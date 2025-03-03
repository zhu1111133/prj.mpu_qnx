#include <UdpInterface.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
using ::testing::_;
using namespace nm;

int socket_return = 0;
int count = 0;

class CUdpInterfaceTest : public testing::Test
{
public:
    CUdpInterfaceTest()
        : cfg{1}                // nmNodeId
    {
    }
    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }

    CNmChannelConfig cfg;
    int result;
};

TEST_F(CUdpInterfaceTest, socket_unsuccessClose)
{
    socket_return = -7;
    CUdpInterface udp_interface(cfg);
    udp_interface.~CUdpInterface();
    EXPECT_EQ(errno, 8); // unsuccessClose
}

TEST_F(CUdpInterfaceTest, socket_unsuccessfulCreationOfEndpoint)
{
    socket_return = -1;
    CUdpInterface udp_interface(cfg);
    EXPECT_EQ(errno, 1); // unsuccessfulSocketCreation
}

TEST_F(CUdpInterfaceTest, socket_successfulCreationOfEndpoint)
{
    socket_return = 1;
    CUdpInterface udp_interface(cfg);
    EXPECT_EQ(errno, 0); // successfulSocketCreation
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
