//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// Mockins
#include "mockins/pipc/protocol/PtmpEndpoint.hpp"
#include "mockins/pipc/protocol/PtpEndpoint.hpp"

#define private public
#include "pipc/session/UserPtpLayer.hpp"
#undef private

// other includes
#include "pipc/ReturnCode.hpp"
#include "pipc/session/UserMsg.hpp"
#define private public
#include "pipc/utils/TrivialVariant.hpp"
#undef private

#include <functional>
#include <gmock/gmock-actions.h>
#include <gmock/gmock-spec-builders.h>
#include <gmock/gmock.h>
#include <gtest/gtest-message.h>
#include <gtest/gtest.h>
#include <iostream>

using namespace pipc;
using namespace session;
using namespace ::testing;
using namespace protocol;
using namespace protocol::mock;

using State       = protocol::LayerState;
using StateChange = protocol::LayerStateChange;

/// @defgroup UserPtpLayer_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: UserPtpLayer_UT
///     :id: TS_UT_UserPtpLayer
///     :status: accepted
///     :tests: SC_PIPC_SESSION
///     :tags: test_interface, test_boundary, test_equi_class
///
///     **Test Design**
///         The main scope of this test is to check the Session UserPtpLayer class public methods.
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable, please see extended rationale below.
///         - **boundary testing** is applicable, please see extended rationale below.
///         - **requirement based testing** is not applicable, requirements are not present, but they are tested in COM.
///         - **interface testing** is applicable, all public functions of session UserPtpLayer class are tested.
///
///     **Extended test techniques rationale**
///
///         - bool pipc::session::UserPtpLayer::Header::operator==(Header other)
///             - equivalence classes testing: applicable, identical and different values used
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Session UserPtpLayer::Header struct and it is tested
///
///         - void pipc::session::UserPtpLayer::deinit(PtpEndpoint<TLayers...>& endpoint)
///             - equivalence classes testing: applicable, tested using different internal state of UserPtpLayer: kValid
///               kInvalid, kValid but with error on endpoint send
///             - boundary testing: applicable, tested with kValid state and error on endpoint send
///             - interface testing: applicable, this is a public function of the Session UserPtpLayer class and it is tested
///
///         - void pipc::session::UserPtpLayer::init(ProviderId providerId, State state = State::kInvalid)
///             - equivalence classes testing: applicable, valid ProviderId with no state and valid ProviderId with given state tested
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Session UserPtpLayer class and it is tested
///
///         - void pipc::session::UserPtpLayer::init()
///             - equivalence classes testing: not applicable, function does not have parameters
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Session UserPtpLayer class and it is tested
///
///         - void pipc::session::UserPtpLayer::prepare(Header& header)
///             - equivalence classes testing: not applicable, only valid header used
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Session UserPtpLayer class and it is tested
///
///         - bool pipc::session::UserPtpLayer::valid()
///             - equivalence classes testing: applicable, tested with default value (not valid initial state) and kValid state given to init before
///               checking the return of valid() method call
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Session UserPtpLayer class and it is tested
///
///         - ProviderId& pipc::session::UserPtpLayer::getProviderId()
///             - equivalence classes testing: not applicable, only valid ProviderId returned and tested
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Session UserPtpLayer class and it is tested
///
///         - State pipc::session::UserPtpLayer::getState()
///             - equivalence classes testing: applicable, tested using kValid and kInvalid USerPtpLayer state
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Session UserPtpLayer class and it is tested
///
///         - SessionId pipc::session::UserPtpLayer::getSessionId()
///             - equivalence classes testing: applicable, default NO_SESSION_ID and different session id tested
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Session UserPtpLayer class and it is tested
///
///         - inline void pipc::session::UserPtpLayer::onNotification(PtpEndpoint<TLayers...>& endpoint, StateChange change)
///             - equivalence classes testing: applicable, different test scenarios used with different values for input parameters
///               please check *UserPtpLayer::onNotification() method call check test case* below
///             - boundary testing: applicable, 0xFFU value for StateChange used and tested
///             - interface testing: applicable, this is a public function of the Session UserPtpLayer class and it is tested
///
///         - ReturnCode pipc::session::UserPtpLayer::requestActivation(PtpEndpoint<TLayers...>& endpoint)
///             - equivalence classes testing: applicable, different initial UserPtpLayer state values used: kInvalid, kBusy, kIdle, kValid, 0xFFU
///             - boundary testing: applicable, 0xFFU state value used when testing
///             - interface testing: applicable, this is a public function of the Session UserPtpLayer class and it is tested
///
///         - ReturnCode pipc::session::UserPtpLayer::requestDeactivation(PtpEndpoint<TLayers...>& endpoint)
///             - equivalence classes testing: applicable, different initial UserPtpLayer state values used: kInvalid, kBusy, kIdle, kValid
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Session UserPtpLayer class and it is tested
///
///         - ReturnCode pipc::session::UserPtpLayer::receive(PtpEndpoint<TLayers...>& endpoint, Message<PayloadRx, NLayer, TLayers...>& pdu)
///             - equivalence classes testing: applicable, different test scenarios used, please see * UserPtpLayer::receiver() method call check test case*
///               below
///             - boundary testing: applicable, 0xFFU state value used when testing
///             - interface testing: applicable, this is a public function of the Session UserPtpLayer class and it is tested
///
///     .. doxygengroup:: UserPtpLayer_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
class UserPtpLayer_UT : public ::testing::Test
{
public:
    UserPtpLayer_UT()
    {
    }
};

