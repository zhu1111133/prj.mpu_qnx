#include "common.hpp"
#include "pipc/linux/UdsConnection.hpp"
#include "pipc/network/Socket.hpp"

#include "gtest/gtest.h"

using namespace std;
using namespace pipc;
using namespace lnx;

#define LOG_PREFIX "PROCESS_A: "

class T_LinuxUds_Client : public testing::Test
{
public:
    ~T_LinuxUds_Client()
    {
        EXPECT_EQ(seteuid(getuid()), 0);
    }

    void connectPimpSocket(bool connectStatus)
    {
        // Simulate different user
        ASSERT_EQ(seteuid(9998), 0);

        UdsConnection con;

        ASSERT_EQ(con.connect(udsSocket), ReturnCode::kOk);

        ASSERT_EQ(con.send(socketId), ReturnCode::kOk);

        uint8_t pimpSocketId = 0;
        ASSERT_TRUE(con.recv(pimpSocketId));

        cout << LOG_PREFIX << "Create pimp socket with id: " << static_cast<int>(pimpSocketId) << endl;

        utils::String pimpSocketName = pimpSocketPrefix + std::to_string(pimpSocketId);
        cout << LOG_PREFIX << "Client: connect socket with name: " << pimpSocketName << endl;
        EXPECT_EQ(m_pimpSocket.connect(pimpSocketName.c_str()) == ReturnCode::kOk, connectStatus);
    }

    network::Socket m_pimpSocket;
};

TEST_F(T_LinuxUds_Client, LinuxUdsPIMPSocketBothProcessesCanReadWrite)
{
    SharedBarrier udsServerAvailable{"UdsServerAvailable", 3};
    SharedBarrier clientsConneted{"ClientsConneted", 3};
    SharedBarrier testFinished{"TestFinished", 3};

    udsServerAvailable.wait();

    connectPimpSocket(true);

    clientsConneted.wait();

    int nrMessages = numberOfPimpMessages;
    while (nrMessages > 0)
    {
        uint64_t receiveValue = 0;
        m_pimpSocket.wait();
        EXPECT_EQ(m_pimpSocket.tryReceive(receiveValue), ReturnCode::kOk);
        cout << ": Received value : " << receiveValue << endl;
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

    connectPimpSocket(false);

    clientsConneted.wait();

    testFinished.wait();
}
