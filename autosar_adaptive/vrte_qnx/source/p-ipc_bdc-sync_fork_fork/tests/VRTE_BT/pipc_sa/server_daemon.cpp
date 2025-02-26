//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2024, ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "ThreadUtils.hpp"
#include "common.hpp"
#include "pipc/ReturnCode.hpp"
#include "pipc/pimp/Socket.hpp"

#include "gtest/gtest.h"

// clang-format off
/// @defgroup BT_Pipc_Sa_Server_Daemon_Tests
/// @verbatim embed:rst:leading-slashes
///
/// See :need:`TS_BT_PIPC_SA_CLIENT` and :need:`TS_BT_PIPC_SA_SERVER` for test spec documentation.
///
/// .. doxygengroup:: BT_Pipc_Sa_Server_Daemon_Test_Cases
///     :project: PIPC
///
/// @endverbatim
// clang-format on

/// @addtogroup BT_Pipc_Sa_Server_Daemon_Test_Cases
/// @verbatim embed:rst:leading-slashes
///
/// :need:`SWS_PIPC_SA_00038`
///
/// **Test Case: Verify that client and server can communicate over socket that was created by a daemon**
///
/// **Test Steps**
///     #. Construct a Socket instance with notifier.
///     #. Wait for the client and server to connect to the socket
///     #. Wait for client and server to finish communication
///
/// **Expected Result**
///     #. The create() call was successful.
///     #. Client and server reported that communication was complete.
///
/// @endverbatim
TEST(Pipc_Sa_Server_Daemon_BT, BidirectionalCommunication_WithCrossoverMode)
{
    pimp::Socket<sizeof(uint64_t), 4, true> socket;
    ASSERT_EQ(socket.create(SOCKET_NAME_CROSSOVER), ReturnCode::kOk);

    PIPC_LOG_INFO() << "Notifying client and server that socket was created ...";
    crossover_barrier.wait();

    PIPC_LOG_INFO() << "Wait for client and server to finish communication ...";
    crossover_barrier.wait();
}
