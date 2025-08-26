//==============================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//==============================================================================

// ara log mockins
#include "fakes/com/someip/logger/someip_log.hpp"
#include "stubs/ara/log/logger.h"

// someip mockins
#include "mockins/ara/com/someip/application.h"
#include "mockins/ara/com/someip/runtime_manager_Static.h"

// COM stubs
#include "stubs/COMClientFlatBuffer/comclient_flatcfg_generated.h"
#include "stubs/COMFlatBuffer/com_flatcfg_generated.h"

// COM mockins
#include "mockins/com/someip/FlatCfgReader.hpp"

// Unit Under Test
#define private public
#define protected public
#include "Runtime.cpp"
#undef private
#undef protected

// Other includes
#include "mocks/ara/com/someip/Mock_message.hpp"
#include "pipc/utils/Optional.hpp"
#include "utils/MockFunctionWrapper.hpp"

#include "gtest/gtest.h"

namespace com
{
namespace someip
{
namespace testing
{
using namespace ara::com::someip;
using namespace ara::com::someip::testing;
using namespace com::someip;
using namespace ::testing;

/// @defgroup Runtime_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: Runtime_UT
///     :id: TS_UT_Runtime
///     :status: draft
///     :tests: SC_COM_SIPGW_GATEWAY
///     :tags: test_interface
///
///     **Test Scope**
///
///         Testing of Runtime.
///
///     **Test Design**
///
///         Construct a new Runtime instance and call the various member functions.
///
///     .. doxygengroup:: Runtime_UT_Test_Cases
///         :project: VRTE
///
/// @endverbatim
class Runtime_UT : public ::testing::Test
{
public:
    Runtime_UT()
    {
        testing::MockRuntimeManager = &runtimeManager;

        // Create a valid runtime for most test cases
        setenv("DSOMEIP_CONFIGURATION", "abc", 1);

        EXPECT_CALL(runtimeManager, create_application).WillOnce(Return(app));
        EXPECT_CALL(*app, init).WillOnce(Return(true));
        EXPECT_CALL(*app, start).Times(1);
        testRuntimeOptional.emplace();
        EXPECT_TRUE(testRuntime.isValid());
    }

    ~Runtime_UT()
    {
        EXPECT_CALL(*app, stop).Times(1);
        EXPECT_CALL(runtimeManager, delete_application);
    }

    /** @brief Mocked(-in) runtime manager. */
    Mock_runtime_manager runtimeManager;

    /** @brief Mocked(-in) application. */
    std::shared_ptr<application> app = std::make_shared<application>();

    /** @brief Mocked subscription state handler. */
    MockFunctionWrapper<void(bool)> subscriptionStateHandler;

    /** @brief Mocked message handler. */
    MockFunctionWrapper<void(const std::shared_ptr<ara::com::someip::message>&)> messageHandler;

    /** @brief Unit Under Test. */
    pipc::utils::Optional<Runtime> testRuntimeOptional;
    Runtime& testRuntime = *testRuntimeOptional;

