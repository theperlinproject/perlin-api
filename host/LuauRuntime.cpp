#include "host/LuauRuntime.hpp"
#include "luau/Wire.hpp"
#include <Luau/Compiler.h>
#include <chrono>
#include <cstdlib>

namespace perlin::mods {
    using namespace luau;
    struct LuauRuntime::Impl {
        using Timer = std::chrono::steady_clock;
        Timer::time_point deadline;
        std::atomic_bool stopped = false;
        size_t used = 0;
        lua_State* state = nullptr;
        CallHandler host;
        abi::Writer input;
        std::vector<uint8_t> output = std::vector<uint8_t>(4096);
        std::string fatal;
        Subscriptions subscriptions{};
        std::array<int, eventIndex.size()> refs{};
        int trampoline = 0;
        unsigned current = 0;
        std::span<const uint8_t> payload;

        static void* allocate(void* ud, void* ptr, size_t oldSize, size_t size) {
            auto& bytes = static_cast<Impl*>(ud)->used;
            if (!ptr)
                oldSize = 0;
            if (!size) {
                bytes -= oldSize;
                std::free(ptr);
                return nullptr;
            }
            if (size > (64u << 20) - (bytes - oldSize))
                return nullptr;
            auto p = std::realloc(ptr, size);
            if (p)
                bytes = bytes - oldSize + size;
            return p;
        }
        static Impl& self(lua_State* L) {
            return *static_cast<Impl*>(lua_callbacks(L)->userdata);
        }
        static void check(lua_State* L, int gc) {
            if (gc >= 0)
                return;
            auto& s = self(L);
            if (s.stopped.load(std::memory_order_relaxed) || Timer::now() > s.deadline)
                luaL_error(L, "Luau execution interrupted");
        }
        static int on(lua_State* L) {
            auto& s = self(L);
            unsigned id = 0;
            if (lua_type(L, 1) == LUA_TSTRING) {
                size_t len;
                auto p = lua_tolstring(L, 1, &len);
                for (auto& e : events)
                    if (std::string_view(p, len) == e.name) {
                        id = e.id;
                        break;
                    }
            } else
                id = luaL_checkunsigned(L, 1);
            if (id >= eventIndex.size() || !eventIndex[id])
                luaL_error(L, "unknown Perlin event");
            if (!lua_isnil(L, 2))
                luaL_checktype(L, 2, LUA_TFUNCTION);
            auto& ref = s.refs[id];
            int replacement = lua_isnil(L, 2) ? 0 : lua_ref(L, 2);
            if (ref)
                lua_unref(L, ref);
            ref = replacement;
            auto& word = s.subscriptions[id / 32];
            unsigned bit = 1u << (id % 32);
            if (ref)
                word |= bit;
            else
                word &= ~bit;
            return 0;
        }
        static int invoke(lua_State* L) {
            auto& s = self(L);
            const int slot = lua_tointeger(L, lua_upvalueindex(1));
            const Operation* op = slot < 0 ? nullptr : &operations[slot];
            unsigned id = op ? op->id : luaL_checkunsigned(L, 1);
            s.input.Clear();
            if (op) {
                if (lua_gettop(L) != (op->request ? 1 : 0))
                    luaL_error(L, "%s expects %d argument(s)", op->name, op->request ? 1 : 0);
                if (op->request) {
                    if (lua_isnil(L, 1))
                        luaL_error(L, "missing request");
                    encode(L, s.input, op->request);
                }
            } else {
                size_t n;
                auto data = luaL_checklstring(L, 2, &n);
                if (n > maxWire)
                    luaL_error(L, "request too large");
                s.input.raw(data, n);
            }
            if (s.input.Size() > maxWire)
                luaL_error(L, "request too large");
            s.fatal.clear();
            int32_t rc;
            for (;;) {
                check(L, -1);
                rc = s.host(id, s.input.data, s.output.data(), static_cast<uint32_t>(s.output.size()),
                            s.fatal);
                if (!s.fatal.empty() || rc == INT32_MIN)
                    luaL_error(L, "host call failed: %s", s.fatal.c_str());
                if (rc >= -abi::kNeedMoreBase)
                    break;
                auto need = size_t(-int64_t(rc) - abi::kNeedMoreBase);
                if (need <= s.output.size() || need > maxWire)
                    luaL_error(L, "invalid response size");
                s.output.resize(need);
            }
            if (rc < 0) {
                lua_pushnil(L);
                lua_pushinteger(L, rc);
                return 2;
            }
            if (size_t(rc) > s.output.size())
                luaL_error(L, "oversized response");
            if (!op)
                lua_pushlstring(L, reinterpret_cast<char*>(s.output.data()), rc);
            else {
                abi::Reader reader(s.output.data(), rc);
                decode(L, reader, op->response);
            }
            return 1;
        }
        static int dispatch(lua_State* L) {
            auto& s = self(L);
            lua_getref(L, s.refs[s.current]);
            auto type = eventIndex[s.current]->payload;
            if (type) {
                abi::Reader reader(s.payload.data(), s.payload.size());
                decode(L, reader, type);
            }
            lua_call(L, type ? 1 : 0, 1);
            return 1;
        }
        void setup() {
            auto L = state;
            luaL_openlibs(L);
            lua_callbacks(L)->userdata = this;
            lua_pushcfunction(L, dispatch, "Perlin event");
            trampoline = lua_ref(L, -1);
            lua_pop(L, 1);
            lua_createtable(L, 0, std::size(operations) + 32);
            lua_pushcfunction(L, on, "on");
            lua_setfield(L, -2, "on");
            lua_pushinteger(L, -1);
            lua_pushcclosure(L, invoke, "raw", 1);
            lua_setfield(L, -2, "raw");
            lua_newtable(L);
            for (int i = 0; i < int(std::size(operations)); ++i) {
                const auto& o = operations[i];
                lua_pushunsigned(L, o.id);
                lua_setfield(L, -2, o.name);
                lua_pushinteger(L, i);
                lua_pushcclosure(L, invoke, o.name, 1);
                lua_setfield(L, -3, o.name);
            }
            lua_setreadonly(L, -1, true);
            lua_setfield(L, -2, "Op");
            lua_newtable(L);
            for (auto& e : events) {
                lua_pushunsigned(L, e.id);
                lua_setfield(L, -2, e.name);
            }
            lua_setreadonly(L, -1, true);
            lua_setfield(L, -2, "Event");
            lua_newtable(L);
            std::string_view group;
            for (auto& c : constants) {
                if (group != c.group) {
                    if (!group.empty()) {
                        lua_setreadonly(L, -1, true);
                        lua_setfield(L, -2, group.data());
                    }
                    group = c.group;
                    lua_newtable(L);
                }
                lua_pushnumber(L, c.value);
                lua_setfield(L, group.empty() ? -3 : -2, c.name);
            }
            if (!group.empty()) {
                lua_setreadonly(L, -1, true);
                lua_setfield(L, -2, group.data());
            }
            lua_setreadonly(L, -1, true);
            lua_setfield(L, -2, "Enum");
            lua_setreadonly(L, -1, true);
            lua_pushvalue(L, -1);
            lua_setglobal(L, "perlin");
            lua_setglobal(L, "papi");
            luaL_sandbox(L);
            luaL_sandboxthread(L);
            lua_callbacks(L)->interrupt = check;
        }
        bool result(int status, std::string& error) {
            if (!status)
                return true;
            auto p = lua_type(state, -1) == LUA_TSTRING ? lua_tostring(state, -1) : nullptr;
            error = p ? p : "Luau script failed";
            lua_settop(state, 0);
            return false;
        }
        ~Impl() {
            if (state)
                lua_close(state);
        }
    };

