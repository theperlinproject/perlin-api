#pragma once
#include <array>
#include <charconv>
#include <chrono>
#include <concepts>
#include <cstdint>
#include <format>
#include <functional>
#include <memory>
#include <optional>
#include <tuple>
#include <string>
#include <string_view>
#include <type_traits>
#include <unordered_map>
#include <variant>
#include <utility>
#include <vector>

#include "perlin/abi.hpp"
#include "perlin/act.hpp"
#include "perlin/game.hpp"
#include "perlin/gfx.hpp"
#include "perlin/input.hpp"
#include "perlin/io.hpp"
#include "perlin/rpc.hpp"
#include "perlin/settings.hpp"
#include "perlin/types.hpp"
#include "perlin/ui.hpp"

namespace perlin {
    enum class Flow { pass, cancel };

    namespace log {
        inline void write(int level, std::string_view text) {
            abi::Writer w;
            w.put<int32_t>(level).str(text);
            (void)detail::call_void(Op::Log, w);
        }
        template <class... Args> void debug(std::format_string<Args...> fmt, Args&&... args) {
            write(0, std::format(fmt, std::forward<Args>(args)...));
        }
        template <class... Args> void info(std::format_string<Args...> fmt, Args&&... args) {
            write(1, std::format(fmt, std::forward<Args>(args)...));
        }
        template <class... Args> void warn(std::format_string<Args...> fmt, Args&&... args) {
            write(2, std::format(fmt, std::forward<Args>(args)...));
        }
        template <class... Args> void error(std::format_string<Args...> fmt, Args&&... args) {
            write(3, std::format(fmt, std::forward<Args>(args)...));
        }
    }

    template <abi::Event E> struct EventTag {
        using Payload = abi::payload_t<E>;
        static constexpr abi::Event id = E;
    };

}

#include "perlin/gen/event_tags.hpp"

namespace perlin {

    template <class T>
    concept EventTagLike = requires {
        typename T::Payload;
        { T::id } -> std::convertible_to<abi::Event>;
    };

}

#include "perlin/detail/runtime/keys.hpp"

namespace perlin {
    inline Result<void> set_mod_icon(std::string_view relative_png) {
        abi::Writer w;
        w.write(relative_png);
        return detail::call_void(Op::IconSet, w);
    }

}

#include "perlin/detail/runtime/commands.hpp"

namespace perlin {
    enum class TimerId : uint32_t {};

    class Context {
    public:
        using Duration = std::chrono::duration<double>;

        template <EventTagLike Tag, class Fn> void on(Fn&& fn) {
            add_handler(Tag::id, wrap<typename Tag::Payload>(std::forward<Fn>(fn)));
        }
        template <abi::Event E, class Fn> void on(Fn&& fn) { on<EventTag<E>>(std::forward<Fn>(fn)); }

        template <class Fn> void on_chat(Fn&& fn) { on<event::ChatReceived>(std::forward<Fn>(fn)); }
        template <class Fn> void on_tick(Fn&& fn) { on<event::Tick>(std::forward<Fn>(fn)); }
        template <class Fn> void on_frame(Fn&& fn) { on<event::Frame>(std::forward<Fn>(fn)); }
        template <class Fn> void on_unload(Fn&& fn) { unload_handlers.push_back(std::forward<Fn>(fn)); }

        template <class Rep, class Period, class Fn>
        TimerId after(std::chrono::duration<Rep, Period> delay, Fn&& fn) {
            return add_timer(std::chrono::duration_cast<Duration>(delay), Duration::zero(),
                             std::forward<Fn>(fn));
        }
        template <class Rep, class Period, class Fn>
        TimerId every(std::chrono::duration<Rep, Period> period, Fn&& fn) {
            const auto p = std::chrono::duration_cast<Duration>(period);
            return add_timer(p, p, std::forward<Fn>(fn));
        }
        void cancel(TimerId timer) {
            for (auto& t : timers)
                if (t.id == timer)
                    t.alive = false;
        }

