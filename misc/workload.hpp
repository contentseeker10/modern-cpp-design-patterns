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

#include <cstdint>

namespace mpatterns::misc
{
    [[nodiscard]] constexpr std::uint64_t work(std::uint64_t state, std::uint64_t tag) noexcept {
        return (state ^ tag) * 0x9e3779b97f4a7c15ULL;
    }
} // namespace mpatterns::misc
