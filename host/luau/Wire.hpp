#pragma once
#include "host/PluginCore.hpp"
#include <lua.h>
#include <lualib.h>
#include <charconv>
#include <cmath>
#include <limits>

namespace perlin::mods::luau {
    enum class Kind {
        Void,
        Bool,
        U8,
        U16,
        U32,
        U64,
        I8,
        I16,
        I32,
        I64,
        F32,
        F64,
        String,
        Bytes,
        RestBytes,
        RestText,
        Record,
        Optional,
        List,
        Pair,
        Array
    };
    struct Type {
        Kind kind;
        unsigned a = 0, b = 0;
    };
    struct Field {
        const char* name;
        unsigned type;
        double initial;
    };
    struct Operation {
        const char* name;
        unsigned id, request, response;
    };
    struct Event {
        const char* name;
        unsigned id, payload;
    };
    struct Constant {
        const char* group;
        const char* name;
        double value;
    };
#include "Schema.inc"
    constexpr auto eventIndex = [] {
        std::array<const Event*, kMaxSubscriptionWords * 32> index{};
        for (auto& e : events)
            index.at(e.id) = &e;
        return index;
    }();
    static_assert(std::size(operations) == abi::kAllOps.size() &&
                  std::size(events) == abi::kAllEvents.size());
    constexpr size_t maxWire = 32u << 20;
    constexpr double exact = 9007199254740991.;

    template <class T> T integer(lua_State* L) {
        if constexpr (sizeof(T) == 8) {
            if (lua_type(L, -1) == LUA_TSTRING) {
                size_t n;
                auto p = lua_tolstring(L, -1, &n);
                T value{};
                auto r = std::from_chars(p, p + n, value);
                if (r.ec != std::errc{} || r.ptr != p + n)
                    luaL_error(L, "invalid 64-bit integer");
                return value;
            }
        }
        auto x = luaL_checknumber(L, -1);
        if (!std::isfinite(x) || x != std::trunc(x) || std::abs(x) > exact ||
            x < double(std::numeric_limits<T>::lowest()) || x > double(std::numeric_limits<T>::max()))
            luaL_error(L, "integer out of range (use decimal strings for large IDs)");
        return static_cast<T>(x);
    }
    template <class T> void push64(lua_State* L, T v) {
        if (std::abs(double(v)) <= exact)
            lua_pushnumber(L, double(v));
        else {
            char buf[32];
            auto r = std::to_chars(buf, buf + sizeof(buf), v);
            lua_pushlstring(L, buf, r.ptr - buf);
        }
    }

    inline void encode(lua_State* L, abi::Writer& w, unsigned index, double initial = 0) {
        luaL_checkstack(L, 4, "nested request");
        if (w.Size() > maxWire)
            luaL_error(L, "request too large");
        const Type t = types[index];
        const bool absent = lua_isnil(L, -1);
        switch (t.kind) {
        case Kind::Void:
            break;
        case Kind::Bool:
            w.boolean(absent ? initial != 0 : luaL_checkboolean(L, -1));
            break;
#define INT_CASE(K, T)                                                                                       \
    case Kind::K:                                                                                            \
        w.put<T>(absent ? static_cast<T>(initial) : integer<T>(L));                                          \
        break
            INT_CASE(U8, uint8_t);
            INT_CASE(I8, int8_t);
            INT_CASE(U16, uint16_t);
            INT_CASE(I16, int16_t);
            INT_CASE(U32, uint32_t);
            INT_CASE(I32, int32_t);
            INT_CASE(U64, uint64_t);
            INT_CASE(I64, int64_t);
#undef INT_CASE
        case Kind::F32:
            w.put<float>(float(absent ? initial : luaL_checknumber(L, -1)));
            break;
        case Kind::F64:
            w.put<double>(absent ? initial : luaL_checknumber(L, -1));
            break;
        case Kind::String:
        case Kind::Bytes:
        case Kind::RestText:
        case Kind::RestBytes: {
            size_t n = 0;
            const void* p = absent                ? ""
                            : lua_isbuffer(L, -1) ? lua_tobuffer(L, -1, &n)
                                                  : static_cast<const void*>(luaL_checklstring(L, -1, &n));
            if (n > maxWire - w.Size())
                luaL_error(L, "request too large");
            if (t.kind == Kind::String || t.kind == Kind::Bytes)
                w.bytes(p, n);
            else
                w.raw(p, n);
            break;
        }
        case Kind::Optional:
            w.boolean(!absent);
            if (!absent)
                encode(L, w, t.a);
            break;
        case Kind::Record: {
            if (!absent)
                luaL_checktype(L, -1, LUA_TTABLE);
            for (unsigned j = 0; j < t.b; ++j) {
                const auto& f = fields[t.a + j];
                if (absent)
                    lua_pushnil(L);
                else
                    lua_rawgetfield(L, -1, f.name);
                encode(L, w, f.type, f.initial);
                lua_pop(L, 1);
            }
            break;
        }
        case Kind::Pair:
        case Kind::List:
        case Kind::Array: {
            if (!absent)
                luaL_checktype(L, -1, LUA_TTABLE);
            unsigned n = absent ? 0 : lua_objlen(L, -1);
            if (t.kind == Kind::List)
                w.put<uint32_t>(n);
            else {
                unsigned required = t.kind == Kind::Pair ? 2 : t.b;
                if (!absent && n != required)
                    luaL_error(L, "incorrect array length");
                n = required;
            }
            if (n > maxWire)
                luaL_error(L, "list too large");
            for (unsigned j = 0; j < n; ++j) {
                if (absent)
                    lua_pushnil(L);
                else
                    lua_rawgeti(L, -1, j + 1);
                encode(L, w, t.kind == Kind::Pair && j ? t.b : t.a);
                lua_pop(L, 1);
            }
            break;
        }
        }
    }