        template <meta::fixed_string Name, class Fn> void command(std::string_view description, Fn&& fn) {
            using Fun = std::remove_cvref_t<Fn>;
            const std::string name(Name.view());
            if constexpr (detail_cmd::takes_call<Fun>()) {
                add_command(name, "", std::string(description),
                            [f = std::forward<Fn>(fn)](const CommandCall& c) mutable { f(c); });
            } else {
                using Args = typename detail_cmd::signature<Fun>::args;
                const std::string usage =
                    detail_cmd::usage_of<Args>(std::make_index_sequence<std::tuple_size_v<Args>>{});
                add_command(name, usage, std::string(description),
                            [f = std::forward<Fn>(fn), usage, name](const CommandCall& c) mutable {
                                Args values{};
                                const bool ok = [&]<size_t... I>(std::index_sequence<I...>) {
                                    return (detail_cmd::parse_arg<std::tuple_element_t<I, Args>>(
                                                c, I, std::get<I>(values)) &&
                                            ...);
                                }(std::make_index_sequence<std::tuple_size_v<Args>>{});
                                if (!ok) {
                                    c.reply("Usage: /{}{}", name, usage);
                                    return;
                                }
                                std::apply(f, std::move(values));
                            });
            }
        }

        template <class Fn>
        void command(std::string name, std::string usage, std::string description, Fn&& fn) {
            add_command(name, usage, description, std::forward<Fn>(fn));
        }

        template <meta::fixed_string Id, class Fn>
        void bind(std::string_view label, Key default_key, Fn&& fn) {
            bind(std::string(Id.view()), std::string(label), default_key, std::forward<Fn>(fn));
        }
        template <class Fn> void bind(std::string id, std::string label, Key default_key, Fn&& fn) {
            abi::Writer w;
            w.write(id, label, key_id(default_key));
            (void)detail::call_void(Op::KeyRegister, w);
            keys[id] = wrap_key(std::forward<Fn>(fn));
        }

        template <class C, class R, class... A> static auto member(C* self, R (C::*fn)(A...)) {
            return [self, fn](A... a) -> R { return (self->*fn)(std::forward<A>(a)...); };
        }
        template <class C, class R, class... A> static auto member(const C* self, R (C::*fn)(A...) const) {
            return [self, fn](A... a) -> R { return (self->*fn)(std::forward<A>(a)...); };
        }
        template <meta::fixed_string Name, class C, class F>
            requires std::is_member_function_pointer_v<F>
        void command(std::string_view description, C* self, F fn) {
            command<Name>(description, member(self, fn));
        }
        template <meta::fixed_string Id, class C, class F>
            requires std::is_member_function_pointer_v<F>
        void bind(std::string_view label, Key default_key, C* self, F fn) {
            bind<Id>(label, default_key, member(self, fn));
        }
        template <meta::fixed_string Layer, class C, class F>
            requires std::is_member_function_pointer_v<F>
        void hud(C* self, F fn, int z = 0) {
            hud<Layer>(member(self, fn), z);
        }
        Context& raw() { return *this; }

        template <meta::fixed_string Layer, class Fn> void hud(Fn&& fn, int z = 0) {
            hud(std::string(Layer.view()), std::forward<Fn>(fn), z);
        }
        template <class Fn> void hud(std::string layer, Fn&& fn, int z = 0) {
            layers.push_back({std::move(layer), z, std::forward<Fn>(fn), {}});
        }

        template <class... Args> void print(std::format_string<Args...> fmt, Args&&... args) {
            (void)act::message(fmt, std::forward<Args>(args)...);
        }

        template <class T, class Fn> void on_change(const Setting<T>& setting, Fn&& fn) {
            change_handlers[std::string(setting.id())].push_back(
                [f = std::forward<Fn>(fn)](const std::string& value) mutable {
                    if constexpr (std::is_invocable_v<Fn&, T>)
                        f(detail_settings::parse<T>(value));
                    else
                        f();
                });
        }
        template <class Fn> void on_press(const Button& button, Fn&& fn) {
            press_handlers[std::string(button.id())] = std::forward<Fn>(fn);
        }
        template <class Fn> void on_setting_changed(Fn&& fn) {
            setting_observers.push_back(std::forward<Fn>(fn));
        }

        Config& config() {
            if (!cfg)
                cfg = std::make_unique<Config>();
            return *cfg;
        }

        uint64_t tick_count() const { return ticks; }
        double uptime() const { return elapsed; }

        void dispatch(abi::Event id, abi::Reader& r, uint32_t& flags);
        void run_unload();

