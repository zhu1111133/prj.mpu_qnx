#include "TestMacros.hpp"
#include "gtest/gtest.h"
#include "protobuf_client/PBClient.hpp"

namespace prd
{
namespace testing
{

TEST(PBClientTest, LcmClientNullptr)
{
    lcm::PBClient pb_client("unused");
    pb_client.start();
    EXPECT_FALSE(pb_client.Connected());
}



}
}