    inline void decode(lua_State* L, abi::Reader& r, unsigned index) {
        luaL_checkstack(L, 4, "nested response");
        const Type t = types[index];
        switch (t.kind) {
        case Kind::Void:
            lua_pushboolean(L, true);
            break;
        case Kind::Bool:
            lua_pushboolean(L, r.boolean());
            break;
        case Kind::I8:
            lua_pushinteger(L, r.get<int8_t>());
            break;
        case Kind::U8:
            lua_pushinteger(L, r.get<uint8_t>());
            break;
        case Kind::I16:
            lua_pushinteger(L, r.get<int16_t>());
            break;
        case Kind::U16:
            lua_pushinteger(L, r.get<uint16_t>());
            break;
        case Kind::I32:
            lua_pushinteger(L, r.get<int32_t>());
            break;
        case Kind::U32:
            lua_pushunsigned(L, r.get<uint32_t>());
            break;
        case Kind::I64:
            push64(L, r.get<int64_t>());
            break;
        case Kind::U64:
            push64(L, r.get<uint64_t>());
            break;
        case Kind::F32:
            lua_pushnumber(L, r.get<float>());
            break;
        case Kind::F64:
            lua_pushnumber(L, r.get<double>());
            break;
        case Kind::String:
        case Kind::Bytes:
        case Kind::RestText:
        case Kind::RestBytes: {
            size_t n = (t.kind == Kind::Bytes || t.kind == Kind::String) ? r.get<uint32_t>() : r.Remaining();
            if (n > r.Remaining())
                luaL_error(L, "truncated string");
            lua_pushlstring(L, reinterpret_cast<const char*>(r.Cursor()), n);
            r.Skip(n);
            break;
        }
        case Kind::Optional:
            if (r.boolean())
                decode(L, r, t.a);
            else
                lua_pushnil(L);
            break;
        case Kind::Record: {
            lua_createtable(L, 0, t.b);
            for (unsigned j = 0; j < t.b; ++j) {
                const auto& f = fields[t.a + j];
                decode(L, r, f.type);
                lua_rawsetfield(L, -2, f.name);
            }
            break;
        }
        case Kind::List:
        case Kind::Array:
        case Kind::Pair: {
            unsigned n = t.kind == Kind::List ? r.get<uint32_t>() : t.kind == Kind::Array ? t.b : 2;
            if (n > maxWire)
                luaL_error(L, "invalid list length");
            lua_createtable(L, n, 0);
            for (unsigned j = 0; j < n; ++j) {
                decode(L, r, t.kind == Kind::Pair && j ? t.b : t.a);
                lua_rawseti(L, -2, j + 1);
            }
            break;
        }
        }
        if (!r.Ok())
            luaL_error(L, "truncated wire data");
    }
}
