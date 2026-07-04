#ifndef NT_TEMPLATES_HPP
#define NT_TEMPLATES_HPP

#include <variant>

#include "cc4h_vision/network/nt_type_map.hpp"

namespace cc4h_vision {

template <typename Variant>
struct unique_variant;

// Base case
template <>
struct unique_variant<std::variant<>> {
    using type = std::variant<>;
};

// Recursive case
template <typename T, typename... Ts>
struct unique_variant<std::variant<T, Ts...>> {
private:
    // Deduplicate the rest first
    using rest = typename unique_variant<std::variant<Ts...>>::type;

    // Check if T already exists in rest
    template <typename U, typename V>
    struct contains;

    template <typename U, typename... Us>
    struct contains<U, std::variant<Us...>>
        : std::bool_constant<(std::is_same_v<U, Us> || ...)> {};

    // Conditionally prepend T if not already present
    template <typename U, typename V>
    struct prepend_unique;

    template <typename U, typename... Us>
    struct prepend_unique<U, std::variant<Us...>> {
        using type =
            std::conditional_t<contains<U, std::variant<Us...>>::value,
                               std::variant<Us...>, std::variant<U, Us...>>;
    };

public:
    using type = typename prepend_unique<T, rest>::type;
};

template <typename T>
using pub_t = typename NTTypeMap<T>::Publisher;
template <typename T>
using sub_t = typename NTTypeMap<T>::Subscriber;

template <typename Variant>
struct PubLookup;

template <typename... Ts>
struct PubLookup<std::variant<Ts...>> {
    using type = typename unique_variant<std::variant<pub_t<Ts>...>>::type;
};
template <typename Variant>
struct SubLookup;

template <typename... Ts>
struct SubLookup<std::variant<Ts...>> {
    using type = typename unique_variant<std::variant<sub_t<Ts>...>>::type;
};

template <typename Variant>
struct all_types_impl;

template <typename... Ts>
struct all_types_impl<std::variant<Ts...>> {
    static constexpr bool v = (requires { NTTypeMap<Ts>::get_topic; } && ...) &&
                              (requires { NTTypeMap<Ts>::Publisher; } && ...) &&
                              (requires { NTTypeMap<Ts>::Subscriber; } && ...);
};

template <typename T>
constexpr bool has_encode = requires { T::encode; };
template <typename T>
constexpr bool has_decode = requires { T::decode; };

template <typename T, typename Variant>
constexpr bool variant_contains_v = false;

template <typename T, typename... Args>
constexpr bool variant_contains_v<T, std::variant<Args...>> =
    (std::is_same_v<T, Args> || ...);

}  // namespace cc4h_vision

#endif  // NT_TEMPLATES_HPP
