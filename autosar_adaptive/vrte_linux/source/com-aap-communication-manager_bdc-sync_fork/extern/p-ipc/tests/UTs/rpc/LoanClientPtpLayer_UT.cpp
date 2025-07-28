/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Stubs

// Mocks
#include "mocks/pipc/protocol/Mock_DefaultLayer.hpp"
#include "pipc/protocol/Layer.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/rpc/LoanClientPtpLayer.hpp"
#undef private
#undef protected

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace protocol;
using namespace protocol::mock;
using namespace rpc;

namespace test
{
namespace rpc_ut
{
class LoanClientPtpLayer_UT : public ::testing::Test
{
public:
    /** @brief Unit Under Test. */
    LoanClientPtpLayer<64> testLayer;
};

/** @test Process a notification about a disconnect. */
TEST_F(LoanClientPtpLayer_UT, onNotification_Invalid)
{
    PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, Mock_DefaultLayer, LoanClientPtpLayer<64>> endpoint;

    testLayer.onNotification<protocol::kApp>(endpoint, LayerStateChange::kInvalid);
}

/** @test Process a notification about a connect. */
TEST_F(LoanClientPtpLayer_UT, onNotification_Valid)
{
    PtpEndpoint<Mock_DefaultLayer, Mock_DefaultLayer, Mock_DefaultLayer, LoanClientPtpLayer<64>> endpoint;

    testLayer.onNotification<protocol::kApp>(endpoint, LayerStateChange::kValid);
}

} // namespace rpc_ut
} // namespace test
