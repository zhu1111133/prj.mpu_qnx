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

/// @defgroup MethodClientFireForgetVoidDelegate_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: MethodClientFireForgetVoidDelegate_UT
///     :id: TS_UT_MethodClientFireForgetVoidDelegate
///     :status: draft
///     :tests: SC_COM_SIPGW_GATEWAY
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of MethodClientFireForgetVoidDelegate.
///
///     **Test Design**
///
///         Construct a new MethodClientFireForgetVoidDelegate instance and call the various member functions.
///
///         .. doxygengroup:: MethodClientFireForgetVoidDelegate_UT_Test_Cases
///             :project: VRTE
///
/// @endverbatim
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

/// @addtogroup MethodClientFireForgetVoidDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call onSomeipMethodRequest through lambda using registerMessageHandler in the init function.**
///
/// **Test Steps**
///  1. Prepare to call the handler(onSomeipMethodRequest) in mock registerMessageHandler
///  2. Call init and call registerMessageHandler from within init.
///
/// **Expected Result**
///  1. Expect registerMessageHandler to be called and the handler(onSomeipMethodRequest) to be executed.
///
/// @endverbatim
TEST_F(MethodClientFireForgetVoidDelegate_UT, init)
{
    EXPECT_CALL(testDelegate.methodClient_, sendRequest(_)).WillOnce(Return(pipc::ReturnCode::kOk));

    EXPECT_CALL(someIpRuntime, registerMessageHandler)
        .WillOnce([](ServiceId, MajorVersion, InstanceId, MethodId, auto messagehandler) -> void {
            NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;
            EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16)));
            messagehandler(std::shared_ptr<message>(msg));
        });
    testDelegate.init();
}

/// @addtogroup MethodClientFireForgetVoidDelegate_UT_Test_Cases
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
TEST_F(MethodClientFireForgetVoidDelegate_UT, onSomeipMethodRequest_sizeBiggerThanExpected)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16 + 512)));
    EXPECT_CALL(testDelegate.methodClient_, sendRequest(_)).Times(0);

    testDelegate.onSomeipMethodRequest(std::shared_ptr<message>(msg));
}

/// @addtogroup MethodClientFireForgetVoidDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test onSomeipMethodRequest with fail send request to the server.**
///
/// **Test Steps**
///  1. Mock a message with acceptable size
///  2. Mock ``methodClient_.sendRequest`` to return an error
///  3. Call onSomeipMethodRequest on the message
///
/// **Expected Result**
///  1. ???
///
/// @endverbatim
// TODO: This test does not test anything. Coverage only.
TEST_F(MethodClientFireForgetVoidDelegate_UT, onSomeipMethodRequest_sendRequestFails)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16)));
    EXPECT_CALL(testDelegate.methodClient_, sendRequest(_)).WillOnce(Return(pipc::ReturnCode::kSessionError));

    testDelegate.onSomeipMethodRequest(std::shared_ptr<message>(msg));
}

/// @addtogroup MethodClientFireForgetVoidDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test onSomeipMethodRequest Ok.**
///
/// **Test Steps**
///  1. Mock a message with acceptable size
///  2. Mock ``methodClient_.sendRequest`` to succeed
///  3. Call onSomeipMethodRequest on the message
///
/// **Expected Result**
///  1. ???
///
/// @endverbatim
// TODO: This test does not test anything. Coverage only.
TEST_F(MethodClientFireForgetVoidDelegate_UT, onSomeipMethodRequest_OK)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>(16)));
    EXPECT_CALL(testDelegate.methodClient_, sendRequest(_)).WillOnce(Return(pipc::ReturnCode::kOk));

    testDelegate.onSomeipMethodRequest(std::shared_ptr<message>(msg));
}

/// @addtogroup MethodClientFireForgetVoidDelegate_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test onSomeipMethodRequest Ok.**
///
/// **Test Steps**
///  1. Mock a message with 0 size
///  2. Mock ``methodClient_.sendRequest`` to not be called
///  3. Call onSomeipMethodRequest on the message
///
/// **Expected Result**
///  1. ???
///
/// @endverbatim
// TODO: This test does not test anything. Coverage only.
TEST_F(MethodClientFireForgetVoidDelegate_UT, onSomeipMethodRequest_0_size)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(*msg, get_message).WillOnce(Return(ara::core::Vector<uint8_t>()));
    EXPECT_CALL(testDelegate.methodClient_, sendRequest(_)).Times(0);

    testDelegate.onSomeipMethodRequest(std::shared_ptr<message>(msg));
}

} // namespace testing
} // namespace someip
} // namespace com
