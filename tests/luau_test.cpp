#include "host/LuauRuntime.hpp"
#include <chrono>
#include <iostream>
#include <stdexcept>
using namespace perlin;
using namespace perlin::mods;

int main() {
    std::string error;
    int logs = 0;
    LuauRuntime vm([&](uint32_t op, std::span<const uint8_t> input, uint8_t* out, uint32_t cap,
                       std::string&) -> int32_t {
        abi::Reader reader(input.data(), input.size());
        switch (static_cast<abi::Op>(op)) {
        case abi::Op::Log:
            if (reader.get<int32_t>() != 1 || reader.str() != "hello" || !reader.Ok() || reader.Remaining())
                return -3;
            ++logs;
            return 0;
        case abi::Op::EntityById:
            if (reader.get<uint64_t>() != UINT64_MAX)
                return -3;
            return -5;
        case abi::Op::Clock:
            if (cap < 8)
                return -24;
            std::memset(out, 0xff, 8);
            return 8;
        case abi::Op::Options:
            if (cap < 8192)
                return -(abi::kNeedMoreBase + 8192);
            std::memset(out, 0, 8192);
            return 8192;
        default:
            return -2;
        }
    });
    auto check = [&](bool ok) {
        if (!ok)
            throw std::runtime_error("Luau test failed: " + error);
    };
    auto load = [&](LuauRuntime& runtime, std::string_view script) {
        return runtime.Load("test.luau", {reinterpret_cast<const uint8_t*>(script.data()), script.size()},
                            error);
    };
    // Compare every script name and numeric ID with the C++ backend.
    LuauRuntime surface({});
    std::string probe;
    for (const auto op : abi::kAllOps) {
        const auto name = std::string(abi::NameOf(op));
        probe += "assert(papi.Op." + name + " == " + std::to_string(uint32_t(op)) + " and type(papi." + name +
                 ") == 'function')\n";
    }
    for (const auto event : abi::kAllEvents) {
        const auto name = std::string(abi::NameOf(event));
        probe += "assert(papi.Event." + name + " == " + std::to_string(uint32_t(event)) + ")\n";
        probe += "papi.on('" + name + "', function() end)\n";
    }
    check(load(surface, probe));
    for (const auto event : abi::kAllEvents)
        check(Subscribed(surface.Wanted(), event));
    check(load(vm, R"(
        assert(io == nil and loadfile == nil and os.execute == nil)
        assert(papi == perlin and papi.ApiRevision > 0)
        for name in pairs(papi.Op) do assert(type(papi[name]) == 'function', name) end
        assert(papi.Clock() == -1)
        assert(#papi.raw(papi.Op.Clock, '') == 8)
        assert(#papi.Options() == 8192)
        local _, err = papi.EntityById({id='18446744073709551615'})
        assert(err == papi.Enum.Status.NotFound)
        assert(not pcall(papi.InventorySelect,{slot=2^40}))
        assert(papi.Log({text='hello', level=papi.Enum.LogLevel.Info}))
        papi.on('Tick', function(t)
            assert(t.tick == '18446744073709551615' and t.dt == 0.25)
            return true
        end)
        papi.on(papi.Event.Frame, function(f) return f.fps == 60 end)
    )"));
    check(logs == 1 && Subscribed(vm.Wanted(), abi::Event::Tick) &&
          !Subscribed(vm.Wanted(), abi::Event::Key));
    abi::Writer writer;
    writer.write(abi::EventTick{.dt = 0.25f, .tick = UINT64_MAX});
    uint32_t flags = 0;
    check(vm.Event(uint32_t(abi::Event::Tick), writer.data, flags, error) && flags == 1);
    writer.Clear();
    writer.write(abi::EventFrame{.fps = 60});
    const auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < 100000; ++i)
        check(vm.Event(uint32_t(abi::Event::Frame), writer.data, flags, error) && flags == 1);
    std::cout << std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - start).count() /
                     100000
              << " ns/frame callback\n";
    LuauRuntime bad({});
    check(!load(bad, "local x = ") && !error.empty());
    LuauRuntime loop({});
    check(load(loop, "papi.on('Tick',function() while true do end end)"));
    loop.Interrupt();
    check(!loop.Event(uint32_t(abi::Event::Tick), writer.data, flags, error));
}
