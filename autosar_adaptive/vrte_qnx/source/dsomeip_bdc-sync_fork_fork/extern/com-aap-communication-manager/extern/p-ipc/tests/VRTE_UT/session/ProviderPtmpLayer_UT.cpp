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
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/protocol/Protocol.hpp"
#include "mockins/pipc/protocol/PtmpEndpoint.hpp"
#include "mockins/pipc/protocol/PtpEndpoint.hpp"

// Mocks
#include "mocks/pipc/protocol/Mock_DefaultLayer.hpp"

#define private public
#include "pipc/session/ProviderPtmpLayer.hpp"
#undef private

// Other includes
#include "pipc/network/PtmpLayer.hpp"
#include "pipc/network/PtpLayer.hpp"
#include "pipc/session/ProviderPtmpLayer.hpp"
#include "pipc/session/ProviderPtpLayer.hpp"
#include "pipc/transport/PtmpLayer.hpp"
#include "pipc/transport/PtpLayer.hpp"
#define private public
#include "pipc/utils/TrivialVariant.hpp"
#undef private

//#include <array>
#include <gtest/gtest.h>

using namespace pipc;
using namespace protocol;
using namespace protocol::mock;
using namespace session;
using namespace ::testing;
using namespace transport;

static constexpr ProviderId MyProviderId{1, 2, 3};

// clang-format off
/// @defgroup ProviderPtmpLayer_UT_Test
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProviderPtmpLayer_UT
///     :id: TS_UT_ProviderPtmpLayer
///     :status: accepted
///     :tests: SC_PIPC_SESSION
///     :tags: test_interface, test_equi_class, test_boundary
///
///     **Test Design**
///         The main scope of this test is to check the Session ProviderPtmpLayer class public methods
///
///     **Test techniques rationale**
///         - **equivalence classes testing** is applicable, please see extended test techniques rationale.
///         - **boundary testing** is applicable for ProviderPtmpLayer::receive() method
///         - **requirement based testing** is not applicable, requirements are not present, but they are tested in COM.
///         - **interface testing** is applicable, all public functions of session ProviderPtmpLayer class are tested.
///
///     **Extended test techniques rationale**
///
///         - void pipc::session::ProviderPtmpLayer::init(ProviderId providerId)
///             - equivalence classes testing: not applicable, only valid values tested here
///             - boundary testing: not applicable, boundary testing is not in scope of this function 
///             - interface testing: applicable, this is a public function of the Session ProviderPtmpLayer class and it is tested
///
///         - ProviderId& pipc::session::ProviderPtmpLayer::getProviderId()
///             - equivalence classes testing: not applicable, used and tested to check the init() was successful
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Session ProviderPtmpLayer class and it is tested
///
///         - State pipc::session::ProviderPtmpLayer::getState()
///             - equivalence classes testing: applicable, all states tested: kValid, kInvalid, kBusy, kIdle, 0xFFU (default)
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Session ProviderPtmpLayer class and it is tested
///
///         - void pipc::session::ProviderPtmpLayer::onNotification(TEndpoint& endpoint, StateChange change, TArgs&&... args)
///             - equivalence classes testing: applicable, tested with different initial internal state values and different 
///               expected internal state values after the call of onNotification()
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Session ProviderPtmpLayer class and it is tested
///
///         - ReturnCode pipc::session::ProviderPtmpLayer::receive(protocol::PtmpEndpoint<NEndpoints, T0, T1, T2, T3, T4, T5, T6, T7>& endpoint, TMsg& pdu, Socket& socket)
///             - equivalence classes testing: applicable, tested with different initial internal state values before calling of receive
///             - boundary testing: applicable, tested using an unkown/unexpected message
///             - interface testing: applicable, this is a public function of the Session ProviderPtmpLayer class and it is tested
///
///         - ReturnCode pipc::session::ProviderPtmpLayer::startOffer()
///             - equivalence classes testing: applicable, tested with different initial internal state values before calling of startOffer
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Session ProviderPtmpLayer class and it is tested
///
///         - void pipc::session::ProviderPtmpLayer::stopOffer()
///             - equivalence classes testing: applicable, tested with different initial internal state values before calling of stopOffer
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Session ProviderPtmpLayer class and it is tested
///
///         - bool pipc::session::ProviderPtmpLayer::Header::operator==(Header other)
///             - equivalence classes testing: applicable, tested using identical and different values for the header sessionId
///             - boundary testing: not applicable, boundary testing is not in scope of this function
///             - interface testing: applicable, this is a public function of the Session ProviderPtmpLayer::Header struct and it is tested
///
///     .. doxygengroup:: ProviderPtmpLayer_UT_Test_Cases
///         :project: PIPC
///
/// @endverbatim
// clang-format on
class ProviderPtmpLayer_UT : public ::testing::Test
{
public:
    using Endpoint     = Mock_PtmpEndpoint<6U,
                                       network::PtpLayer,
                                       transport::PtpLayer,
                                       session::ProviderPtpLayer,
                                       Mock_DefaultLayer,
                                       network::PtmpLayer,
                                       transport::PtmpLayer,
                                       ProviderPtmpLayer,
                                       Mock_DefaultLayer>;
    using UserEndpoint = Endpoint::PtpEndpoint;

