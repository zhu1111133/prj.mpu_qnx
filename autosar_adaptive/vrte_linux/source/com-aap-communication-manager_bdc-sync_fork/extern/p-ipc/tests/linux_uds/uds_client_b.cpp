#include "common.hpp"
#include "pipc/linux/UdsConnection.hpp"
#include "pipc/network/Socket.hpp"

#include "gtest/gtest.h"

using namespace std;
using namespace pipc;
using namespace lnx;

#define LOG_PREFIX "PROCESS_B: "

class T_LinuxUds_Client : public testing::Test
{
public:
    ~T_LinuxUds_Client()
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

        cout << LOG_PREFIX << "Create pimp socket with id: " << static_cast<int>(pimpSocketId) << endl;

        utils::String pimpSocketName = pimpSocketPrefix + std::to_string(pimpSocketId);
        cout << LOG_PREFIX << "Client: connect socket with name: " << pimpSocketName << endl;
        ASSERT_TRUE(m_pimpSocket.connect(pimpSocketName.c_str(), pimp::ConnectionMode::kCrossover) == ReturnCode::kOk);
    }

    network::Socket m_pimpSocket;
};

TEST_F(T_LinuxUds_Client, LinuxUdsPIMPSocketBothProcessesCanReadWrite)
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

TEST_F(T_LinuxUds_Client, LinuxUdsPIMPSocketProcessACannotReadWrite)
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
