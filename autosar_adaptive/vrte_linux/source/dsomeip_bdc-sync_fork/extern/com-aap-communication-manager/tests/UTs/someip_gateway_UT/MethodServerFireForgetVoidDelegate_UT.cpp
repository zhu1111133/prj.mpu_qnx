/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// PIPC mockins
#include "fakes/pipc/loan/SamplePtr.hpp"
//
#include "mockins/pipc/rpc/ServerFireAndForget.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// COM mockins
#include "mockins/com/someip/Runtime.hpp"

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

/**
 * @brief Tests for MethodServerFireForgetVoidDelegate.
 *
 * @remark
 * Mainly copy & paste from MethodServerFireForgetDelegate_UT.
 */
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

/** @test Call to deinit. */
TEST_F(MethodServerFireForgetVoidDelegate_UT, deinit)
{
    EXPECT_CALL(testDelegate.pipcRpcServer_, doUnregistration);
    testDelegate.deinit();
}

/** @test Test start and stop rpc server. */
TEST_F(MethodServerFireForgetVoidDelegate_UT, StartStopOffer)
{
    EXPECT_CALL(testDelegate.pipcRpcServer_, stopOffer);
    testDelegate.stopOffer();
}

/** @test Calls to onPipcRequest. */
TEST_F(MethodServerFireForgetVoidDelegate_UT, onPipcRequest)
{
    EXPECT_CALL(testDelegate.pipcRpcServer_, processNextRequest(pipc::utils::NoLock{})).Times(1);
    testDelegate.onPipcRequest();
}

/** @test Calls the executor function. */
TEST_F(MethodServerFireForgetVoidDelegate_UT, ExecutorCbk)
{
    SessionId sessionId = 123;
    EXPECT_CALL(someIpRuntime, sendMethodRequest(serviceId, majorVer, instanceId, methodId, true, _))
        .WillOnce(Return(ara::core::Result<RequestId>::FromValue(sessionId)));
    utils::FixedCapacityData<16> requestData;
    testDelegate.executorCbk(requestData);
}

} // namespace testing
} // namespace someip
} // namespace com
