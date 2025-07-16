/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// PIPC mockins
#include "mockins/pipc/loan/SamplePtr.hpp"
//
#include "mockins/pipc/rpc/LoanClientUntyped.hpp"
#include "mockins/pipc/sd/Runtime.hpp"

// ara log mockins
#include "fakes/com/someip/logger/someip_log.hpp"
#include "stubs/ara/log/logger.h"

// COM mockins
#include "mockins/com/someip/Runtime.hpp"

// Unit Under Test
#define private public
#define protected public
#include "MethodClientDelegate.hpp"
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

class MethodClientDelegate_UT : public ::testing::Test
{
public:
    MethodClientDelegate_UT()
    {
        serializedSample = new (allocateBuffer) binding::SerializedSample();
        EXPECT_CALL(someIpRuntime, registerMessageHandler);
        testDelegateOptional.emplace(baseProviderId, sampleSize, methodId, someIpRuntime);
    }

    ~MethodClientDelegate_UT()
    {
        EXPECT_CALL(someIpRuntime, unregisterMessageHandler);
        testDelegateOptional->deinit();
    }

    /** @brief Mocked(-in) some/ip runtime. */
    Mock_Runtime someIpRuntime;

    /** @brief Unit Under Test. */
    pipc::utils::Optional<MethodClientDelegate> testDelegateOptional;
    MethodClientDelegate& testDelegate = *testDelegateOptional;

    /** @brief Some example configs. */
    ServiceId serviceId   = 1;
    MajorVersion majorVer = 1;
    InstanceId instanceId = 2;
    EventId methodId      = 3;
    size_t sampleSize     = 128;
    RequestId requestId   = 100;

    PipcProviderId baseProviderId{serviceId, instanceId, methodId, majorVer};
    /** @brief Allocate sample */
    uint8_t allocateBuffer[128];
    binding::SerializedSample* serializedSample;
};

/** @test Test constructor. */
TEST_F(MethodClientDelegate_UT, Constructor)
{
    // Constructor is tested by Fixture setup.
}

/** @test Test onSomeipMethodRequest with a bigger request than allowed. */
TEST_F(MethodClientDelegate_UT, onSomeipMethodRequest_sizeBiggerThanExpected)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(512)));
    EXPECT_CALL(*msg, get_request_id).WillOnce(Return(requestId));
    EXPECT_CALL(someIpRuntime,
                sendMethodReply(serviceId, majorVer, instanceId, methodId, requestId, ReturnCode::E_NOT_OK, _));

    testDelegate.onSomeipRequest(std::shared_ptr<message>(msg));

    EXPECT_EQ(testDelegate.requestIdMap_.size(), 0);
}

/** @test Test onSomeipMethodRequest with fail allocation. */
TEST_F(MethodClientDelegate_UT, onSomeipMethodRequest_allocateFails)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(64)));
    EXPECT_CALL(*msg, get_request_id).WillOnce(Return(requestId));
    EXPECT_CALL(testDelegate.methodClient_, allocate);
    EXPECT_CALL(someIpRuntime,
                sendMethodReply(serviceId, majorVer, instanceId, methodId, requestId, ReturnCode::E_NOT_OK, _));

    testDelegate.onSomeipRequest(std::shared_ptr<message>(msg));

    EXPECT_EQ(testDelegate.requestIdMap_.size(), 0);
}

/** @test Test onSomeipMethodRequest with fail send request to the server. */
TEST_F(MethodClientDelegate_UT, onSomeipMethodRequest_sendRequestFails)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    pipc::loan::mock::Mock_SamplePtr<pipc::utils::Placeholder> sample(
        reinterpret_cast<pipc::utils::Placeholder*>(allocateBuffer));

    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(64)));
    EXPECT_CALL(*msg, get_request_id).WillOnce(Return(requestId));
    EXPECT_CALL(testDelegate.methodClient_, allocate).WillOnce(Return(sample));
    EXPECT_CALL(testDelegate.methodClient_, sendRequest(_, _, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kSessionError));
    EXPECT_CALL(someIpRuntime,
                sendMethodReply(serviceId, majorVer, instanceId, methodId, requestId, ReturnCode::E_NOT_OK, _));

    testDelegate.onSomeipRequest(std::shared_ptr<message>(msg));

    EXPECT_EQ(testDelegate.requestIdMap_.size(), 0);
}

