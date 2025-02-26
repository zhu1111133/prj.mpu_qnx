/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#include "common.hpp"
#include "pipc/Logger.hpp"
#include "pipc/utils/FastSemaphore.hpp"
#define private public
#include "pipc/proc_reg/Server.hpp"
#undef private

#include "gtest/gtest.h"
#include <algorithm>

using namespace pipc;
using namespace proc_reg;

namespace test
{
namespace proc_reg_bt
{
class proc_reg_BT_server : public testing::Test
{
public:
    proc_reg_BT_server()
    {
        server.registerConnectionRequestCmd(
            Server::ConnectionRequestCmd::Create<proc_reg_BT_server, &proc_reg_BT_server::onConnectionRequest>(this));
        server.registerDisconnectNotificationCmd(
            Server::DisconnectNotificationCmd::Create<proc_reg_BT_server, &proc_reg_BT_server::onDisconnectNotification>(
                this));
        server.start();
    }

    ~proc_reg_BT_server()
    {
        server.stop();
    }

    /** @brief Handle a connection request. */
    void onConnectionRequest(const ClientInfo& clientInfo, ServerMsg& reply)
    {
        if (strcmp(clientInfo.procIdentifier, ProcA_Identifier) == 0)
        {
            EXPECT_EQ(clientInfo.uid, ProcA_Uid);
            reply.id     = ServerMsg::Id::kRegisterAck;
            reply.nodeId = ProcA_NodeId;
            registeredPids.emplace_back(clientInfo.pid);
        }
        else if (strcmp(clientInfo.procIdentifier, ProcB_Identifier) == 0)
        {
            EXPECT_EQ(clientInfo.uid, ProcB_Uid);
            reply.id     = ServerMsg::Id::kRegisterAck;
            reply.nodeId = ProcB_NodeId;
            registeredPids.emplace_back(clientInfo.pid);
        }
        else
        {
            PIPC_LOG_ERROR() << "Unknown request received (shouldn't happen)." << std::endl;
        }
    }

    /** @brief Handle a disconnect notification. */
    void onDisconnectNotification(int pid)
    {
        auto item = std::find(registeredPids.begin(), registeredPids.end(), pid);
        if (item != registeredPids.end())
        {
            registeredPids.erase(item);
        }
        if (registeredPids.empty())
        {
            clientsDisconnectedSignal.post();
        }
    }

    /** @brief List of pids, which are registered. */
    std::vector<int> registeredPids;
    /** @brief Signal for notifying about all clients unregistered. */
    utils::FastSemaphore clientsDisconnectedSignal{0, false};
    /** @brief Unit under test. */
    Server server;
};

/**
 * @test Check whether different processes can be registered correctly.
 *
 * The test assertions are done on the client sides, no checking
 * on server side necessary. If some expectations fail, the
 * client procs will report the failure.
 */
TEST_F(proc_reg_BT_server, RegistrationAndShutdown)
{
    // Sync on the server to be available
    Barrier_3.wait();

    // Sync that we are done
    Barrier_3.wait();

    // Wait for all shutdown notifications
    clientsDisconnectedSignal.wait();
}

} // namespace proc_reg_bt
} // namespace test
