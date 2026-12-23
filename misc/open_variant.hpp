/*
 * Modern C++ Design Patterns
 * December 2026
 * 
 * Author: Stepanov V.
 * 
 * Link to repository: 
 * https://github.com/contentseeker10/modern-cpp-design-patterns
*/

#pragma once

#include <concepts>
#include <variant>

namespace mpatterns::misc {
    template <typename... Ls>
    struct Overloaded : Ls... { using Ls::operator()...; };

    /* Helper for creating new type of existing */
    template <typename Variant, typename... NewTs>
    struct extend_variant;

    template <typename... Ts, typename... NewTs>
    struct extend_variant<std::variant<Ts...>, NewTs...> { using type = std::variant<Ts..., NewTs...>; };

    template <typename Variant, typename... NewTs>
    using extend_variant_t = extend_variant<Variant, NewTs...>::type;

    // /* Widens std::variant */
    // template <typename TargetVariant, typename SourceVariant>
    // [[nodiscard]] constexpr TargetVariant widen(SourceVariant&& source) {
    //     return std::visit(
    //         [](auto&& value) -> TargetVariant {
    //             return TargetVariant{std::forward<decltype(value)>(value)};
    //         },
    //         std::forward<SourceVariant>(source)
    //     );
    // }

    /* Checks correctenes of produced type */
    static_assert(std::same_as<
        extend_variant_t<std::variant<int, double>, char>,
        std::variant<int, double, char>
    >);
}