/** @test Test onSomeipMethodRequest Ok. */
TEST_F(MethodClientDelegate_UT, onSomeipMethodRequest_OK)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    pipc::loan::mock::Mock_SamplePtr<pipc::utils::Placeholder> sample(
        reinterpret_cast<pipc::utils::Placeholder*>(allocateBuffer));

    EXPECT_CALL(*msg, get_payload).WillOnce(Return(ara::core::Vector<uint8_t>(64)));
    EXPECT_CALL(*msg, get_request_id).WillOnce(Return(requestId));
    EXPECT_CALL(testDelegate.methodClient_, allocate).WillOnce(Return(sample));
    EXPECT_CALL(testDelegate.methodClient_, sendRequest(_, _, pipc::utils::NoLock{}))
        .WillOnce(
            [&](pipc::loan::mock::Mock_SamplePtr<pipc::utils::Placeholder>&&, pipc::rpc::RequestId& requestId, auto) {
                EXPECT_EQ(serializedSample->size(), 64);
                requestId = 55;
                return pipc::ReturnCode::kOk;
            });

    testDelegate.onSomeipRequest(std::shared_ptr<message>(msg));

    ASSERT_EQ(testDelegate.requestIdMap_.size(), 1);
    EXPECT_EQ(testDelegate.requestIdMap_[55], requestId);

    // When the test delate goes out of scope, a Reply with E_NOT_OK will be send back for active requests.
    EXPECT_CALL(someIpRuntime,
                sendMethodReply(serviceId, majorVer, instanceId, methodId, requestId, ReturnCode::E_NOT_OK, _));
}

/** @test Test onPipcReply with inexistent requestId. */
TEST_F(MethodClientDelegate_UT, onPipcReply_requestNotFound)
{
    pipc::loan::mock::Mock_SamplePtr<pipc::utils::Placeholder> sample(
        reinterpret_cast<pipc::utils::Placeholder*>(allocateBuffer));

    EXPECT_CALL(someIpRuntime, sendMethodReply).Times(0);

    testDelegate.onPipcReply(std::move(sample), 55);
}

/** @test Test onPipcReply OK with positive reply. */
TEST_F(MethodClientDelegate_UT, onPipcReply_Ok_positiveReply)
{
    serializedSample->resize(64);
    testDelegate.requestIdMap_[55] = requestId;

    pipc::loan::mock::Mock_SamplePtr<pipc::utils::Placeholder> sample(
        reinterpret_cast<pipc::utils::Placeholder*>(allocateBuffer));

    EXPECT_CALL(someIpRuntime,
                sendMethodReply(serviceId, majorVer, instanceId, methodId, requestId, ReturnCode::E_OK, _));

    testDelegate.onPipcReply(std::move(sample), 55);
    EXPECT_EQ(testDelegate.requestIdMap_.size(), 0);
}

/** @test Test onPipcReply OK with negative reply. */
TEST_F(MethodClientDelegate_UT, onPipcReply_Ok_negativeReply)
{
    serializedSample->resize(64);
    testDelegate.requestIdMap_[55] = requestId;

    pipc::loan::mock::Mock_SamplePtr<pipc::utils::Placeholder> sample;

    EXPECT_CALL(someIpRuntime,
                sendMethodReply(serviceId, majorVer, instanceId, methodId, requestId, ReturnCode::E_NOT_OK, _));

    testDelegate.onPipcReply(std::move(sample), 55);
    EXPECT_EQ(testDelegate.requestIdMap_.size(), 0);
}

/** @test Test onServerAvailabilityChange. */
TEST_F(MethodClientDelegate_UT, onServerAvailabilityChange)
{
    // Server becomes offline with 1 pending request
    {
        testDelegate.requestIdMap_[55] = requestId;
        EXPECT_CALL(someIpRuntime,
                    sendMethodReply(serviceId, majorVer, instanceId, methodId, requestId, ReturnCode::E_NOT_OK, _));
        testDelegate.onServerAvailabilityChange(false);
    }

    // Server becomes online (nothing to test)
    testDelegate.onServerAvailabilityChange(true);
}

} // namespace testing
} // namespace someip
} // namespace com
