//! @copyright 2020-2023 ETAS GmbH. All rights reserved.

#include <DmConfig_generated.h>
#include <dia_ConfigParserVrteJson.h>
#include <dia_CommChannelDoIP.h>
#include <dia_ConfigurationItemData.h>
#include "gtest/gtest.h"
#include <iostream>
#include <ctime>
#include <string>
#include <fstream>
#include <vector>

using ::testing::_;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::SetArrayArgument;

#define CONFIG_FILE_PATH            "../ConfigParserVrteJsonConfigUT.bin"
#define CONFIG_FILE_PATH_NO_CHILD   "../ConfigParserVrteJsonConfigNoChildUT.bin"

// Mock implementation for file 'dia_PropertyManager.h' from folder 'dia_ConfigParserVrteJson_UT\mocks'
namespace dia {

namespace props {

tDiaResult setProperty( uint32_t, uint8_t )
{
   return dia::DIA_SUCCESS;
}

} // namespace props

} // namespace dia

namespace dia {

/*
 * Test Cases
 */

///<dt>Description</dt><dd>Test of public method getDMConfigFilePath.</dd>
///<dt>Expected result</dt><dd>Return string that was passed to the Constructor.</dd>
TEST( ConfigParserVrteJson, getDMConfigFilePath )
{
   std::string configFilePath = "myTestPath";

   std::unique_ptr<ConfigParserVrteJson> l_pConfigParserVrteJson1 =
      std::make_unique<ConfigParserVrteJson>( "MyConfigParserVrteJson1", configFilePath );

   ASSERT_NE( nullptr, l_pConfigParserVrteJson1 );
   EXPECT_EQ( configFilePath, l_pConfigParserVrteJson1->getDMConfigFilePath() );

   configFilePath = "";

   std::unique_ptr<ConfigParserVrteJson> l_pConfigParserVrteJson2 =
      std::make_unique<ConfigParserVrteJson>( "MyConfigParserVrteJson2", configFilePath );

   ASSERT_NE( nullptr, l_pConfigParserVrteJson2 );
   EXPECT_EQ( configFilePath, l_pConfigParserVrteJson2->getDMConfigFilePath() );

   configFilePath = ".\\TestConfigFiles";

   std::unique_ptr<ConfigParserVrteJson> l_pConfigParserVrteJson3 =
      std::make_unique<ConfigParserVrteJson>( "MyConfigParserVrteJson3", configFilePath );

   ASSERT_NE( nullptr, l_pConfigParserVrteJson3 );
   EXPECT_EQ( configFilePath, l_pConfigParserVrteJson3->getDMConfigFilePath() );
}

///<dt>Description</dt><dd>Test successfull execution of public method parseConfiguration.</dd>
///<dt>Expected result</dt><dd>Return valid pointer and call SetAttributeById with the correct arguments.</dd>
TEST( ConfigParserVrteJson, parseConfiguration )
{
   std::unique_ptr<ukernel::Configuration> configuration;

   dia::ukernel::ConfigurationItemData::initStaticMembers();

   std::unique_ptr<ConfigParserVrteJson> l_pConfigParserVrteJson =
      std::make_unique<ConfigParserVrteJson>( "MyConfigParserVrteJson", CONFIG_FILE_PATH );

   ASSERT_NE( nullptr, l_pConfigParserVrteJson );
   EXPECT_EQ( DIA_SUCCESS, l_pConfigParserVrteJson->parseConfiguration( configuration ) );
   ASSERT_NE( nullptr, configuration );

   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_busNumberEthernet, 0U );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_routeNumberLocal, 0U );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_servRouteNumber, 0U );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_routeNumberCallCnt, 4U );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_servBusNumber, 0U );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_busNumberCallCnt, 3U );

   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_doIpProtocolVersion, 255U );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_doIpProtocolVersionInv, 0U );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_doIpSaLocal, 1863U );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_port, 13400U );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_servNumEchoBytesDiagAckNack, 0U );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_numEchoBytesDiagAckNackCallCnt, 1U );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_servTesterSa, 0x767U );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_testerSaCallCnt, 2U );

   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_trgtSaCallCnt, 6U );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_servTrgtRouting, 0xE400U );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_trgtRoutingCallCnt, 3U );

   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_tcpBuffSize, 131072 );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_tcpBuffSizeCallCnt, 1U );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_tcpMaxReqSize, 1048596 );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_tcpMaxReqSizeCallCnt, 1U );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_udpBuffSize, 128 );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_udpBuffSizeCallCnt, 1U );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_servAliveCheckRespTimeout, 500 );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_servGenInactvTime, 300000 );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_servInitlInactvTime, 2000 );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_servInitlVehAnnounceTime, 100 );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_servVehAnnounceInterval, 500 );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_servVehAnnounceRep, 3 );

   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_ethernetName, "vt0" );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_eid, "000000000000" );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_gid, "000000000000" );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_vin, "00000000000000000" );

   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_gidVinStatusByteUsed, false );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_oemSpecRoutActRespBytesUsed, false );

   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_MaxTimeValidationAndConfirmation, 123U );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_MaxTimeWaitConfAndQuit, 456U );
}