    ProviderPtmpLayer_UT()
    {
    }

    ProviderPtmpLayer providerPtmpLayer;
    network::Socket userSocket;
    Endpoint ptmpEndpoint;
};

// clang-format off
/// @addtogroup ProviderPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: onNotification testing in multiple scenarios**
///
/// **Test Steps**
///     #. using S0, S1 as LayerState.
///     #. using E as LayerStateChange.
///     #. Declare OnNotificationTestCase struct which has LayerState stateIn, stateOut and LayerStateChange event.
///     #. Declare an array of test cases as follows with S0 (stateIn), E (LayerStateChange) and S1 (stateOut)
///         #. {S0::kInvalid, E::kInvalid, S1::kInvalid}
///         #. {S0::kInvalid, E::kValid, S1::kInvalid}
///         #. {S0::kInvalid, E::kIdle, S1::kInvalid}
///         #. {S0::kValid, E::kInvalid, S1::kValid}
///         #. {S0::kValid, E::kValid, S1::kValid}
///         #. {S0::kValid, E::kIdle, S1::kValid}
///         #. {S0::kIdle, E::kInvalid, S1::kIdle}
///         #. {S0::kIdle, E::kValid, S1::kIdle}
///         #. {S0::kIdle, E::kIdle, S1::kIdle}
///         #. {S0::kBusy, E::kInvalid, S1::kInvalid}
///         #. {S0::kBusy, E::kValid, S1::kIdle}
///         #. {S0::kBusy, E::kIdle, S1::kBusy}
///         #. {static_cast<S0>(0xFFU), static_cast<E>(0xFFU), static_cast<S1>(0xFFU)}
///
///     #. For every test case do the following
///         #. Set providerPtmpLayer.state\_ to testCase.stateIn.
///         #. Call providerPtmpLayer.onNotification<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, testCase.event, userEndpoint).
///         #. Assert that after the call of onNotification the state that providerPtmpLayer.getState() returns is equal to the expected
///            stateOut for the current test case.
///
/// **Expected Result**
///     #. ProviderPtmpLayer::onNotification() behaves as expected and changes the internal state based on the given input (test case).
///     #. ProviderPtmpLayer::getState() returns the correct state based on the input given to onNotification().
///
/// @endverbatim
// clang-format on
TEST_F(ProviderPtmpLayer_UT, onNotification)
{
    UserEndpoint userEndpoint;

    using S0 = LayerState;
    using S1 = LayerState;
    using E  = LayerStateChange;

    /** @brief Definition of a test case for onNotification. */
    struct OnNotificationTestCase
    {
        /** @brief The initial state of the layer. */
        LayerState stateIn;
        /** @brief The incoming state change notification. */
        LayerStateChange event;
        /** @brief The expected state of the layer. */
        LayerState stateOut;
    };

    // List of all cases we want to test
    // Invalid events are listed and tested, in this case the expected outputs are equal to the initial states
    OnNotificationTestCase testCases[] = {
        // No. 0
        {S0::kInvalid, E::kInvalid, S1::kInvalid},
        // No. 1
        {S0::kInvalid, E::kValid, S1::kInvalid},
        // No. 2
        {S0::kInvalid, E::kIdle, S1::kInvalid},
        // No. 3
        {S0::kValid, E::kInvalid, S1::kValid},
        // No. 4
        {S0::kValid, E::kValid, S1::kValid},
        // No. 5
        {S0::kValid, E::kIdle, S1::kValid},
        // No. 6
        {S0::kIdle, E::kInvalid, S1::kIdle},
        // No. 7
        {S0::kIdle, E::kValid, S1::kIdle},
        // No. 8
        {S0::kIdle, E::kIdle, S1::kIdle},
        // No. 9
        {S0::kBusy, E::kInvalid, S1::kInvalid},
        // No. 10
        {S0::kBusy, E::kValid, S1::kIdle},
        // No. 11
        {S0::kBusy, E::kIdle, S1::kBusy},
        // No. 12 (default)
        {static_cast<S0>(0xFFU), static_cast<E>(0xFFU), static_cast<S1>(0xFFU)},
    };

    size_t i = 0;
    for (auto& testCase : testCases)
    {
        // Activate below line to see for which testCase the test fails
        // TODO: Could be PIPC_LOG_DEBUG() or something like that later
        PIPC_LOG_DEBUG() << "TestCase no. " << i;

        // Set the initial state
        providerPtmpLayer.state_ = testCase.stateIn;

        // Trigger the event
        providerPtmpLayer.onNotification<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                             testCase.event,
                                                                                             userEndpoint);

        // Assert that the state of the layer is as expected
        ASSERT_EQ(providerPtmpLayer.getState(), testCase.stateOut);
    }
}

