/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/protocol/PtmpEndpoint.hpp"
#include "mockins/pipc/protocol/PtpEndpoint.hpp"

#include <gmock/gmock-spec-builders.h>
#include <gtest/gtest-message.h>

#define private public
#include "pipc/session/UserPtpLayer.hpp"
#undef private
#include <functional>
#include <gtest/gtest.h>
#include <iostream>

using namespace pipc;
using namespace session;
using namespace ::testing;
using namespace protocol;
using namespace protocol::mock;

using State       = protocol::LayerState;
using StateChange = protocol::LayerStateChange;

/**
 * @brief Basic function test.
 */
class UserPtpLayer_UT : public ::testing::Test
{
public:
    UserPtpLayer_UT()
    {
    }
};

/**
 * @test Calling operator==().
 */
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

/**
 * @test Calling init().
 */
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

/**
 * @test Calling prepare().
 */
TEST_F(UserPtpLayer_UT, prepare)
{
    UserPtpLayer userPtpLayer;
    UserPtpLayer::Header header;

    userPtpLayer.prepare(header);
    EXPECT_EQ(header.sessionId, INVALID_SESSION_ID);
}

/**
 * @test Calling valid().
 */
TEST_F(UserPtpLayer_UT, valid)
{
    UserPtpLayer userPtpLayer;

    ProviderId providerId{0xDEAD, 0xC0DE, 0x12};
    EXPECT_FALSE(userPtpLayer.valid());
    userPtpLayer.init(providerId, State::kValid);
    EXPECT_TRUE(userPtpLayer.valid());
}

/**
 * @test Calling getProviderId().
 */
TEST_F(UserPtpLayer_UT, getProviderId)
{
    UserPtpLayer userPtpLayer;
    ProviderId providerId{0xDEAD, 0xC0DE, 0x12};

    userPtpLayer.providerId_ = providerId;
    EXPECT_EQ(userPtpLayer.getProviderId(), providerId);
}

/**
 * @test Calling getState().
 */
TEST_F(UserPtpLayer_UT, getState)
{
    UserPtpLayer userPtpLayer;

    EXPECT_EQ(userPtpLayer.getState(), State::kInvalid);
    userPtpLayer.state_ = State::kValid;
    EXPECT_EQ(userPtpLayer.getState(), State::kValid);
}

/**
 * @test Calling onNotification().
 */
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
                                          {S::kBusy, E::kIdle, S::kBusy}};

    size_t i = 0;
    for (auto& testCase : testCases)
    {
        UserPtpLayer userPtpLayer;
        userPtpLayer.state_ = testCase.stateIn;

        PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, UserPtpLayer, Mock_DefaultLayer> endpoint;
        auto& appLayer = endpoint.getLayer<protocol::kApp>();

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

        userPtpLayer.onNotification<protocol::kSession>(endpoint, testCase.change);
        EXPECT_EQ(userPtpLayer.state_, testCase.stateOut);

        i++;
    }
}

/**
 * @test Calling requestActivation().
 */
TEST_F(UserPtpLayer_UT, requestActivation)
{
    UserPtpLayer userPtpLayer;
    PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, UserPtpLayer, Mock_DefaultLayer> endpoint;

    // default value of state is State::kInvalid.
    EXPECT_EQ(userPtpLayer.requestActivation<protocol::kSession>(endpoint), ReturnCode::kPermissionDenied);

    // Set value of state to State::kValid
    userPtpLayer.state_ = State::kValid;
    EXPECT_EQ(userPtpLayer.requestActivation<protocol::kSession>(endpoint), ReturnCode::kOk);

    // Set value of state to State::kIdle
    userPtpLayer.state_ = State::kIdle;
    EXPECT_CALL(endpoint, send_);
    EXPECT_EQ(userPtpLayer.requestActivation<protocol::kSession>(endpoint), ReturnCode::kOk);

    // Set value of state to State::kBusy
    userPtpLayer.state_ = State::kBusy;
    EXPECT_EQ(userPtpLayer.requestActivation<protocol::kSession>(endpoint), ReturnCode::kOk);
}

/**
 * @test Calling requestDeactivation().
 */
