//========================================================================================================
// C O P Y R I G H T
//--------------------------------------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// This file is property of Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//========================================================================================================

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

/// @defgroup MethodClientDelegate_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MethodClientDelegate_UT
///     :id: TS_UT_MethodClientDelegate
///     :status: accepted
///     :tests: SC_COM_SIPGW_GATEWAY
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of MethodClientDelegate.
///
///     **Test Design**
///
///         Construct a new MethodClientDelegate instance and call the various member functions.
///
///     .. doxygengroup:: MethodClientDelegate_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class MethodClientDelegate_UT : public ::testing::Test
{
public:
    MethodClientDelegate_UT()
    {
        serializedSample = new (allocateBuffer) binding::SerializedSample();
        EXPECT_CALL(someIpRuntime, registerMessageHandler);
        testDelegateOptional.emplace(baseProviderId, reqSampleSize, respSampleSize, maxSlots, methodId, someIpRuntime);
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
    ServiceId serviceId     = 1;
    MajorVersion majorVer   = 1;
    InstanceId instanceId   = 2;
    MethodId methodId       = 3;
    MessageType messageType = e_message_type::RESPONSE;
    size_t reqSampleSize    = 128;
    size_t respSampleSize   = 128;
    size_t maxSlots         = 20;
    RequestId requestId     = 100;

    PipcProviderId baseProviderId{serviceId, instanceId, methodId, majorVer};
    /** @brief Allocate sample */
    uint8_t allocateBuffer[128];
    binding::SerializedSample* serializedSample;
};

/// @addtogroup MethodClientDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call onSomeipRequest through lambda using registerMessageHandler in the init function.**
///
/// **Test Steps**
///  1. Prepare to call the handler(onSomeipRequest) in mock registerMessageHandler
///  2. Call init and call registerMessageHandler from within init.
///
/// **Expected Result**
///  1. Expect registerMessageHandler to be called and the handler(onSomeipRequest) to be executed.
///
/// @endverbatim
TEST_F(MethodClientDelegate_UT, init)
{
    EXPECT_CALL(testDelegate.methodClient_, allocate).WillOnce(Return(nullptr));
    EXPECT_CALL(someIpRuntime, sendMethodReply);
    EXPECT_CALL(someIpRuntime, registerMessageHandler)
        .WillOnce([](ServiceId, MajorVersion, InstanceId, MethodId, auto messagehandler) -> void {
            NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;
            EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16)));
            messagehandler(std::shared_ptr<message>(msg));
        });
    testDelegate.init();
}

/// @addtogroup MethodClientDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test onSomeipMethodRequest with 0 size message.**
///
/// **Test Steps**
///  1. Mock a message with 0 size
///  2. Call onSomeipRequest on the message
///
/// **Expected Result**
///  1. Expect sendMethodReply not to be called
///  2. Expect ``requestIdMap_`` to still be empty
///
/// @endverbatim
TEST_F(MethodClientDelegate_UT, onSomeipMethodRequest_0_size)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(0)));
    EXPECT_CALL(someIpRuntime, sendMethodReply).Times(0);

    testDelegate.onSomeipRequest(std::shared_ptr<message>(msg));

    EXPECT_EQ(testDelegate.requestIdMap_.size(), 0);
}

/// @addtogroup MethodClientDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test onSomeipMethodRequest with a bigger request than allowed.**
///
/// **Test Steps**
///  1. Mock a message with payload size greater than the maximum sample payload
///  2. Call onSomeipRequest on the message
///
/// **Expected Result**
///  1. Expect sendMethodReply to be called with return code E_NOT_OK
///  2. Expect ``requestIdMap_`` to still be empty
///
/// @endverbatim
TEST_F(MethodClientDelegate_UT, onSomeipMethodRequest_sizeBiggerThanExpected)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 515)));
    EXPECT_CALL(*msg, get_request_id).WillOnce(Return(requestId));
    EXPECT_CALL(
        someIpRuntime,
        sendMethodReply(serviceId, majorVer, instanceId, methodId, messageType, requestId, ReturnCode::E_NOT_OK, _));

    testDelegate.onSomeipRequest(std::shared_ptr<message>(msg));

    EXPECT_EQ(testDelegate.requestIdMap_.size(), 0);
}