/// @addtogroup UserPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Equality operator of UserPtpLayer::Header**
///
/// **Test Steps**
///     #. Declare UserPtpLayer::Header header and otherHeader.
///     #. Set the header sessionId to 2.
///     #. Set the otherHeader session to header.sessionId.
///     #. Compare header with otherHeader using equality operator, expect that they are equal.
///     #. Set the otherHeader sessionId to 3.
///     #. Compare header with otherHeader using equality operator, expect that they are not equal.
///
/// **Expected Result**
///     #. Equality operator works as expected, as described above in the test steps.
///
/// @endverbatim
TEST_F(UserPtpLayer_UT, operator_equalto)
{
    UserPtpLayer::Header header;
    header.sessionId = 2;
    UserPtpLayer::Header otherHeader;

    otherHeader.sessionId = header.sessionId;
    EXPECT_TRUE(otherHeader == header);

    otherHeader.sessionId = 3;
    EXPECT_FALSE(otherHeader == header);
}

/// @addtogroup UserPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Use of UserPtpLayer::init()**
///
/// **Test Steps**
///     #. Declare UserPtpLayer userPtpLayer.
///     #. Declare ProviderId providerId{0xDEAD, 0xC0DE, 0x12}.
///     #. Expect that the initial state (default) of userPtpLayer is kInvalid.
///     #. Call userPtpLayer.init().
///     #. Expect that the new state of userPtpLayer is kIdle.
///     #. Call userPtpLayer.init(providerId) setting the providerId\_ to the given argument and the state to default kInvalid.
///     #. Expect that the userPtpLayer.providerId\_ is equal to providerId (provider ID was set correctly).
///     #. Expect that the userPtpLayer.state\_ is kInvalid (default).
///     #. Call userPtpLayer.init(providerId, State::kIdle) setting the providerId\_ and state\_ to the given arguments.
///     #. Expect that the userPtpLayer.providerId\_ is equal to providerId.
///     #. Expect that the userPtpLayer.state\_ is kIdle (state\_ was set correctly).
///
/// **Expected Result**
///     #. UserPtpLayer::init() behaves as expected, as described above in the test steps.
///
/// @endverbatim
TEST_F(UserPtpLayer_UT, init)
{
    UserPtpLayer userPtpLayer;
    ProviderId providerId{0xDEAD, 0xC0DE, 0x12};

    EXPECT_EQ(userPtpLayer.state_, State::kInvalid);

    // init call without arguments.
    userPtpLayer.init();
    EXPECT_EQ(userPtpLayer.state_, State::kIdle);

    // init call with only one argument (providerId).
    userPtpLayer.init(providerId);
    EXPECT_EQ(userPtpLayer.providerId_, providerId);
    EXPECT_EQ(userPtpLayer.state_, State::kInvalid);

    // init call with two arguments (providerId, state).
    userPtpLayer.init(providerId, State::kIdle);
    EXPECT_EQ(userPtpLayer.providerId_, providerId);
    EXPECT_EQ(userPtpLayer.state_, State::kIdle);
}

/// @addtogroup UserPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: UserPtpLayer::getSessionId() method call check**
///
/// **Test Steps**
///     #. Declare UserPtpLayer userPtpLayer.
///     #. Call userPtpLayer.getSessionId() expect that the returned value is equal to *NO_SESSION_ID*.
///     #. Set the userPtpLayer sessionId to 12.
///     #. Call userPtpLayer.getSessionId() expect that the returned value is equal to 12.
///
/// **Expected Result**
///     #. UserPtpLayer::getSessionId() works as intended, as described above in the test steps.
///
/// @endverbatim
TEST_F(UserPtpLayer_UT, getSessionId)
{
    UserPtpLayer userPtpLayer;
    EXPECT_EQ(userPtpLayer.getSessionId(), NO_SESSION_ID);
    userPtpLayer.sessionId_ = static_cast<uint8_t>(12U);
    EXPECT_EQ(userPtpLayer.getSessionId(), static_cast<uint8_t>(12U));
}