    /** @brief Some example configs. */
    ServiceId serviceId     = 1;
    MajorVersion majorVer   = 1;
    MajorVersion minorVer   = 1;
    uint16_t instanceId     = 2;
    EventId eventId         = 3;
    MethodId methodId       = 4;
    MessageType messageType = e_message_type::RESPONSE;
    RequestId requestId     = 100;
};

/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Constructors.**
///
/// **Test Steps**
///  After each step, the runtime is constructed
///
///  1. The env var doesn't exist: unset the environment variable DSOMEIP_CONFIGURATION
///  2. Set a valid env var, mock create_application to return a nullptr
///  3. App init fails: set a valid env var, mock create_application to return a valid app, mock app init to fail
///  4. Everything is fine: set a valid env var, mock create_application to return a valid app, mock app init to succeed
///
/// **Expected Result**
///  1. After step 1: expect isValid() to be false
///  2. After step 2: expect isValid() to be false
///  3. After step 3: expect isValid() to be false
///  4. After step 4: expect isValid() to be true
///
/// @endverbatim
TEST_F(Runtime_UT, Constructors)
{
    EXPECT_CALL(*app, stop).Times(AtLeast(1));
    EXPECT_CALL(runtimeManager, delete_application).Times(AtLeast(1));
    testRuntimeOptional.reset();

    // The env var doesn't exist
    unsetenv("DSOMEIP_CONFIGURATION");
    testRuntimeOptional.emplace();
    ASSERT_FALSE(testRuntime.isValid());

    // create_application returns a nullptr
    setenv("DSOMEIP_CONFIGURATION", "abc", 1);
    EXPECT_CALL(runtimeManager, create_application).WillOnce(Return(nullptr));
    testRuntimeOptional.emplace();
    ASSERT_FALSE(testRuntime.isValid());

    // app init fails
    EXPECT_CALL(runtimeManager, create_application).WillOnce(Return(app));
    EXPECT_CALL(*app, init).WillOnce(Return(false));
    testRuntimeOptional.emplace();
    ASSERT_FALSE(testRuntime.isValid());

    // Everything is fine
    EXPECT_CALL(runtimeManager, create_application).WillOnce(Return(app));
    EXPECT_CALL(*app, init).WillOnce(Return(true));
    EXPECT_CALL(*app, start).Times(1);
    testRuntimeOptional.emplace();
    EXPECT_TRUE(testRuntime.isValid());
}

/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to offerService & stopOfferService.**
///
/// **Test Steps**
///  1. Call offerService
///  2. Call stopOfferService
///
/// **Expected Result**
///  1. Expect offer_service of app to be called
///  2. Expect stop_offer_service of app to be called
///
/// @endverbatim
TEST_F(Runtime_UT, offerService_stopOfferService)
{
    // Offering
    EXPECT_CALL(*testRuntime.app_, offer_service);
    testRuntime.offerService(serviceId, majorVer, minorVer, instanceId);

    // Stop offering
    EXPECT_CALL(*testRuntime.app_, stop_offer_service);
    testRuntime.stopOfferService(serviceId, majorVer, minorVer, instanceId);
}

/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Calls to registerAvailabilityHandler.**
///
/// **Test Steps**
///  1. Call registerAvailabilityHandler with a availabilityHandler
///
/// **Expected Result**
///  1. Expect the availabilityHandler to be called
///
/// @endverbatim
TEST_F(Runtime_UT, registerAvailabilityHandler)
{
    MockFunctionWrapper<void(ServiceId, InstanceId, MajorVersion, MinorVersion, bool available)> availabilityHandler;

    // Register an availability handler and call it directly
    {
        auto wrapperCaller = [this](ServiceId serviceId,
                                    instance_id_t instanceId,
                                    auto wrapper,
                                    MajorVersion majorVer,
                                    MinorVersion minorVer,
                                    bool) { wrapper(serviceId, instanceId, majorVer, minorVer, true, false); };
        EXPECT_CALL(*testRuntime.app_, register_availability_handler).WillOnce(Invoke(wrapperCaller));
        EXPECT_CALL(availabilityHandler, Call);

        testRuntime.registerAvailabilityHandler(availabilityHandler.AsStdFunction(),
                                                serviceId,
                                                majorVer,
                                                minorVer,
                                                instanceId,
                                                false);
    }
}

/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call registerEventSubscriber, good case.**
///
/// **Test Steps**
///  1. Call registerEventSubscriber with a subscriptionStateHandler
///
/// **Expected Result**
///  1. Expect registerEventSubscriber to succeed
///  2. Expect the subscriptionStateHandler to be called
///
/// @endverbatim
TEST_F(Runtime_UT, registerEventSubscriber_Ok)
{
    auto wrapperCaller = [this](ServiceId, instance_id_t, MajorVersion, EventId, auto wrapper) {
        wrapper(0, 0, 0, 0, true);
    };
    EXPECT_CALL(*testRuntime.app_, register_subscriptionstate_handler).WillOnce(Invoke(wrapperCaller));
    EXPECT_CALL(subscriptionStateHandler, Call(true));
    EXPECT_CALL(*testRuntime.app_, register_message_handler);
    bool success = testRuntime.registerEventSubscriber(serviceId,
                                                       majorVer,
                                                       instanceId,
                                                       eventId,
                                                       subscriptionStateHandler.asCommand(),
                                                       messageHandler.asCommand());
    EXPECT_TRUE(success);
}

/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call unregisterEventSubscriber.**
///
/// **Test Steps**
///  1. Call unregisterEventSubscriber
///
/// **Expected Result**
///  1. Expect unregister_subscriptionstate_handler of app to be called
///  2. Expect unregister_message_handler of app to be called
///
/// @endverbatim
TEST_F(Runtime_UT, unregisterEventSubscriber)
{
    EXPECT_CALL(*testRuntime.app_, unregister_subscriptionstate_handler);
    EXPECT_CALL(*testRuntime.app_, unregister_message_handler);
    testRuntime.unregisterEventSubscriber(serviceId, majorVer, instanceId, eventId);
}

/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call subscribe, good case.**
///
/// **Test Steps**
///  1. Call subscribe
///
/// **Expected Result**
///  1. Expect subscribe of app to be called
///
/// @endverbatim
TEST_F(Runtime_UT, subscribe_Ok)
{
    EXPECT_CALL(*testRuntime.app_, subscribe);
    testRuntime.subscribe(serviceId, majorVer, instanceId, eventId);
}

/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call unsubscribe, good case.**
///
/// **Test Steps**
///  1. Call unsubscribe
///
/// **Expected Result**
///  1. Expect unsubscribe of app to be called
///
/// @endverbatim
TEST_F(Runtime_UT, unsubscribe_Ok)
{
    EXPECT_CALL(*testRuntime.app_, unsubscribe);
    testRuntime.unsubscribe(serviceId, majorVer, instanceId, eventId);
}

/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call sendEvent, could not create message.**
///
/// **Test Steps**
///  1. Mock runtimeManager.create_message to return nullptr
///  2. Call sendEvent
///
/// **Expected Result**
///  1. ???
///
/// @endverbatim
// TODO: This test does not test anything. Coverage only.
TEST_F(Runtime_UT, sendEvent_Err_CreateMessage)
{
    EXPECT_CALL(runtimeManager, create_message);
    uint8_t data[4];
    testRuntime.sendEvent(serviceId, majorVer, instanceId, eventId, data);
}

/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call sendEvent, good case.**
///
/// **Test Steps**
///  1. Mock runtimeManager.create_message to return a message
///  2. Call sendEvent
///
/// **Expected Result**
///  1. Expect send_message of app to be called
///
/// @endverbatim
TEST_F(Runtime_UT, sendEvent_Ok)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(runtimeManager, create_message).WillOnce(Return(std::shared_ptr<message>(msg)));
    EXPECT_CALL(*testRuntime.app_, send_message);
    uint8_t data[64];
    testRuntime.sendEvent(serviceId, majorVer, instanceId, eventId, data);
}

/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call sendEvent, data is nullptr**
///
/// **Test Steps**
///  1. Mock runtimeManager.create_message to return a message
///  2. Call sendEvent
///
/// **Expected Result**
///  1. Expect send_message of app to be called
///
/// @endverbatim
TEST_F(Runtime_UT, sendEvent_Ok_data_nullptr)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(runtimeManager, create_message).WillOnce(Return(std::shared_ptr<message>(msg)));
    EXPECT_CALL(*testRuntime.app_, send_message);
    testRuntime.sendEvent(serviceId, majorVer, instanceId, eventId, nullptr);
}

/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call sendS2SEvent, could not create message.**
///
/// **Test Steps**
///  1. Mock runtimeManager.create_message to return nullptr
///  2. Call sendS2SEvent
///
/// **Expected Result**
///  1. ???
///
/// @endverbatim
// TODO: This test does not test anything. Coverage only.
TEST_F(Runtime_UT, sendS2SEvent_Err_CreateMessage)
{
    EXPECT_CALL(runtimeManager, create_message);
    uint8_t data[4];
    testRuntime.sendS2SEvent(serviceId, majorVer, instanceId, eventId, data);
}

/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call sendS2SEvent, good case.**
///
/// **Test Steps**
///  1. Mock runtimeManager.create_message to return a message
///  2. Call sendS2SEvent
///
/// **Expected Result**
///  1. Expect send_message of app to be called
///
/// @endverbatim
TEST_F(Runtime_UT, sendS2SEvent_Ok)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(runtimeManager, create_message).WillOnce(Return(std::shared_ptr<message>(msg)));
    EXPECT_CALL(*testRuntime.app_, send_message);
    uint8_t data[64];
    testRuntime.sendS2SEvent(serviceId, majorVer, instanceId, eventId, data);
}

