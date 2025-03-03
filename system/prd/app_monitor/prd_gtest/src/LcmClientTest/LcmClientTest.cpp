#include "TestMacros.hpp"
#include "gtest/gtest.h"
#include "lcm_client/LcmClient.hpp"
#include "mocks/Mock_ILcmClient.hpp"
#include "mocks/MockPowerModeReceiver.hpp"

#define private public
#define protected public
#include "factory/PowerModeReceiver.hpp"
#include "lcm_client/LcmClientCb.hpp"
#include "signal_client/SignalClient.hpp"

using ::testing::NiceMock;

namespace prd
{
namespace testing
{

TEST(LcmClientTest, Start)
{
    NiceMock<Mock_ILcmClient> iLcmclient;
    std::unique_ptr<lcm::PowerModeReceiver> pm_client{lcm::PowerModeReceiver::Create()};
    lcm::LcmClient client(*pm_client, new lcm::LcmClientCb(iLcmclient));
    client.start();
    client.connected();
    std::string name("vehicleservice");

    client.do_socreset(name);

    client.cancel();
    client.join();

}

TEST(LcmClientTest, lifecycle)
{
    NiceMock<Mock_ILcmClient> iLcmclient;
    std::unique_ptr<lcm::PowerModeReceiver> pm_client{lcm::PowerModeReceiver::Create()};
    lcm::LcmClient client(*pm_client, new lcm::LcmClientCb(iLcmclient));
    client.start();
    client.cancel();
    client.join();

}

}
}
