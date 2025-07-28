/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.
// Mockins
// HINT: We need to stub MsgDispatcher, as the Mock_IRuntime returns a MsgDispatcher reference.
#include "mockins/pipc/network/Socket.hpp"
#include "mockins/pipc/transport/MsgDispatcher.hpp"

// Mocks

// Unit Under Test
#define private public
#define protected public
#include "pipc/pub_sub/Publisher.hpp"
#undef private
#undef protected

#include "gtest/gtest.h"

using namespace pipc;
using namespace protocol;
using namespace transport;
using namespace transport::mock;
using namespace pub_sub;
using namespace ::testing;

static session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace pub_sub_ut
{
/**
 * @brief Basic function tests for a Publisher.
 */
class Publisher_UT : public ::testing::Test
{
public:
    /** @brief A stub socket. */
    network::Socket socket;

    /**
     * @brief Unit under test.
     */
    pub_sub::Publisher<size_t> publisher{MyProviderId};
};

/**
 * @test Send some data while not offering.
 */
TEST_F(Publisher_UT, send_Err_NotOffering)
{
    publisher.send(42U);
}

/**
 * @test Send some data, good case.
 */
TEST_F(Publisher_UT, send_Ok)
{
    publisher.getSessionLayer().state_ = protocol::LayerState::kValid;
    publisher.send(42U);
}

} // namespace pub_sub_ut
} // namespace test