/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call sendS2SEvent, data is nullptr.**
///
/// **Test Steps**
///  1. Mock runtimeManager.create_message to return a message
///  2. Call sendS2SEvent
///
/// **Expected Result**
///  1. Expect send_message of app to be called
///
/// @endverbatim
TEST_F(Runtime_UT, sendS2SEvent_Ok_data_nullptr)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(runtimeManager, create_message).WillOnce(Return(std::shared_ptr<message>(msg)));
    EXPECT_CALL(*testRuntime.app_, send_message);
    testRuntime.sendS2SEvent(serviceId, majorVer, instanceId, eventId, nullptr);
}


/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call registerMessageHandler.**
///
/// **Test Steps**
///  1. Call registerMessageHandler
///
/// **Expected Result**
///  1. Expect register_message_handler of app to be called with the same serviceId, instanceId and methodId
///
/// @endverbatim
TEST_F(Runtime_UT, registerMessageHandler)
{
    EXPECT_CALL(*testRuntime.app_, register_message_handler(serviceId, instanceId, _, methodId, _));
    testRuntime.registerMessageHandler(serviceId,
                                       majorVer,
                                       instanceId,
                                       methodId,
                                       [](const std::shared_ptr<ara::com::someip::message>&) {});
}

/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call unregisterMessageHandler.**
///
/// **Test Steps**
///  1. Call unregisterMessageHandler
///
/// **Expected Result**
///  1. Expect unregister_message_handler of app to be called with the same serviceId, instanceId and methodId
///
/// @endverbatim
TEST_F(Runtime_UT, unregisterMessageHandler)
{
    EXPECT_CALL(*testRuntime.app_, unregister_message_handler(serviceId, instanceId, _, methodId));
    testRuntime.unregisterMessageHandler(serviceId, majorVer, instanceId, methodId);
}

