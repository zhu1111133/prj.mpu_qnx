/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/network/Socket.hpp"

// Mocks
#include "mocks/pipc/rte/Mock_IRuntime.hpp"

// Unit under Test
#define private public
#define protected public
#include "pipc/rpc/ClientBase.hpp"
#undef private
#undef protected

// Regular includes
#include "pipc/utils/Command.hpp"
#include "pipc/utils/Optional.hpp"

#include <gtest/gtest.h>

using namespace ::testing;
using namespace pipc;
using namespace rte::mock;
using namespace rpc;

static session::ProviderId MyProviderId{1, 2, 3};

namespace test
{
namespace rpc_ut
{
/**
 * @brief Basic function test.
 */
class ClientBase_UT : public ::testing::Test
{
public:
    /** @brief The mocked runtime. */
    Mock_IRuntime runtime;

    /** @brief Unit under Test. */
    ClientBase<> client{MyProviderId, runtime};
};

/** @brief Test call to registerServerAvailabilityCbk. */
TEST_F(ClientBase_UT, registerServerAvailabilityCbk)
{
    utils::Command<void*, void(void*, bool)> cbk{};
    client.registerServerAvailabilityCbk(cbk);
}

} // namespace rpc_ut
} // namespace test
