
#include <gtest/gtest.h>

#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <config_types.h>
#define private public
#include <NmConfigDefaultValueProvider.h>
#undef private
#include "jsonPathString.h"

using namespace ::testing;

using namespace nm;

class CNmConfigDefaultValueProvider_UT : public CNmConfigDefaultValueProvider
{
public:
    CNmConfigDefaultValueProvider_UT() : CNmConfigDefaultValueProvider()
    {
    }
};

class CNmConfigDefaultValueProviderTest : public testing::Test
{
public:
    explicit CNmConfigDefaultValueProviderTest() : m_cfgDefValProvider()
    {
    }

	virtual void SetUp()
    {
    }

    virtual void TearDown()
    {
    }

    CNmConfigDefaultValueProvider_UT m_cfgDefValProvider;
};

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_int32_nmCbvPosition)
{
    int32_t value;
    bool    result;
    const ara::core::String path = CS_CVB_POSITION_PATH;
    // Normal int32 UdpNmCluster.nmCbvPosition
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_TRUE(result);
    EXPECT_EQ( value, 0 );
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_int32_nmNidPosition)
{
    int32_t value;
    bool    result;
    const ara::core::String path = CS_NID_POSITION_PATH;
    // Normal int32 UdpNmCluster.nmNidPosition
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_TRUE(result);
    EXPECT_EQ( value, 1 );
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_int32_nmUserDataLength)
{
    int32_t value;
    bool    result;
    const ara::core::String path = CS_USER_DATA_LENGTH_PATH;
    // Normal int32 UdpNmCluster.nmUserDataLength
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_TRUE(result);
    EXPECT_EQ( value, 0 );
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_int32_undefined_name_fail)
{
    int32_t value;
    bool    result;
    const ara::core::String path = "aaa";
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_uint32_nmImmediateNmTransmissions)
{
    uint32_t value;
    bool     result;
    const ara::core::String path = CS_IMMEDIATE_TRANSMISSIONS_PATH;
    // Normal uint32 UdpNmCluster.nmImmediateNmTransmissions
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_TRUE(result);
    EXPECT_EQ( value, (uint32_t)0 );
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_uint32_nmUserDataOffset)
{
    uint32_t value;
    bool     result;
    const ara::core::String path = CS_USER_DATA_OFFSET_PATH;
    // Normal uint32 UdpNmCluster.nmUserDataOffset
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_TRUE(result);
    EXPECT_EQ( value, (uint32_t)0 );
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_uint32_pncVectorLength)
{
    uint32_t value;
    bool     result;
    const ara::core::String path = CS_PNC_VECTOR_LENGTH_PATH;
    // Normal uint32 pncVectorLength
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_TRUE(result);
    EXPECT_EQ( value, (uint32_t)0 );
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_uint32_pncVectorOffset)
{
    uint32_t value;
    bool     result;
    const ara::core::String path = CS_PNC_VECTOR_OFFSET_PATH;
    // Normal uint32 pncVectorOffset
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_TRUE(result);
    EXPECT_EQ( value, (uint32_t)0 );
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_uint32_undefined_name_fail)
{
    uint32_t value;
    bool     result;
    const ara::core::String path = "aaa";
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_double_pncPrepareSleepTimer)
{
    double value;
    bool   result;
    const ara::core::String path = CS_PREPARE_SLEEP_TIMER_PATH;
    // Normal double pncPrepareSleepTimer
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_TRUE(result);
    EXPECT_EQ( value, 0.0 );
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_double_pnResetTimer)
{
    double value;
    bool   result;
    const ara::core::String path = CS_RESET_TIMER_PATH;
    // Normal double pnResetTimer
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_TRUE(result);
    EXPECT_EQ( value, 0.0 );
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_double_nmImmediateNmCycleTime)
{
    double value;
    bool   result;
    const ara::core::String path = CS_IMMEDIATE_CYCLE_TIME_PATH;
    // Normal double UdpNmCluster.nmImmediateNmCycleTime
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_TRUE(result);
    EXPECT_EQ( value, 0.0 );
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_double_nmMsgCycleTime)
{
    double value;
    bool   result;
    const ara::core::String path = CS_MSG_CYC_TIME_PATH;
    // Normal double UdpNmCluster.nmMsgCycleTime
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_TRUE(result);
    EXPECT_EQ( value, 1.0 );
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_double_nmNetworkTimeout)
{
    double value;
    bool   result;
    const ara::core::String path = CS_NW_TIMEOUT_PATH;
    // Normal double UdpNmCluster.nmNetworkTimeout
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_TRUE(result);
    EXPECT_EQ( value, 2.0 );
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_double_nmRepeatMessageTime)
{
    double value;
    bool   result;
    const ara::core::String path = CS_REP_MSG_TIME_PATH;
    // Normal double UdpNmCluster.nmRepeatMessageTime
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_TRUE(result);
    EXPECT_EQ( value, 1.0 );
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_double_nmWaitBusSleepTime)
{
    double value;
    bool   result;
    const ara::core::String path = CS_BUS_SLEEP_TIME_PATH;
    // Normal double UdpNmCluster.nmWaitBusSleepTime
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_TRUE(result);
    EXPECT_EQ( value, 1.0 );
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_double_nmMsgCycleOffset)
{
    double value;
    bool   result;
    const ara::core::String path = CS_COM_MSG_OFFSET_PATH;
    // Normal double UdpNmCluster.UdpNmNode.nmMsgCycleOffset
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_TRUE(result);
    EXPECT_EQ( value, 0.0 );
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_double_undefined_name_fail)
{
    double value;
    bool   result;
    const ara::core::String path = "aaa";
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_bool_nmPncParticipation)
{
    bool value;
    bool result;
    const ara::core::String path = CS_PARTICIPATION_PATH;
    // Normal bool UdpNmCluster.nmPncParticipation
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_TRUE(result);
    EXPECT_FALSE( value );
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_bool_allNmMessagesKeepAwake)
{
    bool value;
    bool result;
    const ara::core::String path = CS_MSG_KEEP_AWAKE_PATH;
    // Normal bool UdpNmCluster.UdpNmNode.allNmMessagesKeepAwake
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_TRUE(result);
    EXPECT_FALSE( value );
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_bool_undefined_name_fail)
{
    bool value;
    bool result;
    const ara::core::String path = "aaa";
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_string_pseudo_data)
{
    // m_defalutValueStringMap is empty, so pseudo data is set
    const ara::core::String path = "pseudoName";
    const ara::core::String default_value = "defaultString";
    m_cfgDefValProvider.m_defalutValueStringMap[path] = default_value;
    ara::core::String value;
    bool result;
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_TRUE(result);
    EXPECT_EQ( value, default_value );
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_string_undefined_name_fail)
{
    const ara::core::String path = "pseudoName";
    ara::core::String value;
    bool result;
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigDefaultValueProviderTest, getDefaultValue_bool_nmPnHandleMultipleNetworkRequests)
{
    bool value;
    bool result;
    const ara::core::String path = CS_MULTIPLE_NETWORK_REQUESTS_PATH;
    // Normal bool UdpNmCluster.UdpNmNode.nmPnHandleMultipleNetworkRequests
    result = m_cfgDefValProvider.getDefaultValue( path, value );
    EXPECT_TRUE(result);
    EXPECT_FALSE( value );
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

