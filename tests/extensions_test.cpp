#include "perlin/host.hpp"
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>

namespace abi = perlin::abi;
using abi::Op;
using abi::Status;
static unsigned checks = 0;
#define CHECK(...) do { ++checks; if (!(__VA_ARGS__)) { \
    std::fprintf(stderr, "extension check failed on line %d: %s\n", __LINE__, #__VA_ARGS__); \
    std::exit(1); } } while (false)

struct Context { unsigned calls = 0; Status status = Status::Ok; };

// Instantiate the real SDK adapter for every restored typed operation, with
// both successful and failing expected results. No game dependencies needed.
template<Op O, uint32_t Id> void CheckOperation() {
    using Spec = abi::OpSpec<O>;
    using Req = typename Spec::Request;
    using Res = typename Spec::Response;
    static_assert(static_cast<uint32_t>(O) == Id);
    abi::host::OpTable<Context> table;
    table.Handle<O>([](Context& c, const auto&...) {
        ++c.calls;
        if constexpr (std::is_same_v<Res, abi::Nothing>) {
            return c.status == Status::Ok ? std::expected<void,Status>{} : std::expected<void,Status>{std::unexpected(c.status)};
        } else {
            return c.status == Status::Ok ? std::expected<Res,Status>{Res{}} : std::expected<Res,Status>{std::unexpected(c.status)};
        }
    });
    abi::Writer in, out, expected;
    if constexpr (!std::is_same_v<Req, abi::Nothing>) in.write(Req{});
    if constexpr (!std::is_same_v<Res, abi::Nothing>) expected.write(Res{});
    Context ctx;
    CHECK(table.Call(ctx, Id, in.data, out, ~uint32_t{0}) == Status::Ok);
    CHECK(ctx.calls == 1);
    CHECK(out.data == expected.data);
    out.Clear();
    ctx.status = Status::Unavailable;
    CHECK(table.Call(ctx, Id, in.data, out, ~uint32_t{0}) == Status::Unavailable);
    CHECK(ctx.calls == 2 && out.data.empty());
    if constexpr (Spec::kPermission != 0u) {
        CHECK(table.Call(ctx, Id, in.data, out, 0) == Status::Denied);
        CHECK(ctx.calls == 2 && out.data.empty());
    }
    if (!in.data.empty()) {
        auto truncated = std::span<const uint8_t>(in.data).first(in.data.size()-1);
        CHECK(table.Call(ctx, Id, truncated, out, ~uint32_t{0}) == Status::BadArguments);
        CHECK(ctx.calls == 2 && out.data.empty());
    }
}

int main() {
    static_assert(abi::kApiRevision == 5);
    static_assert(sizeof(abi::ScreenRoute) == 1);
    static_assert(static_cast<uint32_t>(abi::Event::ScreenReplaceFrame) == 80);
    static_assert(abi::EventSpec<abi::Event::ScreenReplaceFrame>::kCancellable);
    static_assert(std::is_same_v<abi::payload_t<abi::Event::ScreenReplaceFrame>, abi::EventScreenReplace>);
    static_assert(std::is_same_v<abi::OpSpec<Op::ScreenReplace>::Request, abi::ScreenReplacement>);
    std::map<abi::ScreenRoute,std::string> routes;
    for (uint8_t route = 0; route < 12; ++route) {
        auto kind = static_cast<abi::ScreenRoute>(route);
        routes.emplace(kind, "plugin");
        abi::Writer w;
        w.write(abi::ScreenReplacement{kind, true});
        CHECK(w.data == std::vector<uint8_t>({route, 1}));
        auto payload = abi::host::Encode<abi::Event::ScreenReplaceFrame>({kind, 640, 480, 1.0f, 2.0f});
        CHECK(payload.Size() == 17 && payload.data.front() == route);
        abi::Reader r(payload.Data(), payload.Size());
        auto event = r.read<abi::EventScreenReplace>();
        CHECK(r.Ok() && !r.Remaining());
        CHECK(event.route == kind && event.guiWidth == 640 && event.guiHeight == 480 && event.mouseX == 1.f && event.mouseY == 2.f);
    }
    CHECK(routes.size() == 12);
    CheckOperation<Op::ServicePublish, 0x8200>();
    CheckOperation<Op::ServiceRemove, 0x8201>();
    CheckOperation<Op::ServiceList, 0x8202>();
    CheckOperation<Op::PluginProfileGet, 0x8203>();
    CheckOperation<Op::PluginProfileReset, 0x8204>();
    CheckOperation<Op::PluginReloadSelf, 0x8205>();
    CheckOperation<Op::PluginProfileEnable, 0x8206>();
    CheckOperation<Op::RuntimeAssetsReplace, 0x8210>();
    CheckOperation<Op::RuntimeAssetsList, 0x8211>();
    CheckOperation<Op::AudioVoiceStart, 0x8220>();
    CheckOperation<Op::AudioVoiceUpdate, 0x8221>();
    CheckOperation<Op::AudioVoiceSeek, 0x8222>();
    CheckOperation<Op::AudioVoiceStop, 0x8223>();
    CheckOperation<Op::AudioVoiceList, 0x8224>();
    CheckOperation<Op::AudioMixerGet, 0x8225>();
    CheckOperation<Op::AudioMixerSet, 0x8226>();
    CheckOperation<Op::ScreenReplace, 0x8230>();
    CheckOperation<Op::ScreenReplaceList, 0x8231>();
    CheckOperation<Op::ScreenCloseCustom, 0x8232>();
    CheckOperation<Op::VirtualSectionSet, 0x8240>();
    CheckOperation<Op::VirtualChunkRemove, 0x8241>();
    CheckOperation<Op::LocalActorMove, 0x8250>();
    CheckOperation<Op::LocalActorVariableSet, 0x8251>();
    CheckOperation<Op::LocalActorVariableRemove, 0x8252>();
    CheckOperation<Op::PostEffectGet, 0x8260>();
    CheckOperation<Op::PostEffectAvailable, 0x8261>();
    std::printf("restored extension ABI: %u checks passed\n", checks);
}