// clang-format off
/// @addtogroup ProviderPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Receive a message with incorrect Session Id**
///
/// **Test Steps**
///     #. Declare UserEndpoint::Message<UserMsg, static_cast<size_t>(protocol::LayerType::kSession)> receivedMsg.
///     #. Set the receivedMsg header sessionId to 5U.
///     #. Test Case 1
///         #. Set the providerPtmpLayer internal state to kBusy.
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket)
///            expect that the result is ReturnCode::kSessionError.
///
///     #. Test Case 2
///         #. Set the providerPtmpLayer internal state to kIdle.
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket)
///            expect that the result is ReturnCode::kSessionError.
///
///     #. Test Case 3
///         #. Set the providerPtmpLayer internal state to kInvalid.
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket)
///            expect that the result is ReturnCode::kSessionError.
///
///     #. Test Case 4
///         #. Set the providerPtmpLayer internal state to kValid.
///         #. Mock ptmpEndpoint.get() to return nullptr.
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket)
///            expect that the result is ReturnCode::kSessionError.
///
/// **Expected Result**
///     #. ProviderPtmpLayer::receive() behaves as expected while providerPtmpLayer has different internal states.
///
/// @endverbatim
// clang-format on
TEST_F(ProviderPtmpLayer_UT, receive_incorrectSessionId)
{
    UserEndpoint::Message<UserMsg, static_cast<size_t>(protocol::LayerType::kSession)> receivedMsg;
    receivedMsg.header().sessionId = 5U;

    // the layer is in state kBusy
    providerPtmpLayer.state_ = LayerState::kBusy;
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kIdle
    providerPtmpLayer.state_ = LayerState::kIdle;
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kInvalid
    providerPtmpLayer.state_ = LayerState::kInvalid;
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kValid
    providerPtmpLayer.state_ = LayerState::kValid;
    EXPECT_CALL(ptmpEndpoint, get).Times(1).WillOnce(Return(nullptr));
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kSessionError);
}

