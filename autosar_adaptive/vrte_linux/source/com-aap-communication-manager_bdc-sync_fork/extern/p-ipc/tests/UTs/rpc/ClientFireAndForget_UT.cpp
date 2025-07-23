/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/network/Socket.hpp"

// Mocks

// Unit under Test
#define private public
#define protected public
#include "pipc/rpc/ClientFireAndForget.hpp"
#undef private
#undef protected

// Regular includes
#include "mocks/pipc/rte/Mock_IRuntime.hpp"
#include "pipc/utils/Optional.hpp"

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace rte::mock;
using namespace protocol;
using namespace rpc;

static session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace rpc_ut
{
/**
 * @brief Basic function test.
 */
class ClientFireAndForget_UT : public ::testing::Test
{
public:
    /** @brief The mocked runtime. */
    Mock_IRuntime runtime;

    /** @brief The stubbed socket. */
    network::Socket socket;
};

/** @test Send a request with size_t data while connected. */
TEST_F(ClientFireAndForget_UT, sendRequest_Size_t_OK)
{
    ClientFireAndForget<size_t> client{MyProviderId, runtime};
    client.getNetworkLayer().init(socket);
    client.getSessionLayer().state_ = LayerState::kValid;
    EXPECT_CALL(socket, trySend_);
    ASSERT_EQ(client.sendRequest(42), ReturnCode::kOk);
}

/** @test Send a request with size_t data while not connected. */
TEST_F(ClientFireAndForget_UT, sendRequest_Size_t_NotConnected)
{
    ClientFireAndForget<size_t> client{MyProviderId, runtime};
    client.getNetworkLayer().init(socket);
    EXPECT_CALL(socket, trySend_).Times(0);
    ASSERT_EQ(client.sendRequest(42), ReturnCode::kNotConnected);
}

/** @test Send a request with no data while connected. */
TEST_F(ClientFireAndForget_UT, sendRequest_Void_OK)
{
    ClientFireAndForget<void> client{MyProviderId, runtime};
    client.getNetworkLayer().init(socket);
    client.getSessionLayer().state_ = LayerState::kValid;
    EXPECT_CALL(socket, trySend_);
    ASSERT_EQ(client.sendRequest(), ReturnCode::kOk);
}

/** @test Send a request with no data while not connected. */
TEST_F(ClientFireAndForget_UT, sendRequest_Void_NotConnected)
{
    ClientFireAndForget<void> client{MyProviderId, runtime};
    client.getNetworkLayer().init(socket);
    EXPECT_CALL(socket, trySend_).Times(0);
    ASSERT_EQ(client.sendRequest(), ReturnCode::kNotConnected);
}

} // namespace rpc_ut
} // namespace test
