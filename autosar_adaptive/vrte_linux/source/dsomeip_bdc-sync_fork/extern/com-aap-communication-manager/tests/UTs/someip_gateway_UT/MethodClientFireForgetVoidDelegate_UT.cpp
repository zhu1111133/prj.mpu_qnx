/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// PIPC mockins
#include "mockins/pipc/loan/SamplePtr.hpp"
//
#include "mockins/pipc/rpc/ClientFireAndForget.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// ara log mockins
#include "fakes/com/someip/logger/someip_log.hpp"
#include "stubs/ara/log/logger.h"

// COM mockins
#include "mockins/com/someip/Runtime.hpp"

// Unit Under Test
#define private public
#define protected public
#include "MethodClientFireForgetVoidDelegate.hpp"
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
 * @brief Tests for MethodClientFireForgetVoidDelegate.
 *
 * @remark
 * Mainly copy & paste from MethodClientFireForgetDelegate_UT.
 */
class MethodClientFireForgetVoidDelegate_UT : public ::testing::Test
{
public:
    MethodClientFireForgetVoidDelegate_UT()
    {
        EXPECT_CALL(someIpRuntime, registerMessageHandler);
        testDelegateOptional.emplace(baseProviderId, methodId, someIpRuntime);
    }

    ~MethodClientFireForgetVoidDelegate_UT()
    {
        EXPECT_CALL(someIpRuntime, unregisterMessageHandler);
        testDelegateOptional->deinit();
    }

    /** @brief Mocked(-in) some/ip runtime. */
    Mock_Runtime someIpRuntime;

    /** @brief Unit Under Test. */
    pipc::utils::Optional<MethodClientFireForgetVoidDelegate> testDelegateOptional;
    MethodClientFireForgetVoidDelegate& testDelegate = *testDelegateOptional;

    /** @brief Some example configs. */
    ServiceId serviceId   = 1;
    InstanceId instanceId = 2;
    EventId methodId      = 3;
    MajorVersion majorVer = 4;
    SessionId sessionId   = 100;

    binding_pipc::SomeIpProviderId baseProviderId{serviceId, instanceId, methodId, majorVer};
};

/** @test Test constructor. */
TEST_F(MethodClientFireForgetVoidDelegate_UT, Constructor)
{
    // Constructor is tested by Fixture setup.
}

/** @test Test onSomeipMethodRequest with a bigger request than allowed. */
TEST_F(MethodClientFireForgetVoidDelegate_UT, onSomeipMethodRequest_sizeBiggerThanExpected)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(512)));
    EXPECT_CALL(testDelegate.methodClient_, sendRequest(_)).Times(0);

    testDelegate.onSomeipMethodRequest(std::shared_ptr<message>(msg));
}

/** @test Test onSomeipMethodRequest with fail send request to the server. */
TEST_F(MethodClientFireForgetVoidDelegate_UT, onSomeipMethodRequest_sendRequestFails)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>()));
    EXPECT_CALL(testDelegate.methodClient_, sendRequest(_)).WillOnce(Return(pipc::ReturnCode::kSessionError));

    testDelegate.onSomeipMethodRequest(std::shared_ptr<message>(msg));
}

/** @test Test onSomeipMethodRequest Ok. */
TEST_F(MethodClientFireForgetVoidDelegate_UT, onSomeipMethodRequest_OK)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>()));
    EXPECT_CALL(testDelegate.methodClient_, sendRequest(_)).WillOnce(Return(pipc::ReturnCode::kOk));

    testDelegate.onSomeipMethodRequest(std::shared_ptr<message>(msg));
}

} // namespace testing
} // namespace someip
} // namespace com
