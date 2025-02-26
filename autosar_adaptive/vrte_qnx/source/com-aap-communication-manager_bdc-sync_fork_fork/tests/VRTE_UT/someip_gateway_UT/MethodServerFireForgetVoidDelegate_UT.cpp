//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

// PIPC mockins
#include "fakes/pipc/loan/SamplePtr.hpp"
//
#include "mockins/pipc/rpc/ServerFireAndForget.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// COM mockins
#include "mockins/com/someip/Runtime.hpp"

// ara log mockins
#include "fakes/com/someip/logger/someip_log.hpp"
#include "stubs/ara/log/logger.h"

// Unit Under Test
#define private public
#define protected public
#include "MethodServerFireForgetVoidDelegate.hpp"
#undef private
#undef protected

// Other includes
#include "mocks/ara/com/someip/Mock_message.hpp"
#include "pipc/utils/Optional.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace someip
{
namespace testing
{
using namespace ara::com::someip;
using namespace com::someip;
using namespace ::testing;

/// @defgroup MethodServerFireForgetVoidDelegate_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MethodServerFireForgetVoidDelegate_UT
///     :id: TS_UT_MethodServerFireForgetVoidDelegate
///     :status: draft
///     :tests: SC_COM_SIPGW_GATEWAY
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of MethodServerFireForgetVoidDelegate.
///
///     **Test Design**
///
///         Construct a new MethodServerFireForgetVoidDelegate instance and call the various member functions.
///
///     .. doxygengroup:: MethodServerFireForgetVoidDelegate_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class MethodServerFireForgetVoidDelegate_UT : public ::testing::Test
{
public:
    MethodServerFireForgetVoidDelegate_UT()
    {
        testDelegateOptional.emplace(baseProviderId, methodId, someIpRuntime);
        EXPECT_CALL(testDelegate.pipcRpcServer_, startOffer);
        testDelegate.startOffer();
    }

    /** @brief Mocked(-in) some/ip runtime. */
    Mock_Runtime someIpRuntime;

    /** @brief Unit Under Test. */
    pipc::utils::Optional<MethodServerFireForgetVoidDelegate> testDelegateOptional;
    MethodServerFireForgetVoidDelegate& testDelegate = *testDelegateOptional;

    /** @brief Some example configs. */
    ServiceId serviceId   = 1;
    MajorVersion majorVer = 1;
    MinorVersion minorVer = 1;
    InstanceId instanceId = 2;
    MethodId methodId     = 3;

    binding_pipc::SomeIpProviderId baseProviderId{serviceId, instanceId, methodId, majorVer};
};

/// @addtogroup MethodServerFireForgetVoidDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to deinit.**
///
/// **Test Steps**
///  1. Call deinit
///
/// **Expected Result**
///  1. Expect call to ``pipcRpcServer_.doUnregistration``
///
/// @endverbatim
TEST_F(MethodServerFireForgetVoidDelegate_UT, deinit)
{
    EXPECT_CALL(testDelegate.pipcRpcServer_, doUnregistration);
    testDelegate.deinit();
}

/// @addtogroup MethodServerFireForgetVoidDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test start and stop rpc server.**
///
/// **Test Steps**
///  1. Call stopOffer
///
/// **Expected Result**
///  1. Expect stopOffer of ``pipcRpcServer_`` to be called
///
/// @endverbatim
TEST_F(MethodServerFireForgetVoidDelegate_UT, StartStopOffer)
{
    EXPECT_CALL(testDelegate.pipcRpcServer_, stopOffer);
    testDelegate.stopOffer();
}

/// @addtogroup MethodServerFireForgetVoidDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test start and stop rpc server and start it again with error during start offering.**
///
/// **Test Steps**
///  1. Stop offering
///  2. Mock pipcRcpServer_startOffer to return an error
///  3. Call startOffer
///
/// **Expected Result**
///  1. Expect a fatal log-message
///
/// @endverbatim
// TODO: This test does not test anything. Coverage only.
TEST_F(MethodServerFireForgetVoidDelegate_UT, StartStopStartOffer_ErrorStartOffer)
{
    EXPECT_CALL(testDelegate.pipcRpcServer_, stopOffer);
    testDelegate.stopOffer();
    EXPECT_CALL(testDelegate.pipcRpcServer_, startOffer).WillOnce(Return(pipc::ReturnCode::kAppError));
    // TODO: EXPECT_CALL to Logger::LogFatal
    testDelegate.startOffer();
}

/// @addtogroup MethodServerFireForgetVoidDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to onPipcRequest.**
///
/// **Test Steps**
///  1. Call onPipcRequest
///
/// **Expected Result**
///  1. Expect ``pipcRpcServer_.processNextRequest`` to be called once
///
/// @endverbatim
TEST_F(MethodServerFireForgetVoidDelegate_UT, onPipcRequest)
{
    EXPECT_CALL(testDelegate.pipcRpcServer_, processNextRequest(pipc::utils::NoLock{})).Times(1);
    testDelegate.onPipcRequest();
}

/// @addtogroup MethodServerFireForgetVoidDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls the executor function.**
///
/// **Test Steps**
///  1. Mock runtime sendMethodRequest to return a valid value
///  2. Call registeredExecutor
///
/// **Expected Result**
///  1. Expect runtime sendMethodRequest to be called
///
/// @endverbatim
TEST_F(MethodServerFireForgetVoidDelegate_UT, ExecutorCbk)
{
    SessionId sessionId = 123;
    EXPECT_CALL(someIpRuntime, sendMethodRequest(serviceId, majorVer, instanceId, methodId, true, _))
        .WillOnce(Return(ara::core::Result<RequestId>::FromValue(sessionId)));
    utils::FixedCapacityData<16> requestData;

    // Call executorCbk through lambda in registerExecutor
    testDelegate.pipcRpcServer_.registeredExecutor(requestData);
}

/// @addtogroup MethodServerFireForgetVoidDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls the executor function with error during sendMethodRequest.**
///
/// **Test Steps**
///  1. Mock runtime sendMethodRequest to return an error
///  2. Call executorCbk
///
/// **Expected Result**
///  1. Expect runtime sendMethodRequest to be called
///  2. Expect a fatal log-message
///
/// @endverbatim
TEST_F(MethodServerFireForgetVoidDelegate_UT, ExecutorCbk_ErrorSendMethodRequest)
{
    EXPECT_CALL(someIpRuntime, sendMethodRequest(serviceId, majorVer, instanceId, methodId, true, _))
        .WillOnce(Return(ara::core::Result<RequestId>::FromError(ara::com::ComErrc::kServiceNotAvailable)));
    MethodServerFireForgetVoidDelegate::FixedCapacityData requestData;
    // TODO: EXPECT_CALL to Logger::LogError
    testDelegate.executorCbk(requestData);
}

} // namespace testing
} // namespace someip
} // namespace com
