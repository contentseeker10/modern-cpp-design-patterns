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

#include "strategy_common.hpp"

#include "misc/workload.hpp"

#include <concepts>
#include <cstdint>
#include <vector>
#include <utility>

/* 
 * Pattern: Strategy
 * Category: Behavioral
 * Approach: Static (policy with concept)
 * 
 * Case scenario: 
 * Game engine graphics renderer requires different graphics frameworks.
*/
namespace mpatterns::strategy::policy
{
    /* Concrete class 1 */
    class OpenGLStrategy {
    public:
        [[nodiscard]] std::uint64_t render(Shape shape) const noexcept { 
            return misc::work(shape.data, kOpenGLTag); 
        }
    };

    /* Concrete class 2 */
    class DirectXStrategy {
    public:
        [[nodiscard]] std::uint64_t render(Shape shape) const noexcept { 
            return misc::work(shape.data, kDirectXTag); 
        }
    };

    /* Concrete class 3 */
    class VulkanStrategy {
    public:
        [[nodiscard]] std::uint64_t render(Shape shape) const noexcept { 
            return misc::work(shape.data, kVulkanTag); 
        }
    };

    template <typename T>
    concept RenderPolicy = requires(const T obj, Shape s) {
        { obj.render(s) } noexcept -> std::convertible_to<std::uint64_t>;
    };

    /* Context class */
    template <RenderPolicy RStrategy>
    class GraphicsRenderer {
    public:
        explicit GraphicsRenderer(std::vector<Shape> shapes, RStrategy render_strategy = {})
        : shapes_{std::move(shapes)}, render_strategy_{std::move(render_strategy)} 
        {}

        [[nodiscard]] std::uint64_t do_render() const noexcept { 
            std::uint64_t result {};
            for (const auto& sh : shapes_) { 
                result += render_strategy_.render(sh); 
            } 
            return result;
        }
    private:
        std::vector<Shape> shapes_;
        RStrategy render_strategy_;
    };
} // namespace mpatterns::strategy::policy


/* 
 * Pattern: Strategy
 * Category: Behavioral
 * Approach: Static (CRTP)
 * 
 * Case scenario: 
 * Game engine graphics renderer requires different graphics frameworks.
*/
namespace mpatterns::strategy::crtp
{
    /* Base class */
    template <typename Derived>
    class RenderStrategy {
    public:
        RenderStrategy& operator=(const RenderStrategy&) = default;
        RenderStrategy& operator=(RenderStrategy&&)      = default;

        [[nodiscard]] std::uint64_t render(Shape shape) const noexcept {
            return static_cast<const Derived*>(this)->render_impl(shape);
        }
    protected:
        ~RenderStrategy() = default;
        friend Derived;
    private:
        RenderStrategy()                      = default;
        RenderStrategy(const RenderStrategy&) = default;
        RenderStrategy(RenderStrategy&&)      = default;
    };

    /* Concrete class 1 */
    class OpenGLStrategy : public RenderStrategy<OpenGLStrategy> {
    public:
        [[nodiscard]] std::uint64_t render_impl(Shape shape) const noexcept { 
            return misc::work(shape.data, kOpenGLTag); 
        }
    };

    /* Concrete class 2 */
    class DirectXStrategy : public RenderStrategy<DirectXStrategy> {
    public:
        [[nodiscard]] std::uint64_t render_impl(Shape shape) const noexcept { 
            return misc::work(shape.data, kDirectXTag); 
        }
    };

    /* Concrete class 3 */
    class VulkanStrategy : public RenderStrategy<VulkanStrategy> {
    public:
        [[nodiscard]] std::uint64_t render_impl(Shape shape) const noexcept { 
            return misc::work(shape.data, kVulkanTag); 
        }
    };

    /* Context class */
    template <typename RStrategy>
        requires std::derived_from<RStrategy, RenderStrategy<RStrategy>>
    class GraphicsRenderer {
    public:
        explicit GraphicsRenderer(std::vector<Shape> shapes, RStrategy render_strategy = {})
        : shapes_{std::move(shapes)}, render_strategy_{std::move(render_strategy)} 
        {}

        [[nodiscard]] std::uint64_t do_render() const noexcept { 
            std::uint64_t result {};
            for (const auto& sh : shapes_) { 
                result += render_strategy_.render(sh); 
            } 
            return result;
        }
    private:
        std::vector<Shape> shapes_;
        RStrategy render_strategy_;
    };
} // namespace mpatterns::strategy::crtp

/* 
 * Pattern: Strategy
 * Category: Behavioral
 * Approach: Static (deducing this)
 * 
 * Case scenario: 
 * Game engine graphics renderer requires different graphics frameworks.
*/
namespace mpatterns::strategy::deducing_this
{
    /* Base class */
    class RenderStrategy {
    public:
        RenderStrategy()  = default;

        RenderStrategy(const RenderStrategy&)            = default;
        RenderStrategy& operator=(const RenderStrategy&) = default;
        RenderStrategy(RenderStrategy&&)                 = default;
        RenderStrategy& operator=(RenderStrategy&&)      = default;

        [[nodiscard]] std::uint64_t render(this const auto& self, Shape shape) noexcept {
            return self.render_impl(shape);
        }
    protected:
        ~RenderStrategy() = default;
    };

    /* Concrete class 1 */
    class OpenGLStrategy : public RenderStrategy {
    public:
        [[nodiscard]] std::uint64_t render_impl(Shape shape) const noexcept { 
            return misc::work(shape.data, kOpenGLTag); 
        }
    };

    /* Concrete class 2 */
    class DirectXStrategy : public RenderStrategy {
    public:
        [[nodiscard]] std::uint64_t render_impl(Shape shape) const noexcept { 
            return misc::work(shape.data, kDirectXTag); 
        }
    };

    /* Concrete class 3 */
    class VulkanStrategy : public RenderStrategy {
    public:
        [[nodiscard]] std::uint64_t render_impl(Shape shape) const noexcept { 
            return misc::work(shape.data, kVulkanTag); 
        }
    };

    /* Context class */
    template <typename RStrategy>
        requires std::derived_from<RStrategy, RenderStrategy>
    class GraphicsRenderer {
    public:
        explicit GraphicsRenderer(std::vector<Shape> shapes, RStrategy render_strategy = {})
        : shapes_{std::move(shapes)}, render_strategy_{std::move(render_strategy)} 
        {}

        [[nodiscard]] std::uint64_t do_render() const noexcept { 
            std::uint64_t result {};
            for (const auto& sh : shapes_) { 
                result += render_strategy_.render(sh); 
            }
            return result;
        }
    private:
        std::vector<Shape> shapes_;
        RStrategy render_strategy_;
    };
} // namespace mpatterns::strategy::deducing_this
