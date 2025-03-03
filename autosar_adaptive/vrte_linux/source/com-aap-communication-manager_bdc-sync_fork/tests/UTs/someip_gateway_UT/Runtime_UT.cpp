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

class Runtime_UT : public ::testing::Test
{
public:
    Runtime_UT()
    {
        testing::MockRuntimeManager = &runtimeManager;

        // Create a valid runtime for most test cases
        setenv("DSOMEIP_CONFIGURATION", "abc", 1);

        EXPECT_CALL(runtimeManager, create_application).WillOnce(Return(app));
        EXPECT_CALL(*app, init);
        EXPECT_CALL(*app, start);
        testRuntimeOptional.emplace();
        EXPECT_TRUE(testRuntime.isValid());
    }

    ~Runtime_UT()
    {
        EXPECT_CALL(*app, stop);
        EXPECT_CALL(runtimeManager, delete_application);
    }

    /** @brief Mocked(-in) runtime manager. */
    Mock_runtime_manager runtimeManager;

    /** @brief Mocked(-in) application. */
    std::shared_ptr<application> app = std::make_shared<application>();

    /** @brief Mocked subscription state handler. */
    MockFunction<void(bool)> subscriptionStateHandler;

    /** @brief Mocked message handler. */
    MockFunction<void(const std::shared_ptr<ara::com::someip::message>&)> messageHandler;

    /** @brief Unit Under Test. */
    pipc::utils::Optional<Runtime> testRuntimeOptional;
    Runtime& testRuntime = *testRuntimeOptional;

    /** @brief Some example configs. */
    ServiceId serviceId   = 1;
    MajorVersion majorVer = 1;
    MajorVersion minorVer = 1;
    InstanceId instanceId = 2;
    EventId eventId       = 3;
    MethodId methodId     = 4;
    RequestId requestId   = 100;
};

/** @test Constructors. */
TEST_F(Runtime_UT, Constructors)
{
    EXPECT_CALL(*app, stop);
    EXPECT_CALL(runtimeManager, delete_application);
    testRuntimeOptional.reset();

    // The env var doesn't exist
    unsetenv("DSOMEIP_CONFIGURATION");
    testRuntimeOptional.emplace();
    ASSERT_FALSE(testRuntime.isValid());

    // create_application returns a nullptr
    setenv("DSOMEIP_CONFIGURATION", "abc", 1);
    EXPECT_CALL(runtimeManager, create_application);
    testRuntimeOptional.emplace();
    ASSERT_FALSE(testRuntime.isValid());

    // Everything is fine
    EXPECT_CALL(runtimeManager, create_application).WillOnce(Return(app));
    EXPECT_CALL(*app, init);
    EXPECT_CALL(*app, start);
    testRuntimeOptional.emplace();
    EXPECT_TRUE(testRuntime.isValid());
}

/** @test Calls to offerService & stopOfferService. */
TEST_F(Runtime_UT, offerService_stopOfferService)
{
    // Offering
    EXPECT_CALL(*testRuntime.app_, offer_service);
    testRuntime.offerService(serviceId, majorVer, minorVer, instanceId);

    // Stop offering
    EXPECT_CALL(*testRuntime.app_, stop_offer_service);
    testRuntime.stopOfferService(serviceId, majorVer, minorVer, instanceId);
}