// clang-format off
/// @addtogroup ProviderPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Receive a message with correct session id**
///
/// **Test Steps**
///     #. Declare UserEndpoint userEndpoint.
///     #. Declare UserEndpoint::Message<UserMsg, static_cast<size_t>(protocol::LayerType::kSession)> receivedMsg.
///     #. Set the receivedMsg header sessionId to 5U
///     #. Test Case 1
///         #. Set the providerPtmpLayer internal state to kBusy.
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket)
///            expect that the result is ReturnCode::kSessionError.
///
///     #. Test Case 2
///         #. Set the providerPtmpLayer internal state to kIdle.
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket)
///            expect that the result is ReturnCode::kSessionError.
///
///     #. Test Case 3
///         #. Set the providerPtmpLayer internal state to kInvalid
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket)
///            expect that the result is ReturnCode::kSessionError.
///
///     #. Test Case 4
///         #. Set the providerPtmpLayer internal state to kValid.
///         #. Mock ptmpEndpoint.get() to return userEndpoint.
///         #. Mock userEndpoint.receiver\_() to return kOk.
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket)
///            expect that the result is ReturnCode::kOk, receiving was successful.
///
///     #. Test Case 5
///         #. providerPtmpLayer internal state was already set to kValid.
///         #. Mock ptmpEndpoint.get() to return userEndpoint.
///         #. Mock userEndpoint.receiver\_() to return kNetworkError.
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket)
///            expect that the result is ReturnCode::kSessionError due to an error on the network layer.
///
/// **Expected Result**
///     #. ProviderPtmpLayer::receive() behaves as expected while providerPtmpLayer has different internal states.
///
/// @endverbatim
// clang-format on
TEST_F(ProviderPtmpLayer_UT, receive_correctSessionId)
{
    UserEndpoint userEndpoint;
    UserEndpoint::Message<UserMsg, static_cast<size_t>(protocol::LayerType::kSession)> receivedMsg;
    receivedMsg.header().sessionId = 5U;

    // the layer is in state kBusy
    providerPtmpLayer.state_ = LayerState::kBusy;
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kIdle
    providerPtmpLayer.state_ = LayerState::kIdle;
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kInvalid
    providerPtmpLayer.state_ = LayerState::kInvalid;
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kValid, endpoint receive ok
    providerPtmpLayer.state_ = LayerState::kValid;
    EXPECT_CALL(ptmpEndpoint, get).Times(1).WillOnce(Return(&userEndpoint));
    EXPECT_CALL(userEndpoint, receive_).Times(1).WillOnce(Return(ReturnCode::kOk));
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kOk);

    // the layer is in state kValid, but errot at receive in endpoint
    EXPECT_CALL(ptmpEndpoint, get).Times(1).WillOnce(Return(&userEndpoint));
    EXPECT_CALL(userEndpoint, receive_).Times(1).WillOnce(Return(ReturnCode::kNetworkError));
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kSessionError);
}

/// @addtogroup ProviderPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call stopOffer in different scenarios**
///
/// **Test Steps**
///     #. Test Case 1
///         #. Call providerPtmpLayer.stopOffer() without a service that was already offered.
///         #. Expect that the internal state of providerPtmpLayer is kBusy.
///
///     #. Test Case 2
///         #. Set the providerPtmpLayer internal state to kIdle.
///         #. Call providerPtmpLayer.stopOffer().
///         #. Expect that the internal state of providerPtmpLayer is kIdle.
///
///     #. Test Case 3
///         #. Set the providerPtmpLayer internal state to kInvalid.
///         #. Call providerPtmpLayer.stopOffer().
///         #. Expect that the internal state of providerPtmpLayer is kInvalid.
///
///     #. Test Case 4
///         #. Set the providerPtmpLayer internal state to kValid (service was already offered).
///         #. Call providerPtmpLayer.stopOffer().
///         #. Expect that the internal state of providerPtmpLayer is kIdle.
///
///     #. Test Case 5
///         #. Set the providerPtmpLayer internal state to 0xFFU.
///         #. Call providerPtmpLayer.stopOffer().
///         #. Expect that the internal state of providerPtmpLayer is 0xFFU.
///
/// **Expected Result**
///     #. ProviderPtmpLayer::stopOffer() behaves as expected while providerPtmpLayer has different internal states.
///
/// @endverbatim
TEST_F(ProviderPtmpLayer_UT, stopOffer)
{
    // For the cases where provider is already not offering , stopOffer should not change the provider state
    providerPtmpLayer.stopOffer();
    EXPECT_EQ(providerPtmpLayer.getState(), LayerState::kBusy);

    providerPtmpLayer.state_ = LayerState::kIdle;
    providerPtmpLayer.stopOffer();
    EXPECT_EQ(providerPtmpLayer.getState(), LayerState::kIdle);

    providerPtmpLayer.state_ = LayerState::kInvalid;
    providerPtmpLayer.stopOffer();
    EXPECT_EQ(providerPtmpLayer.getState(), LayerState::kInvalid);

    // Check for a provider with state kValid (offering)
    providerPtmpLayer.state_ = LayerState::kValid;
    providerPtmpLayer.stopOffer();
    EXPECT_EQ(providerPtmpLayer.getState(), LayerState::kIdle);

    providerPtmpLayer.state_ = static_cast<LayerState>(0xFFU);
    providerPtmpLayer.stopOffer();
    EXPECT_EQ(providerPtmpLayer.getState(), static_cast<LayerState>(0xFFU));
}