/// @addtogroup UserPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: UserPtpLayer::deinit() method call check**
///
/// **Test Steps**
///     #. Declare UserPtpLayer userPtpLayer.
///     #. Declare PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, UserPtpLayer, Mock_DefaultLayer> endpoint.
///     #. Test Case 1
///         #. Set the userPtpLayer state to kInvalid.
///         #. Expect of endpoint.send\_() is not called.
///         #. Call userPtpLayer.deinit(endpoint) on the Session layer.
///         #. Expect that the state of userPtpLayer has not changed and it is kInvalid, no sending was done.
///
///     #. Test Case 2
///         #. Set the userPtpLayer state to kValid.
///         #. Mock endpoint.send() to check that the received payload header is equal to *NO_SESSION_ID* (255U) and payload index is of type
///            DisconnectNotification then return ReturnCode::kOk.
///         #. Call userPtpLayer.deinit(endpoint) on the Session layer.
///         #. Expect that the userPtpLayer.state\_ has changed from kValid to kInvalid.
///
///     #. Test Case 3
///         #. Set the userPtpLayer state to kValid.
///         #. Mock endpoint.send() to check that the received payload header is equal to *NO_SESSION_ID* (255U) and payload index is of type
///            DisconnectNotification then return ReturnCode::kAppError (send fails).
///         #. Call userPtpLayer.deinit(endpoint) on the Session layer.
///         #. Expect that the userPtpLayer.state\_ has changed from kValid to kInvalid.
///
/// **Expected Result**
///     #. UserPtpLayer::deinit() works as expected in different scenarios, as described above in test steps.
///
/// @endverbatim
TEST_F(UserPtpLayer_UT, deinit)
{
    UserPtpLayer userPtpLayer;
    PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, UserPtpLayer, Mock_DefaultLayer> endpoint;

    // state is not kValid or kBusy
    userPtpLayer.state_ = State::kInvalid;
    EXPECT_CALL(endpoint, send_(_)).Times(0);
    userPtpLayer.deinit<static_cast<size_t>(protocol::LayerType::kSession)>(endpoint);
    EXPECT_EQ(userPtpLayer.getState(), State::kInvalid);

    // state is kValue
    userPtpLayer.state_ = State::kValid;
    EXPECT_CALL(endpoint, send_(_)).WillOnce(Invoke([](const void* buffer) -> ReturnCode {
        auto payload = reinterpret_cast<const UserPtpLayer::Message<UserPtpLayer::PayloadTx,
                                                                    static_cast<size_t>(protocol::LayerType::kSession),
                                                                    Mock_DefaultLayer,
                                                                    Mock_DefaultLayer,
                                                                    UserPtpLayer,
                                                                    Mock_DefaultLayer>*>(buffer);
        EXPECT_EQ(payload->header().sessionId, NO_SESSION_ID);
        EXPECT_EQ(payload->payload().index(), static_cast<uint8_t>(UserMsgs::Type::kDisconnectNotification));

        return ReturnCode::kOk;
    }));
    userPtpLayer.deinit<static_cast<size_t>(protocol::LayerType::kSession)>(endpoint);
    EXPECT_EQ(userPtpLayer.getState(), State::kInvalid);

    // state is kValue, endpoint.send() fails
    userPtpLayer.state_ = State::kValid;
    EXPECT_CALL(endpoint, send_(_)).WillOnce(Invoke([](const void* buffer) -> ReturnCode {
        auto payload = reinterpret_cast<const UserPtpLayer::Message<UserPtpLayer::PayloadTx,
                                                                    static_cast<size_t>(protocol::LayerType::kSession),
                                                                    Mock_DefaultLayer,
                                                                    Mock_DefaultLayer,
                                                                    UserPtpLayer,
                                                                    Mock_DefaultLayer>*>(buffer);
        EXPECT_EQ(payload->header().sessionId, NO_SESSION_ID);
        EXPECT_EQ(payload->payload().index(), static_cast<uint8_t>(UserMsgs::Type::kDisconnectNotification));

        return ReturnCode::kAppError;
    }));
    // TODO: EXPECT_CALL to PIPC_LOG_FATAL
    userPtpLayer.deinit<static_cast<size_t>(protocol::LayerType::kSession)>(endpoint);
    EXPECT_EQ(userPtpLayer.getState(), State::kInvalid);
}

/// @addtogroup UserPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: UserPtpLayer::prepare() method call check**
///
/// **Test Steps**
///     #. Declare UserPtpLayer userPtpLayer.
///     #. Declare UserPtpLayer::Header header.
///     #. Call userPtpLayer.prepare(header) setting the header.sessionId to userPtpLayer.sessionId\_ which is *NO_SESSION_ID*.
///     #. Check that the header.sessionId is equal to *NO_SESSION_ID* (255U).
///
/// **Expected Result**
///     #. UserPtpLayer::prepare() works as expected, as described above in the test steps.
///
/// @endverbatim
TEST_F(UserPtpLayer_UT, prepare)
{
    UserPtpLayer userPtpLayer;
    UserPtpLayer::Header header;

    userPtpLayer.prepare(header);
    EXPECT_EQ(header.sessionId, NO_SESSION_ID);
}

/// @addtogroup UserPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: UserPtpLayer::valid() method call check**
///
/// **Test Steps**
///     #. Declare UserPtpLayer userPtpLayer.
///     #. Declare and initialize ProviderId providerId{0xDEAD, 0xC0DE, 0x12}.
///     #. Call userPtpLayer.valid(), expect that the result is false (state is different than kValid).
///     #. Call userPtpLayer.init(providerId, State::kValid).
///     #. Call userPtpLayer.valid(), expect that the result is true (as the state was changed to kValid when calling init()).
///
/// **Expected Result**
///     #. UserPtpLayer::valid() works as expected, as described above in the test steps.
///
/// @endverbatim
TEST_F(UserPtpLayer_UT, valid)
{
    UserPtpLayer userPtpLayer;

    ProviderId providerId{0xDEAD, 0xC0DE, 0x12};
    EXPECT_FALSE(userPtpLayer.valid());
    userPtpLayer.init(providerId, State::kValid);
    EXPECT_TRUE(userPtpLayer.valid());
}

/// @addtogroup UserPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: UserPtpLayer::getProviderId() method call check**
///
/// **Test Steps**
///     #. Declare UserPtpLayer userPtpLayer.
///     #. Declare and initialize ProviderId providerId{0xDEAD, 0xC0DE, 0x12}.
///     #. Set the userPtpLayer.providerId\_ to providerId.
///     #. Compare the result of userPtpLayer.getProviderId() with providerId, expect that they are equal.
///
/// **Expected Result**
///     #. UserPtpLayer::getProviderId() works as expected, as described above in the test steps.
///
/// @endverbatim
TEST_F(UserPtpLayer_UT, getProviderId)
{
    UserPtpLayer userPtpLayer;
    ProviderId providerId{0xDEAD, 0xC0DE, 0x12};

    userPtpLayer.providerId_ = providerId;
    EXPECT_EQ(userPtpLayer.getProviderId(), providerId);
}

