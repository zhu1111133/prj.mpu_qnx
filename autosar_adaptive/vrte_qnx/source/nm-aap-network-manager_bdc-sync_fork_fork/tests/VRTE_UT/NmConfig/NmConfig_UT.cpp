#include <NmConfig.h>
#include "Stubs/NmMachineCfg.h"
#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Return;
using namespace nm;

class CNmConfigTest : public testing::Test
{
public:
    CNmConfigTest()
    {
    }

    virtual void SetUp()
    {
    }
    virtual void TearDown()
    {
    }
};

TEST_F(CNmConfigTest, constructor_shallLoadConfigurationViaNmMachineCfgAndCreateNmMessage)
{
    CNmConfig nmConfig;

    EXPECT_EQ(nmConfig.m_nmChannelConfigs.size(), 2);
    EXPECT_EQ(nmConfig.m_nmChannelConfigs[0]->m_nmLocalAddress, "192.168.1.10");
    EXPECT_EQ(nmConfig.m_nmChannelConfigs[1]->m_nmLocalAddress, "192.168.1.11");

    EXPECT_EQ(nmConfig.m_nmPnStateMachineConfigs[0]->m_ident, "PN1");
    EXPECT_EQ(nmConfig.m_nmPnStateMachineConfigs[1]->m_ident, "PN2");
    EXPECT_EQ(nmConfig.m_nmPnStateMachineConfigs[2]->m_ident, "PN3");

    EXPECT_EQ(nmConfig.m_nmNetworkHandleConfigs[0]->m_serviceInstanceId, 1);
    EXPECT_EQ(nmConfig.m_nmNetworkHandleConfigs[1]->m_serviceInstanceId, 2);
    EXPECT_EQ(nmConfig.m_nmNetworkHandleConfigs[2]->m_serviceInstanceId, 3);
    EXPECT_EQ(nmConfig.m_nmNetworkHandleConfigs[3]->m_serviceInstanceId, 4);

    EXPECT_EQ(nmConfig.m_messages.size(), nmConfig.m_nmChannelConfigs.size());
    EXPECT_EQ(nmConfig.m_messages.count("192.168.1.10"), 1);
    EXPECT_EQ(nmConfig.m_messages.count("192.168.1.11"), 1);
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
