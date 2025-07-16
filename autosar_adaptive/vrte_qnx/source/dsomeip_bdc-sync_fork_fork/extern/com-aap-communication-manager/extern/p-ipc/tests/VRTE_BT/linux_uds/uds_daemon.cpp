//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © 2021-2024, Robert Bosch GmbH and ETAS GmbH and DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#include "common.hpp"
#include "pipc/linux/UdsConnection.hpp"
#include "pipc/linux/UdsListener.hpp"
#include "pipc/network/Socket.hpp"
#include "pipc/psx/AccessControlList.hpp"

#include "gtest/gtest.h"
#include <map>
#include <string.h>

using namespace std;
using namespace pipc;
using namespace lnx;
using Permission = utils::Permission;

#define LOG_PREFIX "DAEMON: "

// clang-format off
/// @defgroup BT_LinuxUds_Daemon_Tests
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: BT_LinuxUds_Daemon
///     :id: TS_BT_LINUXUDS_DAEMON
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
///         - equivalence class testing: not applicable, only valid values are expected to be used here, more extensive testing for recv can be found in SocketBase_UT
///         - boundary testing: not applicable, no boundary testing in scope of this BT, we expect the ReturnCode to be kOk
///         - requirements based testing: applicable, diagrams that explain the functioning of this test are present, the requirements are tested in COM
///         - interface testing: applicable, *recv* is a public function of the SocketBase class, which is the parent class of UdsConnection
///
///     - ReturnCode pipc::lnx::UdsConnection::send(const T& msg)
///         - equivalence class testing: not applicable, although multiple partitions can be identified here, such as different dataTypes, only unsigned integers are in scope of this BT, more extensive testing in UdsConnection_UT
///         - boundary testing: not applicable, no boundary testing in scope of this BT, we expect the ReturnCode to be kOk
///         - requirements based testing: applicable, diagrams that explain the functioning of this test are present, the requirements are tested in COM
///         - interface testing: applicable, *send* is a public function of UdsConnection class and it is tested here
///
///     - network::Socket / psx::AccessControlList classes and methods
///         - equivalence class testing: not applicable, the objects are created as fundamentals of the test design. The used classes are tested in there respective UTs (Socket_UT, AccessControlList_UT).
///         - boundary testing: not applicable, the objects are created as fundamentals of the test design. The used classes are tested in there respective UTs (Socket_UT, AccessControlList_UT).
///         - requirement based testing: not applicable, as the classes are not tested in this BT.
///         - interface testing: not applicable, the objects are created as fundamentals of the test design. The used classes are tested in there respective UTs (Socket_UT, AccessControlList_UT).
///
///     .. doxygengroup:: BT_LinuxUds_Daemon_Test_Cases
///         :project: PIPC
/// @endverbatim
// clang-format on
class BT_LinuxUds_Daemon : public testing::Test
{
public:
    static uint8_t currentPimpSocketId;

    struct PimpInfo
    {
        uint8_t pimpSocketId;
        std::shared_ptr<network::Socket> pimpSocket;
        std::shared_ptr<psx::AccessControlList> pimpFilePermissions;
    };

    map<std::string, PimpInfo> pimpMap;