/// @addtogroup UserPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: UserPtpLayer::getState() method call check**
///
/// **Test Steps**
///     #. Declare UserPtpLayer userPtpLayer.
///     #. Call userPtpLayer.getState(), expect that the return is kInvalid (default value).
///     #. Set the userPtpLayer.state\_ to State::kValid.
///     #. Call userPtpLayer.getState(), expect that the return is kValid (because the state was changed).
///
/// **Expected Result**
///     #. UserPtpLayer::getState() works as expected, as described above in the test steps.
///
/// @endverbatim
TEST_F(UserPtpLayer_UT, getState)
{
    UserPtpLayer userPtpLayer;

    EXPECT_EQ(userPtpLayer.getState(), State::kInvalid);
    userPtpLayer.state_ = State::kValid;
    EXPECT_EQ(userPtpLayer.getState(), State::kValid);
}

/// @addtogroup UserPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: UserPtpLayer::onNotification() method call check**
///
/// **Test Steps**
///     #. Using S as State, using E as StateChange.
///     #. Declare OnNotificationTestCase which has State stateIn, StateChange change, State stateOut.
///     #. Declare an array of test cases as follows
///         #. {S::kValid, E::kValid, S::kValid}
///         #. {S::kValid, E::kInvalid, S::kInvalid}
///         #. {S::kValid, E::kIdle, S::kValid}
///         #. {S::kInvalid, E::kValid, S::kIdle}
///         #. {S::kInvalid, E::kInvalid, S::kInvalid}
///         #. {S::kInvalid, E::kIdle, S::kInvalid}
///         #. {S::kIdle, E::kValid, S::kIdle}
///         #. {S::kIdle, E::kInvalid, S::kInvalid}
///         #. {S::kIdle, E::kIdle, S::kIdle}
///         #. {S::kBusy, E::kValid, S::kBusy}
///         #. {S::kBusy, E::kInvalid, S::kInvalid}
///         #. {S::kBusy, E::kIdle, S::kBusy}
///         #. {static_cast<S>(0xFFU), static_cast<E>(0xFFU), static_cast<S>(0xFFU)}}
///
///     #. For every test case declare above
///         #. Declare UserPtpLayer userPtpLayer.
///         #. Change the userPtpLayer.state\_ to testCase.stateIn.
///         #. Declare PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, UserPtpLayer, Mock_DefaultLayer> endpoint.
///         #. Declare auto& appLayer = endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().
///         #. Based on testCase.change to the following
///             #. change == kInvalid, expect call of appLayer.onNotification\_(StateChange::kInvalid).
///             #. change == kValid and testCase.stateIn == kInvalid, expect call of appLayer.onNotification\_(StateChange::kIdle).
///             #. change == kIdle, do nothing.
///             #. default, do nothing.
///
///         #. Call userPtpLayer.onNotification(endpoint, testCase.change) on the Session Layer.
///         #. Expect that the userPtpLayer.state\_ after call of onNotification is equal to testCase.stateOut.
///
/// **Expected Result**
///     #. UserPtpLayer::onNotification() behaves as expected in different scenarios, as described above in the test steps.
///
/// @endverbatim
TEST_F(UserPtpLayer_UT, onNotification)
{
    using S = State;
    using E = StateChange;

    /** @brief Definition of a test case for onNotification. */
    struct OnNotificationTestCase
    {
        /** @brief The initial state. */
        State stateIn;
        /** @brief The state change */
        StateChange change;
        /** @brief The expected state. */
        State stateOut;
    };

    // List of all cases we want to test
    OnNotificationTestCase testCases[] = {{S::kValid, E::kValid, S::kValid},
                                          {S::kValid, E::kInvalid, S::kInvalid},
                                          {S::kValid, E::kIdle, S::kValid},

                                          {S::kInvalid, E::kValid, S::kIdle},
                                          {S::kInvalid, E::kInvalid, S::kInvalid},
                                          {S::kInvalid, E::kIdle, S::kInvalid},

                                          {S::kIdle, E::kValid, S::kIdle},
                                          {S::kIdle, E::kInvalid, S::kInvalid},
                                          {S::kIdle, E::kIdle, S::kIdle},

                                          {S::kBusy, E::kValid, S::kBusy},
                                          {S::kBusy, E::kInvalid, S::kInvalid},
                                          {S::kBusy, E::kIdle, S::kBusy},

                                          {static_cast<S>(0xFFU), static_cast<E>(0xFFU), static_cast<S>(0xFFU)}};

    size_t i = 0;
    for (auto& testCase : testCases)
    {
        UserPtpLayer userPtpLayer;
        userPtpLayer.state_ = testCase.stateIn;

        PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, UserPtpLayer, Mock_DefaultLayer> endpoint;
        auto& appLayer = endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>();

        switch (testCase.change)
        {
        case E::kInvalid:
            if (testCase.stateIn == State::kValid || testCase.stateIn == State::kIdle
                || testCase.stateIn == State::kBusy)
            {
                EXPECT_CALL(appLayer, onNotification_(StateChange::kInvalid));
            }
            break;
        case E::kValid:
            if (testCase.stateIn == State::kInvalid)
            {
                EXPECT_CALL(appLayer, onNotification_(StateChange::kIdle));
            }
            break;
        case E::kIdle:
        default:
            break;
        }

        userPtpLayer.onNotification<static_cast<size_t>(protocol::LayerType::kSession)>(endpoint, testCase.change);
        EXPECT_EQ(userPtpLayer.state_, testCase.stateOut);

        i++;
    }
}