/// @addtogroup MethodClientDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test onSomeipMethodRequest with fail allocation.**
///
/// **Test Steps**
///  1. Mock a message with acceptable size
///  2. Mock ``methodClient_.allocate`` to return nullptr (i.e. to fail)
///  3. Call onSomeipRequest on the message
///
/// **Expected Result**
///  1. Expect sendMethodReply to be called with return code E_NOT_OK
///  2. Expect ``requestIdMap_`` to still be empty
///
/// @endverbatim
TEST_F(MethodClientDelegate_UT, onSomeipMethodRequest_allocateFails)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 64)));
    EXPECT_CALL(*msg, get_request_id).WillOnce(Return(requestId));
    EXPECT_CALL(testDelegate.methodClient_, allocate).WillOnce(Return(nullptr));
    EXPECT_CALL(
        someIpRuntime,
        sendMethodReply(serviceId, majorVer, instanceId, methodId, messageType, requestId, ReturnCode::E_NOT_OK, _));

    testDelegate.onSomeipRequest(std::shared_ptr<message>(msg));

    EXPECT_EQ(testDelegate.requestIdMap_.size(), 0);
}

/// @addtogroup MethodClientDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test onSomeipMethodRequest with fail send request to the server.**
///
/// **Test Steps**
///  1. Mock a message with acceptable size
///  2. Mock ``methodClient_.allocate`` to return the sample
///  3. Mock ``methodClient_.sendRequest`` to return an error
///  4. Call onSomeipRequest on the message
///
/// **Expected Result**
///  1. Expect sendMethodReply to be called with return code E_NOT_OK
///  2. Expect ``requestIdMap_`` to still be empty
///
/// @endverbatim
TEST_F(MethodClientDelegate_UT, onSomeipMethodRequest_sendRequestFails)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    pipc::loan::mock::Mock_SamplePtr<pipc::utils::Placeholder> sample(
        reinterpret_cast<pipc::utils::Placeholder*>(allocateBuffer));

    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 64)));
    EXPECT_CALL(*msg, get_request_id).WillOnce(Return(requestId));
    EXPECT_CALL(testDelegate.methodClient_, allocate).WillOnce(Return(sample));
    EXPECT_CALL(testDelegate.methodClient_, sendRequest(_, _, pipc::utils::NoLock{}))
        .WillOnce(Return(pipc::ReturnCode::kSessionError));
    EXPECT_CALL(
        someIpRuntime,
        sendMethodReply(serviceId, majorVer, instanceId, methodId, messageType, requestId, ReturnCode::E_NOT_OK, _));

    testDelegate.onSomeipRequest(std::shared_ptr<message>(msg));

    EXPECT_EQ(testDelegate.requestIdMap_.size(), 0);
}

/// @addtogroup MethodClientDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test onSomeipMethodRequest Ok.**
///
/// **Test Steps**
///  1. Mock a message with acceptable size
///  2. Mock ``methodClient_.allocate`` to return the sample
///  3. Mock ``methodClient_.sendRequest`` to succeed
///  4. Call onSomeipRequest on the message
///
/// **Expected Result**
///  1. Expect sendMethodReply to be called with the mocked size and mocked requestId and return OK
///  2. Expect size of ``requestIdMap_`` to be 1
///  3. Expect ``requestIdMap_`` to contain a request with the correct requestId
///  4. Expect a Reply with E_NOT_OK will be send back for active requests when the delegate goes out of scope
///
/// @endverbatim
TEST_F(MethodClientDelegate_UT, onSomeipMethodRequest_OK)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    pipc::loan::mock::Mock_SamplePtr<pipc::utils::Placeholder> sample(
        reinterpret_cast<pipc::utils::Placeholder*>(allocateBuffer));

    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 64)));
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

    // When the test delegate goes out of scope, a Reply with E_NOT_OK will be send back for active requests.
    EXPECT_CALL(
        someIpRuntime,
        sendMethodReply(serviceId, majorVer, instanceId, methodId, messageType, requestId, ReturnCode::E_NOT_OK, _));
}

/// @addtogroup MethodClientDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test onPipcReply with inexistent requestId.**
///
/// **Test Steps**
///  1. Create a sample
///  2. Call onPipcReply on the sample
///
/// **Expected Result**
///  1. Expect sendMethodReply not to be called
///
/// @endverbatim
TEST_F(MethodClientDelegate_UT, onPipcReply_requestNotFound)
{
    pipc::loan::mock::Mock_SamplePtr<pipc::utils::Placeholder> sample(
        reinterpret_cast<pipc::utils::Placeholder*>(allocateBuffer));

    EXPECT_CALL(someIpRuntime, sendMethodReply).Times(0);

    testDelegate.onPipcReply(std::move(sample), 55, false);
}