// clang-format off
/// @addtogroup ProviderPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Call startOffer in different scenarios**
///
/// **Test Steps**
///     #. Test Case 1
///         #. Call providerPtmpLayer.startOffer() with default internal state, expect the the return code is kPermissionDenied.
///         #. Expect that the internal state of providerPtmpLayer is kBusy.
///
///     #. Test Case 2
///         #. Set the providerPtmpLayer internal state to kInvalid.
///         #. Call providerPtmpLayer.startOffer() expect that the return code is kPermissionDenied.
///         #. Expect that the internal state of providerPtmpLayer is kInvalid.
///
///     #. Test Case 3
///         #. Set the providerPtmpLayer internal state to kIdle.
///         #. Call providerPtmpLayer.startOffer() expect that the return code is kOk.
///         #. Expect that the internal state of providerPtmpLayer is kValid.
///
///     #. Test Case 4
///         #. Set the providerPtmpLayer internal state to kValid.
///         #. Call providerPtmpLayer.startOffer() expect that the return code is kOk.
///         #. Expect that the internal state of providerPtmpLayer is kValid.
///
///     #. Test Case 5
///         #. Set the providerPtmpLayer internal state to 0xFFU.
///         #. Call providerPtmpLayer.startOffer() expect that the return code is kPermissionDenied.
///         #. Expect that the internal state of providerPtmpLayer is 0xFFU.
///
/// **Expected Result**
///     #. ProviderPtmpLayer::startOffer() behaves as expected while providerPtmpLayer has different internal states.
///
/// @endverbatim
// clang-format on
TEST_F(ProviderPtmpLayer_UT, startOffer)
{
    // Offer request in progress or not allowed to offer
    EXPECT_EQ(providerPtmpLayer.startOffer(), ReturnCode::kPermissionDenied);
    EXPECT_EQ(providerPtmpLayer.getState(), LayerState::kBusy);

    providerPtmpLayer.state_ = LayerState::kInvalid;
    EXPECT_EQ(providerPtmpLayer.startOffer(), ReturnCode::kPermissionDenied);
    EXPECT_EQ(providerPtmpLayer.getState(), LayerState::kInvalid);

    // Ready to offer
    providerPtmpLayer.state_ = LayerState::kIdle;
    EXPECT_EQ(providerPtmpLayer.startOffer(), ReturnCode::kOk);
    EXPECT_EQ(providerPtmpLayer.getState(), LayerState::kValid);

    // Already offering
    providerPtmpLayer.state_ = LayerState::kValid;
    EXPECT_EQ(providerPtmpLayer.startOffer(), ReturnCode::kOk);
    EXPECT_EQ(providerPtmpLayer.getState(), LayerState::kValid);

    providerPtmpLayer.state_ = static_cast<LayerState>(0xFFU);
    EXPECT_EQ(providerPtmpLayer.startOffer(), ReturnCode::kPermissionDenied);
    EXPECT_EQ(providerPtmpLayer.getState(), static_cast<LayerState>(0xFFU));
}

/// @addtogroup ProviderPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Check initialization based on providerId is correct**
///
/// **Test Steps**
///     #. Declare and initialize ProviderId providerId{0x123, 0x0405, 0x67}.
///     #. Call providerPtmpLayer.init(providerId).
///     #. Check that the providerId was set correctly and it is identical to the one defined previously.
///        by comparing the result of getProviderId() with providerId.
///
/// **Expected Result**
///     #. Call of ProviderPtmpLayer::init() was successful and the providerId was set to the correct provided value.
///
/// @endverbatim
TEST_F(ProviderPtmpLayer_UT, providerId)
{
    ProviderId providerId{0x123, 0x0405, 0x67};
    providerPtmpLayer.init(providerId);
    EXPECT_EQ(providerPtmpLayer.getProviderId(), providerId);
}

