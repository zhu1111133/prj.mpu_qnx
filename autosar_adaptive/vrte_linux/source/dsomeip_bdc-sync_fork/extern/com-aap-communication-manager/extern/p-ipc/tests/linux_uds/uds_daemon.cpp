#include "common.hpp"
#include "pipc/linux/UdsConnection.hpp"
#include "pipc/linux/UdsListener.hpp"
#include "pipc/network/Socket.hpp"
#include "pipc/psx/AccessControlList.hpp"

#include "gtest/gtest.h"
#include <map>

using namespace std;
using namespace pipc;
using namespace lnx;
using Permission = utils::Permission;

#define LOG_PREFIX "DAEMON: "

class T_LinuxUds_Daemon : public testing::Test
{
public:
    static uint8_t currentPimpSocketId;

    struct PimpInfo
    {
        uint8_t pimpSocketId;
        std::shared_ptr<network::Socket> pimpSocket;
        std::shared_ptr<psx::AccessControlList> pimpFilePermissions;
    };

    map<utils::String, PimpInfo> pimpMap;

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

            cout << LOG_PREFIX << "Connected client with pid: " << credentials.pid << " uid: " << credentials.uid
                 << " gid: " << credentials.gid << " socketId: " << socketId << endl;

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
                ASSERT_TRUE(pimpSocketExists->second.pimpFilePermissions->writePermissionsToFile());
            }
            else
            {
                // Pimp socket does not exists. Create a new one
                PimpInfo newPimp;
                newPimp.pimpSocketId = currentPimpSocketId++;
                newPimp.pimpSocket   = make_shared<network::Socket>();

                utils::String pimpSocketName = pimpSocketPrefix + std::to_string(newPimp.pimpSocketId);
                cout << LOG_PREFIX << "Create socket with name: " << pimpSocketName << endl;
                newPimp.pimpSocket->create(pimpSocketName.c_str());

                newPimp.pimpFilePermissions = make_shared<psx::AccessControlList>(utils::String("/dev/shm/")
                                                                                        + pimpSocketName);

                // Add standard permisions
                newPimp.pimpFilePermissions->addPermissionEntry(ACL_USER_OBJ, Permission::kRead | Permission::kWrite);
                newPimp.pimpFilePermissions->addPermissionEntry(ACL_GROUP_OBJ, Permission::kNone);
                newPimp.pimpFilePermissions->addPermissionEntry(ACL_OTHER, Permission::kNone);

                // Add specific permissions
                newPimp.pimpFilePermissions->addPermissionEntry(ACL_USER, clientPermission->second, credentials.uid);

                ASSERT_TRUE(newPimp.pimpFilePermissions->writePermissionsToFile());

                sendBackPimpSocketId = newPimp.pimpSocketId;

                pimpMap.emplace(socketId, std::move(newPimp));
            }

            ASSERT_EQ(con.send(sendBackPimpSocketId), ReturnCode::kOk);

            clientCount--;
        }
    }
};

uint8_t T_LinuxUds_Daemon::currentPimpSocketId = 1;

TEST_F(T_LinuxUds_Daemon, LinuxUdsPIMPSocketBothProcessesCanReadWrite)
{
    SharedBarrier udsServerAvailable{"UdsServerAvailable", 3};
    SharedBarrier clientsConneted{"ClientsConneted", 3};
    SharedBarrier testFinished{"TestFinished", 3};

    UdsListener listener;
    ASSERT_TRUE(listener.createSocket(udsSocket, 0666));
    udsServerAvailable.wait();

    waitForClients(listener,
                   2,
                   {{9998, Permission::kRead | Permission::kWrite}, {9999, Permission::kRead | Permission::kWrite}});

    clientsConneted.wait();
    testFinished.wait();
}

TEST_F(T_LinuxUds_Daemon, LinuxUdsPIMPSocketProcessACannotReadWrite)
{
    SharedBarrier udsServerAvailable{"UdsServerAvailable", 3};
    SharedBarrier clientsConneted{"ClientsConneted", 3};
    SharedBarrier testFinished{"TestFinished", 3};

    UdsListener listener;
    ASSERT_TRUE(listener.createSocket(udsSocket, 0666));
    udsServerAvailable.wait();

    waitForClients(listener, 2, {{9998, Permission::kNone}, {9999, Permission::kRead | Permission::kWrite}});

    clientsConneted.wait();

    testFinished.wait();
}
