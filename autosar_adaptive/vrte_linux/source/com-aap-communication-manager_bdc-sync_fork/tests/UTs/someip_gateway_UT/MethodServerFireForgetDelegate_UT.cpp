/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// PIPC mockins
#include "fakes/pipc/loan/SamplePtr.hpp"
//
#include "mockins/pipc/rpc/LoanServerFireAndForgetUntyped.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// COM mockins
#include "mockins/com/someip/Runtime.hpp"

// Unit Under Test
#define private public
#define protected public
#include "MethodServerFireForgetDelegate.hpp"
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

class MethodServerFireForgetDelegate_UT : public ::testing::Test
{
public:
    MethodServerFireForgetDelegate_UT()
    {
        testDelegateOptional.emplace(baseProviderId, serializationSize, methodId, someIpRuntime);
        EXPECT_CALL(testDelegate.pipcRpcServer_, startOffer);
        testDelegate.startOffer();
    }

    /** @brief Mocked(-in) some/ip runtime. */
    Mock_Runtime someIpRuntime;

    /** @brief Unit Under Test. */
    pipc::utils::Optional<MethodServerFireForgetDelegate> testDelegateOptional;
    MethodServerFireForgetDelegate& testDelegate = *testDelegateOptional;

    /** @brief Some example configs. */
    ServiceId serviceId      = 1;
    MajorVersion majorVer    = 1;
    MinorVersion minorVer    = 0;
    InstanceId instanceId    = 2;
    MethodId methodId        = 3;
    size_t serializationSize = 10240;

    binding_pipc::SomeIpProviderId baseProviderId{serviceId,
                                                  instanceId,
                                                  methodId,
                                                  majorVer};
};

/** @test Call to init. */
TEST_F(MethodServerFireForgetDelegate_UT, init)
{
    // An example how to test lambdas which are only instantiated on the stack
    // and directly passed to a mock (will be replaced by command pattern soon).
    SessionId sessionId = 123;
    EXPECT_CALL(someIpRuntime, sendMethodRequest(serviceId, majorVer, instanceId, methodId, true, _))
        .WillOnce(Return(ara::core::Result<RequestId>::FromValue(sessionId)));
    EXPECT_CALL(testDelegate.pipcRpcServer_, registerExecutor).WillOnce([](auto functor) {
        functor({});
        return pipc::ReturnCode::kOk;
    });

    testDelegate.init();
}

/** @test Call to deinit. */
TEST_F(MethodServerFireForgetDelegate_UT, deinit)
{
    EXPECT_CALL(testDelegate.pipcRpcServer_, doUnregistration);
    testDelegate.deinit();
}

/** @test Test start and stop rpc server. */
TEST_F(MethodServerFireForgetDelegate_UT, StartStopOffer)
{
    EXPECT_CALL(testDelegate.pipcRpcServer_, stopOffer);
    testDelegate.stopOffer();
}

/** @test Calls to onPipcRequest. */
TEST_F(MethodServerFireForgetDelegate_UT, onPipcRequest)
{
    EXPECT_CALL(testDelegate.pipcRpcServer_, processNextRequest(pipc::utils::NoLock{})).Times(1);
    testDelegate.onPipcRequest();
}

/** @test Calls the executor function. */
TEST_F(MethodServerFireForgetDelegate_UT, ExecutorCbk)
{
    SessionId sessionId = 123;
    EXPECT_CALL(someIpRuntime, sendMethodRequest(serviceId, majorVer, instanceId, methodId, true, _))
        .WillOnce(Return(ara::core::Result<RequestId>::FromValue(sessionId)));
    pipc::utils::Placeholder requestData;
    testDelegate.executorCbk(requestData);
}

} // namespace testing
} // namespace someip
} // namespace com
