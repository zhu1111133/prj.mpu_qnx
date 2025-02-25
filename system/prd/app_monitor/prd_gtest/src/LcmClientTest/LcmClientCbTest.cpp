#include "TestMacros.hpp"
#include "gtest/gtest.h"
#include "lcm_client/LcmClientCb.hpp"
#include "mocks/Mock_ILcmClient.hpp"

namespace prd
{
namespace testing
{

TEST(T_LcmClient,onShutdown)
{
    Mock_ILcmClient iLcmclient;
    lcm::LcmClientCb client(iLcmclient);
    client.onshutdown_prepare();
    client.onshutdown();
}

TEST(T_LcmClient,onSuspending)
{
    Mock_ILcmClient iLcmclient;
    lcm::LcmClientCb client(iLcmclient);
    client.onsuspending();
}

TEST(T_LcmClient,Resuming)
{
    Mock_ILcmClient iLcmclient;
    lcm::LcmClientCb client(iLcmclient);
    client.onresuming();
}

}
}
