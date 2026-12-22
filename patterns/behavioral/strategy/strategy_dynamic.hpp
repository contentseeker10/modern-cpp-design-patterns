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

#include <cassert>
#include <cstdint>
#include <vector>
#include <memory>

/* 
 * Pattern: Strategy
 * Category: Behavioral 
 * Approach: Dynamic (GoF)
 * 
 * Case scenario: 
 * Game engine graphics renderer requires different graphics frameworks.
*/
namespace mpatterns::strategy::dynamic
{

    /* Base class */
    class RenderStrategy {
    public:
        RenderStrategy()          = default;
        virtual ~RenderStrategy() = default;

        RenderStrategy(const RenderStrategy&)            = delete;
        RenderStrategy& operator=(const RenderStrategy&) = delete;
        RenderStrategy(RenderStrategy&&)                 = delete;
        RenderStrategy& operator=(RenderStrategy&&)      = delete;

        [[nodiscard]] virtual std::uint64_t render(Shape shape) const noexcept = 0;
    };

    /* Concrete class 1 */
    class OpenGLStrategy : public RenderStrategy {
    public:
        [[nodiscard]] std::uint64_t render(Shape shape) const noexcept override { 
            return misc::work(shape.data, kOpenGLTag); 
        }
    };

    /* Concrete class 2 */
    class DirectXStrategy : public RenderStrategy {
    public:
        [[nodiscard]] std::uint64_t render(Shape shape) const noexcept override { 
            return misc::work(shape.data, kDirectXTag); 
        }
    };

    /* Concrete class 3 */
    class VulkanStrategy : public RenderStrategy {
    public:
        [[nodiscard]] std::uint64_t render(Shape shape) const noexcept override { 
            return misc::work(shape.data, kVulkanTag); 
        }
    };
    
    /* Context class */
    class GraphicsRenderer {
    public:
        explicit GraphicsRenderer(std::vector<Shape> shapes, std::unique_ptr<RenderStrategy> render_strategy)
        : shapes_{std::move(shapes)}, render_strategy_{std::move(render_strategy)} 
        { assert(render_strategy_ != nullptr && "Given strategy is nullptr"); }

        [[nodiscard]] std::uint64_t do_render() const noexcept { 
            std::uint64_t result {};
            for (const auto& sh : shapes_) { 
                result += render_strategy_->render(sh); 
            } 
            return result;
        }

        void change_strategy(std::unique_ptr<RenderStrategy> render_strategy) noexcept { 
            assert(render_strategy != nullptr && "Given strategy is nullptr");
            render_strategy_ = std::move(render_strategy); 
        }
    private:
        std::vector<Shape> shapes_;
        std::unique_ptr<RenderStrategy> render_strategy_;
    };

} // namespace mpatterns::strategy::dynamic
