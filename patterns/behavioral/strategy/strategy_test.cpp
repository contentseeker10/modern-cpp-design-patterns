/*
 * Modern C++ Design Patterns
 * December 2026
 * 
 * Author: Stepanov V.
 * 
 * Link to repository: 
 * https://github.com/contentseeker10/modern-cpp-design-patterns
*/

#include "strategy_dynamic.hpp"
#include "strategy_static.hpp"
#include "strategy_functional.hpp"
#include "strategy_closed_variant.hpp"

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

    /* Configuration for Strategy test suite */
    class StrategyTest : public testing::Test {
    protected:
        StrategyTest() : shapes_{ 1, 2, 3, 4, 5 } {}
        std::vector<Shape> shapes_;
    };
    
    namespace dynamic
    {
        /* Configuration for Strategy Dynamic test suite */
        class StrategyDynamicTest : public StrategyTest {};

        TEST_F(StrategyDynamicTest, OpenGLMatchesExpected) {
            GraphicsRenderer gr(shapes_, std::make_unique<OpenGLStrategy>());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
        }
    
        TEST_F(StrategyDynamicTest, DirectXMatchesExpected) {
            GraphicsRenderer gr(shapes_, std::make_unique<DirectXStrategy>());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }
    
        TEST_F(StrategyDynamicTest, VulkanMatchesExpected) {
            GraphicsRenderer gr(shapes_, std::make_unique<VulkanStrategy>());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kVulkanTag));
        }

        TEST_F(StrategyDynamicTest, SwitchesStrategyAtRuntime) {
            GraphicsRenderer gr(shapes_, std::make_unique<OpenGLStrategy>());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
            gr.change_strategy(std::make_unique<DirectXStrategy>());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }

        TEST_F(StrategyDynamicTest, ResultDoesNotChange) {
            GraphicsRenderer gr(shapes_, std::make_unique<OpenGLStrategy>());
            auto fst = gr.do_render();
            auto snd = gr.do_render();
            EXPECT_EQ(fst, snd);
        }
    } // namespace dynamic

    namespace policy
    {
        class StrategyPolicyTest : public StrategyTest {};

        TEST_F(StrategyPolicyTest, OpenGLMatchesExpected) {
            GraphicsRenderer gr(shapes_, OpenGLStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
        }

        TEST_F(StrategyPolicyTest, DirectXMatchesExpected) {
            GraphicsRenderer gr(shapes_, DirectXStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }

        TEST_F(StrategyPolicyTest, VulkanMatchesExpected) {
            GraphicsRenderer gr(shapes_, VulkanStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kVulkanTag));
        }

        TEST_F(StrategyPolicyTest, ResultDoesNotChange) {
            GraphicsRenderer<OpenGLStrategy> gr(shapes_, OpenGLStrategy());
            auto fst = gr.do_render();
            auto snd = gr.do_render();
            EXPECT_EQ(fst, snd);
        }
    } // namespace policy

    namespace crtp
    {
        /* Configuration for Strategy CRTP test suite */
        class StrategyCRTPTest : public StrategyTest {};

        TEST_F(StrategyCRTPTest, OpenGLMatchesExpected) {
            GraphicsRenderer gr(shapes_, OpenGLStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
        }

        TEST_F(StrategyCRTPTest, DirectXMatchesExpected) {
            GraphicsRenderer gr(shapes_, DirectXStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }

        TEST_F(StrategyCRTPTest, VulkanMatchesExpected) {
            GraphicsRenderer gr(shapes_, VulkanStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kVulkanTag));
        }

        TEST_F(StrategyCRTPTest, ResultDoesNotChange) {
            GraphicsRenderer gr(shapes_, OpenGLStrategy());
            auto fst = gr.do_render();
            auto snd = gr.do_render();
            EXPECT_EQ(fst, snd);
        }
    } // namespace crtp
    
    namespace deducing_this
    {
        class StrategyDeducingThisTest : public StrategyTest {};

        TEST_F(StrategyDeducingThisTest, OpenGLMatchesExpected) {
            GraphicsRenderer gr(shapes_, OpenGLStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
        }

        TEST_F(StrategyDeducingThisTest, DirectXMatchesExpected) {
            GraphicsRenderer gr(shapes_, DirectXStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }

        TEST_F(StrategyDeducingThisTest, VulkanMatchesExpected) {
            GraphicsRenderer gr(shapes_, VulkanStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kVulkanTag));
        }

        TEST_F(StrategyDeducingThisTest, ResultDoesNotChange) {
            GraphicsRenderer gr(shapes_, OpenGLStrategy());
            auto fst = gr.do_render();
            auto snd = gr.do_render();
            EXPECT_EQ(fst, snd);
        }
    } // namespace deducing_this

    namespace functional
    {
        class StrategyFunctionalTest : public StrategyTest {};

        TEST_F(StrategyFunctionalTest, OpenGLMatchesExpected) {
            GraphicsRenderer gr(shapes_, OpenGLStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
        }
    
        TEST_F(StrategyFunctionalTest, DirectXMatchesExpected) {
            GraphicsRenderer gr(shapes_, DirectXStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }
    
        TEST_F(StrategyFunctionalTest, VulkanMatchesExpected) {
            GraphicsRenderer gr(shapes_, VulkanStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kVulkanTag));
        }

        TEST_F(StrategyFunctionalTest, SwitchesStrategyAtRuntime) {
            GraphicsRenderer gr(shapes_, OpenGLStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
            gr.change_strategy(DirectXStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }

        TEST_F(StrategyFunctionalTest, ResultDoesNotChange) {
            GraphicsRenderer gr(shapes_, OpenGLStrategy());
            auto fst = gr.do_render();
            auto snd = gr.do_render();
            EXPECT_EQ(fst, snd);
        }

        TEST_F(StrategyFunctionalTest, LambdaAsStrategy) {
            auto opengl_lambda = [](Shape s) noexcept { return misc::work(s.data, kOpenGLTag); };
            GraphicsRenderer gr(shapes_, opengl_lambda);
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
        }
    } // namespace functional

    namespace closed_variant
    {
        class StrategyClosedVariantTest : public StrategyTest {};

        TEST_F(StrategyClosedVariantTest, OpenGLMatchesExpected) {
            GraphicsRenderer gr(shapes_, OpenGLStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
        }
    
        TEST_F(StrategyClosedVariantTest, DirectXMatchesExpected) {
            GraphicsRenderer gr(shapes_, DirectXStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }
    
        TEST_F(StrategyClosedVariantTest, VulkanMatchesExpected) {
            GraphicsRenderer gr(shapes_, VulkanStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kVulkanTag));
        }

        TEST_F(StrategyClosedVariantTest, SwitchesStrategyAtRuntime) {
            GraphicsRenderer gr(shapes_, OpenGLStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kOpenGLTag));
            gr.change_strategy(DirectXStrategy());
            EXPECT_EQ(gr.do_render(), expected(shapes_, kDirectXTag));
        }

        TEST_F(StrategyClosedVariantTest, ResultDoesNotChange) {
            GraphicsRenderer gr(shapes_, OpenGLStrategy());
            auto fst = gr.do_render();
            auto snd = gr.do_render();
            EXPECT_EQ(fst, snd);
        }
    } // namespace closed_variant
    

    TEST_F(StrategyTest, ResultOfDynamicSameAsStaticPolicy) {
        dynamic::GraphicsRenderer dgr(shapes_, std::make_unique<dynamic::OpenGLStrategy>());
        policy::GraphicsRenderer sgr(shapes_, policy::OpenGLStrategy());
        EXPECT_EQ(dgr.do_render(), sgr.do_render());
    }

    TEST_F(StrategyTest, ResultOfDynamicSameAsStaticCRTP) {
        dynamic::GraphicsRenderer dgr(shapes_, std::make_unique<dynamic::OpenGLStrategy>());
        crtp::GraphicsRenderer sgr(shapes_, crtp::OpenGLStrategy());
        EXPECT_EQ(dgr.do_render(), sgr.do_render());
    }

    TEST_F(StrategyTest, ResultOfDynamicSameAsStaticDeducingThis) {
        dynamic::GraphicsRenderer dgr(shapes_, std::make_unique<dynamic::OpenGLStrategy>());
        deducing_this::GraphicsRenderer sgr(shapes_, deducing_this::OpenGLStrategy());
        EXPECT_EQ(dgr.do_render(), sgr.do_render());
    }

    TEST_F(StrategyTest, ResultOfDynamicSameAsFunctional) {
        dynamic::GraphicsRenderer dgr(shapes_, std::make_unique<dynamic::OpenGLStrategy>());
        functional::GraphicsRenderer fgr(shapes_, functional::OpenGLStrategy());
        EXPECT_EQ(dgr.do_render(), fgr.do_render());
    }

    TEST_F(StrategyTest, ResultOfDynamicSameAsClosedVariant) {
        dynamic::GraphicsRenderer dgr(shapes_, std::make_unique<dynamic::OpenGLStrategy>());
        closed_variant::GraphicsRenderer fgr(shapes_, closed_variant::OpenGLStrategy());
        EXPECT_EQ(dgr.do_render(), fgr.do_render());
    }
    
} // namespace mpatterns::strategy

