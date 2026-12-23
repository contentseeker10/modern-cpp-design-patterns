/*
 * Modern C++ Design Patterns
 * December 2026
 * 
 * Author: Stepanov V.
 * 
 * Link to repository: 
 * https://github.com/contentseeker10/modern-cpp-design-patterns
*/

#include "strategy_common.hpp"

#include "strategy_dynamic.hpp"
#include "strategy_static.hpp"
#include "strategy_functional.hpp"
#include "strategy_closed_variant.hpp"
#include "strategy_type_erasure.hpp"
#include "strategy_open_variant.hpp"

#include "misc/workload.hpp"
#include "misc/open_variant.hpp"

#include <gtest/gtest.h>

#include <cstdint>
#include <vector>
#include <span>
#include <memory>

namespace mpatterns::strategy
{
    namespace
    {
        /* Standard, expected in this case scenario */
        /* Guarantees that all approaches have same algorithm and result */
        std::uint64_t expected(std::span<const Shape> shapes, std::uint64_t tag) {
            std::uint64_t acc {};
            for (const auto& s : shapes) {
                acc += misc::work(s.data, tag);
            }
            return acc;
        }
    } // namespace

    // NOLINTBEGIN(misc-use-internal-linkage)
    /* Configuration for Strategy test suite */
    class StrategyTest : public testing::Test {
    protected:
        StrategyTest() : shapes_{ 1, 2, 3, 4, 5 } {}
        std::vector<Shape> shapes_;
    };

    class StrategyDynamicTest       : public StrategyTest {};
    class StrategyPolicyTest        : public StrategyTest {};
    class StrategyCRTPTest          : public StrategyTest {};
    class StrategyDeducingThisTest  : public StrategyTest {};
    class StrategyFunctionalTest    : public StrategyTest {};
    class StrategyClosedVariantTest : public StrategyTest {};
    class StrategyTypeErasureTest   : public StrategyTest {};
    class StrategyOpenVariantTest   : public StrategyTest {};
    // NOLINTEND(misc-use-internal-linkage)

    namespace dynamic
    {
        TEST_F(StrategyDynamicTest, OpenGLMatchesExpected) {
            const GraphicsRenderer gr(shapes_, std::make_unique<OpenGLStrategy>());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
        }
    
        TEST_F(StrategyDynamicTest, DirectXMatchesExpected) {
            const GraphicsRenderer gr(shapes_, std::make_unique<DirectXStrategy>());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }
    
