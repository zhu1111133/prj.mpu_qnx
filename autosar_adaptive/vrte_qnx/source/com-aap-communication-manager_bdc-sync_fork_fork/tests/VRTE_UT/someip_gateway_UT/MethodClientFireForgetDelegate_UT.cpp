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

/// @defgroup MethodClientFireForgetDelegate_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MethodClientFireForgetDelegate_UT
///     :id: TS_UT_MethodClientFireForgetDelegate
///     :status: draft
///     :tests: SC_COM_SIPGW_GATEWAY
///     :tags:  test_interface
///
///     **Test Scope**
///
///         Testing of MethodClientFireForgetDelegate.
///
///     **Test Design**
///
///         Construct a new MethodClientFireForgetDelegate instance and call the various member functions.
///
///     .. doxygengroup:: MethodClientFireForgetDelegate_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class MethodClientFireForgetDelegate_UT : public ::testing::Test
{
public:
    MethodClientFireForgetDelegate_UT()
    {
        serializedSample = new (allocateBuffer) binding::SerializedSample();
        EXPECT_CALL(someIpRuntime, registerMessageHandler);
        testDelegateOptional.emplace(baseProviderId, sampleSize, maxSlots, methodId, someIpRuntime);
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
    MethodId methodId     = 3;
    size_t sampleSize     = 128;
    size_t maxSlots       = 20;
    SessionId sessionId   = 100;

    binding_pipc::SomeIpProviderId baseProviderId{serviceId, instanceId, methodId};
    /** @brief Allocate sample */
    uint8_t allocateBuffer[128];
    binding::SerializedSample* serializedSample;
};

/// @addtogroup MethodClientFireForgetDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call to init.**
///
/// **Test Steps**
///  1. Prepare to call the handler(onSomeipMethodRequest) in mock registerMessageHandler
///  2. Call init and call registerMessageHandler from within init.
///
/// **Expected Result**
///  1. Expect registerMessageHandler to be called and the handler(onSomeipMethodRequest) to be executed.
///
/// @endverbatim
TEST_F(MethodClientFireForgetDelegate_UT, init)
{
    EXPECT_CALL(testDelegate_.methodClient_, allocate).WillOnce(Return(nullptr));

    EXPECT_CALL(someIpRuntime, registerMessageHandler)
        .WillOnce([](ServiceId, MajorVersion, InstanceId, MethodId, auto messagehandler) -> void {
            NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;
            EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16)));
            messagehandler(std::shared_ptr<message>(msg));
        });
    testDelegate_.init();
}

/// @addtogroup MethodClientFireForgetDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test onSomeipMethodRequest with a bigger request than allowed.**
///
/// **Test Steps**
///  1. Mock a message with payload size greater than the maximum sample payload
///  2. Call onSomeipMethodRequest on the message
///
/// **Expected Result**
///  1. Expect ``methodClient_.allocate`` not to be called
///  2. Expect ``requestIdMap_`` to still be empty
///
/// @endverbatim
TEST_F(MethodClientFireForgetDelegate_UT, onSomeipMethodRequest_sizeBiggerThanExpected)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 512)));
    EXPECT_CALL(testDelegate_.methodClient_, allocate).Times(0);

    testDelegate_.onSomeipMethodRequest(std::shared_ptr<message>(msg));
}

/// @addtogroup MethodClientFireForgetDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test onSomeipMethodRequest with a 0 size message.**
///
/// **Test Steps**
///  1. Mock a message with 0 size
///  2. Call onSomeipMethodRequest on the message
///
/// **Expected Result**
///  1. Expect ``methodClient_.allocate`` not to be called
///  2. Expect ``requestIdMap_`` to still be empty
///
/// @endverbatim
TEST_F(MethodClientFireForgetDelegate_UT, onSomeipMethodRequest_0_size)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>()));
    EXPECT_CALL(testDelegate_.methodClient_, allocate).Times(0);

    testDelegate_.onSomeipMethodRequest(std::shared_ptr<message>(msg));
}

/// @addtogroup MethodClientFireForgetDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test onSomeipMethodRequest with fail allocation.**
///
/// **Test Steps**
///  1. Mock a message with acceptable size
///  2. Mock ``methodClient_.allocate`` to return nullptr (i.e. to fail)
///  3. Call onSomeipMethodRequest on the message
///
/// **Expected Result**
///  1. Expect sendRequest not to be called
///
/// @endverbatim
TEST_F(MethodClientFireForgetDelegate_UT, onSomeipMethodRequest_allocateFails)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 64)));
    EXPECT_CALL(testDelegate_.methodClient_, allocate).WillOnce(Return(nullptr));
    EXPECT_CALL(testDelegate_.methodClient_, sendRequest(_)).Times(0);

    testDelegate_.onSomeipMethodRequest(std::shared_ptr<message>(msg));
}

/// @addtogroup MethodClientFireForgetDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test onSomeipMethodRequest with fail send request to the server.**
///
/// **Test Steps**
///  1. Mock a message with acceptable size
///  2. Mock ``methodClient_.allocate`` to return the sample
///  3. Mock ``methodClient_.sendRequest`` to return an error
///  4. Call onSomeipMethodRequest on the message
///
/// **Expected Result**
///  1. ???
///
/// @endverbatim
// TODO: This test does not test anything. Coverage only.
TEST_F(MethodClientFireForgetDelegate_UT, onSomeipMethodRequest_sendRequestFails)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    pipc::loan::mock::Mock_SamplePtr<pipc::utils::Placeholder> sample(
        reinterpret_cast<pipc::utils::Placeholder*>(allocateBuffer));

    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 64)));
    EXPECT_CALL(testDelegate_.methodClient_, allocate).WillOnce(Return(sample));
    EXPECT_CALL(testDelegate_.methodClient_, sendRequest(_)).WillOnce(Return(pipc::ReturnCode::kSessionError));

    testDelegate_.onSomeipMethodRequest(std::shared_ptr<message>(msg));
}

/// @addtogroup MethodClientFireForgetDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test onSomeipMethodRequest Ok.**
///
/// **Test Steps**
///  1. Mock a message with acceptable size
///  2. Mock ``methodClient_.allocate`` to return the sample
///  3. Mock ``methodClient_.sendRequest`` to succeed
///  4. Call onSomeipMethodRequest on the message
///
/// **Expected Result**
///  1. ???
///
/// @endverbatim
// TODO: This test does not test anything. Coverage only.
TEST_F(MethodClientFireForgetDelegate_UT, onSomeipMethodRequest_OK)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    pipc::loan::mock::Mock_SamplePtr<pipc::utils::Placeholder> sample(
        reinterpret_cast<pipc::utils::Placeholder*>(allocateBuffer));

    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 64)));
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