/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call sendMethodRequest, the service is not available.**
///
/// **Test Steps**
///  1. Mock app.is_available to return false
///  2. Call sendMethodRequest
///
/// **Expected Result**
///  1. ???
///
/// @endverbatim
// TODO: This test does not test anything. Coverage only.
TEST_F(Runtime_UT, sendMethodRequest_Err_ServiceNotAvailable)
{
    EXPECT_CALL(*testRuntime.app_, is_available).WillOnce(Return(false));
    uint8_t data[64];
    ASSERT_FALSE(testRuntime.sendMethodRequest(serviceId, majorVer, instanceId, methodId, false, data).HasValue());
}

/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call sendMethodRequest, could not create message.**
///
/// **Test Steps**
///  1. Mock app.is_available to return true
///  2. Mock runtimeManager.create_message to return nullptr
///  3. Call sendMethodRequest
///
/// **Expected Result**
///  1. ???
///
/// @endverbatim
// TODO: This test does not test anything. Coverage only.
TEST_F(Runtime_UT, sendMethodRequest_Err_CreateMessage)
{
    EXPECT_CALL(*testRuntime.app_, is_available).WillOnce(Return(true));
    EXPECT_CALL(runtimeManager, create_message);
    uint8_t data[64];
    ASSERT_FALSE(testRuntime.sendMethodRequest(serviceId, majorVer, instanceId, methodId, false, data).HasValue());
}

/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call sendMethodRequest, good case.**
///
/// **Test Steps**
///  1. Mock app.is_available to return true
///  2. Mock runtimeManager.create_message to return a message
///  3. Call sendMethodRequest
///  4. Call sendMethodRequest
///  5. Call sendMethodRequest with data set to nullptr
///  6. Call sendMethodRequest with data set to nullptr
///
/// **Expected Result**
///  1. After step 3: expect sendMethodRequest is successful
///  2. After step 3: expect that send_message of app is called
///  3. After step 4: expect sendMethodRequest is successful
///  4. After step 4: expect that send_message of app is called again
///  5. After step 5: expect sendMethodRequest is successful
///  6. After step 5: expect that send_message of app is called
///  7. After step 6: expect sendMethodRequest is successful
///  8. After step 6: expect that send_message of app is called again
///
/// @endverbatim
TEST_F(Runtime_UT, sendMethodRequest_Ok)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(*testRuntime.app_, is_available).WillRepeatedly(Return(true));
    EXPECT_CALL(runtimeManager, create_message).WillRepeatedly(Return(std::shared_ptr<message>(msg)));
    uint8_t data[64];

    EXPECT_CALL(*testRuntime.app_, send_message(_));
    ASSERT_TRUE(testRuntime.sendMethodRequest(serviceId, majorVer, instanceId, methodId, false, data).HasValue());
    EXPECT_CALL(*testRuntime.app_, send_message(_));
    ASSERT_TRUE(testRuntime.sendMethodRequest(serviceId, majorVer, instanceId, methodId, true, data).HasValue());

    EXPECT_CALL(*testRuntime.app_, send_message(_));
    ASSERT_TRUE(testRuntime.sendMethodRequest(serviceId, majorVer, instanceId, methodId, false, nullptr).HasValue());
    EXPECT_CALL(*testRuntime.app_, send_message(_));
    ASSERT_TRUE(testRuntime.sendMethodRequest(serviceId, majorVer, instanceId, methodId, true, nullptr).HasValue());
}