/// @addtogroup UserPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: UserPtpLayer::requestActivation() method call check**
///
/// **Test Steps**
///     #. Declare UserPtpLayer userPtpLayer.
///     #. Declare PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, UserPtpLayer, Mock_DefaultLayer> endpoint.
///     #. Test Case 1
///         #. Call userPtpLayer.requestActivation(endpoint) on the Session Layer with default kInvalid userPtpLayer.state\_.
///         #. Expect that the return is kPermissionDenied.
///
///     #. Test Case 2
///         #. Set the userPtpLayer.state\_ to kValid.
///         #. Call userPtpLayer.requestActivation(endpoint) on the Session Layer.
///         #. Expect that the return is kOk.
///
///     #. Test Case 3
///         #. Set the userPtpLayer.state\_ to kIdle.
///         #. Call userPtpLayer.requestActivation(endpoint) on the Session Layer.
///         #. Expect that the return is kOk.
///
///     #. Test Case 4
///         #. Set the userPtpLayer.state\_ to kBusy.
///         #. Call userPtpLayer.requestActivation(endpoint) on the Session Layer.
///         #. Expect that the return is kOk.
///
///     #. Test Case 5
///         #. Set the userPtpLayer.state\_ to 0xFFU.
///         #. Call userPtpLayer.requestActivation(endpoint) on the Session Layer.
///         #. Expect that the return is kGeneralError.
///
/// **Expected Result**
///     #. UserPtpLayer::requestActivation() works as expected in different scenarios, as described above in the test steps.
///
/// @endverbatim
TEST_F(UserPtpLayer_UT, requestActivation)
{
    UserPtpLayer userPtpLayer;
    PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, UserPtpLayer, Mock_DefaultLayer> endpoint;

    // default value of state is State::kInvalid.
    EXPECT_EQ(userPtpLayer.requestActivation<static_cast<size_t>(protocol::LayerType::kSession)>(endpoint),
              ReturnCode::kPermissionDenied);

    // Set value of state to State::kValid
    userPtpLayer.state_ = State::kValid;
    EXPECT_EQ(userPtpLayer.requestActivation<static_cast<size_t>(protocol::LayerType::kSession)>(endpoint),
              ReturnCode::kOk);

    // Set value of state to State::kIdle
    userPtpLayer.state_ = State::kIdle;
    EXPECT_CALL(endpoint, send_);
    EXPECT_EQ(userPtpLayer.requestActivation<static_cast<size_t>(protocol::LayerType::kSession)>(endpoint),
              ReturnCode::kOk);

    // Set value of state to State::kBusy
    userPtpLayer.state_ = State::kBusy;
    EXPECT_EQ(userPtpLayer.requestActivation<static_cast<size_t>(protocol::LayerType::kSession)>(endpoint),
              ReturnCode::kOk);

    // Set value of state to default
    userPtpLayer.state_ = static_cast<State>(0xFFU);
    EXPECT_EQ(userPtpLayer.requestActivation<static_cast<size_t>(protocol::LayerType::kSession)>(endpoint),
              ReturnCode::kGeneralError);
}

