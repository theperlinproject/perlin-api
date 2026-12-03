#include "perlin/host.hpp"

#include <cstdio>
#include <cstdlib>

namespace abi = perlin::abi;
namespace host = abi::host;
using abi::Op;
using abi::Status;
using host::Result;

static unsigned checks = 0;
static void Check(bool ok, const char* condition, int line) {
    ++checks;
    if (!ok) {
        std::fprintf(stderr, "host dispatch check failed at line %d: %s\n", line, condition);
        std::exit(1);
    }
}
#define CHECK(...) Check(bool(__VA_ARGS__), #__VA_ARGS__, __LINE__)

struct Context {
    unsigned calls = 0;
    Status failure = Status::Ok;
    Result<int64_t> clock = int64_t{73};
};

// The shared SDK historically also accepted expected-like custom handlers.
struct CustomResult {
    bool success;
    int64_t value;
    bool has_value() const { return success; }
    Status error() const { return Status::NotFound; }
    explicit operator bool() const { return success; }
    int64_t operator*() const { return value; }
};

int main() {
    Context ctx;
    host::OpTable<Context> table;
    const std::vector<uint8_t> bytes{0, 0xff, 0x80, 0x42};
    const uint32_t storage = static_cast<uint32_t>(abi::Permission::Storage);
    const uint32_t sockets = static_cast<uint32_t>(abi::Permission::Sockets);

    // The two registrations below reproduce the exact return types from
    // PluginHost.cpp in the MSVC WindowsStore failure.
    table.Handle<Op::StorageRead>([&](Context& c, const abi::StorageReadRequest& req) -> Result<abi::RestBytes> {
        ++c.calls;
        if (c.failure != Status::Ok)
            return std::unexpected(c.failure);
        if (req.path == "missing")
            return std::unexpected(Status::NotFound);
        return abi::RestBytes{req.path == "empty" ? std::vector<uint8_t>{} : bytes};
    });
    table.Handle<Op::SocketOpen>([](Context& c, const abi::SocketOpenRequest&) -> Result<void> {
        ++c.calls;
        if (c.failure != Status::Ok)
            return std::unexpected(c.failure);
        return {};
    });
    table.Handle<Op::StorageWrite>([](Context& c, const abi::StorageWriteRequest&) -> Result<void> {
        ++c.calls;
        if (c.failure != Status::Ok)
            return std::unexpected(c.failure);
        return {};
    });
    table.Handle<Op::StorageExists>([](Context& c, const abi::StorageExistsRequest& req) -> Result<bool> {
        ++c.calls;
        if (c.failure != Status::Ok)
            return std::unexpected(c.failure);
        return req.path != "missing";
    });
    table.Handle<Op::StorageList>([](Context& c, const abi::StorageListRequest&) -> Result<abi::StorageListResponse> {
        ++c.calls;
        if (c.failure != Status::Ok)
            return std::unexpected(c.failure);
        return abi::StorageListResponse{{"a", "b/c"}};
    });
    table.Handle<Op::Log>([](Context& c, const abi::LogRequest&) { ++c.calls; });
    table.Handle<Op::CommandUnregister>([](Context& c, const abi::CommandUnregisterRequest&) -> Status {
        ++c.calls;
        return c.failure;
    });
    table.Handle<Op::Clock>([](Context& c) -> int64_t {
        ++c.calls;
        return 0x123456789abcdefLL;
    });

    abi::Writer out;
    auto call = [&](Op op, const abi::Writer& in, uint32_t granted = ~uint32_t{0}) {
        out.Clear();
        return table.Call(ctx, static_cast<uint32_t>(op), in.data, out, granted);
    };
    auto encode = [](const auto& request) {
        abi::Writer w;
        w.write(request);
        return w;
    };
    auto read = encode(abi::StorageReadRequest{"test"});
    auto empty = encode(abi::StorageReadRequest{"empty"});
    auto missing = encode(abi::StorageReadRequest{"missing"});
    auto socket = encode(abi::SocketOpenRequest{});
    auto write = encode(abi::StorageWriteRequest{"test", bytes});
    auto exists = encode(abi::StorageExistsRequest{"missing"});
    auto list = encode(abi::StorageListRequest{"dir"});
    auto log = encode(abi::LogRequest{});
    auto command = encode(abi::CommandUnregisterRequest{});
    abi::Writer noargs;

    CHECK(call(Op::StorageRead, read, storage) == Status::Ok);
    CHECK(out.data == bytes); // RestBytes must be raw bytes, not an expected or length-prefixed vector.
    CHECK(ctx.calls == 1);
    CHECK(call(Op::StorageRead, empty, storage) == Status::Ok);
    CHECK(out.data.empty());
    CHECK(call(Op::StorageRead, missing, storage) == Status::NotFound);
    CHECK(out.data.empty());
    CHECK(ctx.calls == 3);
    CHECK(call(Op::StorageRead, read, 0) == Status::Denied);
    CHECK(out.data.empty());
    CHECK(ctx.calls == 3);
    for (size_t n = 0; n < read.Size(); ++n) {
        abi::Writer truncated;
        truncated.raw(read.Data(), n);
        CHECK(call(Op::StorageRead, truncated, storage) == Status::BadArguments);
        CHECK(out.data.empty());
        CHECK(ctx.calls == 3);
    }
    CHECK(call(Op::StorageRead, read, sockets) == Status::Denied);
    CHECK(ctx.calls == 3);

    CHECK(call(Op::SocketOpen, socket, sockets) == Status::Ok);
    CHECK(out.data.empty());
    CHECK(ctx.calls == 4);
    CHECK(call(Op::SocketOpen, socket, storage) == Status::Denied);
    CHECK(ctx.calls == 4);
    CHECK(call(Op::StorageWrite, write, storage) == Status::Ok);
    CHECK(out.data.empty());
    CHECK(call(Op::StorageExists, exists, storage) == Status::Ok);
    CHECK(out.data == std::vector<uint8_t>{0});
    CHECK(call(Op::StorageList, list, storage) == Status::Ok);
    CHECK(out.data == encode(abi::StorageListResponse{{"a", "b/c"}}).data);
    CHECK(call(Op::Log, log, 0) == Status::Ok);
    CHECK(out.data.empty());
    CHECK(call(Op::CommandUnregister, command) == Status::Ok);
    CHECK(out.data.empty());
    CHECK(call(Op::Clock, noargs) == Status::Ok);
    CHECK(out.data == encode(int64_t{0x123456789abcdefLL}).data);

    // Every ABI error propagates unchanged for both expected<T> and expected<void>.
    for (Status status : {Status::UnknownOp, Status::Denied, Status::BadArguments,
                          Status::Unavailable, Status::NotFound, Status::Failed}) {
        ctx.failure = status;
        const unsigned before = ctx.calls;
        CHECK(call(Op::StorageRead, read, storage) == status);
        CHECK(out.data.empty());
        CHECK(call(Op::StorageWrite, write, storage) == status);
        CHECK(out.data.empty());
        CHECK(call(Op::StorageList, list, storage) == status);
        CHECK(out.data.empty());
        CHECK(call(Op::StorageExists, exists, storage) == status);
        CHECK(out.data.empty());
        CHECK(call(Op::SocketOpen, socket, sockets) == status);
        CHECK(out.data.empty());
        CHECK(call(Op::CommandUnregister, command) == status);
        CHECK(out.data.empty());
        CHECK(ctx.calls == before + 6);
    }
    ctx.failure = Status::Ok;
    CHECK(call(static_cast<Op>(0xffffffffu), noargs) == Status::UnknownOp);
    CHECK(out.data.empty());

    // No-request handlers exercise the other invocation signature.
    table.Handle<Op::Clock>([](Context& c) -> Result<int64_t> { return c.clock; });
    CHECK(call(Op::Clock, noargs) == Status::Ok);
    CHECK(out.data == encode(int64_t{73}).data);
    ctx.clock = std::unexpected(Status::Unavailable);
    CHECK(call(Op::Clock, noargs) == Status::Unavailable);
    CHECK(out.data.empty());
    table.Handle<Op::Clock>([](Context& c) -> const Result<int64_t>& { return c.clock; });
    CHECK(call(Op::Clock, noargs) == Status::Unavailable);
    CHECK(out.data.empty());
    ctx.clock = int64_t{98};
    CHECK(call(Op::Clock, noargs) == Status::Ok);
    CHECK(out.data == encode(int64_t{98}).data);
    table.Handle<Op::Clock>([](Context& c) -> CustomResult { return {c.failure == Status::Ok, 99}; });
    CHECK(call(Op::Clock, noargs) == Status::Ok);
    CHECK(out.data == encode(int64_t{99}).data);
    ctx.failure = Status::NotFound;
    CHECK(call(Op::Clock, noargs) == Status::NotFound);
    CHECK(out.data.empty());
    // A no-response handler's non-status value was always intentionally discarded.
    table.Handle<Op::Log>([](Context& c, const abi::LogRequest&) { return ++c.calls; });
    const unsigned before = ctx.calls;
    CHECK(call(Op::Log, log) == Status::Ok);
    CHECK(ctx.calls == before + 1);
    CHECK(out.data.empty());
    std::printf("host dispatch: %u checks passed\n", checks);
}
