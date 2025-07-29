/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#include "ara/com/ProxyMethod.hpp"
#include "mocks/ara/com/Mock_IProxyMethod.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace testing
{
using namespace ::testing;

using Arg0Type   = uint8_t;
using Arg1Type   = bool;
using OutputType = uint8_t;

/// @defgroup ProxyMethod_UT_tests proxy_method UT tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProxyMethod_UT
///     :id: TS_UT_ProxyMethod
///     :status: accepted
///     :tests: SWS_CM_EXT_90483_1
///     :tags: test_req_based
///
///     **Test Scope**
///
///         The test cases cover all methods of ProxyMethod.
///
///     **Test Design**
///
///         Check the various class functions of ProxyMethod.
///
///         .. doxygengroup:: ProxyMethod_UT_Test_Cases
///             :project: VRTE
///
/// @endverbatim
class ProxyMethod_UT : public Test
{
};

/// @addtogroup ProxyMethod_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Basic functionality of some ProxyMethod instantiations**
///
/// **Test Steps**
///  1. Check forward functionality of the ProxyMethod's methods.
///
/// **Expected Result**
///  Calls to ProxyMethod's methods are forwarded to the mocked implementations.
///
/// @endverbatim
//@ID{[SWS_CM_EXT_90483_1]}
TEST_F(ProxyMethod_UT, BasicTest)
{
    // No arguments
    {
        using Method     = ara::com::ProxyMethod<OutputType>;
        using MockMethod = ara::com::testing::Mock_IProxyMethod<OutputType>;

        auto mockIProxyMethod = std::make_unique<MockMethod>();
        EXPECT_CALL(*mockIProxyMethod, BracketOperator()).WillOnce(Return(8));
        EXPECT_CALL(*mockIProxyMethod, GetE2EStateMachineState()).WillOnce(Return(ara::com::e2e::SMState::kValid));

        Method method(std::move(mockIProxyMethod));
        auto future = method();
        ASSERT_EQ(future.get(), 8);
        ASSERT_EQ(method.GetE2EStateMachineState(), ara::com::e2e::SMState::kValid);
    }

    // One argument
    {
        using Method     = ara::com::ProxyMethod<OutputType, Arg0Type>;
        using MockMethod = ara::com::testing::Mock_IProxyMethodArg1<OutputType, Arg0Type>;

        auto mockIProxyMethod = std::make_unique<MockMethod>();
        EXPECT_CALL(*mockIProxyMethod, BracketOperator(7)).WillOnce(Return(8));
        EXPECT_CALL(*mockIProxyMethod, GetE2EStateMachineState()).WillOnce(Return(ara::com::e2e::SMState::kValid));

        Method method(std::move(mockIProxyMethod));
        auto future = method(7);
        ASSERT_EQ(future.get(), 8);
        ASSERT_EQ(method.GetE2EStateMachineState(), ara::com::e2e::SMState::kValid);
    }

    // Two arguments
    {
        using Method     = ara::com::ProxyMethod<OutputType, Arg0Type, Arg1Type>;
        using MockMethod = ara::com::testing::Mock_IProxyMethodArg2<OutputType, Arg0Type, Arg1Type>;

        auto mockIProxyMethod = std::make_unique<MockMethod>();
        EXPECT_CALL(*mockIProxyMethod, BracketOperator(13, false)).WillOnce(Return(11));
        EXPECT_CALL(*mockIProxyMethod, GetE2EStateMachineState()).WillOnce(Return(ara::com::e2e::SMState::kValid));
        Method method(std::move(mockIProxyMethod));
        auto future = method(13, false);
        ASSERT_EQ(future.get(), 11);
        ASSERT_EQ(method.GetE2EStateMachineState(), ara::com::e2e::SMState::kValid);
    }
}

/// @addtogroup ProxyMethod_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Basic functionality of some ProxyMethodFireForget instantiations**
///
/// **Test Steps**
///  1. Check forward functionality of the ProxyMethodFireForget's methods.
///
/// **Expected Result**
///  Calls to ProxyMethodFireForget's methods are forwarded to the mocked implementations.
///
/// @endverbatim
TEST_F(ProxyMethod_UT, FireForgetBasicTest)
{
    // One argument
    {
        auto mockIProxyMethod = std::unique_ptr<::ara::com::testing::Mock_IProxyMethodFireForgetArg1<Arg0Type>>(
            new ::ara::com::testing::Mock_IProxyMethodFireForgetArg1<Arg0Type>());
        EXPECT_CALL(*mockIProxyMethod, BracketOperator(7));
        ::ara::com::ProxyMethodFireForget<Arg0Type> method(std::move(mockIProxyMethod));
        method(7);
    }

    // Two arguments
    {
        auto mockIProxyMethod = std::unique_ptr<::ara::com::testing::Mock_IProxyMethodFireForgetArg2<Arg0Type, Arg1Type>>(
            new ::ara::com::testing::Mock_IProxyMethodFireForgetArg2<Arg0Type, Arg1Type>());
        EXPECT_CALL(*mockIProxyMethod, BracketOperator(13, false));
        ::ara::com::ProxyMethodFireForget<Arg0Type, Arg1Type> method(std::move(mockIProxyMethod));
        method(13, false);
    }
}

} // namespace testing
} // namespace com