// clang-format off
/// @addtogroup ProviderPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: call of ProviderPtmpLayer::Header equality operator**
///
/// **Test Steps**
///     #. Declare and initialize ProviderPtmpLayer::Header header1 and header2.
///     #. Set both headers sessionId to 5U.
///     #. Check that the header1 is equal to header2 by calling equality operator, expect that the result is true.
///     #. Declare and initialize ProviderPtmpLayer::Header header3 and set its sessionId to 7U.
///     #. Call equality operator between header1 and header3, expect that the result is false because the headers have different sessionIds.
///
/// **Expected Result**
///     #. Equality operator behaves as expected, as described above in the test steps.
///
/// @endverbatim
// clang-format on
TEST_F(ProviderPtmpLayer_UT, ProviderPtmpLayer_Header_equalOperator)
{
    // compare 2 ProviderPtmpLayer::Header instances with the same sessionId
    ProviderPtmpLayer::Header header1;
    ProviderPtmpLayer::Header header2;
    header1.sessionId = 5U;
    header2.sessionId = 5U;
    EXPECT_EQ((header1 == header2), true);

    // compare 2 ProviderPtmpLayer::Header instances with different sessionIds
    ProviderPtmpLayer::Header header3;
    header3.sessionId = 7U;
    EXPECT_EQ((header1 == header3), false);
}

// clang-format off
/// @addtogroup ProviderPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: receive a disconnect notification**
///
/// **Test Steps**
///     #. Declare UserEndpoint::Message<UserMsg, static_cast<size_t>(protocol::LayerType::kSession)> receivedMsg.
///     #. Declare UserEndpoint userEndpoint.
///     #. Set the receivedMsg header sessionId to NO_SESSION_ID (255U).
///     #. Set the receivedMsg payload to UserMsgs::DisconnectNotification.
///     #. Test Case 1
///         #. Set the providerPtmpLayer state to kBusy.
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket).
///         #. Expect that the return code is kSessionError.
///
///     #. Test Case 2
///         #. Set the providerPtmpLayer state to kIdle.
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket).
///         #. Expect that the return code is kSessionError.
///
///     #. Test Case 3
///         #. Set the providerPtmpLayer state to kInvalid.
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket).
///         #. Expect that the return code is kSessionError.
///
///     #. Test Case 4
///         #. Set the providerPtmpLayer state to kValid.
///         #. Mock ptmpEndpoint.find\_() to return a reference to userEndpoint once.
///         #. Expect one call of ptmpEndpoint.invalidate() because the userEndpoint was found and it should be invalidated.
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket).
///         #. Expect that the return code is kOk.
///
///     #. Test Case 5
///         #. Set the providerPtmpLayer state to kValid.
///         #. Mock ptmpEndpoint.find\_() to return nullptr once.
///         #. Expect ptmpEndpoint.invalidate() is not called because the userEndpoint was not found and it should not be invalidated.
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket).
///         #. Expect that the return code is kOk.
///
/// **Expected Result**
///     #. ProviderPtmpLayer::receive() works as expected when receiving a DisconnectNotification.
///
/// @endverbatim
// clang-format on
TEST_F(ProviderPtmpLayer_UT, receive_disconnectNotification)
{
    UserEndpoint::Message<UserMsg, static_cast<size_t>(protocol::LayerType::kSession)> receivedMsg;
    UserEndpoint userEndpoint;
    receivedMsg.header().sessionId = NO_SESSION_ID;
    receivedMsg.payload().emplace<UserMsgs::DisconnectNotification>();

    // the layer is in state kBusy
    providerPtmpLayer.state_ = LayerState::kBusy;
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kIdle
    providerPtmpLayer.state_ = LayerState::kIdle;
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kInvalid
    providerPtmpLayer.state_ = LayerState::kInvalid;
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kValid
    providerPtmpLayer.state_ = LayerState::kValid;

    // state kValid, user endpoint found , shall invalidate it
    EXPECT_CALL(ptmpEndpoint, find_).Times(1).WillOnce(Return(&userEndpoint));
    EXPECT_CALL(ptmpEndpoint, invalidate).Times(1);
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kOk);

    // state kValid, user endpoint not found , shall not do any invalidation
    EXPECT_CALL(ptmpEndpoint, find_).Times(1).WillOnce(Return(nullptr));
    EXPECT_CALL(ptmpEndpoint, invalidate).Times(0);
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kOk);
}