/** @test Calls to registerAvailabilityHandler. */
TEST_F(Runtime_UT, registerAvailabilityHandler)
{
    MockFunction<void(ServiceId, InstanceId, MajorVersion, MinorVersion, bool available)> availabilityHandler;

    // Register an availability handler and call it directly
    {
        auto wrapperCaller = [this](ServiceId serviceId,
                                    InstanceId instanceId,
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

/** @test Call registerEventSubscriber, good case. */
TEST_F(Runtime_UT, registerEventSubscriber_Ok)
{
    auto wrapperCaller = [this](ServiceId, InstanceId, MajorVersion, EventId, auto wrapper) {
        wrapper(0, 0, 0, 0, true);
    };
    EXPECT_CALL(*testRuntime.app_, register_subscriptionstate_handler).WillOnce(Invoke(wrapperCaller));
    EXPECT_CALL(subscriptionStateHandler, Call(true));
    EXPECT_CALL(*testRuntime.app_, register_message_handler);
    bool success = testRuntime.registerEventSubscriber(serviceId,
                                                       majorVer,
                                                       instanceId,
                                                       eventId,
                                                       subscriptionStateHandler.AsStdFunction(),
                                                       messageHandler.AsStdFunction());
    EXPECT_TRUE(success);
}

/** @test Call unregisterEventSubscriber. */
TEST_F(Runtime_UT, unregisterEventSubscriber)
{
    EXPECT_CALL(*testRuntime.app_, unregister_subscriptionstate_handler);
    EXPECT_CALL(*testRuntime.app_, unregister_message_handler);
    testRuntime.unregisterEventSubscriber(serviceId, majorVer, instanceId, eventId);
}

/** @test Call subscribe, good case. */
TEST_F(Runtime_UT, subscribe_Ok)
{
    EXPECT_CALL(*testRuntime.app_, subscribe);
    testRuntime.subscribe(serviceId, majorVer, instanceId, eventId);
}

/** @test Call unsubscribe, good case. */
TEST_F(Runtime_UT, unsubscribe_Ok)
{
    EXPECT_CALL(*testRuntime.app_, unsubscribe);
    testRuntime.unsubscribe(serviceId, majorVer, instanceId, eventId);
}

/** @test Call sendEvent, could not create message. */
TEST_F(Runtime_UT, sendEvent_Err_CreateMessage)
{
    EXPECT_CALL(runtimeManager, create_message);
    uint8_t data[4];
    testRuntime.sendEvent(serviceId, majorVer, instanceId, eventId, data);
}

/** @test Call sendEvent, good case. */
TEST_F(Runtime_UT, sendEvent_Ok)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(runtimeManager, create_message).WillOnce(Return(std::shared_ptr<message>(msg)));
    EXPECT_CALL(*testRuntime.app_, send_message);
    uint8_t data[64];
    testRuntime.sendEvent(serviceId, majorVer, instanceId, eventId, data);
}

/** @test Call sendS2SEvent, could not create message. */
TEST_F(Runtime_UT, sendS2SEvent_Err_CreateMessage)
{
    EXPECT_CALL(runtimeManager, create_message);
    uint8_t data[4];
    testRuntime.sendS2SEvent(serviceId, majorVer, instanceId, eventId, data);
}

/** @test Call sendS2SEvent, good case. */
TEST_F(Runtime_UT, sendS2SEvent_Ok)
{
    NiceMock<Mock_message>* msg = new NiceMock<Mock_message>;

    EXPECT_CALL(runtimeManager, create_message).WillOnce(Return(std::shared_ptr<message>(msg)));
    EXPECT_CALL(*testRuntime.app_, send_message);
    uint8_t data[64];
    testRuntime.sendS2SEvent(serviceId, majorVer, instanceId, eventId, data);
}

/** @test Call registerMessageHandler. */
TEST_F(Runtime_UT, registerMessageHandler)
{
    EXPECT_CALL(*testRuntime.app_, register_message_handler(serviceId, instanceId, _, methodId, _));
    testRuntime.registerMessageHandler(serviceId,
                                       majorVer,
                                       instanceId,
                                       methodId,
                                       [](const std::shared_ptr<ara::com::someip::message>&) {});
}

/** @test Call unregisterMessageHandler. */
TEST_F(Runtime_UT, unregisterMessageHandler)
{
    EXPECT_CALL(*testRuntime.app_, unregister_message_handler(serviceId, instanceId, _, methodId));
    testRuntime.unregisterMessageHandler(serviceId, majorVer, instanceId, methodId);
}

/** @test Call sendMethodRequest, the service is not available. */
TEST_F(Runtime_UT, sendMethodRequest_Err_ServiceNotAvailable)
{
    EXPECT_CALL(*testRuntime.app_, is_available).WillOnce(Return(false));
    uint8_t data[64];
    ASSERT_FALSE(testRuntime.sendMethodRequest(serviceId, majorVer, instanceId, methodId, false, data).HasValue());
}

/** @test Call sendMethodRequest, could not create message. */
TEST_F(Runtime_UT, sendMethodRequest_Err_CreateMessage)
{
    EXPECT_CALL(*testRuntime.app_, is_available).WillOnce(Return(true));
    EXPECT_CALL(runtimeManager, create_message);
    uint8_t data[64];
    ASSERT_FALSE(testRuntime.sendMethodRequest(serviceId, majorVer, instanceId, methodId, false, data).HasValue());
}

/** @test Call sendMethodRequest, good case. */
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
}

/** @test Call sendMethodReply, bad case. */
TEST_F(Runtime_UT, sendMethodReply_NOK)
{
    EXPECT_CALL(runtimeManager, create_message);
    uint8_t data[64];
    testRuntime.sendMethodReply(serviceId, majorVer, instanceId, methodId, requestId, ReturnCode::E_OK, data);
}

/** @test Call sendMethodReply, good case. */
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
    EXPECT_CALL(*msg, set_payload(_));
    EXPECT_CALL(*msg, set_length(72)); // data 64 + 8 someip header
    EXPECT_CALL(*testRuntime.app_, send_message(_));

    uint8_t data[64];
    testRuntime.sendMethodReply(serviceId, majorVer, instanceId, methodId, requestId, ReturnCode::E_OK, data);
}

/** @test Call sendMethodReply with bad error code, good case. */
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
    EXPECT_CALL(*msg, set_payload(_));
    EXPECT_CALL(*msg, set_length(8)); // 8 someip header
    EXPECT_CALL(*testRuntime.app_, send_message(_));

    testRuntime.sendMethodReply(serviceId, majorVer, instanceId, methodId, requestId, ReturnCode::E_NOT_OK, nullptr);
}

/******************************************

TODO:
Tests for the remaining methods,
once their implementation is proven in use.

********************************************/

} // namespace testing
} // namespace someip
} // namespace com