///<dt>Description</dt><dd>Test successfull execution of public method parseConfiguration when there are no optional nodes in the json config file.</dd>
///<dt>Expected result</dt><dd>Return valid pointer and no calls to SetAttributeById for optional nodes.</dd>
TEST( ConfigParserVrteJson, parseConfigurationNoOptionalChild )
{
   std::unique_ptr<ukernel::Configuration> configuration;

   dia::ukernel::ConfigurationItemData::initStaticMembers();

   std::unique_ptr<ConfigParserVrteJson> l_pConfigParserVrteJson =
      std::make_unique<ConfigParserVrteJson>( "MyConfigParserVrteJson", CONFIG_FILE_PATH_NO_CHILD );

   ASSERT_NE( nullptr, l_pConfigParserVrteJson );
   EXPECT_EQ( DIA_SUCCESS, l_pConfigParserVrteJson->parseConfiguration( configuration ) );
   ASSERT_NE( nullptr, configuration );

   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_routeNumberCallCnt, 0U );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_busNumberCallCnt, 0U );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_numEchoBytesDiagAckNackCallCnt, 0U );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_trgtSaCallCnt, 0U );
   EXPECT_EQ( dia::ukernel::ConfigurationItemData::s_trgtRoutingCallCnt, 0U );
}

/// Test execution of public method parseConfiguration in case of error condition: Cannot read file.
/// Verify that ConfigParserVrteJson::parseConfiguration returns DIA_FAILED when it cannot read file.
TEST( ConfigParserVrteJson, parseConfiguration_fileopen_error )
{
   std::unique_ptr<ukernel::Configuration> configuration;

   dia::ukernel::ConfigurationItemData::initStaticMembers();

   std::unique_ptr<ConfigParserVrteJson> l_pConfigParserVrteJson =
      std::make_unique<ConfigParserVrteJson>( "MyConfigParserVrteJson", "" );

   // Verify that parseConfiguration returns DIA_FAILED when it cannot read file
   ASSERT_NE( nullptr, l_pConfigParserVrteJson );
   EXPECT_EQ( DIA_FAILED, l_pConfigParserVrteJson->parseConfiguration( configuration ) );
}

/// Test execution of public method parseConfiguration in case of error condition: Invalid config file is provided.
/// Verify that ConfigParserVrteJson::parseConfiguration returns DIA_FAILED when the buffer is not a valid dia::dmconfig::DmConfig object.
TEST( ConfigParserVrteJson, parseConfigurationVerifyDmConfigBuffer )
{
   // Create a binary file containing an empty buffer
   std::string   configFilePath = "ConfigParserVrteJsonConfigUT.bin";
   std::ofstream outfile( configFilePath, std::ofstream::binary );

   if( outfile )
   {
      std::vector<char> buffer( 1024 );
      outfile.write( buffer.data(), buffer.size() );
      outfile.close();
   }

   std::unique_ptr<ukernel::Configuration> configuration;

   dia::ukernel::ConfigurationItemData::initStaticMembers();

   std::unique_ptr<ConfigParserVrteJson> l_pConfigParserVrteJson =
      std::make_unique<ConfigParserVrteJson>( "MyConfigParserVrteJson", configFilePath );

   // Verify that parseConfiguration returns DIA_FAILED when the buffer is not a valid dia::dmconfig::DmConfig object
   ASSERT_NE( nullptr, l_pConfigParserVrteJson );
   EXPECT_EQ( DIA_FAILED, l_pConfigParserVrteJson->parseConfiguration( configuration ) );
}

} // namespace dia
