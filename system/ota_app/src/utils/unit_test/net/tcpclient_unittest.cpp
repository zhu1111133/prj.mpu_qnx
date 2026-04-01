#include "gtest/gtest.h"
#include "tcpclient.hpp"

using namespace bosch::bsw;
using namespace bosch::bsw::swupdate::net;

void TcpClient::startConnect(const String&, UInt16, FLoat, UInt16) {}

namespace {

class ConcreteTcpClient : public TcpClient {
public:
    bool connectCalled = false;
    void startConnect(const String&, UInt16, FLoat, UInt16) override
    {
        connectCalled = true;
    }
};

}  // namespace

TEST(TcpClientTest, DerivedClassCanOverrideStartConnect)
{
    ConcreteTcpClient client;
    client.startConnect("127.0.0.1", 8080, 5.0, 0);
    EXPECT_TRUE(client.connectCalled);
}

TEST(TcpClientTest, BaseClassConstructionAndDestructionDoNotCrash)
{
    auto client = std::make_unique<ConcreteTcpClient>();
    EXPECT_NE(client, nullptr);
    client.reset();
}