/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call sendMethodReply, bad case.**
///
/// **Test Steps**
///  1. Mock runtimeManager.create_message to return nullptr
///  2. Call sendMethodReply
///
/// **Expected Result**
///  1. ???
///
/// @endverbatim
// TODO: This test does not test anything. Coverage only.
TEST_F(Runtime_UT, sendMethodReply_NOK)
{
    EXPECT_CALL(runtimeManager, create_message);
    uint8_t data[64];
    testRuntime
        .sendMethodReply(serviceId, majorVer, instanceId, methodId, messageType, requestId, ReturnCode::E_OK, data);
}

/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call sendMethodReply, good case.**
///
/// **Test Steps**
///  1. Mock runtimeManager.create_message to return a valid message
///  2. Call sendMethodReply with return code E_OK
///
/// **Expected Result**
///  1. Expect that the correct values are set on the message (notably the return code is E_OK)
///  2. Expect that send_message of app is called
///
/// @endverbatim
TEST_F(Runtime_UT, sendMethodReply_OK)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(runtimeManager, create_message).WillOnce(Return(std::shared_ptr<message>(msg)));

    EXPECT_CALL(*msg, set_service_id(serviceId));
    EXPECT_CALL(*msg, set_instance_id(instanceId));
    EXPECT_CALL(*msg, set_method_id(methodId));
    EXPECT_CALL(*msg, set_interface_version(_));
    EXPECT_CALL(*msg, set_protocol_version(_));
    EXPECT_CALL(*msg, set_message_type(ara::com::someip::e_message_type::RESPONSE));
    EXPECT_CALL(*msg, set_return_code(ReturnCode::E_OK));
    EXPECT_CALL(*msg, set_request_id(requestId));
    EXPECT_CALL(*msg, set_message(_));
    EXPECT_CALL(*testRuntime.app_, send_message(_));

    uint8_t data[64];
    testRuntime
        .sendMethodReply(serviceId, majorVer, instanceId, methodId, messageType, requestId, ReturnCode::E_OK, data);
}

/// @addtogroup Runtime_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call sendMethodReply with bad error code, good case.**
///
/// **Test Steps**
///  1. Mock runtimeManager.create_message to return a valid message
///  2. Call sendMethodReply with return code E_NOT_OK
///
/// **Expected Result**
///  1. Expect that the correct values are set on the message (notably the return code is E_NOT_OK)
///  2. Expect that send_message of app is called
///
/// @endverbatim
TEST_F(Runtime_UT, sendMethodReply_withErrorCode_OK)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(runtimeManager, create_message).WillOnce(Return(std::shared_ptr<message>(msg)));

    EXPECT_CALL(*msg, set_service_id(serviceId));
    EXPECT_CALL(*msg, set_instance_id(instanceId));
    EXPECT_CALL(*msg, set_method_id(methodId));
    EXPECT_CALL(*msg, set_interface_version(_));
    EXPECT_CALL(*msg, set_protocol_version(_));
    EXPECT_CALL(*msg, set_message_type(ara::com::someip::e_message_type::RESPONSE));
    EXPECT_CALL(*msg, set_return_code(ReturnCode::E_NOT_OK));
    EXPECT_CALL(*msg, set_request_id(requestId));
    EXPECT_CALL(*msg, set_message(_));
    EXPECT_CALL(*testRuntime.app_, send_message(_));

    testRuntime.sendMethodReply(serviceId,
                                majorVer,
                                instanceId,
                                methodId,
                                messageType,
                                requestId,
                                ReturnCode::E_NOT_OK,
                                nullptr);
}

/******************************************

TODO:
Tests for the remaining methods,
once their implementation is proven in use.

********************************************/

} // namespace testing
} // namespace someip
} // namespace com