// clang-format off
/// @addtogroup ProviderPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Receive a connection request with different providerId**
///
/// **Test Steps**
///     #. Declare UserEndpoint::Message<UserMsg, static_cast<size_t>(protocol::LayerType::kSession)> receivedMsg.
///     #. Call providerPtmpLayer.init(MyProviderId) and MyProviderId was initialized with {1, 2, 3}.
///     #. Declare and initialize ProviderId RequestProviderId{4, 5, 6}.
///     #. Set the receivedMsg sessionId to NO_SESSION_ID (255U).
///     #. Set the receivedMsg payload to UserMsgs::ConnectionRequest(RequestProviderId).
///     #. Test Case 1
///         #. Set the providerPtmpLayer internal state to kBusy.
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket).
///         #. Expect that the return code is kSessionError.
///
///     #. Test Case 2
///         #. Set the providerPtmpLayer internal state to kIdle.
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket).
///         #. Expect that the return code is kSessionError.
///
///     #. Test Case 3
///         #. Set the providerPtmpLayer internal state to kInvalid.
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket).
///         #. Expect that the return code is kSessionError.
///
///     #. Test Case 4
///         #. Set the providerPtmpLayer internal state to kValid.
///         #. Expect ptmpEndpoint.find\_() is not called.
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket).
///         #. Expect that the return code is kOk.
///
/// **Expected Result**
///     #. ProviderPtmpLayer::receive() works as expected when receiving a ConnectionRequest with an invalid providerId.
///
/// @endverbatim
// clang-format on
TEST_F(ProviderPtmpLayer_UT, receive_connectionRequest_ProviderId_nOk)
{
    UserEndpoint::Message<UserMsg, static_cast<size_t>(protocol::LayerType::kSession)> receivedMsg;

    providerPtmpLayer.init(MyProviderId);

    ProviderId RequestProviderId{4, 5, 6};

    receivedMsg.header().sessionId = NO_SESSION_ID;
    receivedMsg.payload().emplace<UserMsgs::ConnectionRequest>(RequestProviderId);

    // The layer is in state kBusy
    providerPtmpLayer.state_ = LayerState::kBusy;
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kSessionError);

    // The layer is in state kIdle
    providerPtmpLayer.state_ = LayerState::kIdle;
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kSessionError);

    // The layer is in state kInvalid
    providerPtmpLayer.state_ = LayerState::kInvalid;
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kSessionError);

    // The layer is in state kValid
    providerPtmpLayer.state_ = LayerState::kValid;
    EXPECT_CALL(ptmpEndpoint, find_).Times(0);
    // TODO: socket mockin is moved, need to get it and expect the call on it instead
    // EXPECT_CALL(userSocket, send_);
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kOk);
}