/// @addtogroup UserPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: UserPtpLayer::requestDeactivation() method call check**
///
/// **Test Steps**
///     #. Declare UserPtpLayer userPtpLayer.
///     #. Declare PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, UserPtpLayer, Mock_DefaultLayer> endpoint.
///     #. Declare auto& appLayer = endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().
///     #. Test Case 1
///         #. Set the userPtpLayer.state\_ to kInvalid.
///         #. Call userPtpLayer.requestDeactivation(endpoint) on the Session Layer.
///         #. Expect that the return is kOk.
///
///     #. Test Case 2
///         #. Set the userPtpLayer.state\_ to kIdle.
///         #. Call userPtpLayer.requestDeactivation(endpoint) on the Session Layer.
///         #. Expect that the return is kOk.
///
///     #. Test Case 3
///         #. Set the userPtpLayer.state\_ to kValid.
///         #. Expect call of appLayer.onNotification(StateChange::kIdle).
///         #. Expect call of endpoint.send\_().
///         #. Call userPtpLayer.requestDeactivation(endpoint) on the Session Layer.
///         #. Expect that the return is kOk.
///         #. Check that the internal state of userPtpLayer has changed from kValid to kIdle.
///
///     #. Test Case 4
///         #. Set the userPtpLayer.state\_ to kBusy.
///         #. Expect call of appLayer.onNotification(StateChange::kIdle).
///         #. Expect call of endpoint.send\_().
///         #. Call userPtpLayer.requestDeactivation(endpoint) on the Session Layer.
///         #. Expect that the return is kOk.
///         #. Check that the internal state of userPtpLayer has changed from kBusy to kIdle.
///
/// **Expected Result**
///     #. UserPtpLayer::requestDeactivation() works as expected in different scenarios, as described above in the test steps.
///
/// @endverbatim
TEST_F(UserPtpLayer_UT, requestDeactivation)
{
    UserPtpLayer userPtpLayer;
    PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, UserPtpLayer, Mock_DefaultLayer> endpoint;
    auto& appLayer = endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>();

    // Set state to any value different from State::kValid and State::kBusy, e.g. State::kInvalid.
    userPtpLayer.state_ = State::kInvalid;
    EXPECT_EQ(userPtpLayer.requestDeactivation<static_cast<size_t>(protocol::LayerType::kSession)>(endpoint),
              ReturnCode::kOk);

    // Set state to any value different from State::kValid and State::kBusy, e.g. State::kIdle.
    userPtpLayer.state_ = State::kIdle;
    EXPECT_EQ(userPtpLayer.requestDeactivation<static_cast<size_t>(protocol::LayerType::kSession)>(endpoint),
              ReturnCode::kOk);

    // Set value of state to State::kValid
    userPtpLayer.state_ = State::kValid;
    EXPECT_CALL(appLayer, onNotification_(StateChange::kIdle));
    EXPECT_CALL(endpoint, send_);
    EXPECT_EQ(userPtpLayer.requestDeactivation<static_cast<size_t>(protocol::LayerType::kSession)>(endpoint),
              ReturnCode::kOk);
    EXPECT_EQ(userPtpLayer.state_, State::kIdle);

    // Set value of state to State::kBusy
    userPtpLayer.state_ = State::kBusy;
    EXPECT_CALL(appLayer, onNotification_(StateChange::kIdle));
    EXPECT_CALL(endpoint, send_);
    userPtpLayer.requestDeactivation<static_cast<size_t>(protocol::LayerType::kSession)>(endpoint);
    EXPECT_EQ(userPtpLayer.requestDeactivation<static_cast<size_t>(protocol::LayerType::kSession)>(endpoint),
              ReturnCode::kOk);
    EXPECT_EQ(userPtpLayer.state_, State::kIdle);
}