    void waitForClients(UdsListener& listener, int clientCount, const std::map<uid_t, Permission>& clientPermissions)
    {
        while (clientCount > 0)
        {
            int clientFd = listener.acceptClient();
            ASSERT_TRUE(clientFd != -1);
            UdsConnection con;
            ASSERT_EQ(con.connect(clientFd), ReturnCode::kOk);

            UdsPeerCredentials credentials;
            ASSERT_EQ(con.getPeerCredentials(credentials), ReturnCode::kOk);

            char socketId[100]{0};
            size_t amountRead = 0;
            ASSERT_TRUE(con.recv(socketId, sizeof(socketId), amountRead));
            EXPECT_GT(amountRead, 0u);
            EXPECT_LT(amountRead, 100u);

            PIPC_LOG_DEBUG() << LOG_PREFIX << "Connected client with pid: " << credentials.pid
                             << " uid: " << credentials.uid << " gid: " << credentials.gid << " socketId: " << socketId;

            auto clientPermission = clientPermissions.find(credentials.uid);
            ASSERT_TRUE(clientPermission != clientPermissions.end());

            uint8_t sendBackPimpSocketId = 0;

            // Check if socket already exists for processId and uid
            auto pimpSocketExists = pimpMap.find(socketId);
            if (pimpSocketExists != pimpMap.end())
            {
                // Pimp socket already exists. Send back existing pimp socket id
                sendBackPimpSocketId = pimpSocketExists->second.pimpSocketId;

                // Add specific permission
                pimpSocketExists->second.pimpFilePermissions->addPermissionEntry(ACL_USER,
                                                                                 clientPermission->second,
                                                                                 credentials.uid);
                ASSERT_EQ(pimpSocketExists->second.pimpFilePermissions->writePermissionsToFile(), ReturnCode::kOk);
            }
            else
            {
                // Pimp socket does not exists. Create a new one
                PimpInfo newPimp;
                newPimp.pimpSocketId = currentPimpSocketId++;
                newPimp.pimpSocket   = make_shared<network::Socket>();

                std::string pimpSocketName = pimpSocketPrefix + std::to_string(newPimp.pimpSocketId);
                PIPC_LOG_DEBUG() << LOG_PREFIX << "Create socket with name: " << pimpSocketName;
                newPimp.pimpSocket->create(pimpSocketName.c_str());

                std::string aclFile         = std::string("/dev/shm/") + pimpSocketName;
                newPimp.pimpFilePermissions = make_shared<psx::AccessControlList>(
                    pipc::utils::StringView{aclFile.c_str()});

                // Add standard permisions
                newPimp.pimpFilePermissions->addPermissionEntry(ACL_USER_OBJ,
                                                                pipc::utils::bitwise_or(Permission::kRead,
                                                                                        Permission::kWrite));
                newPimp.pimpFilePermissions->addPermissionEntry(ACL_GROUP_OBJ, Permission::kNone);
                newPimp.pimpFilePermissions->addPermissionEntry(ACL_OTHER, Permission::kNone);

                // Add specific permissions
                newPimp.pimpFilePermissions->addPermissionEntry(ACL_USER, clientPermission->second, credentials.uid);

                ASSERT_EQ(newPimp.pimpFilePermissions->writePermissionsToFile(), ReturnCode::kOk);

                sendBackPimpSocketId = newPimp.pimpSocketId;

                pimpMap.emplace(socketId, std::move(newPimp));
            }

            ASSERT_EQ(con.send(sendBackPimpSocketId), ReturnCode::kOk);

            clientCount--;
        }
    }
};

uint8_t BT_LinuxUds_Daemon::currentPimpSocketId = 1;

/// @addtogroup BT_LinuxUds_Daemon_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Read+write permissions allow communication across processes**
///
/// **Test Steps**
///     #. Create a UdsListener instance accessible by all system users.
///     #. Notify the clients that the instance was created.
///     #. Accept both incoming client connections and create a PIMP socket. Set
///        the ACL of the socket to permit both client users to read and write.
///     #. Wait until both clients are connected.
///     #. Wait until both clients are finished.
///
///  .. uml:: BT_LinuxUds/04_test_body_1.puml
///
/// **Expected Result**
///     Verify that two clients connect.
/// @endverbatim
TEST_F(BT_LinuxUds_Daemon, PIMPSocketBothProcessesCanReadWrite)
{
    SharedBarrier udsServerAvailable{"UdsServerAvailable", 3};
    SharedBarrier clientsConneted{"ClientsConneted", 3};
    SharedBarrier testFinished{"TestFinished", 3};

    UdsListener listener;
    ASSERT_TRUE(listener.createSocket(udsSocket, 0666));
    udsServerAvailable.wait();

    waitForClients(listener,
                   2,
                   {{9998, pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite)},
                    {9999, pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite)}});

    clientsConneted.wait();
    testFinished.wait();
}

/// @addtogroup BT_LinuxUds_Daemon_Test_Cases
/// @verbatim embed:rst:leading-slashes
/// **Test Case: Missing permissions prevent communication across processes**
///
/// **Test Steps**
///     #. Create a UdsListener instance accessible by all system users.
///     #. Notify the clients that the instance was created.
///     #. Accept both incoming client connections and create a PIMP socket. Set
///        the ACL of the socket to permit only one client user to read and write.
///        Send the id of the PIMP socket back to the clients.
///     #. Wait until both clients are connected.
///     #. Wait until both clients are finished.
///
///  .. uml:: BT_LinuxUds/04_test_body_2.puml
///
/// **Expected Result**
///     Verify that two clients connect.
/// @endverbatim
TEST_F(BT_LinuxUds_Daemon, PIMPSocketProcessACannotReadWrite)
{
    SharedBarrier udsServerAvailable{"UdsServerAvailable", 3};
    SharedBarrier clientsConneted{"ClientsConneted", 3};
    SharedBarrier testFinished{"TestFinished", 3};

    UdsListener listener;
    ASSERT_TRUE(listener.createSocket(udsSocket, 0666));
    udsServerAvailable.wait();

    waitForClients(listener,
                   2,
                   {{9998, Permission::kNone}, {9999, pipc::utils::bitwise_or(Permission::kRead, Permission::kWrite)}});

    clientsConneted.wait();

    testFinished.wait();
}
