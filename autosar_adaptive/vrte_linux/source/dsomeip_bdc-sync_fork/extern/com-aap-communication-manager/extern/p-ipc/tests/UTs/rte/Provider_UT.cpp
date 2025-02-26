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
#include "pipc/rte/Provider.hpp"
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
class Provider_UT : public ::testing::Test
{
public:
    using Provider = rte::Provider<1U>;

    /** @brief The mocked MsgDispatcher. */
    Mock_MsgDispatcher dispatcher;

    /** @brief The mocked runtime. */
    Mock_IRuntime runtime;

    /** @brief The mocked(-in) socket. */
    network::Socket socket;

    /** @brief Unit under Test. */
    Provider provider{MyProviderId, runtime};
};

/** @test Calls to doRegistration & doUnregistration. */
TEST_F(Provider_UT, doRegistration_doUnregistration)
{
    EXPECT_CALL(runtime, getDispatcher).WillRepeatedly(ReturnRef(dispatcher));

    // Error: Invalid port
    {
        EXPECT_CALL(dispatcher, registerCbk).WillOnce(Return(transport::INVALID_PORT));
        EXPECT_CALL(runtime, registerProvider).Times(0);
        provider.doRegistration();

        EXPECT_CALL(dispatcher, unregisterCbk).Times(0);
        EXPECT_CALL(runtime, unregisterProvider).Times(0);
        provider.doUnregistration();
    }

    // Error: Invalid port (using a "custom" callback)
    {
        EXPECT_CALL(dispatcher, registerCbk).WillOnce(Return(transport::INVALID_PORT));
        EXPECT_CALL(runtime, registerProvider).Times(0);
        provider.doRegistration(Provider::ReceiveData);

        EXPECT_CALL(dispatcher, unregisterCbk).Times(0);
        EXPECT_CALL(runtime, unregisterProvider).Times(0);
        provider.doUnregistration();
    }

    // No errors
    {
        EXPECT_CALL(dispatcher, registerCbk).WillOnce(Return(42));
        EXPECT_CALL(runtime, registerProvider);
        provider.doRegistration();
        EXPECT_EQ(provider.getPort(), 42);

        EXPECT_CALL(dispatcher, unregisterCbk).Times(1);
        EXPECT_CALL(runtime, unregisterProvider).Times(1);
        provider.doUnregistration();
        EXPECT_EQ(provider.getPort(), transport::INVALID_PORT);
    }
}

/** @test Call to Receive. */
TEST_F(Provider_UT, Receive)
{
    Provider::Endpoint::Message<session::UserMsg, protocol::kSession> pdu;

    Provider::Receive(provider, socket, reinterpret_cast<utils::Placeholder*>(&pdu));
}

/** @test Call to ReceiveData. */
TEST_F(Provider_UT, ReceiveData)
{
    Provider::Endpoint::Message<session::UserMsg, protocol::kSession> pdu;

    Provider::ReceiveData(provider, socket, reinterpret_cast<utils::Placeholder*>(&pdu));
}

/** @test Call to getPort. */
TEST_F(Provider_UT, getPort)
{
    ASSERT_EQ(provider.getPort(), transport::INVALID_PORT);
}

/** @test Call to getProviderId. */
TEST_F(Provider_UT, getProviderId)
{
    ASSERT_EQ(provider.getProviderId(), MyProviderId);
}

/** @test Call to getSegmentSize. */
TEST_F(Provider_UT, getSegmentSize)
{
    ASSERT_EQ(provider.getSegmentSize(), 0);
}

/** @test Call to isProvider. */
TEST_F(Provider_UT, isProvider)
{
    ASSERT_TRUE(provider.isProvider());
}

/** @test Call to onProviderOnline & onProviderOffline. */
TEST_F(Provider_UT, onProviderOnline_onProviderOffline)
{
    provider.onProviderOnline(socket, static_cast<transport::Port>(10));
    provider.onProviderOffline();
}

/** @test Call to onProviderOnline. */
TEST_F(Provider_UT, onSocketOffline)
{
    provider.onSocketOffline(socket);
}

/** @test Call to init. */
TEST_F(Provider_UT, init)
{
    provider.init(false);
}

/** @test Call to startOffer & stopOffer. */
TEST_F(Provider_UT, startOffer_stopOffer)
{
    // Start offering when in invalid state
    provider.startOffer();

    // Start offering when in valid state
    provider.init(true);
    EXPECT_CALL(runtime, startOffer);
    provider.startOffer();

    // Stop offering
    EXPECT_CALL(runtime, stopOffer);
    provider.stopOffer();
}

/** @test Call to isOffering. */
TEST_F(Provider_UT, isOffering)
{
    ASSERT_EQ(provider.isOffering(), provider.getSessionLayer().getState() == protocol::LayerState::kValid);
}

} // namespace rte_ut
} // namespace test