    LuauRuntime::LuauRuntime(CallHandler host) : impl(std::make_unique<Impl>()) {
        impl->host = std::move(host);
    }
    LuauRuntime::~LuauRuntime() = default;
    Subscriptions LuauRuntime::Wanted() const {
        return impl->subscriptions;
    }
    void LuauRuntime::Interrupt() {
        impl->stopped.store(true, std::memory_order_relaxed);
    }
    bool LuauRuntime::Load(std::string_view name, std::span<const uint8_t> source, std::string& error) {
        auto& s = *impl;
        if (s.state || source.size() > (2u << 20)) {
            error = "invalid Luau load or source exceeds 2 MiB";
            return false;
        }
        std::string text(source.begin(), source.end());
        if (text.starts_with("\xef\xbb\xbf"))
            text.erase(0, 3);
        auto code = Luau::compile(text, {.optimizationLevel = 2});
        s.state = lua_newstate(Impl::allocate, &s);
        if (!s.state) {
            error = "cannot create Luau state";
            return false;
        }
        s.setup();
        s.deadline = Impl::Timer::now() + std::chrono::seconds(2);
        if (!s.result(luau_load(s.state, ("@" + std::string(name)).c_str(), code.data(), code.size(), 0),
                      error))
            return false;
        return s.result(lua_pcall(s.state, 0, 0, 0), error);
    }
    bool LuauRuntime::Event(uint32_t id, std::span<const uint8_t> payload, uint32_t& flags,
                            std::string& error) {
        auto& s = *impl;
        flags = 0;
        if (id >= s.refs.size() || !s.refs[id])
            return true;
        s.current = id;
        s.payload = payload;
        s.deadline = Impl::Timer::now() + std::chrono::milliseconds(250);
        auto L = s.state;
        lua_getref(L, s.trampoline);
        if (!s.result(lua_pcall(L, 0, 1, 0), error))
            return false;
        flags = lua_isboolean(L, -1) ? (lua_toboolean(L, -1) ? abi::kEventCancel : 0) : lua_tounsigned(L, -1);
        lua_pop(L, 1);
        return true;
    }
}