/// @addtogroup MethodClientDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test onPipcReply OK with positive reply.**
///
/// **Test Steps**
///  1. Mock a request in ``requestIdMap_``
///  2. Create a sample
///  3. Call onPipcReply wih the sample and the requestId of step 1
///
/// **Expected Result**
///  1. Expect sendMethodReply to be called with E_OK
///  2. Expect the ``requestIdMap_`` to be empty
///
/// @endverbatim
TEST_F(MethodClientDelegate_UT, onPipcReply_Ok_positiveReply)
{
    serializedSample->resize(64);
    testDelegate.requestIdMap_[55] = requestId;

    pipc::loan::mock::Mock_SamplePtr<pipc::utils::Placeholder> sample(
        reinterpret_cast<pipc::utils::Placeholder*>(allocateBuffer));

    EXPECT_CALL(someIpRuntime,
                sendMethodReply(serviceId, majorVer, instanceId, methodId, messageType, requestId, ReturnCode::E_OK, _));

    testDelegate.onPipcReply(std::move(sample), 55, false);
    EXPECT_EQ(testDelegate.requestIdMap_.size(), 0);
}

/// @addtogroup MethodClientDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test onPipcReply OK with negative reply.**
///
/// **Test Steps**
///  1. Mock a request in ``requestIdMap_``
///  2. Create an empty sample
///  3. Call onPipcReply wih the empty sample and the requestId of step 1
///
/// **Expected Result**
///  1. Expect sendMethodReply to be called with E_NOT_OK
///  2. Expect the ``requestIdMap_`` to be empty
///
/// @endverbatim
TEST_F(MethodClientDelegate_UT, onPipcReply_Ok_negativeReply)
{
    serializedSample->resize(64);
    testDelegate.requestIdMap_[55] = requestId;

    pipc::loan::mock::Mock_SamplePtr<pipc::utils::Placeholder> sample;

    EXPECT_CALL(
        someIpRuntime,
        sendMethodReply(serviceId, majorVer, instanceId, methodId, messageType, requestId, ReturnCode::E_NOT_OK, _));

    testDelegate.onPipcReply(std::move(sample), 55, false);
    EXPECT_EQ(testDelegate.requestIdMap_.size(), 0);
}

/// @addtogroup MethodClientDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test onPipcReply with isAppError.**
///
/// **Test Steps**
///  1. Mock a request in ``requestIdMap_``
///  2. Create a sample
///  3. Call onPipcReply wih the sample, the requestId of step 1 and isAppError equal true
///
/// **Expected Result**
///  1. Expect sendMethodReply to be called with message type ERROR and E_NOT_OK
///  2. Expect the ``requestIdMap_`` to be empty
///
/// @endverbatim
TEST_F(MethodClientDelegate_UT, onPipcReply_AppError)
{
    serializedSample->resize(64);
    testDelegate.requestIdMap_[55] = requestId;

    pipc::loan::mock::Mock_SamplePtr<pipc::utils::Placeholder> sample(
        reinterpret_cast<pipc::utils::Placeholder*>(allocateBuffer));

    EXPECT_CALL(someIpRuntime,
                sendMethodReply(serviceId,
                                majorVer,
                                instanceId,
                                methodId,
                                e_message_type::ERROR,
                                requestId,
                                ReturnCode::E_NOT_OK,
                                _));

    testDelegate.onPipcReply(std::move(sample), 55, true);
    EXPECT_EQ(testDelegate.requestIdMap_.size(), 0);
}

/// @addtogroup MethodClientDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test onServerAvailabilityChange.**
///
/// **Test Steps**
///  1. Mock a request in ``requestIdMap_``
///  2. Call onServerAvailabilityChange with false
///  3. Call onServerAvailabilityChange with true
///
/// **Expected Result**
///  1. For step 2: Expect sendMethodReply to be called with E_NOT_OK
///
/// @endverbatim
TEST_F(MethodClientDelegate_UT, onServerAvailabilityChange)
{
    // Server becomes offline with 1 pending request
    {
        testDelegate.requestIdMap_[55] = requestId;
        EXPECT_CALL(someIpRuntime,
                    sendMethodReply(
                        serviceId, majorVer, instanceId, methodId, messageType, requestId, ReturnCode::E_NOT_OK, _));
        testDelegate.onServerAvailabilityChange(false);
    }

    // Server becomes online (nothing to test)
    testDelegate.onServerAvailabilityChange(true);
}

} // namespace testing
} // namespace someip
} // namespace com
