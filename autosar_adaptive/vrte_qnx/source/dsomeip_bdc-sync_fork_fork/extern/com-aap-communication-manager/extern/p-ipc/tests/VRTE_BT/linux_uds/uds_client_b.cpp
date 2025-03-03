//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2023-2024, ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "common.hpp"
#include "pipc/linux/UdsConnection.hpp"
#include "pipc/network/Socket.hpp"

#include "gtest/gtest.h"
#include <string>

using namespace std;
using namespace pipc;
using namespace lnx;

#define LOG_PREFIX "PROCESS_B: "

// clang-format off
/// @defgroup BT_LinuxUds_Client_B_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_LinuxUds_Client_B
///     :id: TS_BT_LINUXUDS_CLIENT_B
///     :status: accepted
///     :tests: SB_LIB_PIPC
///     :tags: test_equi_class, test_req_based
///
///     - ReturnCode pipc::lnx::UdsConnection::connect(int fileDescriptor)
///         - equivalence class testing: applicable, multiple partitions can be identified here, such as credentials match, credentials don't match, both are tested in this BT
///         - boundary testing: not applicable, no boundary testing in scope of this BT, only the UdsConnection is tested here and only valid values are expected to be used
///         - requirement based testing: applicable, diagrams that explain the functioning of this test are present, the requirements are tested in COM
///         - interface testing: applicable, *connect* is a public function of the UdsConnection class and it is tested here
///
///     - ReturnCode pipc::lnx::UdsConnection::getPeerCredentials(UdsPeerCredentials& udsCredentials)
///         - equivalence class testing: not applicable, the parameter is used to return the udsCredentials, hence the reference to it
///         - boundary testing: not applicable, no boundary testing in scope of this BT, we expect the ReturnCode to be kOk
///         - requirements based testing: applicable, diagrams that explain the functioning of this test are present, the requirements are tested in COM
///         - interface testing: applicable, *getPeerCredentials* is a public function of the UdsConnection class and it is tested here
///
///     - bool pipc::lnx::SocketBase::recv(void* buf, const size_t bufSize, size_t& amountRead)
///         - equivalence class testing: not applicable, only valid values are expected to be used here, more extensive testing for recv can be found in SocketBase_UT.cpp
///         - boundary testing: not applicable, no boundary testing in scope of this BT, we expect the ReturnCode to be kOk
///         - requirements based testing: applicable, diagrams that explain the functioning of this test are present, the requirements are tested in COM
///         - interface testing: applicable, *recv* is a public function of the SocketBase class, which is the parent class of UdsConnection
///
///     - ReturnCode pipc::lnx::UdsConnection::send(const T& msg)
///         - equivalence class testing: not applicable, although multiple partitions can be identified here, such as different dataTypes, only unsigned integers are in scope of this BT, more extensive testing in UdsConnection_UT.cpp
///         - boundary testing: not applicable, no boundary testing in scope of this BT, we expect the ReturnCode to be kOk
///         - requirements based testing: applicable, diagrams that explain the functioning of this test are present, the requirements are tested in COM
///         - interface testing: applicable, *send* is a public function of UdsConnection class and it is tested here
///
///     - network::Socket class and methods
///         - equivalence class testing: not applicable, the objects are created as fundamentals of the test design. The used classes are tested in there respective UTs (Socket_UT).
///         - boundary testing: not applicable, the objects are created as fundamentals of the test design. The used classes are tested in there respective UTs (Socket_UT).
///         - requirement based testing: not applicable, as the classes are not tested in this BT.
///         - interface testing: not applicable, the objects are created as fundamentals of the test design. The used classes are tested in there respective UTs (Socket_UT).
///
///     .. doxygengroup:: BT_LinuxUds_Client_B_Test_Cases
///         :project: PIPC
/// @endverbatim
// clang-format on
class BT_LinuxUds_Client_B : public testing::Test
{
public:
    ~BT_LinuxUds_Client_B()
    {
        EXPECT_EQ(seteuid(getuid()), 0);
    }

