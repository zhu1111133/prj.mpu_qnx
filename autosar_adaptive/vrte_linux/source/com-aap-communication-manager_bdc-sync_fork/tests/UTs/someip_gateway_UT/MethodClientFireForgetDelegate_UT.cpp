/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// PIPC mockins
#include "mockins/pipc/loan/SamplePtr.hpp"
//
#include "mockins/pipc/rpc/LoanClientFireAndForgetUntyped.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// ara log mockins
#include "fakes/com/someip/logger/someip_log.hpp"
#include "stubs/ara/log/logger.h"

// COM mockins
#include "mockins/com/someip/Runtime.hpp"

// Unit Under Test
#define private public
#define protected public
#include "MethodClientFireForgetDelegate.hpp"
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

class MethodClientFireForgetDelegate_UT : public ::testing::Test
{
public:
    MethodClientFireForgetDelegate_UT()
    {
        serializedSample = new (allocateBuffer) binding::SerializedSample();
        EXPECT_CALL(someIpRuntime, registerMessageHandler);
        testDelegateOptional.emplace(baseProviderId, sampleSize, methodId, someIpRuntime);
    }

    ~MethodClientFireForgetDelegate_UT()
    {
        EXPECT_CALL(someIpRuntime, unregisterMessageHandler);
        testDelegateOptional->deinit();
    }

    /** @brief Mocked(-in) some/ip runtime. */
    Mock_Runtime someIpRuntime;

    /** @brief Unit Under Test. */
    pipc::utils::Optional<MethodClientFireForgetDelegate> testDelegateOptional;
    MethodClientFireForgetDelegate& testDelegate_ = *testDelegateOptional;

    /** @brief Some example configs. */
    ServiceId serviceId   = 1;
    InstanceId instanceId = 2;
    EventId methodId      = 3;
    size_t sampleSize     = 128;
    SessionId sessionId   = 100;

    binding_pipc::SomeIpProviderId baseProviderId{serviceId,
                                                  instanceId,
                                                  methodId};
    /** @brief Allocate sample */
    uint8_t allocateBuffer[128];
    binding::SerializedSample* serializedSample;
};

/** @test Test constructor. */
TEST_F(MethodClientFireForgetDelegate_UT, Constructor)
{
    // Constructor is tested by Fixture setup.
}

/** @test Test onSomeipMethodRequest with a bigger request than allowed. */
TEST_F(MethodClientFireForgetDelegate_UT, onSomeipMethodRequest_sizeBiggerThanExpected)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(512)));
    EXPECT_CALL(testDelegate_.methodClient_, allocate).Times(0);

    testDelegate_.onSomeipMethodRequest(std::shared_ptr<message>(msg));
}

/** @test Test onSomeipMethodRequest with fail allocation. */
TEST_F(MethodClientFireForgetDelegate_UT, onSomeipMethodRequest_allocateFails)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(64)));
    EXPECT_CALL(testDelegate_.methodClient_, allocate);
    EXPECT_CALL(testDelegate_.methodClient_, sendRequest(_)).Times(0);

    testDelegate_.onSomeipMethodRequest(std::shared_ptr<message>(msg));
}

/** @test Test onSomeipMethodRequest with fail send request to the server. */
TEST_F(MethodClientFireForgetDelegate_UT, onSomeipMethodRequest_sendRequestFails)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    pipc::loan::mock::Mock_SamplePtr<pipc::utils::Placeholder> sample(
        reinterpret_cast<pipc::utils::Placeholder*>(allocateBuffer));

    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(64)));
    EXPECT_CALL(testDelegate_.methodClient_, allocate).WillOnce(Return(sample));
    EXPECT_CALL(testDelegate_.methodClient_, sendRequest(_)).WillOnce(Return(pipc::ReturnCode::kSessionError));

    testDelegate_.onSomeipMethodRequest(std::shared_ptr<message>(msg));
}

/** @test Test onSomeipMethodRequest Ok. */
TEST_F(MethodClientFireForgetDelegate_UT, onSomeipMethodRequest_OK)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    pipc::loan::mock::Mock_SamplePtr<pipc::utils::Placeholder> sample(
        reinterpret_cast<pipc::utils::Placeholder*>(allocateBuffer));

    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(64)));
    EXPECT_CALL(testDelegate_.methodClient_, allocate).WillOnce(Return(sample));
    EXPECT_CALL(testDelegate_.methodClient_, sendRequest(_))
        .WillOnce([&](pipc::loan::mock::Mock_SamplePtr<pipc::utils::Placeholder>&&) {
            EXPECT_EQ(serializedSample->size(), 64);
            return pipc::ReturnCode::kOk;
        });

    testDelegate_.onSomeipMethodRequest(std::shared_ptr<message>(msg));
}

} // namespace testing
} // namespace someip
} // namespace com