TEST_F(UserPtpLayer_UT, requestDeactivation)
{
    UserPtpLayer userPtpLayer;
    PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, UserPtpLayer, Mock_DefaultLayer> endpoint;
    auto& appLayer = endpoint.getLayer<protocol::kApp>();

    // Set state to any value different from State::kValid and State::kBusy, e.g. State::kInvalid.
    userPtpLayer.state_ = State::kInvalid;
    EXPECT_EQ(userPtpLayer.requestDeactivation<protocol::kSession>(endpoint), ReturnCode::kOk);

    // Set state to any value different from State::kValid and State::kBusy, e.g. State::kIdle.
    userPtpLayer.state_ = State::kIdle;
    EXPECT_EQ(userPtpLayer.requestDeactivation<protocol::kSession>(endpoint), ReturnCode::kOk);

    // Set value of state to State::kValid
    userPtpLayer.state_ = State::kValid;
    EXPECT_CALL(appLayer, onNotification_(StateChange::kIdle));
    EXPECT_CALL(endpoint, send_);
    EXPECT_EQ(userPtpLayer.requestDeactivation<protocol::kSession>(endpoint), ReturnCode::kOk);
    EXPECT_EQ(userPtpLayer.state_, State::kIdle);

    // Set value of state to State::kBusy
    userPtpLayer.state_ = State::kBusy;
    EXPECT_CALL(appLayer, onNotification_(StateChange::kIdle));
    EXPECT_CALL(endpoint, send_);
    userPtpLayer.requestDeactivation<protocol::kSession>(endpoint);
    EXPECT_EQ(userPtpLayer.requestDeactivation<protocol::kSession>(endpoint), ReturnCode::kOk);
    EXPECT_EQ(userPtpLayer.state_, State::kIdle);
}

/**
 * @test Calling receive().
 */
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
           {S::kInvalid, ProviderMsgs::kConnectionDeny, Check::Invalid, S::kInvalid, R::kSessionError},

           {S::kIdle, ProviderMsgs::Type::kConnectionAcknowledge, Check::Invalid, S::kIdle, R::kSessionError},
           {S::kIdle, ProviderMsgs::Type::kConnectionDeny, Check::Invalid, S::kIdle, R::kSessionError},

           {S::kBusy, ProviderMsgs::Type::kConnectionAcknowledge, Check::Invalid, S::kValid, R::kOk},
           {S::kBusy, ProviderMsgs::Type::kConnectionDeny, Check::Invalid, S::kInvalid, R::kOk},

           {S::kValid, ProviderMsgs::Type::kConnectionAcknowledge, ValidNotCorrect, S::kValid, R::kSessionError},
           {S::kValid, ProviderMsgs::Type::kConnectionDeny, ValidNotCorrect, S::kValid, R::kSessionError},

           {S::kInvalid, ProviderMsgs::Type::kConnectionAcknowledge, ValidNotCorrect, S::kInvalid, R::kSessionError},
           {S::kInvalid, ProviderMsgs::Type::kConnectionDeny, ValidNotCorrect, S::kInvalid, R::kSessionError},

           {S::kIdle, ProviderMsgs::Type::kConnectionAcknowledge, ValidNotCorrect, S::kIdle, R::kSessionError},
           {S::kIdle, ProviderMsgs::Type::kConnectionDeny, ValidNotCorrect, S::kIdle, R::kSessionError},

           {S::kBusy, ProviderMsgs::Type::kConnectionAcknowledge, ValidNotCorrect, S::kBusy, R::kSessionError},
           {S::kBusy, ProviderMsgs::Type::kConnectionDeny, ValidNotCorrect, S::kBusy, R::kSessionError}};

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
        auto& appLayer = endpoint.getLayer<protocol::kApp>();

        protocol::Message<ProviderMsg, kSession, Mock_DefaultLayer, Mock_DefaultLayer, UserPtpLayer, Mock_DefaultLayer>
            msg;

        // Add Type to message.
        switch (testCase.providerMsg)
        {
        case ProviderMsgs::Type::kConnectionAcknowledge:
            msg.payload().emplace<ProviderMsgs::ConnectionAcknowledge>();
            break;
        case ProviderMsgs::Type::kConnectionDeny:
        default:
            msg.payload().emplace<ProviderMsgs::ConnectionDeny>();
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
            msg.header().sessionId = INVALID_SESSION_ID;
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
        EXPECT_EQ(userPtpLayer.receive<kSession>(endpoint, msg), testCase.returnCode);
        EXPECT_EQ(userPtpLayer.state_, testCase.stateOut);
        if (updateSessionId)
        {
            EXPECT_EQ(userPtpLayer.sessionId_,
                      utils::Get<ProviderMsgs::kConnectionAcknowledge>(msg.payload()).sessionId);
        }
        i++;
    }
}
