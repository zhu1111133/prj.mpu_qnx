//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "common.hpp"
#include "pipc/logger/Logger.hpp"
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
/// @defgroup BT_proc_reg_BT_server_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_proc_reg_BT_server
///     :id: TS_BT_proc_reg_BT_server
///     :status: accepted
///     :tests:
///     :tags: test_equi_class, test_interface
///
///     - void pipc::proc_reg::Server::start()
///
///         - equivalence class testing: not applicable, the function is just required to ensure a correct user sequence
///           and start the Server before the test execution
///         - boundary testing: is not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable because *start* is a public function of the class Server and it is used
///
///     - void pipc::proc_reg::Server::stop()
///
///         - equivalence class testing: not applicable, the function is just required to ensure a correct user sequence
///           and stop the Server after the test execution
///         - boundary testing: is not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable because *stop* is a public function of the class Server and it is used
///
///     - void onConnectionRequest(), function used when a client requests to be registered to the server
///
///         - equivalence class testing: applicable, identified partitions are
///
///             - ClientInfo valid
///             - ClientInfo invalid
///             - ServerMsg reply is returned always as valid value, no invalid replies or Nacks are returned as this is
///               out of scope of the test.
///
///         - boundary testing: is not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable because this function is called after registering it with
///           pipc::proc_reg::Server::registerConnectionRequestCmd(ConnectionRequestCmd cmd), as such, in this function
///           it is checked whether or not the client sent the correct/valid values to the server
///
///     .. doxygengroup:: BT_proc_reg_BT_server_Tests_Test_Cases
///        :project: PIPC
///
/// @endverbatim
class proc_reg_BT_server : public testing::Test
{
public:
    proc_reg_BT_server()
    {
        server.registerConnectionRequestCmd(
            Server::ConnectionRequestCmd::create<decltype(&proc_reg_BT_server::onConnectionRequest),
                                                 &proc_reg_BT_server::onConnectionRequest>(*this));
        server.registerDisconnectNotificationCmd(
            Server::DisconnectNotificationCmd::create<decltype(&proc_reg_BT_server::onDisconnectNotification),
                                                      &proc_reg_BT_server::onDisconnectNotification>(*this));
        server.start();
    }

    ~proc_reg_BT_server()
    {
        server.stop();
    }

    /** @brief Handle a connection request. */
    void onConnectionRequest(ClientInfo clientInfo, ServerMsg& reply)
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
            PIPC_LOG_ERROR() << "Unknown request received (shouldn't happen).";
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

/// @addtogroup BT_proc_reg_BT_server_Tests_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test of registration and shutdown behaviour**
///
/// **Test Steps**
///     #. The server waits for 2 clients to connect
///     #. Server shuts down normally
///
/// **Expected Result:**
///     Test does not fail, checks are done on the client side
/// @endverbatim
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
