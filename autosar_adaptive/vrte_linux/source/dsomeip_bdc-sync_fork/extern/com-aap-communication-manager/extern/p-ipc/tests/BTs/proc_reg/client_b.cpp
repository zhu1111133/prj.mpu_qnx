/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "common.hpp"
#define private public
#include "pipc/proc_reg/Client.hpp"
#undef private
#include "gtest/gtest.h"
#include <iostream>

using namespace pipc;
using namespace proc_reg;

namespace test
{
namespace proc_reg_bt
{
class proc_reg_BT_client_b : public testing::Test
{
public:
    proc_reg_BT_client_b()
    {
        EXPECT_EQ(seteuid(ProcB_Uid), 0);
    }

    ~proc_reg_BT_client_b()
    {
        EXPECT_EQ(seteuid(getuid()), 0);
    }

    /** @brief Unit under test. */
    Client client;
};

/**
 * @test Check whether different processes can be registered correctly.
 *
 * Send a registration request with proc_b's unique configuration
 * and assert for a registration acknowledge.
 */
TEST_F(proc_reg_BT_client_b, RegistrationAndShutdown)
{
    // Sync on the server to be available
    Barrier_3.wait();

    ClientMsg request;
    ServerMsg response;

    request.id = ClientMsg::Id::kRegisterReq;
    strcpy(request.procIdentifier, ProcB_Identifier);
    EXPECT_EQ(client.sendRequest(request, response), ReturnCode::kOk);
    EXPECT_EQ(response.id, ServerMsg::Id::kRegisterAck);
    EXPECT_EQ(response.nodeId, ProcB_NodeId);

    // Sync that we are done
    Barrier_3.wait();
}

} // namespace proc_reg_bt
} // namespace test
