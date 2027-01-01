#pragma once
#include "host/PluginCore.hpp"
#include <memory>

namespace perlin::mods {
    class LuauRuntime {
    public:
        explicit LuauRuntime(CallHandler handler);
        ~LuauRuntime();
        bool Load(std::string_view name, std::span<const uint8_t> source, std::string& error);
        bool Event(uint32_t id, std::span<const uint8_t> payload, uint32_t& flags, std::string& error);
        Subscriptions Wanted() const;
        void Interrupt();

    private:
        struct Impl;
        std::unique_ptr<Impl> impl;
    };
}