/// @addtogroup UserPtpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: UserPtpLayer::receiver() method call check**
///
/// **Test Steps**
///     #. Declare enum SessionIdCheck{ValidAndCorrect, ValidNotCorrect, Invalid}, Valid: Session Id != SESSION_ID_INVALID
///        Correct: UserPtpLayer.sessionId == Header.sessionId, Invalid SessionId == SESSION_ID_INVALID.
///     #. Using S as State, using R as ReturnCode, using Check as SessionIdCheck.
///     #. Declare ReceiveTestCase struct {State stateIn, ProviderMsgs::Type providerMsg, SessionIdCheck sessionIdCheck, State stateOut, ReturnCode returnCode}.
///     #. Declare array of testCases of type ReceiveTestCase as follows
///         #. {S::kValid, ProviderMsgs::Type::kConnectionAcknowledge, SessionIdCheck::ValidAndCorrect, S::kValid, R::kOk}
///         #. {S::kValid, ProviderMsgs::Type::kConnectionDeny, SessionIdCheck::ValidAndCorrect, S::kValid, R::kOk}
///         #. {S::kInvalid, ProviderMsgs::Type::kConnectionAcknowledge, Check::ValidAndCorrect, S::kInvalid, R::kOk}
///         #. {S::kInvalid, ProviderMsgs::Type::kConnectionDeny, Check::ValidAndCorrect, S::kInvalid, R::kOk}
///         #. {S::kIdle, ProviderMsgs::Type::kConnectionAcknowledge, Check::ValidAndCorrect, S::kIdle, R::kOk}
///         #. {S::kIdle, ProviderMsgs::Type::kConnectionDeny, Check::ValidAndCorrect, S::kIdle, R::kOk}
///         #. {S::kBusy, ProviderMsgs::Type::kConnectionAcknowledge, Check::ValidAndCorrect, S::kBusy, R::kOk}
///         #. {S::kBusy, ProviderMsgs::Type::kConnectionDeny, Check::ValidAndCorrect, S::kBusy, R::kOk}
///         #. {S::kValid, ProviderMsgs::Type::kConnectionAcknowledge, Check::Invalid, S::kValid, R::kSessionError}
///         #. {S::kValid, ProviderMsgs::Type::kConnectionDeny, Check::Invalid, S::kValid, R::kSessionError}
///         #. {S::kInvalid, ProviderMsgs::Type::kConnectionAcknowledge, Check::Invalid, S::kInvalid, R::kSessionError}
///         #. {S::kInvalid, ProviderMsgs::Type::kConnectionDeny, Check::Invalid, S::kInvalid, R::kSessionError}
///         #. {S::kIdle, ProviderMsgs::Type::kConnectionAcknowledge, Check::Invalid, S::kIdle, R::kSessionError}
///         #. {S::kIdle, ProviderMsgs::Type::kConnectionDeny, Check::Invalid, S::kIdle, R::kSessionError}
///         #. {S::kBusy, ProviderMsgs::Type::kConnectionAcknowledge, Check::Invalid, S::kValid, R::kOk}
///         #. {S::kBusy, ProviderMsgs::Type::kConnectionDeny, Check::Invalid, S::kInvalid, R::kOk}
///         #. {S::kBusy, static_cast<ProviderMsgs::Type>(0xFFU), Check::Invalid, S::kBusy, R::kSessionError}
///         #. {S::kValid, ProviderMsgs::Type::kConnectionAcknowledge, ValidNotCorrect, S::kValid, R::kSessionError}
///         #. {S::kValid, ProviderMsgs::Type::kConnectionDeny, ValidNotCorrect, S::kValid, R::kSessionError}
///         #. {S::kInvalid, ProviderMsgs::Type::kConnectionAcknowledge, ValidNotCorrect, S::kInvalid, R::kSessionError}
///         #. {S::kInvalid, ProviderMsgs::Type::kConnectionDeny, ValidNotCorrect, S::kInvalid, R::kSessionError}
///         #. {S::kIdle, ProviderMsgs::Type::kConnectionAcknowledge, ValidNotCorrect, S::kIdle, R::kSessionError}
///         #. {S::kIdle, ProviderMsgs::Type::kConnectionDeny, ValidNotCorrect, S::kIdle, R::kSessionError}
///         #. {S::kBusy, ProviderMsgs::Type::kConnectionAcknowledge, ValidNotCorrect, S::kBusy, R::kSessionError}
///         #. {S::kBusy, ProviderMsgs::Type::kConnectionDeny, ValidNotCorrect, S::kBusy, R::kSessionError}
///         #. {static_cast<S>(0xFFU), ProviderMsgs::Type::kConnectionAcknowledge, Check::Invalid, static_cast<S>(0xFFU), R::kSessionError}
///
///     #. For every testCase
///         #. Declare UserPtpLayer userPtpLayer.
///         #. Set the userPtpLayer state to testCase.stateIn.
///         #. Change the userPtpLayer sessionId to 12.
///         #. Declare and initialize SessionId validAndCorrect {userPtpLayer.sessionId\_}.
///         #. Declare and initialize SessionId validNotCorrect to 20.
///         #. Declare and initialize bool updateSessionId to false.
///         #. Declare PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, UserPtpLayer, Mock_DefaultLayer> endpoint.
///         #. Declare auto& appLayer = endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>().
///         #. Declare protocol::Message<ProviderMsg, static_cast<size_t>(LayerType::kSession), Mock_DefaultLayer, Mock_DefaultLayer, UserPtpLayer, Mock_DefaultLayer>msg.
///         #. Based on testCase.providerMsg set the msg.payload to providerMsg.
///         #. Based on testCase.SessionIdCheck set the msg.header.sessionId to 
///             #. validAndCorrect (expect call of appLayer.receive\_(&msg)) => Check::ValidAndCorrect.
///             #. validNotCorrect => Check::ValidNotCorrect.
///             #. NO_SESSION_ID => Check::Invalid
///                 #. If testCase.stateIn is kBusy and providerMsg is of type kConnectionAcknowledge set updateSessionId to true and expect call of appLayer.onNotification\_(StateChange::kValid).
///                 #. If testCase.stateIn is kBusy and providerMsg is of type kConnectionDeny, expect call of appLayer.onNotification\_(StateChange::kInvalid).
///
///         #. Call userPtpLayer.receive(endpoint, msg).
///         #. Expect that the return code of receive is equal to testCase.returnCode.
///         #. Expect that the userPtpLayer.state is equal to testCase.stateOut.
///         #. If updateSessionId was set to true then check the userPtpLayer.sessionId was set correctly to msg.payload sessionId.
///
/// **Expected Result**
///     #. UserPtpLayer::receive() works as expected in different scenarios, as described above in the test steps.
///
/// @endverbatim
TEST_F(UserPtpLayer_UT, receive)
{
    // Valid: SessionId != SESSION_ID_INVALID
    // Correct: UserPtpLayer.sessionId == Header.sessionId
    // Invalid: SessionId == SESSION_ID_INVALID
    enum SessionIdCheck
    {
        ValidAndCorrect,
        ValidNotCorrect,
        Invalid
    };
    using S     = State;
    using R     = ReturnCode;
    using Check = SessionIdCheck;

    /** @brief Definition of a test case for onNotification. */
    struct ReceiveTestCase
    {
        /** @brief The initial state. */
        State stateIn;
        /** @brief The received message. */
        ProviderMsgs::Type providerMsg;
        /** @brief sessionId validity. */
        SessionIdCheck sessionIdCheck;
        /** @brief The expected state. */
        State stateOut;
        /** @brief The expected return code. */
        ReturnCode returnCode;
    };

    // List of all cases we want to test
    ReceiveTestCase testCases[]
        = {{S::kValid, ProviderMsgs::Type::kConnectionAcknowledge, SessionIdCheck::ValidAndCorrect, S::kValid, R::kOk},
           {S::kValid, ProviderMsgs::Type::kConnectionDeny, SessionIdCheck::ValidAndCorrect, S::kValid, R::kOk},

           {S::kInvalid, ProviderMsgs::Type::kConnectionAcknowledge, Check::ValidAndCorrect, S::kInvalid, R::kOk},
           {S::kInvalid, ProviderMsgs::Type::kConnectionDeny, Check::ValidAndCorrect, S::kInvalid, R::kOk},

           {S::kIdle, ProviderMsgs::Type::kConnectionAcknowledge, Check::ValidAndCorrect, S::kIdle, R::kOk},
           {S::kIdle, ProviderMsgs::Type::kConnectionDeny, Check::ValidAndCorrect, S::kIdle, R::kOk},

           {S::kBusy, ProviderMsgs::Type::kConnectionAcknowledge, Check::ValidAndCorrect, S::kBusy, R::kOk},
           {S::kBusy, ProviderMsgs::Type::kConnectionDeny, Check::ValidAndCorrect, S::kBusy, R::kOk},

           {S::kValid, ProviderMsgs::Type::kConnectionAcknowledge, Check::Invalid, S::kValid, R::kSessionError},
           {S::kValid, ProviderMsgs::Type::kConnectionDeny, Check::Invalid, S::kValid, R::kSessionError},

           {S::kInvalid, ProviderMsgs::Type::kConnectionAcknowledge, Check::Invalid, S::kInvalid, R::kSessionError},
           {S::kInvalid, ProviderMsgs::Type::kConnectionDeny, Check::Invalid, S::kInvalid, R::kSessionError},

           {S::kIdle, ProviderMsgs::Type::kConnectionAcknowledge, Check::Invalid, S::kIdle, R::kSessionError},
           {S::kIdle, ProviderMsgs::Type::kConnectionDeny, Check::Invalid, S::kIdle, R::kSessionError},

           {S::kBusy, ProviderMsgs::Type::kConnectionAcknowledge, Check::Invalid, S::kValid, R::kOk},
           {S::kBusy, ProviderMsgs::Type::kConnectionDeny, Check::Invalid, S::kInvalid, R::kOk},
           {S::kBusy, static_cast<ProviderMsgs::Type>(0xFFU), Check::Invalid, S::kBusy, R::kSessionError},

           {S::kValid, ProviderMsgs::Type::kConnectionAcknowledge, ValidNotCorrect, S::kValid, R::kSessionError},
           {S::kValid, ProviderMsgs::Type::kConnectionDeny, ValidNotCorrect, S::kValid, R::kSessionError},

           {S::kInvalid, ProviderMsgs::Type::kConnectionAcknowledge, ValidNotCorrect, S::kInvalid, R::kSessionError},
           {S::kInvalid, ProviderMsgs::Type::kConnectionDeny, ValidNotCorrect, S::kInvalid, R::kSessionError},

           {S::kIdle, ProviderMsgs::Type::kConnectionAcknowledge, ValidNotCorrect, S::kIdle, R::kSessionError},
           {S::kIdle, ProviderMsgs::Type::kConnectionDeny, ValidNotCorrect, S::kIdle, R::kSessionError},

           {S::kBusy, ProviderMsgs::Type::kConnectionAcknowledge, ValidNotCorrect, S::kBusy, R::kSessionError},
           {S::kBusy, ProviderMsgs::Type::kConnectionDeny, ValidNotCorrect, S::kBusy, R::kSessionError},

           // clang-format off
           {static_cast<S>(0xFFU), ProviderMsgs::Type::kConnectionAcknowledge, Check::Invalid, static_cast<S>(0xFFU), R::kSessionError}};
           // clang-format on

    size_t i = 0;
    for (auto& testCase : testCases)
    {
        UserPtpLayer userPtpLayer;
        userPtpLayer.state_       = testCase.stateIn;
        userPtpLayer.sessionId_   = 12;
        SessionId validAndCorrect = userPtpLayer.sessionId_;
        SessionId validNotCorrect = 20;
        bool updateSessionId      = false;

        PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, UserPtpLayer, Mock_DefaultLayer> endpoint;
        auto& appLayer = endpoint.getLayer<static_cast<size_t>(protocol::LayerType::kApp)>();

        protocol::Message<ProviderMsg,
                          static_cast<size_t>(LayerType::kSession),
                          Mock_DefaultLayer,
                          Mock_DefaultLayer,
                          UserPtpLayer,
                          Mock_DefaultLayer>
            msg;

        // Add Type to message.
        switch (testCase.providerMsg)
        {
        case ProviderMsgs::Type::kConnectionAcknowledge:
            msg.payload().emplace<ProviderMsgs::ConnectionAcknowledge>();
            break;
        case ProviderMsgs::Type::kConnectionDeny:
            msg.payload().emplace<ProviderMsgs::ConnectionDeny>();
            break;
        default:
            msg.payload().idx_ = 0xFFU;
            break;
        }

        // Add SessionId to message and test.
        if (testCase.sessionIdCheck == Check::ValidAndCorrect)
        {
            msg.header().sessionId = validAndCorrect;
            EXPECT_CALL(appLayer, receive_(&msg));
        }
        if (testCase.sessionIdCheck == Check::ValidNotCorrect)
        {
            msg.header().sessionId = validNotCorrect;
        }
        if (testCase.sessionIdCheck == Check::Invalid)
        {
            msg.header().sessionId = NO_SESSION_ID;
            if (testCase.stateIn == State::kBusy)
            {
                if (testCase.providerMsg == ProviderMsgs::Type::kConnectionAcknowledge)
                {
                    updateSessionId = true;
                    EXPECT_CALL(appLayer, onNotification_(StateChange::kValid));
                }
                if (testCase.providerMsg == ProviderMsgs::Type::kConnectionDeny)
                {
                    EXPECT_CALL(appLayer, onNotification_(StateChange::kInvalid));
                }
            }
        }
        EXPECT_EQ(userPtpLayer.receive<static_cast<size_t>(LayerType::kSession)>(endpoint, msg), testCase.returnCode);
        EXPECT_EQ(userPtpLayer.state_, testCase.stateOut);
        if (updateSessionId)
        {
            EXPECT_EQ(userPtpLayer.sessionId_,
                      utils::Get<static_cast<size_t>(ProviderMsgs::Type::kConnectionAcknowledge)>(msg.payload())
                          .sessionId);
        }
        i++;
    }
}