    void connectPimpSocket()
    {
        // Simulate different user
        ASSERT_EQ(seteuid(9999), 0);

        UdsConnection con;

        ASSERT_EQ(con.connect(udsSocket), ReturnCode::kOk);

        ASSERT_EQ(con.send(socketId), ReturnCode::kOk);

        uint8_t pimpSocketId = 0;
        ASSERT_TRUE(con.recv(pimpSocketId));

        PIPC_LOG_DEBUG() << LOG_PREFIX << "Create pimp socket with id: " << static_cast<int>(pimpSocketId);

        std::string pimpSocketName = pimpSocketPrefix + std::to_string(pimpSocketId);
        PIPC_LOG_DEBUG() << LOG_PREFIX << "Client: connect socket with name: " << pimpSocketName;
        ASSERT_TRUE(m_pimpSocket.connect(pimpSocketName.c_str(), pimp::ConnectionMode::kCrossover) == ReturnCode::kOk);
    }

    network::Socket m_pimpSocket;
};

/// @addtogroup BT_LinuxUds_Client_B_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Read+write permissions allow communication across processes**
///
/// **Test Steps**
///     #. Wait until the daemon created the UDS server socket.
///     #. Change the system user of this app via setuid().
///     #. Connect to the UDS server and send the same id as client A.
///     #. Receive the PIMP Socket id and connect to the PIMP Socket instance with
///        it.
///     #. Notify the daemon that the client is connected.
///     #. Call trySend() on the PIMP socket and sleep 100 ms afterwards for 15
///        times.
///     #. Notify the daemon that the client is finished.
///
/// **Expected Result**
///     #. Verify that the client could connect to the UDS socket.
///     #. Verify that the client could connect to the PIMP Socket.
///     #. Verify that 15 messages could be sent over the PIMP Socket.
/// @endverbatim
TEST_F(BT_LinuxUds_Client_B, PIMPSocketBothProcessesCanReadWrite)
{
    SharedBarrier udsServerAvailable{"UdsServerAvailable", 3};
    SharedBarrier clientsConneted{"ClientsConneted", 3};
    SharedBarrier testFinished{"TestFinished", 3};

    udsServerAvailable.wait();

    connectPimpSocket();

    clientsConneted.wait();

    uint64_t counter = 1;
    int nrMessages   = numberOfPimpMessages;
    while (nrMessages > 0)
    {
        EXPECT_TRUE(m_pimpSocket.trySend(counter++) == ReturnCode::kOk);
        usleep(100000); // 100 ms sleep
        nrMessages--;
    }

    testFinished.wait();
}

/// @addtogroup BT_LinuxUds_Client_B_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Missing permissions prevent communication across processes**
///
/// **Test Steps**
///
///     #. Wait until the daemon created the UDS server socket.
///     #. Change the system user of this app via setuid().
///     #. Connect to the UDS server and send the same id as client A.
///     #. Receive the PIMP Socket id and connect to the PIMP Socket instance with
///        it.
///     #. Notify the daemon that the client is connected.
///     #. Call trySend() on the PIMP socket and sleep 10 ms afterwards for 15
///        times.
///     #. Notify the daemon that the client is finished.
///
/// **Expected Result**
///     #. Verify that the client could connect to the UDS socket.
///     #. Verify that the client could connect to the PIMP Socket.
///     #. Verify that 15 messages could be sent over the PIMP Socket.
/// @endverbatim
TEST_F(BT_LinuxUds_Client_B, PIMPSocketProcessACannotReadWrite)
{
    SharedBarrier udsServerAvailable{"UdsServerAvailable", 3};
    SharedBarrier clientsConneted{"ClientsConneted", 3};
    SharedBarrier testFinished{"TestFinished", 3};

    udsServerAvailable.wait();

    connectPimpSocket();

    clientsConneted.wait();

    uint64_t counter = 1;
    int nrMessages   = numberOfPimpMessages;
    while (nrMessages > 0)
    {
        EXPECT_TRUE(m_pimpSocket.trySend(counter++) == ReturnCode::kOk);
        usleep(10000); // 10 ms sleep
        nrMessages--;
    }

    testFinished.wait();
}
