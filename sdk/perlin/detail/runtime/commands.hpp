#pragma once

namespace perlin {
    struct CommandCall {
        std::string name;
        std::string raw_args;
        std::vector<std::string> args;

        size_t size() const { return args.size(); }
        bool empty() const { return args.empty(); }
        const std::string& operator[](size_t i) const { return args[i]; }
        std::string_view arg_or(size_t i, std::string_view fallback) const {
            return i < args.size() ? std::string_view(args[i]) : fallback;
        }

        template <class... A> void reply(std::format_string<A...> fmt, A&&... a) const {
            (void)act::message(fmt, std::forward<A>(a)...);
        }
    };

    namespace detail_cmd {
        template <class T> struct is_optional : std::false_type {};
        template <class T> struct is_optional<std::optional<T>> : std::true_type {};

        template <class F> struct signature : signature<decltype(&F::operator())> {};
        template <class C, class R, class... A> struct signature<R (C::*)(A...) const> {
            using args = std::tuple<std::remove_cvref_t<A>...>;
        };
        template <class C, class R, class... A> struct signature<R (C::*)(A...)> {
            using args = std::tuple<std::remove_cvref_t<A>...>;
        };
        template <class R, class... A> struct signature<R (*)(A...)> {
            using args = std::tuple<std::remove_cvref_t<A>...>;
        };

        template <class T> bool parse_value(std::string_view token, T& out) {
            if constexpr (std::is_same_v<T, bool>) {
                if (token == "true" || token == "on" || token == "1" || token == "yes")
                    out = true;
                else if (token == "false" || token == "off" || token == "0" || token == "no")
                    out = false;
                else
                    return false;
                return true;
            } else if constexpr (std::is_same_v<T, std::string>) {
                out = std::string(token);
                return true;
            } else if constexpr (std::is_enum_v<T>) {
                const auto value = meta::enum_cast_nocase<T>(token);
                if (!value)
                    return false;
                out = *value;
                return true;
            } else if constexpr (std::is_floating_point_v<T>) {
                return perlin::detail::parse_floating(token, out);
            } else {
                static_assert(std::is_integral_v<T>, "unsupported command argument type");
                const auto r = std::from_chars(token.data(), token.data() + token.size(), out);
                return r.ec == std::errc{} && r.ptr == token.data() + token.size();
            }
        }

        template <class T> bool parse_arg(const CommandCall& call, size_t index, T& out) {
            if constexpr (is_optional<T>::value) {
                if (index >= call.args.size()) {
                    out = std::nullopt;
                    return true;
                }
                typename T::value_type inner{};
                if (!parse_value<typename T::value_type>(call.args[index], inner))
                    return false;
                out = std::move(inner);
                return true;
            } else {
                return index < call.args.size() && parse_value<T>(call.args[index], out);
            }
        }

        template <class T> std::string describe() {
            if constexpr (is_optional<T>::value) {
                return "[" + describe<typename T::value_type>().substr(1);
            } else if constexpr (std::is_same_v<T, bool>) {
                return "<on|off>";
            } else if constexpr (std::is_same_v<T, std::string>) {
                return "<text>";
            } else if constexpr (std::is_enum_v<T>) {
                std::string out = "<";
                for (size_t i = 0; i < meta::enum_count<T>; i++) {
                    if (i)
                        out += '|';
                    out += meta::enum_names<T>[i];
                }
                return out + ">";
            } else if constexpr (std::is_floating_point_v<T>) {
                return "<number>";
            } else {
                return "<integer>";
            }
        }

        template <class T> std::string describe_closed() {
            std::string text = describe<T>();
            if (is_optional<T>::value && !text.empty())
                text.back() = ']';
            return text;
        }

        template <class Tuple, size_t... I> std::string usage_of(std::index_sequence<I...>) {
            std::string out;
            ((out += " " + describe_closed<std::tuple_element_t<I, Tuple>>()), ...);
            return out;
        }

        template <class F> constexpr bool takes_call() {
            using Args = typename signature<std::remove_cvref_t<F>>::args;
            if constexpr (std::tuple_size_v<Args> == 1)
                return std::is_same_v<std::tuple_element_t<0, Args>, CommandCall>;
            else
                return false;
        }
    }
}
