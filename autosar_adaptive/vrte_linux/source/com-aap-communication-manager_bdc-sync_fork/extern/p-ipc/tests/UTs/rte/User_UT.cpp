/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/transport/MsgDispatcher.hpp"
#include "mocks/pipc/protocol/Mock_DefaultLayer.hpp"

// Mocks
#include "mocks/pipc/rte/Mock_IRuntime.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/rte/User.hpp"
#undef private
#undef protected

// Regular includes
#include "pipc/utils/Optional.hpp"

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace rte;
using namespace rte::mock;
using namespace transport::mock;

static session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace rte_ut
{
/**
 * @brief Basic function test.
 */
class User_UT : public ::testing::Test
{
public:
    using User = rte::User<protocol::mock::Mock_DefaultLayer>;

    /** @brief The mocked MsgDispatcher. */
    Mock_MsgDispatcher dispatcher;

    /** @brief The mocked runtime. */
    Mock_IRuntime runtime;

    /** @brief The mocked(-in) socket. */
    network::Socket socket;

    /** @brief Unit under Test. */
    User user{MyProviderId, runtime};
};

/** @test Calls to doRegistration & doUnregistration. */
TEST_F(User_UT, doRegistration_doUnregistration)
{
    EXPECT_CALL(runtime, getDispatcher).WillRepeatedly(ReturnRef(dispatcher));

    // Error: Invalid port
    {
        EXPECT_CALL(dispatcher, registerCbk).WillOnce(Return(transport::INVALID_PORT));
        EXPECT_CALL(runtime, registerUser).Times(0);
        user.doRegistration();

        EXPECT_CALL(dispatcher, unregisterCbk).Times(0);
        EXPECT_CALL(runtime, unregisterUser).Times(0);
        user.doUnregistration();
    }

    // Error: Invalid port (using a "custom" callback)
    {
        EXPECT_CALL(dispatcher, registerCbk).WillOnce(Return(transport::INVALID_PORT));
        EXPECT_CALL(runtime, registerUser).Times(0);
        user.doRegistration(User::ReceiveData);

        EXPECT_CALL(dispatcher, unregisterCbk).Times(0);
        EXPECT_CALL(runtime, unregisterUser).Times(0);
        user.doUnregistration();
    }

    // No errors
    {
        EXPECT_CALL(dispatcher, registerCbk).WillOnce(Return(42));
        EXPECT_CALL(runtime, registerUser);
        user.doRegistration();
        EXPECT_EQ(user.getPort(), 42);

        EXPECT_CALL(dispatcher, unregisterCbk).Times(1);
        EXPECT_CALL(runtime, unregisterUser).Times(1);
        user.doUnregistration();
        EXPECT_EQ(user.getPort(), transport::INVALID_PORT);
    }
}

/** @test Call doUnregistration while being connected. */
TEST_F(User_UT, doUnregistration_WhileConnected)
{
    EXPECT_CALL(runtime, getDispatcher).WillRepeatedly(ReturnRef(dispatcher));
    EXPECT_CALL(dispatcher, registerCbk).WillOnce(Return(42));
    EXPECT_CALL(runtime, registerUser);
    user.doRegistration();
    user.endpoint_.init(socket, 43);

    // Set to connected state manually
    user.getSessionLayer().state_ = protocol::LayerState::kValid;

    EXPECT_CALL(dispatcher, unregisterCbk).Times(1);
    EXPECT_CALL(runtime, unregisterUser).Times(1);
    EXPECT_CALL(socket, trySend_);
    user.doUnregistration();
}

/** @test Call to Receive. */
TEST_F(User_UT, Receive)
{
    User::Endpoint::Message<session::ProviderMsg, protocol::kSession> pdu;

    User::Receive(user, socket, reinterpret_cast<utils::Placeholder*>(&pdu));
}

/** @test Call to ReceiveData. */
TEST_F(User_UT, ReceiveData)
{
    User::Endpoint::Message<session::ProviderMsg, protocol::kSession> pdu;

    User::ReceiveData(user, socket, reinterpret_cast<utils::Placeholder*>(&pdu));
}

/** @test Call to getPort. */
TEST_F(User_UT, getPort)
{
    ASSERT_EQ(user.getPort(), transport::INVALID_PORT);
}

/** @test Call to getProviderId. */
TEST_F(User_UT, getProviderId)
{
    ASSERT_EQ(user.getProviderId(), MyProviderId);
}

/** @test Call to getSegmentSize. */
TEST_F(User_UT, getSegmentSize)
{
    ASSERT_EQ(user.getSegmentSize(), 0);
}

/** @test Call to isProvider. */
TEST_F(User_UT, isProvider)
{
    ASSERT_FALSE(user.isProvider());
}

/** @test Call to onProviderOnline & onProviderOffline. */
TEST_F(User_UT, onProviderOnline_onProviderOffline)
{
    // Provider becomes online
    EXPECT_CALL(user.getAppLayer(), onNotification_);
    user.onProviderOnline(socket, static_cast<transport::Port>(10));

    // Provider becomes offline
    EXPECT_CALL(user.getAppLayer(), onNotification_);
    user.onProviderOffline();

    // Provider becomes offline again
    user.onProviderOffline();
}

/** @test Call to onProviderOnline. */
TEST_F(User_UT, onSocketOffline)
{
    // Provider becomes online
    EXPECT_CALL(user.getAppLayer(), onNotification_);
    user.onProviderOnline(socket, static_cast<transport::Port>(10));

    // Socket becomes offline
    EXPECT_CALL(user.getAppLayer(), onNotification_);
    user.onSocketOffline(socket);

    // Socket becomes offline again
    user.onSocketOffline(socket);
}

/** @test Call to init. */
TEST_F(User_UT, init)
{
    user.init(false);
}

/** @test Call to isConnected. */
TEST_F(User_UT, isConnected)
{
    ASSERT_EQ(user.isConnected(), user.getSessionLayer().getState() == protocol::LayerState::kValid);
}

} // namespace rte_ut
} // namespace test