        using Subscriptions = std::array<uint32_t, abi::kSubscriptionWords>;
        Subscriptions subscriptions() const {
            Subscriptions mask{};
            const auto set = [&mask](uint32_t id) {
                if (id / 32 < mask.size())
                    mask[id / 32] |= 1u << (id % 32);
            };
            set(static_cast<uint32_t>(abi::Event::HttpResponse));
            set(static_cast<uint32_t>(abi::Event::SettingChanged));
            for (const auto& entry : handlers)
                if (!entry.second.empty())
                    set(static_cast<uint32_t>(entry.first));
            if (!timers.empty())
                set(static_cast<uint32_t>(abi::Event::Tick));
            if (!layers.empty())
                set(static_cast<uint32_t>(abi::Event::Frame));
            if (!commands.empty())
                set(static_cast<uint32_t>(abi::Event::Command));
            if (!keys.empty())
                set(static_cast<uint32_t>(abi::Event::Key));
            return mask;
        }

    private:
        struct Timer {
            TimerId id;
            double due, period;
            std::function<void()> fn;
            bool alive = true;
        };
        struct Layer {
            std::string name;
            int z;
            std::function<void(ui::Canvas&)> draw;
            std::vector<uint8_t> last;
        };
        using Handler = std::function<Flow(abi::Reader&)>;

        template <class P, class Fn> Handler wrap(Fn&& fn) {
            return [f = std::forward<Fn>(fn)](abi::Reader& r) mutable -> Flow {
                if constexpr (std::is_same_v<P, abi::EventNothing>) {
                    if constexpr (std::is_void_v<std::invoke_result_t<Fn&>>) {
                        f();
                        return Flow::pass;
                    } else {
                        return f();
                    }
                } else {
                    P payload = r.read<P>();
                    if constexpr (std::is_invocable_v<Fn&>) {
                        if constexpr (std::is_void_v<std::invoke_result_t<Fn&>>) {
                            f();
                            return Flow::pass;
                        } else {
                            return f();
                        }
                    } else if constexpr (std::is_void_v<std::invoke_result_t<Fn&, const P&>>) {
                        f(payload);
                        return Flow::pass;
                    } else {
                        return f(payload);
                    }
                }
            };
        }

        template <class Fn> std::function<void(bool)> wrap_key(Fn&& fn) {
            if constexpr (std::is_invocable_v<Fn&, bool>)
                return std::forward<Fn>(fn);
            else
                return [f = std::forward<Fn>(fn)](bool down) mutable {
                    if (down)
                        f();
                };
        }

        void add_handler(abi::Event id, Handler h) {
            handlers[static_cast<uint32_t>(id)].push_back(std::move(h));
        }

        void add_command(const std::string& name, const std::string& usage, const std::string& description,
                         std::function<void(const CommandCall&)> fn) {
            abi::Writer w;
            w.write(name, usage.empty() ? std::string("/") + name : "/" + name + usage, description);
            (void)detail::call_void(Op::CommandRegister, w);
            commands[name] = std::move(fn);
        }

    public:
        void remove_command(const std::string& name) {
            abi::Writer w;
            w.write(name);
            (void)detail::call_void(Op::CommandUnregister, w);
            commands.erase(name);
        }
        template <meta::fixed_string Name> void remove_command() { remove_command(std::string(Name.view())); }

    private:
        template <class Fn> TimerId add_timer(Duration delay, Duration period, Fn&& fn) {
            const TimerId id = static_cast<TimerId>(next_timer++);
            timers.push_back({id, elapsed + delay.count(), period.count(), std::forward<Fn>(fn), true});
            return id;
        }

        void run_timers();
        void draw_layers(const abi::EventFrame& frame);
        static std::vector<std::string> split(const std::string& text);

        std::unordered_map<uint32_t, std::vector<Handler>> handlers;
        std::vector<std::function<void()>> unload_handlers;
        std::vector<Timer> timers;
        std::vector<Layer> layers;
        std::unordered_map<std::string, std::function<void(const CommandCall&)>> commands;
        std::unordered_map<std::string, std::function<void(bool)>> keys;
        std::unordered_map<std::string, std::vector<std::function<void(const std::string&)>>> change_handlers;
        std::unordered_map<std::string, std::function<void()>> press_handlers;
        std::vector<std::function<void(const abi::EventSettingChanged&)>> setting_observers;
        std::unique_ptr<Config> cfg;
        uint32_t next_timer = 1;
        uint64_t ticks = 0;
        double elapsed = 0;
    };

}

#include "perlin/detail/runtime/dispatch.hpp"

namespace perlin {
    namespace detail {
        inline Context& context() {
            static Context ctx;
            return ctx;
        }
    }
}

#include "perlin/detail/runtime/exports.hpp"
