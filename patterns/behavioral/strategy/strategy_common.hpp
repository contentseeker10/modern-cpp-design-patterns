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

/* Common for all approaches of Strategy pattern */
namespace mpatterns::strategy
{
    /* Object to render */
    struct Shape {
        constexpr Shape(std::uint64_t d) noexcept : data{d} {}
        std::uint64_t data {};
    };
    
    /* Utility constants for testing purpose */
    inline constexpr std::uint64_t kOpenGLTag  = 1;
    inline constexpr std::uint64_t kDirectXTag = 2;
    inline constexpr std::uint64_t kVulkanTag  = 3;
} // namespace mpatterns::strategy