        TEST_F(StrategyDynamicTest, VulkanMatchesExpected) {
            const GraphicsRenderer gr(shapes_, std::make_unique<VulkanStrategy>());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kVulkanTag));
        }

        TEST_F(StrategyDynamicTest, SwitchesStrategyAtRuntime) {
            GraphicsRenderer gr(shapes_, std::make_unique<OpenGLStrategy>());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
            gr.change_strategy(std::make_unique<DirectXStrategy>());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }

        TEST_F(StrategyDynamicTest, ResultDoesNotChange) {
            const GraphicsRenderer gr(shapes_, std::make_unique<OpenGLStrategy>());
            auto fst = gr.do_render();
            auto snd = gr.do_render();
            EXPECT_EQ(fst, snd);
        }
    } // namespace dynamic

    namespace policy
    {
        TEST_F(StrategyPolicyTest, OpenGLMatchesExpected) {
            const GraphicsRenderer gr(shapes_, OpenGLStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
        }

        TEST_F(StrategyPolicyTest, DirectXMatchesExpected) {
            const GraphicsRenderer gr(shapes_, DirectXStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }

        TEST_F(StrategyPolicyTest, VulkanMatchesExpected) {
            const GraphicsRenderer gr(shapes_, VulkanStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kVulkanTag));
        }

        TEST_F(StrategyPolicyTest, ResultDoesNotChange) {
            const GraphicsRenderer<OpenGLStrategy> gr(shapes_, OpenGLStrategy());
            auto fst = gr.do_render();
            auto snd = gr.do_render();
            EXPECT_EQ(fst, snd);
        }
    } // namespace policy

    namespace crtp
    {
        TEST_F(StrategyCRTPTest, OpenGLMatchesExpected) {
            const GraphicsRenderer gr(shapes_, OpenGLStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
        }

        TEST_F(StrategyCRTPTest, DirectXMatchesExpected) {
            const GraphicsRenderer gr(shapes_, DirectXStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }

        TEST_F(StrategyCRTPTest, VulkanMatchesExpected) {
            const GraphicsRenderer gr(shapes_, VulkanStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kVulkanTag));
        }

        TEST_F(StrategyCRTPTest, ResultDoesNotChange) {
            const GraphicsRenderer gr(shapes_, OpenGLStrategy());
            auto fst = gr.do_render();
            auto snd = gr.do_render();
            EXPECT_EQ(fst, snd);
        }
    } // namespace crtp
    
    namespace deducing_this
    {
        TEST_F(StrategyDeducingThisTest, OpenGLMatchesExpected) {
            const GraphicsRenderer gr(shapes_, OpenGLStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
        }

        TEST_F(StrategyDeducingThisTest, DirectXMatchesExpected) {
            const GraphicsRenderer gr(shapes_, DirectXStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }

        TEST_F(StrategyDeducingThisTest, VulkanMatchesExpected) {
            const GraphicsRenderer gr(shapes_, VulkanStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kVulkanTag));
        }

        TEST_F(StrategyDeducingThisTest, ResultDoesNotChange) {
            const GraphicsRenderer gr(shapes_, OpenGLStrategy());
            auto fst = gr.do_render();
            auto snd = gr.do_render();
            EXPECT_EQ(fst, snd);
        }
    } // namespace deducing_this

    namespace functional
    {
        TEST_F(StrategyFunctionalTest, OpenGLMatchesExpected) {
            const GraphicsRenderer gr(shapes_, OpenGLStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
        }
    
        TEST_F(StrategyFunctionalTest, DirectXMatchesExpected) {
            const GraphicsRenderer gr(shapes_, DirectXStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }
    
        TEST_F(StrategyFunctionalTest, VulkanMatchesExpected) {
            const GraphicsRenderer gr(shapes_, VulkanStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kVulkanTag));
        }

        TEST_F(StrategyFunctionalTest, SwitchesStrategyAtRuntime) {
            GraphicsRenderer gr(shapes_, OpenGLStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
            gr.change_strategy(DirectXStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }

        TEST_F(StrategyFunctionalTest, ResultDoesNotChange) {
            const GraphicsRenderer gr(shapes_, OpenGLStrategy());
            auto fst = gr.do_render();
            auto snd = gr.do_render();
            EXPECT_EQ(fst, snd);
        }

        TEST_F(StrategyFunctionalTest, LambdaAsStrategy) {
            auto opengl_lambda = [](Shape s) noexcept { return misc::work(s.data, kOpenGLTag); };
            const GraphicsRenderer gr(shapes_, opengl_lambda);
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
        }
    } // namespace functional

    namespace closed_variant
    {
        TEST_F(StrategyClosedVariantTest, OpenGLMatchesExpected) {
            const GraphicsRenderer gr(shapes_, OpenGLStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
        }
    
        TEST_F(StrategyClosedVariantTest, DirectXMatchesExpected) {
            const GraphicsRenderer gr(shapes_, DirectXStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }
    
        TEST_F(StrategyClosedVariantTest, VulkanMatchesExpected) {
            const GraphicsRenderer gr(shapes_, VulkanStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kVulkanTag));
        }

        TEST_F(StrategyClosedVariantTest, SwitchesStrategyAtRuntime) {
            GraphicsRenderer gr(shapes_, OpenGLStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
            gr.change_strategy(DirectXStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }

        TEST_F(StrategyClosedVariantTest, ResultDoesNotChange) {
            const GraphicsRenderer gr(shapes_, OpenGLStrategy());
            auto fst = gr.do_render();
            auto snd = gr.do_render();
            EXPECT_EQ(fst, snd);
        }

        TEST_F(StrategyClosedVariantTest, EasilyExtendableOperations) {
            const auto custom_visitor = [](Shape s, const auto&) noexcept {
                return misc::work(s.data, /*Custom tag*/ 5);
            };
            const GraphicsRenderer gr(shapes_, OpenGLStrategy());
            EXPECT_EQ(gr.do_render(custom_visitor), expected(shapes_, 5));
        }
    } // namespace closed_variant
    
    namespace type_erasure {
        TEST_F(StrategyTypeErasureTest, OpenGLMatchesExpected) {
            const GraphicsRenderer gr(shapes_, OpenGLStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
        }

        TEST_F(StrategyTypeErasureTest, DirectXMatchesExpected) {
            const GraphicsRenderer gr(shapes_, DirectXStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }

        TEST_F(StrategyTypeErasureTest, VulkanMatchesExpected) {
            const GraphicsRenderer gr(shapes_, VulkanStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kVulkanTag));
        }

        TEST_F(StrategyTypeErasureTest, SwitchesStrategyAtRuntime) {
            GraphicsRenderer gr(shapes_, OpenGLStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
            gr.change_strategy(DirectXStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }

        TEST_F(StrategyTypeErasureTest, ResultDoesNotChange) {
            const GraphicsRenderer gr(shapes_, OpenGLStrategy());
            auto fst = gr.do_render();
            auto snd = gr.do_render();
            EXPECT_EQ(fst, snd);
        }
        
        TEST_F(StrategyTypeErasureTest, EasilyExtendableTypes) {
            GraphicsRenderer gr(shapes_, OpenGLStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
            struct MetalStrategy { 
                [[nodiscard]] std::uint64_t render(Shape s) const noexcept { 
                    return misc::work(s.data, /*kMetalTag*/ 4); 
                } 
            };
            gr.change_strategy(MetalStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, /*kMetalTag*/ 4));
            
        }
    } // namespace type_erasure

    namespace open_variant {
        TEST_F(StrategyOpenVariantTest, OpenGLMatchesExpected) {
            const GraphicsRenderer gr(shapes_, OpenGLStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
        }
    
        TEST_F(StrategyOpenVariantTest, DirectXMatchesExpected) {
            const GraphicsRenderer gr(shapes_, DirectXStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }
    
        TEST_F(StrategyOpenVariantTest, VulkanMatchesExpected) {
            const GraphicsRenderer gr(shapes_, VulkanStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kVulkanTag));
        }

        TEST_F(StrategyOpenVariantTest, SwitchesStrategyAtRuntime) {
            GraphicsRenderer gr(shapes_, OpenGLStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
            gr.change_strategy(DirectXStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }

        TEST_F(StrategyOpenVariantTest, ResultDoesNotChange) {
            const GraphicsRenderer gr(shapes_, OpenGLStrategy());
            auto fst = gr.do_render();
            auto snd = gr.do_render();
            EXPECT_EQ(fst, snd);
        }

        TEST_F(StrategyOpenVariantTest, EasilyExtendableTypes) {
            struct MetalStrategy {};
            const auto metal_visitor = [](Shape s, const MetalStrategy&) noexcept { 
                return misc::work(s.data, /*kMetalTag*/ 4); 
            };
            const auto extended_visitor = misc::Overloaded{RenderVisitor{}, metal_visitor};
            const GraphicsRenderer<misc::extend_variant_t<RenderStrategy, MetalStrategy>> gr(shapes_, MetalStrategy());
            EXPECT_EQ(gr.do_render(extended_visitor), expected(shapes_, /*kMetalTag*/ 4));
        }

        TEST_F(StrategyOpenVariantTest, EasilyExtendableOperations) {
            const auto custom_visitor = [](Shape s, const auto&) noexcept {
                return misc::work(s.data, /*Custom tag*/ 5);
            };
            const GraphicsRenderer gr(shapes_, OpenGLStrategy());
            EXPECT_EQ(gr.do_render(custom_visitor), expected(shapes_, 5));
        }
    } // namespace open_variant

    TEST_F(StrategyTest, ResultOfDynamicSameAsStaticPolicy) {
        const dynamic::GraphicsRenderer dgr(shapes_, std::make_unique<dynamic::OpenGLStrategy>());
        const policy::GraphicsRenderer sgr(shapes_, policy::OpenGLStrategy());
        EXPECT_EQ(dgr.do_render(), sgr.do_render());
    }

    TEST_F(StrategyTest, ResultOfDynamicSameAsStaticCRTP) {
        const dynamic::GraphicsRenderer dgr(shapes_, std::make_unique<dynamic::OpenGLStrategy>());
        const crtp::GraphicsRenderer sgr(shapes_, crtp::OpenGLStrategy());
        EXPECT_EQ(dgr.do_render(), sgr.do_render());
    }

    TEST_F(StrategyTest, ResultOfDynamicSameAsStaticDeducingThis) {
        const dynamic::GraphicsRenderer dgr(shapes_, std::make_unique<dynamic::OpenGLStrategy>());
        const deducing_this::GraphicsRenderer sgr(shapes_, deducing_this::OpenGLStrategy());
        EXPECT_EQ(dgr.do_render(), sgr.do_render());
    }

    TEST_F(StrategyTest, ResultOfDynamicSameAsFunctional) {
        const dynamic::GraphicsRenderer dgr(shapes_, std::make_unique<dynamic::OpenGLStrategy>());
        const functional::GraphicsRenderer fgr(shapes_, functional::OpenGLStrategy());
        EXPECT_EQ(dgr.do_render(), fgr.do_render());
    }

    TEST_F(StrategyTest, ResultOfDynamicSameAsClosedVariant) {
        const dynamic::GraphicsRenderer dgr(shapes_, std::make_unique<dynamic::OpenGLStrategy>());
        const closed_variant::GraphicsRenderer fgr(shapes_, closed_variant::OpenGLStrategy());
        EXPECT_EQ(dgr.do_render(), fgr.do_render());
    }

    TEST_F(StrategyTest, ResultOfDynamicSameAsTypeErasure) {
        const dynamic::GraphicsRenderer dgr(shapes_, std::make_unique<dynamic::OpenGLStrategy>());
        const type_erasure::GraphicsRenderer tegr(shapes_, type_erasure::OpenGLStrategy());
        EXPECT_EQ(dgr.do_render(), tegr.do_render());
    }

    TEST_F(StrategyTest, ResultOfDynamicSameAsOpenVariant) {
        const dynamic::GraphicsRenderer dgr(shapes_, std::make_unique<dynamic::OpenGLStrategy>());
        const open_variant::GraphicsRenderer ovgr(shapes_, open_variant::OpenGLStrategy());
        EXPECT_EQ(dgr.do_render(), ovgr.do_render());
    }
    
} // namespace mpatterns::strategy

