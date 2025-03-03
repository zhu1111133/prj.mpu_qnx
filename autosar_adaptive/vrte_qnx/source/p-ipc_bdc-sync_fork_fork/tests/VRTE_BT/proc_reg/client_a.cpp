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
/// @defgroup BT_proc_reg_BT_client_a_Tests
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: BT_proc_reg_BT_client_a
///     :id: TS_BT_proc_reg_BT_client_a
///     :status: accepted
///     :tests:
///     :tags: test_equi_class, test_interface
///
///     - ReturnCode pipc::proc_reg::Client::sendRequest(const ClientMsg& reqMsg, ServerMsg& repMsg)
///         - equivalence classes testing: applicable because we have two separate clients that use different values for nodeId (0 for this client)
///         - boundary testing: is not applicable, no boundary testing in scope of this BT.
///         - requirement based testing: is not applicable, no requirements traced here, but they are tested in COM
///         - interface testing: applicable, because *sendRequest* is a public function of the class Client and it is asserted that the sending was successful
///
///     .. doxygengroup:: BT_proc_reg_BT_client_a_Tests_Test_Cases
///        :project: PIPC
///
/// @endverbatim
class proc_reg_BT_client_a : public testing::Test
{
public:
    proc_reg_BT_client_a()
    {
        EXPECT_EQ(seteuid(ProcA_Uid), 0);
    }

    ~proc_reg_BT_client_a()
    {
        EXPECT_EQ(seteuid(getuid()), 0);
    }

    /** @brief Unit under test. */
    Client client;
};

/// @addtogroup BT_proc_reg_BT_client_a_Tests_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Test of registration and shutdown behaviour**
///
/// **Test Steps**
///     #. Wait for the server to be available
///     #. Create registration request message
///     #. Send registration request message
///     #. Receive response from the server
///     #. Check if the response message ID is kRegisterAck (meaning the registration was acknowledged)
///     #. Check that the correct nodeId is present in the response
///
/// **Expected Result:**
///     Client is able to register to the server and the server is sending back
///     the correct response in which the id is kRegisterAck and nodeId
///     is the one that the client sent in the request
/// @endverbatim
TEST_F(proc_reg_BT_client_a, RegistrationAndShutdown)
{
    // Sync on the server to be available
    Barrier_3.wait();

    ClientMsg request;
    ServerMsg response;

    request.id = ClientMsg::Id::kRegisterReq;
    strcpy(request.procIdentifier, ProcA_Identifier);
    EXPECT_EQ(client.sendRequest(request, response), ReturnCode::kOk);
    EXPECT_EQ(response.id, ServerMsg::Id::kRegisterAck);
    EXPECT_EQ(response.nodeId, ProcA_NodeId);

    // Sync that we are done
    Barrier_3.wait();
}

} // namespace proc_reg_bt
} // namespace test
