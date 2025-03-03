
#include <gtest/gtest.h>

#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <config_types.h>

#define private public
#include <NmConfigValidator.h>
#undef private

#include "jsonPathString.h"

using namespace ::testing;

using namespace nm;

class CNmConfigValidator_UT : public CNmConfigValidatorExt
{
public:
    CNmConfigValidator_UT() : CNmConfigValidatorExt()
    {
    }
};

class CNmConfigValidatorTest : public testing::Test
{
public:
    explicit CNmConfigValidatorTest() : m_configValidator()
    {
    }

	virtual void SetUp()
    {
    }

    virtual void TearDown()
    {
    }

    CNmConfigValidator_UT m_configValidator;

};

TEST_F(CNmConfigValidatorTest, checkValidation_int32_nmCbvPosition)
{
    bool result;
    const ara::core::String path = CS_CVB_POSITION_PATH;
    result = m_configValidator.checkValidation( path, (int32_t)0 );
    EXPECT_TRUE(result);
    result = m_configValidator.checkValidation( path, (int32_t)1 );
    EXPECT_TRUE(result);
    result = m_configValidator.checkValidation( path, (int32_t)CFG_OFF_HEX );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_int32_nmNidPosition)
{
    bool result;
    const ara::core::String path = CS_NID_POSITION_PATH;
    result = m_configValidator.checkValidation( path, (int32_t)0 );
    EXPECT_TRUE(result);
    result = m_configValidator.checkValidation( path, (int32_t)1 );
    EXPECT_TRUE(result);
    result = m_configValidator.checkValidation( path, (int32_t)CFG_OFF_HEX );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_int32_nmUserDataLength)
{
    bool result;
    const ara::core::String path = CS_USER_DATA_LENGTH_PATH;
    result = m_configValidator.checkValidation( path , (int32_t)0 );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_int32_nmNodeId)
{
    bool result;
    const ara::core::String path = CS_UDP_NODE_ID_PATH;
    result = m_configValidator.checkValidation( path , (int32_t)0 );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_int32_nmCbvPositionFail)
{
    bool result;
    const ara::core::String path = CS_CVB_POSITION_PATH;
    result = m_configValidator.checkValidation( path, (int32_t)2 );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_int32_nmNidPositionFail)
{
    bool result;
    const ara::core::String path = CS_NID_POSITION_PATH;
    result = m_configValidator.checkValidation( path, (int32_t)3 );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_int32_nmUserDataLengthFail)
{
    bool result;
    const ara::core::String path = CS_USER_DATA_LENGTH_PATH;
    result = m_configValidator.checkValidation( path , (int32_t)1 );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_int32_nmNodeIdFail)
{
    bool result;
    const ara::core::String path = CS_UDP_NODE_ID_PATH;
    result = m_configValidator.checkValidation( path , (int32_t)-1 );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_int32_Unexpected)
{
    bool result;
    const ara::core::String path = "a";
    result = m_configValidator.checkValidation( path , (int32_t)0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_uint32_serviceInstanceId)
{
    bool result;
    const ara::core::String path = CS_SERVICE_ID_PATH;
    result = m_configValidator.checkValidation( path, (uint32_t)0 );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_uint32_udpPort)
{
    bool result;
    const ara::core::String path = CS_UDP_PORT_PATH;
    result = m_configValidator.checkValidation( path, (uint32_t)0 );
    EXPECT_TRUE(result);
    result = m_configValidator.checkValidation( path, (uint32_t)65535 );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_uint32_nmImmediateNmTransmissions)
{
    bool result;
    const ara::core::String path = CS_IMMEDIATE_TRANSMISSIONS_PATH;
    result = m_configValidator.checkValidation( path, (uint32_t)1 );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_uint32_nmUserDataOffset)
{
    bool result;
    const ara::core::String path = CS_USER_DATA_OFFSET_PATH;
    result = m_configValidator.checkValidation( path, (uint32_t)0 );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_uint32_pncVectorLength)
{
    bool result;
    const ara::core::String path = CS_PNC_VECTOR_LENGTH_PATH;
    result = m_configValidator.checkValidation( path, (uint32_t)1 );
    EXPECT_TRUE(result);
    result = m_configValidator.checkValidation( path, (uint32_t)63 );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_uint32_pncVectorOffset)
{
    bool result;
    const ara::core::String path = CS_PNC_VECTOR_OFFSET_PATH;
    result = m_configValidator.checkValidation( path, (uint32_t)1 );
    EXPECT_TRUE(result);
    result = m_configValidator.checkValidation( path, (uint32_t)63 );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_uint32_pncIdentifier)
{
    bool result;
    const ara::core::String path = CS_PNC_IDENTIFIER_PATH;
    result = m_configValidator.checkValidation( path, (uint32_t)8 );
    EXPECT_TRUE(result);
    result = m_configValidator.checkValidation( path, (uint32_t)511 );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_uint32_udpPortFail)
{
    bool result;
    const ara::core::String path = CS_UDP_PORT_PATH;
    result = m_configValidator.checkValidation( path, (uint32_t)65536 );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_uint32_nmUserDataOffsetFail)
{
    bool result;
    const ara::core::String path = CS_USER_DATA_OFFSET_PATH;
    result = m_configValidator.checkValidation( path, (uint32_t)1 );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_uint32_pncVectorLengthFail)
{
    bool result;
    const ara::core::String path = CS_PNC_VECTOR_LENGTH_PATH;
    result = m_configValidator.checkValidation( path, (uint32_t)64 );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_uint32_pncVectorOffsetFail)
{
    bool result;
    const ara::core::String path = CS_PNC_VECTOR_OFFSET_PATH;
    result = m_configValidator.checkValidation( path, (uint32_t)64 );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_uint32_pncIdentifierFail)
{
    bool result;
    const ara::core::String path = CS_PNC_IDENTIFIER_PATH;
    result = m_configValidator.checkValidation( path, (uint32_t)7 );
    EXPECT_FALSE(result);
    result = m_configValidator.checkValidation( path, (uint32_t)512 );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_uint32_Unexpected)
{
    bool result;
    const ara::core::String path = "a";
    result = m_configValidator.checkValidation( path, (uint32_t)0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_double_pncPrepareSleepTimer)
{
    bool result;
    const ara::core::String path = CS_PREPARE_SLEEP_TIMER_PATH;
    result = m_configValidator.checkValidation( "pncPrepareSleepTimer", (double)1.0 );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_double_pnResetTimer)
{
    bool result;
    const ara::core::String path = CS_RESET_TIMER_PATH;
    result = m_configValidator.checkValidation( path, (double)1.0 );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_double_nmImmediateNmCycleTime)
{
    bool result;
    const ara::core::String path = CS_IMMEDIATE_CYCLE_TIME_PATH;
    result = m_configValidator.checkValidation( path, (double)1.0 );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_double_nmMsgCycleTime)
{
    bool result;
    const ara::core::String path = CS_MSG_CYC_TIME_PATH;
    result = m_configValidator.checkValidation( path, (double)1.0 );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_double_nmNetworkTimeout)
{
    bool result;
    const ara::core::String path = CS_NW_TIMEOUT_PATH;
    result = m_configValidator.checkValidation( path, (double)1.0 );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_double_nmRepeatMessageTime)
{
    bool result;
    const ara::core::String path = CS_REP_MSG_TIME_PATH;
    result = m_configValidator.checkValidation( path, (double)1.0 );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_double_nmWaitBusSleepTime)
{
    bool result;
    const ara::core::String path = CS_BUS_SLEEP_TIME_PATH;
    result = m_configValidator.checkValidation( path, (double)1.0 );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_double_nmMsgCycleOffset)
{
    bool result;
    const ara::core::String path = CS_COM_MSG_OFFSET_PATH;
    result = m_configValidator.checkValidation( path, (double)0 );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_double_pncPrepareSleepTimerFail)
{
    bool result;
    const ara::core::String path = CS_PREPARE_SLEEP_TIMER_PATH;
    result = m_configValidator.checkValidation( path, (double)-1.0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_double_pnResetTimerFail)
{
    bool result;
    const ara::core::String path = CS_RESET_TIMER_PATH;
    result = m_configValidator.checkValidation( path, (double)0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_double_nmImmediateNmCycleTimeFail)
{
    bool result;
    const ara::core::String path = CS_MSG_CYC_TIME_PATH;
    result = m_configValidator.checkValidation( path, (double)-0.1 );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_double_nmMsgCycleTimeFail)
{
    bool result;
    const ara::core::String path = CS_MSG_CYC_TIME_PATH;
    result = m_configValidator.checkValidation( path, (double)0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_double_nmNetworkTimeoutFail)
{
    bool result;
    const ara::core::String path = CS_NW_TIMEOUT_PATH;
    result = m_configValidator.checkValidation( path, (double)0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_double_nmRepeatMessageTimeFail)
{
    bool result;
    const ara::core::String path = CS_REP_MSG_TIME_PATH;
    result = m_configValidator.checkValidation( path, (double)0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_double_nmWaitBusSleepTimeFail)
{
    bool result;
    const ara::core::String path = CS_BUS_SLEEP_TIME_PATH;
    result = m_configValidator.checkValidation( path, (double)-1.0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_double_nmMsgCycleOffsetFail)
{
    bool result;
    const ara::core::String path = CS_COM_MSG_OFFSET_PATH;
    result = m_configValidator.checkValidation( path, (double)1 );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_double_Unexpected)
{
    bool result;
    const ara::core::String path = "a";
    result = m_configValidator.checkValidation( path, (double)0 );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_string)
{
    bool result;
    ara::core::Vector<std::pair<ara::core::String,ara::core::String>>  normalValues = { 
        { CS_IDENT_PATH, "a" },
        { CS_IPV4ADDR_PATH, "0.0.0.0" },
        { CS_IPV4ADDR_PATH, "101.102.103.104" },
        { CS_IPV4ADDR_PATH, "223.255.255.255" },
        { CS_IPV4MADDR_PATH, "224.0.0.0" },
        { CS_IPV4MADDR_PATH, "231.121.122.123" },
        { CS_COM_IPV4ADDR_PATH, "0.0.0.0" },
        { CS_COM_IPV4ADDR_PATH, "116.126.127.128" },
        { CS_COM_IPV4ADDR_PATH, "223.255.255.255" },
        { CS_PNC_MAPPING_IDENT_PATH, "a" },
        { CS_PNC_PHY_NW_END_IPV4ADDR_PATH, "0.0.0.0"},
        { CS_PNC_PHY_NW_END_IPV4ADDR_PATH, "116.126.127.128" },
        { CS_PNC_PHY_NW_END_IPV4ADDR_PATH, "223.255.255.255" }
    };

    for( auto& value : normalValues ) {
        result = m_configValidator.checkValidation( value.first, value.second );
        if( result == false ) {
            std::cout << "ERROR DETECT " << value.first << " , " << value.second << std::endl;
        }
        EXPECT_TRUE(result);
    }
}

TEST_F(CNmConfigValidatorTest, checkValidation_stringFail)
{
    bool result;
    ara::core::Vector<std::pair<ara::core::String,ara::core::String>>  errorValues = {
        { CS_IDENT_PATH, "" }, 
        { CS_IPV4ADDR_PATH, "234.0.0.0" },
        { CS_IPV4ADDR_PATH, "256.0.0.0" },
        { CS_IPV4ADDR_PATH, "0.256.0.0" },
        { CS_IPV4ADDR_PATH, "0.0.256.0" },
        { CS_IPV4ADDR_PATH, "0.0.0.256" },
        { CS_IPV4ADDR_PATH, "0.0.0.0.0" },
        { CS_IPV4ADDR_PATH, "a.0.0.0" },
        { CS_IPV4ADDR_PATH, "" },
        { CS_IPV4MADDR_PATH, "223.0.0.0" },
        { CS_IPV4MADDR_PATH, "256.0.0.0" },
        { CS_IPV4MADDR_PATH, "224.256.0.0" },
        { CS_IPV4MADDR_PATH, "224.0.256.0" },
        { CS_IPV4MADDR_PATH, "224.0.0.256" },
        { CS_IPV4MADDR_PATH, "224.0.0.0.0" },
        { CS_IPV4MADDR_PATH, "240.0.0.0.0" },
        { CS_IPV4MADDR_PATH, "a.0.0.0" },
        { CS_COM_IPV4ADDR_PATH, "234.0.0.0" },
        { CS_COM_IPV4ADDR_PATH, "256.0.0.0" },
        { CS_COM_IPV4ADDR_PATH, "0.256.0.0" },
        { CS_COM_IPV4ADDR_PATH, "0.0.256.0" },
        { CS_COM_IPV4ADDR_PATH, "0.0.0.256" },
        { CS_COM_IPV4ADDR_PATH, "0,0.0.0.0" },
        { CS_COM_IPV4ADDR_PATH, "a.0.0.0" },
        { "a", "0.0.0.0" },
        { CS_PNC_PHY_NW_END_IPV4ADDR_PATH, "234.0.0.0"},
        { CS_PNC_PHY_NW_END_IPV4ADDR_PATH, "256.0.0.0" },
        { CS_PNC_PHY_NW_END_IPV4ADDR_PATH, "0.256.0.0" },
        { CS_PNC_PHY_NW_END_IPV4ADDR_PATH, "0.0.256.0" },
        { CS_PNC_PHY_NW_END_IPV4ADDR_PATH, "0.0.0.256" },
        { CS_PNC_PHY_NW_END_IPV4ADDR_PATH, "0.0.0.0.0" },
        { CS_PNC_PHY_NW_END_IPV4ADDR_PATH, "a.0.0.0" }
    };

    for( auto& value : errorValues ) {
        result = m_configValidator.checkValidation( value.first, value.second );
        if( result == true ) {
            std::cout << "ERROR DETECT " << value.first << " , " << value.second << std::endl;
        }
        EXPECT_FALSE(result);
    }
}

TEST_F(CNmConfigValidatorTest, checkValidation_bool_nmPncParticipation)
{
    bool result;
    const ara::core::String path = CS_PARTICIPATION_PATH;
    result = m_configValidator.checkValidation( path, false );
    EXPECT_TRUE(result);
    result = m_configValidator.checkValidation( path, true );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_bool_allNmMessagesKeepAwake)
{
    bool result;
    const ara::core::String path = CS_MSG_KEEP_AWAKE_PATH;
    result = m_configValidator.checkValidation( path, false );
    EXPECT_TRUE(result);
    result = m_configValidator.checkValidation( path, true );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_bool_nmPnHandleMultipleNetworkRequests)
{
    bool result;
    const ara::core::String path = CS_MULTIPLE_NETWORK_REQUESTS_PATH;
    result = m_configValidator.checkValidation( path, false );
    EXPECT_TRUE(result);
    result = m_configValidator.checkValidation( path, true );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_bool_Unexpected)
{
    bool result;
    result = m_configValidator.checkValidation( "a", true );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_obj_Normal)
{
    struct CMachineDesignConfig               MachineDesginCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesginCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesginCfg.m_pnResetTimer = 3.0;
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = 1;
    udpNmClusterArray.back().m_nmMsgCycleTime = 1.0;
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.0;
    udpNmClusterArray.back().m_nmRepeatMessageTime = 10;
    udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset = 0;
    nmInstantiationArray.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.back().m_ident = "ID1";
    mappingCfgArray.emplace_back();
    mappingCfgArray.back().m_ident = "ID1";
    mappingCfgArray.back().m_physicalChannelList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.1.11";
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.1.12";
    result = m_configValidator.checkValidation( MachineDesginCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_obj_CnNormal)
{
    struct CMachineDesignConfig               MachineDesginCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesginCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesginCfg.m_pnResetTimer = 3.0;
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = false;
    udpNmClusterArray.back().m_nmCbvPosition = CFG_OFF_HEX;
    udpNmClusterArray.back().m_nmNidPosition = 1;
    udpNmClusterArray.back().m_nmMsgCycleTime = 1.0;
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.0;
    udpNmClusterArray.back().m_nmRepeatMessageTime = 10;
    udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset = 0;
    nmInstantiationArray.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.back().m_ident = "ID1";
    mappingCfgArray.emplace_back();
    mappingCfgArray.back().m_ident = "ID1";
    mappingCfgArray.back().m_physicalChannelList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.1.11";
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.1.12";
    result = m_configValidator.checkValidation( MachineDesginCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_obj_CbvUndefFail)
{
    struct CMachineDesignConfig               MachineDesginCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;   // Verification target
    udpNmClusterArray.back().m_nmCbvPosition = CFG_OFF_HEX; // Verification target
    result = m_configValidator.checkValidation( MachineDesginCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_obj_VOffCbvFail)
{
    struct CMachineDesignConfig               MachineDesginCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    systemCfg.m_pncVectorOffset = 2;                        // Verification target
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;   // Verification target
    udpNmClusterArray.back().m_nmCbvPosition = 2;           // Verification target
    result = m_configValidator.checkValidation( MachineDesginCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_obj_VOffNidFail)
{
    struct CMachineDesignConfig               MachineDesginCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    systemCfg.m_pncVectorOffset = 2;                        // Verification target
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;   // Verification target
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = 2;           // Verification target
    result = m_configValidator.checkValidation( MachineDesginCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_obj_CbvEqNidFail)
{
    struct CMachineDesignConfig               MachineDesginCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesginCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesginCfg.m_pnResetTimer = 3.0;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;
    udpNmClusterArray.back().m_nmCbvPosition = 0;           // Verification target
    udpNmClusterArray.back().m_nmNidPosition = 0;           // Verification target
    udpNmClusterArray.back().m_nmMsgCycleTime = 1.0;
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.0;
    mappingCfgArray.emplace_back();
    result = m_configValidator.checkValidation( MachineDesginCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_obj_NidEqOFF)
{
    struct CMachineDesignConfig               MachineDesginCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesginCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesginCfg.m_pnResetTimer = 3.0;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = CFG_OFF_HEX;     // Verification target
    udpNmClusterArray.back().m_nmMsgCycleTime = 1.0;
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.0;
    mappingCfgArray.emplace_back();
    result = m_configValidator.checkValidation( MachineDesginCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_obj_RstTimLessThanEqCycTimFail)
{
    struct CMachineDesignConfig               MachineDesginCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesginCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesginCfg.m_pnResetTimer = 3.0;                  // Verification target
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = 1;
    udpNmClusterArray.back().m_nmMsgCycleTime = 3.0;        // Verification target
    result = m_configValidator.checkValidation( MachineDesginCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_obj_SlpTimPulusRstTimIsTimeoutOrMoreFail)
{
    struct CMachineDesignConfig               MachineDesginCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesginCfg.m_pncPrepareSleepTimer = 3.0;      // Verification target
    MachineDesginCfg.m_pnResetTimer = 3.0;              // Verification target
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = 1;
    udpNmClusterArray.back().m_nmMsgCycleTime = 2.0;
    udpNmClusterArray.back().m_nmNetworkTimeout = 6.0;  // Verification target
    result = m_configValidator.checkValidation( MachineDesginCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_obj_mappingCfgEmptyFail)
{
    struct CMachineDesignConfig               MachineDesginCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesginCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesginCfg.m_pnResetTimer = 3.0;
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = 1;
    udpNmClusterArray.back().m_nmMsgCycleTime = 1.0;
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.0;
    udpNmClusterArray.back().m_nmRepeatMessageTime = 10;
    udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset = 0;
    nmInstantiationArray.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.back().m_ident = "ID1";
    result = m_configValidator.checkValidation( MachineDesginCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_obj_Normal_messageEmptyFail)
{
    struct CMachineDesignConfig               MachineDesginCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesginCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesginCfg.m_pnResetTimer = 3.0;
    systemCfg.m_pncVectorLength = 0;                            // Verification target
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = false;
    udpNmClusterArray.back().m_nmCbvPosition = CFG_OFF_HEX;     // Verification target
    udpNmClusterArray.back().m_nmNidPosition = CFG_OFF_HEX;     // Verification target
    udpNmClusterArray.back().m_nmMsgCycleTime = 1.0;
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.0;
    udpNmClusterArray.back().m_nmRepeatMessageTime = 10;
    udpNmClusterArray.back().m_nmUserDataLength = 0;            // Verification target
    udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset = 0;
    nmInstantiationArray.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.back().m_ident = "ID1";
    mappingCfgArray.emplace_back();
    result = m_configValidator.checkValidation( MachineDesginCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_obj_CnNormal_messageEmptyFail)
{
    struct CMachineDesignConfig               MachineDesginCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesginCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesginCfg.m_pnResetTimer = 3.0;
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = false;      // Verification target
    udpNmClusterArray.back().m_nmCbvPosition = CFG_OFF_HEX;     // Verification target
    udpNmClusterArray.back().m_nmNidPosition = CFG_OFF_HEX;     // Verification target
    udpNmClusterArray.back().m_nmMsgCycleTime = 1.0;
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.0;
    udpNmClusterArray.back().m_nmRepeatMessageTime = 10;
    udpNmClusterArray.back().m_nmUserDataLength = 0;            // Verification target
    udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset = 0;
    nmInstantiationArray.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.back().m_ident = "ID1";
    mappingCfgArray.emplace_back();
    result = m_configValidator.checkValidation( MachineDesginCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_obj_TimoutLessThanEqCycTimFail)
{
    struct CMachineDesignConfig               MachineDesginCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesginCfg.m_pncPrepareSleepTimer = -2.0;             // Normal=3.0
    MachineDesginCfg.m_pnResetTimer = 8.0;                      // Normal=3.0
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = 1;
    udpNmClusterArray.back().m_nmMsgCycleTime = 7.0;            // Verification target (Normal=1.0)
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.0;          // Verification target 
    udpNmClusterArray.back().m_nmUserDataLength = 0;
    udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset = 0;
    nmInstantiationArray.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.back().m_ident = "ID1";
    mappingCfgArray.emplace_back();
    result = m_configValidator.checkValidation( MachineDesginCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_obj_TimoutCycTimNotIntegerMultipleFail)
{
    struct CMachineDesignConfig               MachineDesginCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesginCfg.m_pncPrepareSleepTimer = -2.0;             // Normal=3.0
    MachineDesginCfg.m_pnResetTimer = 8.0;                      // Normal=3.0
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = 1;
    udpNmClusterArray.back().m_nmMsgCycleTime = 7.0;            // Verification target (Normal=1.0)
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.1;          // Verification target (Normal=7.0)
    udpNmClusterArray.back().m_nmUserDataLength = 0;
    udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset = 0;
    nmInstantiationArray.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.back().m_ident = "ID1";
    mappingCfgArray.emplace_back();
    result = m_configValidator.checkValidation( MachineDesginCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}


TEST_F(CNmConfigValidatorTest, checkValidation_obj_RptMsgTimCycTimNotIntegerMultipleFail)
{
    struct CMachineDesignConfig               MachineDesginCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesginCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesginCfg.m_pnResetTimer = 3.0;
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = false;
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = 1;
    udpNmClusterArray.back().m_nmMsgCycleTime = 2.0;            // Verification target (Normal=10)
    udpNmClusterArray.back().m_nmNetworkTimeout = 8.0;
    udpNmClusterArray.back().m_nmRepeatMessageTime = 9.0;       // Verification target (Normal=1.0)
    result = m_configValidator.checkValidation( MachineDesginCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_obj_CycTimLessThanEqCycOffFail)
{
    struct CMachineDesignConfig               MachineDesginCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesginCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesginCfg.m_pnResetTimer = 3.0;
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = 1;
    udpNmClusterArray.back().m_nmMsgCycleTime = 1.0;            // Verification target
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.0;
    udpNmClusterArray.back().m_nmRepeatMessageTime = 10;
    udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset = 1.0; // Verification target (Normal=0)
    nmInstantiationArray.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.back().m_ident = "ID1";
    mappingCfgArray.emplace_back();
    mappingCfgArray.back().m_ident = "ID1";
    mappingCfgArray.back().m_physicalChannelList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.1.11";
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.1.12";
    result = m_configValidator.checkValidation( MachineDesginCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_obj_NetWorkHandle)
{
    struct CMachineDesignConfig               MachineDesginCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesginCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesginCfg.m_pnResetTimer = 3.0;
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = 1;
    udpNmClusterArray.back().m_nmMsgCycleTime = 1.0;
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.0;
    udpNmClusterArray.back().m_nmRepeatMessageTime = 10;
    udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset = 0;
    nmInstantiationArray.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.back().m_ident = "ID1";
    nmInstantiationArray.back().m_vlanList.emplace_back();
    nmInstantiationArray.back().m_vlanList.back().m_ipv4Address = "192.168.2.14";
    mappingCfgArray.emplace_back();
    mappingCfgArray.back().m_ident = "ID0";
    mappingCfgArray.back().m_physicalChannelList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.0.11";
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.0.12";
    mappingCfgArray.emplace_back();
    mappingCfgArray.back().m_ident = "ID1";
    mappingCfgArray.back().m_physicalChannelList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.2.11";
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.2.12";
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.2.13";
    result = m_configValidator.checkValidation( MachineDesginCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_TRUE(result);
}

TEST_F(CNmConfigValidatorTest, checkValidation_obj_NetWorkHandleFail)
{
    struct CMachineDesignConfig               MachineDesginCfg;
    ara::core::Vector<CNmInstantiationConfig> nmInstantiationArray;
    ara::core::Vector<CUdpNmClusterConfig>    udpNmClusterArray;
    struct CSystemConfig                      systemCfg;
    ara::core::Vector<CPncMappingConfig>      mappingCfgArray;
    bool result;
    
    MachineDesginCfg.m_pncPrepareSleepTimer = 3.0;
    MachineDesginCfg.m_pnResetTimer = 3.0;
    systemCfg.m_pncVectorLength = 6;
    systemCfg.m_pncVectorOffset = 2;
    udpNmClusterArray.emplace_back();
    udpNmClusterArray.back().m_nmPncParticipation = true;
    udpNmClusterArray.back().m_nmCbvPosition = 0;
    udpNmClusterArray.back().m_nmNidPosition = 1;
    udpNmClusterArray.back().m_nmMsgCycleTime = 1.0;
    udpNmClusterArray.back().m_nmNetworkTimeout = 7.0;
    udpNmClusterArray.back().m_nmRepeatMessageTime = 10;
    udpNmClusterArray.back().m_udpNmNodeList.emplace_back();
    udpNmClusterArray.back().m_udpNmNodeList.back().m_nmMsgCycleOffset = 0;
    nmInstantiationArray.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.emplace_back();
    nmInstantiationArray.back().m_partialNetworkList.back().m_ident = "ID1";
    nmInstantiationArray.back().m_vlanList.emplace_back();
    nmInstantiationArray.back().m_vlanList.back().m_ipv4Address = "192.168.2.13";
    mappingCfgArray.emplace_back();
    mappingCfgArray.back().m_ident = "ID0";
    mappingCfgArray.back().m_physicalChannelList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.0.11";
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.0.12";
    mappingCfgArray.emplace_back();
    mappingCfgArray.back().m_ident = "ID1";
    mappingCfgArray.back().m_physicalChannelList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.2.11";
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.2.12";
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.emplace_back();
    mappingCfgArray.back().m_physicalChannelList.back().m_networkEndpointList.back().m_ipv4Address = "192.168.2.13";
    result = m_configValidator.checkValidation( MachineDesginCfg,
                                                nmInstantiationArray,
                                                udpNmClusterArray,
                                                systemCfg,
                                                mappingCfgArray );
    EXPECT_FALSE(result);
}

int main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