// clang-format off
/// @addtogroup ProviderPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Receive a connection request with correct providerId**
///
/// **Test Steps**
///     #. Declare UserEndpoint::Message<UserMsg, static_cast<size_t>(protocol::LayerType::kSession)> receivedMsg.
///     #. Call providerPtmpLayer.init(MyProviderId) and MyProviderId was initialized with {1, 2, 3}.
///     #. Set the receivedMsg sessionId to NO_SESSION_ID (255U).
///     #. Set the receivedMsg payload to UserMsgs::ConnectionRequest(MyProviderId).
///     #. Test Case 1
///         #. Set the providerPtmpLayer internal state to kBusy.
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket).
///         #. Expect that the return code is kSessionError.
///
///     #. Test Case 2
///         #. Set the providerPtmpLayer internal state to kIdle.
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket).
///         #. Expect that the return code is kSessionError.
///
///     #. Test Case 3
///         #. Set the providerPtmpLayer internal state to kInvalid.
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket).
///         #. Expect that the return code is kSessionError.
///
///     #. Test Case 4
///         #. Set the providerPtmpLayer internal state to kValid.
///         #. Mock ptmpEndpoint.find\_() to return nullptr (endpoint not found).
///         #. Mock ptmpEndpoint.allocate() to return a reference to userEndpoint (endpoint was allocated).
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket).
///         #. Expect that the return code is kOk.
///
///     #. Test Case 5
///         #. Set the providerPtmpLayer internal state to kValid.
///         #. Mock ptmpEndpoint.find\_() to return nullptr (endpoint not found).
///         #. Mock ptmpEndpoint.allocate() to return nullptr (allocation of the endpoint failed).
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket).
///         #. Expect that the return code is kOk.
///
///     #. Test Case 6
///         #. Set the providerPtmpLayer internal state to kValid.
///         #. Mock ptmpEndpoint.find\_() to return a reference to userEndpoint.
///         #. Expect ptmpEndpoint.allocate() is not called because the endpoint was already found.
///         #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket).
///         #. Expect that the return code is kOk.
///
/// **Expected Result**
///     #. ProviderPtmpLayer::receive() works as expected when receiving a ConnectionRequest with correct providerId.
///
/// @endverbatim
// clang-format on
TEST_F(ProviderPtmpLayer_UT, receive_connectionRequest_ProviderId_Ok)
{
    UserEndpoint::Message<UserMsg, static_cast<size_t>(protocol::LayerType::kSession)> receivedMsg;
    providerPtmpLayer.init(MyProviderId);

    receivedMsg.header().sessionId = NO_SESSION_ID;
    receivedMsg.payload().emplace<UserMsgs::ConnectionRequest>(MyProviderId);

    // the layer is in state kBusy
    providerPtmpLayer.state_ = LayerState::kBusy;
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kIdle
    providerPtmpLayer.state_ = LayerState::kIdle;
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kInvalid
    providerPtmpLayer.state_ = LayerState::kInvalid;
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kSessionError);

    // the layer is in state kValid
    providerPtmpLayer.state_ = LayerState::kValid;

    // state kValid, user endpoint isn't in the provider list (allocate succeed)
    UserEndpoint userEndpoint;
    EXPECT_CALL(ptmpEndpoint, find_).Times(1).WillOnce(Return(nullptr));
    EXPECT_CALL(ptmpEndpoint, allocate).Times(1).WillOnce(Return(&userEndpoint));
    // TODO: socket mockin is moved, need to get it and expect the call on it instead
    // EXPECT_CALL(userSocket, send_);
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kOk);

    // state kValid, user endpoint isn't in the provider list (allocate failed)
    EXPECT_CALL(ptmpEndpoint, find_).Times(1).WillOnce(Return(nullptr));
    EXPECT_CALL(ptmpEndpoint, allocate).Times(1).WillOnce(Return(nullptr));
    // TODO: socket mockin is moved, need to get it and expect the call on it instead
    // EXPECT_CALL(userSocket, send_);
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kOk);

    // state kValid, user endpoint is already in the provider list
    EXPECT_CALL(ptmpEndpoint, find_).Times(1).WillOnce(Return(&userEndpoint));
    EXPECT_CALL(ptmpEndpoint, allocate).Times(0);
    // TODO: socket mockin is moved, need to get it and expect the call on it instead
    // EXPECT_CALL(userSocket, send_);
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kOk);
}

// clang-format off
/// @addtogroup ProviderPtmpLayer_UT_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Receive a message with unexpected payload index (not recognized/unknown message)**
///
/// **Test Steps**
///     #. Declare UserEndpoint::Message<UserMsg, static_cast<size_t>(protocol::LayerType::kSession)> receivedMsg.
///     #. Set the receivedMsg header sessionId to NO_SESSION_ID (255U).
///     #. Set the receivedMsg payload index to 0xFFU.
///     #. Set the providerPtmpLayer internal state to kValid.
///     #. Call providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint, receivedMsg, userSocket).
///     #. Expect that the return code is kSessionError.
///
/// **Expected Result**
///     #. ProviderPtmpLayer::receive() works as expected when receiving a message with unexpected payload (not recognized/unknown message).
///
/// @endverbatim
// clang-format on
TEST_F(ProviderPtmpLayer_UT, receive_not_understood_message)
{
    UserEndpoint::Message<UserMsg, static_cast<size_t>(protocol::LayerType::kSession)> receivedMsg;
    receivedMsg.header().sessionId = NO_SESSION_ID;
    receivedMsg.payload().idx_     = 0xFFU;
    providerPtmpLayer.state_       = LayerState::kValid;
    EXPECT_EQ(providerPtmpLayer.receive<static_cast<size_t>(protocol::LayerType::kSession)>(ptmpEndpoint,
                                                                                            receivedMsg,
                                                                                            userSocket),
              ReturnCode::kSessionError);
}
