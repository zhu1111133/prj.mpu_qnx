/*!
 * \file
 *
 * \brief      unit test for DoIP_Protocol
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#define private     public
#define protected   public
#include "DoIP_Protocol.h"
#undef private
#undef protected
#include "dia_UTbasicSetup.h"
#include "mocks/mock_DoIP_EthernetBus.h"
#include "mocks/mock_DoIP_Thread.h"
#include "mocks/mock_DoIP_Connection.h"
#include <dia_MockMicroCoreRealMock.h>
#include <dia_MockConfigurationManager.h>
#include <dia_MockPropertyManager.h>
#include <dia_utilities.h>
#include <dia_Profiler.h>

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>
// C++ standard headers
#include <string>
#include <memory>


using ::testing::Return;
using ::testing::_;

namespace dia {

namespace doip {

class MockDoIPSocket
   : public DoIP_Socket
{
public:
   MOCK_METHOD5( recvfrom, ssize_t( void*, size_t, int, struct sockaddr*, socklen_t* ) );
   MOCK_METHOD0( getFd, int() );
   MOCK_METHOD3( create, int (int, int, int) );
   MOCK_METHOD4( setsockopt, int (int, int, const void*, socklen_t) );
   MOCK_METHOD2( bind, int (const struct sockaddr* /* addr */, socklen_t /* addren */) );
   MOCK_METHOD2( accept, int (struct sockaddr*, socklen_t*) );
   MOCK_METHOD5( sendto, ssize_t( const void*, size_t, int, const struct sockaddr*, socklen_t ) );
   MOCK_METHOD1( listen, int (int) );
   MOCK_METHOD( int, close, ( ) );
};

class DoIP_Protocol_UT
   : public ::testing::Test,
     public BasicSetup
{
protected:
   void SetUp() override
   {
      DoIP_Protocol::setShutdownFlag( false );
      BasicSetup::init();
      m_localCfg.doIpProtocolVersion             = m_DOIP_PROTOCOL_VERSION;
      m_localCfg.doIpProtocolVersionInv          = m_DOIP_PROTOCOL_VERSION_INV;
      m_localCfg.portNumber                      = m_port;
      m_localCfg.localTargetSA                   = m_targetAddress;
      m_localCfg.aliveCheckResponseTimeout       = m_aliveCheckResponseTimeout;
      m_localCfg.generalInactivityTime           = m_generalInactivityTime;
      m_localCfg.initialInactivityTime           = m_initialInactivityTime;
      m_localCfg.initialVehicleAnnouncementTime  = m_initialVehicleAnnouncementTime;
      m_localCfg.vehicleAnnouncementInterval     = m_vehicleAnnouncementInterval;
      m_localCfg.vehicle_Announcement_Repetition = m_vehicleAnnouncementRepetition;
      m_localCfg.tcpBufferSize                   = m_tcpBufferSize;
      m_localCfg.tcpMaxMessageSize               = m_tcpMaxMessageSize;
      m_localCfg.udpBufferSize                   = m_udpBufferSize;
      m_ethernetBus_p                            = new Mock_tclEthernetBus( m_busNumber, m_ethDeviceName );
   }

   void TearDown() override
   {
      BasicSetup::deinit();
   }

   t_CreateInstanceOfMicroCoreFP  m_orgCreateInstanceOfMicroCore_fp { nullptr };
   t_GetInstanceOfMicroCoreFP     m_orgGetInstanceOfMicroCore_fp { nullptr };
   t_ReleaseInstanceOfMicroCoreFP m_orgReleaseInstanceOfMicroCore_fp { nullptr };
};

class StubDoIP_Protocol
   : public DoIP_Protocol
{
public:
   StubDoIP_Protocol( DoIP_Factory& f_doIPFactory_r, tclEthernetBus& f_bus_r, DoIPLocalCfg const& f_localCfg_r )
      : DoIP_Protocol( f_doIPFactory_r, f_bus_r, f_localCfg_r )
   {
   }

   std::list<DoIP_Connection*>& getDoIP_Connections()
   {
      return oDoIP_Connections;
   }
};


// ----------------------------------------------------------------------------

tDiaResult fakePropertyMaxTesterConnectionsOutOfRange( uint32_t /*f_propId*/, props::tPropBackendU8& f_propValue_r )
{
   f_propValue_r = 0x256U;

   return DIA_SUCCESS;
}

tDiaResult fakePropertyMaxTesterConnectionsRangeOk( uint32_t /*f_propId*/, props::tPropBackendU8& f_propValue_r )
{
   f_propValue_r = 0x1U;

   return DIA_SUCCESS;
}

tDiaResult fakePropertyMaxTesterConnectionsReturnFailed( uint32_t /*f_propId*/, props::tPropBackendU8& f_propValue_r )
{
   f_propValue_r = 0x1U;

   return DIA_FAILED;
}

/// Description:
///    Verify the functionality of the constructor call
///
/// Expected result:
///    Validate the TCP and UDP threads are created.
TEST_F( DoIP_Protocol_UT, firsttest )
{
   m_localCfg.m_bUseGIDVINStatusByte               = false;
   m_localCfg.m_bUseOemSpecificRoutingActRespBytes = true;
   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Test functionality of vVehicleIdentification_PrepareMessage() when m_bUseGIDVINStatusByte is configured to false
///
/// Expected result:
///    Validate vehicle identification message is constructed properly. As m_bUseGIDVINStatusByte is configured to false, the status byte will not be updated in constructed message.
TEST_F( DoIP_Protocol_UT, configtest_DoNotUseGIDVINStatusByte )
{
   uint8_t VehIdNum[17] = { 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U, 0x07U,
                            0x08U, 0x09U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U,
                            0x06U, 0x07U, 0x08U };
   uint8_t GIDExp[6] = { 0x06U, 0x05U, 0x04U, 0x03U, 0x02U, 0x01U };
   uint8_t EIDExp[6] = { 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };

   m_localCfg.m_bUseGIDVINStatusByte               = false;
   m_localCfg.m_bUseOemSpecificRoutingActRespBytes = true;
   m_localCfg.eid                                  = "010203040506";
   m_localCfg.gid                                  = "060504030201";

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   uint8_t buf[41];

   buf[40] = 0xeeU; // assign value which will not be set internally
   protocol_p->vSetStaticVIN( VehIdNum, 17U );
   protocol_p->vVehicleIdentification_PrepareMessage( buf );
   EXPECT_EQ( 0xeeU, buf[40] );

   for( uint8_t i { 0U }; i < 17U; ++i )
   {
      EXPECT_EQ( buf[8U + i], VehIdNum[i] );
   }

   for( uint8_t i { 0 }; i < 6U; ++i )
   {
      EXPECT_EQ( buf[8U + 17U + 2U + i], EIDExp[i] );
   }

   for( uint8_t i { 0U }; i < 6U; ++i )
   {
      EXPECT_EQ( buf[8U + 17U + 2U + 6U + i], GIDExp[i] );
   }
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Test functionality of vVehicleIdentification_PrepareMessage() when m_bUseGIDVINStatusByte is configured to true
///
/// Expected result:
///    Validate vehicle identification message is constructed properly. As m_bUseGIDVINStatusByte is configured to true, the status byte will be updated in constructed message.
TEST_F( DoIP_Protocol_UT, configtest_UseGIDVINStatusByte )
{
   uint8_t VehIdNum[17] = { 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U, 0x07U,
                            0x08U, 0x09U, 0x01U, 0x02U, 0x03U, 0x04U, 0x05U,
                            0x06U, 0x07U, 0x08U };
   uint8_t GIDExp[6] = { 0x06U, 0x05U, 0x04U, 0x03U, 0x02U, 0x01U };
   uint8_t EIDExp[6] = { 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };

   m_localCfg.m_bUseGIDVINStatusByte               = true;
   m_localCfg.m_bUseOemSpecificRoutingActRespBytes = true;
   m_localCfg.eid                                  = "010203040506";
   m_localCfg.gid                                  = "060504030201";

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   uint8_t buf[41];

   buf[40] = 0xeeU; // assign value which will not be set internally
   protocol_p->vSetStaticVIN( VehIdNum, 17U );
   protocol_p->vVehicleIdentification_PrepareMessage( buf );
   EXPECT_NE( 0xeeU, buf[40] );

   for( uint8_t i { 0U }; i < 17U; ++i )
   {
      EXPECT_EQ( buf[8U + i], VehIdNum[i] );
   }

   for( uint8_t i { 0U }; i < 6U; ++i )
   {
      EXPECT_EQ( buf[8U + 17U + 2U + i], EIDExp[i] );
   }

   for( uint8_t i { 0U }; i < 6U; ++i )
   {
      EXPECT_EQ( buf[8U + 17U + 2U + 6U + i], GIDExp[i] );
   }
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Test functionality of getTesterPriority()
///
/// Expected result:
///    Validate the tester priority cached value.
TEST_F( DoIP_Protocol_UT, getTesterPriority )
{
   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   DoIP_ActiveTesterCfg activeTesterCfg { protocol_p->rGetTesterCfg( m_targetAddress ) };

   //no tester config - default priority value
   EXPECT_EQ( 0U, activeTesterCfg.getTesterPriority() );

   DoIP_TesterCfg* testerConfig_p { protocol_p->poAddTesterCfg( m_targetAddress, 0x05U, 10U ) };

   EXPECT_EQ( 10U, testerConfig_p->priority );

   activeTesterCfg = protocol_p->rGetTesterCfg( m_targetAddress );
   EXPECT_EQ( 10U, activeTesterCfg.getTesterPriority() );

   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Test functionality of poAddTesterCfg()
///
/// Expected result:
///    Validate the tester address is getting added in the list. Positive Test case.
TEST_F( DoIP_Protocol_UT, poAddTesterCfg )
{
   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   DoIP_TesterCfg* testerConfig_p { protocol_p->poAddTesterCfg( m_targetAddress, 0x05U, 0U ) };

   EXPECT_EQ( 0x05U, testerConfig_p->numEchoBytesDiagAckNack );

   DoIP_ActiveTesterCfg activeTesterCfg { protocol_p->rGetTesterCfg( m_targetAddress ) };
   uint16_t             testerAddress { activeTesterCfg.getTesterAddr() };

   EXPECT_EQ( m_targetAddress, testerAddress );

   DIA_TR_INF( "Tester Address : %4x NumDiagAckNack : %4x \n\n", testerAddress, testerConfig_p->numEchoBytesDiagAckNack );
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Test functionality of rGetTesterCfg()
///
/// Expected result:
///    Validate the functionality of rGetTesterCfg() in case the list is empty where default tester address will be returned.
TEST_F( DoIP_Protocol_UT, rGetTesterCfg_EmptyList )
{
   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   DoIP_ActiveTesterCfg activeTesterCfg { protocol_p->rGetTesterCfg( m_targetAddress ) };
   uint16_t             testerAddress { activeTesterCfg.getTesterAddr() };

   EXPECT_EQ( 0xFFFFU, testerAddress );

   DIA_TR_INF( "Tester Address : %4x \n\n", testerAddress );
   delete protocol_p;
   protocol_p = nullptr;
}
/// Description:
///    Test functionality of vGetEIDGID()
///
/// Expected result:
///    verify the EID and GID values returned by vGetEIDGID() is as per the expectation.
TEST_F( DoIP_Protocol_UT, vGetEIDGID )
{
   uint8_t EID[6], EIDExp[6] = { 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };
   uint8_t GID[6], GIDExp[6] = { 0x06U, 0x05U, 0x04U, 0x03U, 0x02U, 0x01U };

   m_localCfg.eid = "010203040506";
   m_localCfg.gid = "060504030201";

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   protocol_p->vGetEIDGID( EID, GID );

   for( uint8_t i { 0U }; i < 6U; ++i )
   {
      EXPECT_EQ( EIDExp[i], EID[i] );
      EXPECT_EQ( GIDExp[i], GID[i] );
   }
   delete protocol_p;
   protocol_p = nullptr;

   if( nullptr != m_ethernetBus_p )
   {
      delete m_ethernetBus_p;
      m_ethernetBus_p = nullptr;
   }
}

/// Description:
///    Test functionality of vGetEIDGID()
///
/// Expected result:
///    verify that if EID is not set, then it will not be returned in call of vGetEIDGID.
TEST_F( DoIP_Protocol_UT, vGetEIDGID_1 )
{
   uint8_t EID[6], EIDExp[6];
   uint8_t GID[6], GIDExp[6] = { 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };

   memset( EID, 0, 6 );
   memset( EIDExp, 0, 6 );

   m_localCfg.gid = "010203040506";

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   EXPECT_CALL( *m_ethernetBus_p, bHasValidMacAddress() ).WillOnce( ::testing::Return( false ) );
   protocol_p->vGetEIDGID( EID, GID );

   for( uint8_t i { 0U }; i < 6U; ++i )
   {
      EXPECT_EQ( EIDExp[i], EID[i] );
      EXPECT_EQ( GIDExp[i], GID[i] );
   }

   delete protocol_p;
   protocol_p = nullptr;

   if( nullptr != m_ethernetBus_p )
   {
      delete m_ethernetBus_p;
      m_ethernetBus_p = nullptr;
   }
}

/// Description:
///    Test functionality of vGetEIDGID()
///
/// Expected result:
///    verify that if EID is not set, then MAC address is returned as EID using call of pu8GetMacAddress().
TEST_F( DoIP_Protocol_UT, vGetEIDGID_2 )
{
   uint8_t EID[6], EIDExp[6] = { 0x06U, 0x05U, 0x04U, 0x03U, 0x02U, 0x01U };
   uint8_t GID[6], GIDExp[6] = { 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };

   memset( EID, 0, 6 );
   m_localCfg.gid = "010203040506";

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   EXPECT_CALL( *m_ethernetBus_p, bHasValidMacAddress() ).WillOnce( ::testing::Return( true ) );
   EXPECT_CALL( *m_ethernetBus_p, pu8GetMacAddress() ).WillOnce( ::testing::Return( EIDExp ) );
   protocol_p->vGetEIDGID( EID, GID );

   for( uint8_t i { 0U }; i < 6U; ++i )
   {
      EXPECT_EQ( EIDExp[i], EID[i] );
      EXPECT_EQ( GIDExp[i], GID[i] );
   }

   delete protocol_p;
   protocol_p = nullptr;

   if( nullptr != m_ethernetBus_p )
   {
      delete m_ethernetBus_p;
      m_ethernetBus_p = nullptr;
   }
}

/// Description:
///    Test functionality of vSetStaticVIN()
///
/// Expected result:
///    verify that updated Vehicle identification value is used while preparing the VID messages.
TEST_F( DoIP_Protocol_UT, vSetStaticVIN_1 )
{
   uint8_t buf[41];

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   protocol_p->vSetStaticVIN( m_vinArray, 17U );
   protocol_p->vVehicleIdentification_PrepareMessage( buf );

   for( uint8_t i { 0U }; i < 17U; ++i )
   {
      EXPECT_EQ( m_vinArray[i], buf[8 + i] );
   }
   delete protocol_p;
   protocol_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

/// Description:
///    Test functionality of vSetStaticVIN() with limited size
///
/// Expected result:
///    verify that updated Vehicle identification value is used while preparing the VIN messages.
TEST_F( DoIP_Protocol_UT, vSetStaticVIN_2 )
{
   uint8_t copyVinSize { 5U };
   uint8_t buf[41];

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   protocol_p->vSetStaticVIN( m_vinArray, copyVinSize );
   protocol_p->vVehicleIdentification_PrepareMessage( buf );

   for( uint8_t i { 0U }; i < copyVinSize; ++i )
   {
      EXPECT_EQ( m_vinArray[i], buf[8 + i] );
   }

   for( uint8_t i { copyVinSize }; i < 17U; ++i )
   {
      EXPECT_NE( m_vinArray[i], buf[8 + i] );
   }
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Test functionality of vSetStaticVIN() with invalid length is passed
///
/// Expected result:
///    verify that as Vehicle identification length in invalid, VIN bytes from vehicle identification messages shall be filled with invalidity pattern.
TEST_F( DoIP_Protocol_UT, vSetStaticVIN_3 )
{
   uint8_t buf[41];

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   protocol_p->vSetStaticVIN( m_vinArray, 0U );
   protocol_p->vVehicleIdentification_PrepareMessage( buf );

   // Validating that VIN bytes are filled with Invalidity Pattern as invalid length is passed to vSetStaticVIN()
   for( uint8_t i { 0U }; i < 17U; ++i )
   {
      EXPECT_EQ( 0xAAU, buf[8 + i] );
   }
   delete protocol_p;
   protocol_p = nullptr;
}


/// Description:
///    Test factory method to return 17-byte VIN string
std::string TestFactoryMethod()
{
   return "ABCDEFGHIJKLMNOPQ";
}

/// Description:
///    Test functionality of vGetActiveVIN()
///
/// Expected result:
///    verify that dynamic Vehicle identification value is used while preparing the VID messages.
TEST_F( DoIP_Protocol_UT, vGetActiveVIN_DynamicVin_valid )
{
   // prepare MockMicroCore
   getMicroCoreFunctionPointers( m_orgCreateInstanceOfMicroCore_fp, m_orgGetInstanceOfMicroCore_fp, m_orgReleaseInstanceOfMicroCore_fp );
   setMicroCoreFunctionPointers( UTcreateInstanceOfMicroCoreRealMock, UTgetInstanceOfMicroCoreRealMock, UTreleaseInstanceOfMicroCoreRealMock );

   // create mock object and  add test factory method
   ukernel::MockMicroCore::s_mockMicroCore_p = new MockMicroCore;
   ukernel::MockMicroCore::s_mockMicroCore_p->m_mockFactory.addFactoryMethodGeneric( "TestFactoryMethodName", TestFactoryMethod );

   // prepeare expected calls
   EXPECT_CALL( *ukernel::MockMicroCore::s_mockMicroCore_p, getInstanceOfMicroCore() ).WillRepeatedly( Return( ukernel::MockMicroCore::s_mockMicroCore_p ) );
   EXPECT_CALL( m_factory, createTimer() ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( *m_ethernetBus_p, bHasValidMacAddress() ).WillOnce( ::testing::Return( false ) );

   // create DoIP_Protocol instance
   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   protocol_p->vSetStaticVIN( m_vinArray, 17U );

   // Create instance of ConfigurationManager with configuration for the dynamic VIN factory method
   bool originalSettingOf_ConfigurationManager_useMockSingleton { ukernel::MockConfigurationManager::useMockSingleton };
   bool originalSettingOf_ConfigurationManager_preventSingletonCreation { ukernel::MockConfigurationManager::preventSingletonCreation };

   ukernel::MockConfigurationManager::useMockSingleton         = false;
   ukernel::MockConfigurationManager::preventSingletonCreation = false;
   std::unique_ptr<ukernel::ConfigurationItem> configItemDoIp_up { std::make_unique<ukernel::ConfigurationItem>( "DoIP" ) };

   ASSERT_EQ( DIA_SUCCESS, configItemDoIp_up->setAttributeByID( "DynamicVinFactoryMethodName", std::string( "TestFactoryMethodName" ) ) );

   // Create instance of ConfigurationManager with configuration for the dynamic VIN factory method
   std::unique_ptr<ukernel::Configuration> testConfig_up { std::make_unique<ukernel::Configuration>( "TestConfig" ) };

   ASSERT_EQ( DIA_SUCCESS, testConfig_up->addConfigItem( configItemDoIp_up ) );
   ukernel::ConfigurationManager* configurationManager_p { ukernel::getInstanceOfConfigurationManager() };

   configurationManager_p->addConfiguration( "TestConfig", std::move( testConfig_up ) );

   // Call the VID message preparation to verify the output message
   uint8_t testMessageBuffer[41U] {};

   protocol_p->vVehicleIdentification_PrepareMessage( testMessageBuffer );

   // Define the expected VIN
   uint8_t expectedVehIdNum[17] = { 0x41U, 0x42U, 0x43U, 0x44U, 0x45U, 0x46U, 0x47U,
                                    0x48U, 0x49U, 0x4AU, 0x4BU, 0x4CU, 0x4DU, 0x4EU,
                                    0x4FU, 0x50U, 0x51U };

   // check the result
   for( uint8_t i { 0U }; i < 17U; ++i )
   {
      EXPECT_EQ( expectedVehIdNum[i], testMessageBuffer[8U + i] );
   }

   // cleanup and restore original state of MockConfigurationManager and MockMicroCore
   delete ukernel::MockMicroCore::s_mockMicroCore_p;
   ukernel::MockMicroCore::s_mockMicroCore_p = nullptr;

   delete protocol_p;
   protocol_p = nullptr;

   ukernel::UTreleaseInstanceOfConfigurationManager();
   ukernel::MockConfigurationManager::useMockSingleton         = originalSettingOf_ConfigurationManager_useMockSingleton;
   ukernel::MockConfigurationManager::preventSingletonCreation = originalSettingOf_ConfigurationManager_preventSingletonCreation;

   // restore the mock
   setMicroCoreFunctionPointers( m_orgCreateInstanceOfMicroCore_fp, m_orgGetInstanceOfMicroCore_fp, m_orgReleaseInstanceOfMicroCore_fp );
}

/// Description:
///    Test functionality of vGetActiveVIN() with invalid factory method
///
/// Expected result:
///    verify that static Vehicle identification value is used while preparing the VID messages.
TEST_F( DoIP_Protocol_UT, vGetActiveVIN_InvalidTestMethod )
{
   // prepare MockMicroCore
   getMicroCoreFunctionPointers( m_orgCreateInstanceOfMicroCore_fp, m_orgGetInstanceOfMicroCore_fp, m_orgReleaseInstanceOfMicroCore_fp );
   setMicroCoreFunctionPointers( UTcreateInstanceOfMicroCoreRealMock, UTgetInstanceOfMicroCoreRealMock, UTreleaseInstanceOfMicroCoreRealMock );

   // create mock object and  add test factory method
   ukernel::MockMicroCore::s_mockMicroCore_p = new MockMicroCore;
   ukernel::MockMicroCore::s_mockMicroCore_p->m_mockFactory.addFactoryMethodGeneric( "TestFactoryMethodName", nullptr );

   // prepeare expected calls
   EXPECT_CALL( *ukernel::MockMicroCore::s_mockMicroCore_p, getInstanceOfMicroCore() ).WillRepeatedly( Return( ukernel::MockMicroCore::s_mockMicroCore_p ) );
   EXPECT_CALL( m_factory, createTimer() ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( *m_ethernetBus_p, bHasValidMacAddress() ).WillOnce( ::testing::Return( false ) );

   // create DoIP_Protocol instance
   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   protocol_p->vSetStaticVIN( m_vinArray, 17U );

   // Create instance of ConfigurationManager with configuration for the dynamic VIN factory method
   bool m_originalSettingOf_ConfigurationManager_useMockSingleton { ukernel::MockConfigurationManager::useMockSingleton };
   bool m_originalSettingOf_ConfigurationManager_preventSingletonCreation { ukernel::MockConfigurationManager::preventSingletonCreation };

   ukernel::MockConfigurationManager::useMockSingleton         = false;
   ukernel::MockConfigurationManager::preventSingletonCreation = false;
   std::unique_ptr<ukernel::ConfigurationItem> configItemDoIp_up { std::make_unique<ukernel::ConfigurationItem>( "DoIP" ) };

   ASSERT_EQ( DIA_SUCCESS, configItemDoIp_up->setAttributeByID( "DynamicVinFactoryMethodName", std::string( "TestFactoryMethodName" ) ) );

   // Create instance of ConfigurationManager with configuration for the dynamic VIN factory method
   std::unique_ptr<ukernel::Configuration> testConfig_up { std::make_unique<ukernel::Configuration>( "TestConfig" ) };

   ASSERT_EQ( DIA_SUCCESS, testConfig_up->addConfigItem( configItemDoIp_up ) );
   ukernel::ConfigurationManager* configurationManager_p { ukernel::getInstanceOfConfigurationManager() };

   configurationManager_p->addConfiguration( "TestConfig", std::move( testConfig_up ) );

   // Call the VID message preparation to verify the output message
   uint8_t testMessageBuffer[41U] {};

   protocol_p->vVehicleIdentification_PrepareMessage( testMessageBuffer );

   // check the result
   for( uint8_t i { 0U }; i < 17U; ++i )
   {
      EXPECT_EQ( m_vinArray[i], testMessageBuffer[8U + i] );
   }

   // cleanup and restore original state of MockConfigurationManager and MockMicroCore
   delete ukernel::MockMicroCore::s_mockMicroCore_p;
   ukernel::MockMicroCore::s_mockMicroCore_p = nullptr;

   delete protocol_p;
   protocol_p = nullptr;

   ukernel::UTreleaseInstanceOfConfigurationManager();
   ukernel::MockConfigurationManager::useMockSingleton         = m_originalSettingOf_ConfigurationManager_useMockSingleton;
   ukernel::MockConfigurationManager::preventSingletonCreation = m_originalSettingOf_ConfigurationManager_preventSingletonCreation;

   // restore the mock
   setMicroCoreFunctionPointers( m_orgCreateInstanceOfMicroCore_fp, m_orgGetInstanceOfMicroCore_fp, m_orgReleaseInstanceOfMicroCore_fp );
}

/// Description:
///    Test functionality of vGetActiveVIN() with null MicroCore
///
/// Expected result:
///    verify that static Vehicle identification value is used while preparing the VID messages.
TEST_F( DoIP_Protocol_UT, vGetActiveVIN_NullptrMicroCore )
{
   // prepare MockMicroCore
   getMicroCoreFunctionPointers( m_orgCreateInstanceOfMicroCore_fp, m_orgGetInstanceOfMicroCore_fp, m_orgReleaseInstanceOfMicroCore_fp );
   setMicroCoreFunctionPointers( UTcreateInstanceOfMicroCoreRealMock, UTgetInstanceOfMicroCoreRealMock, UTreleaseInstanceOfMicroCoreRealMock );

   // create mock object and  add test factory method
   ukernel::MockMicroCore::s_mockMicroCore_p = nullptr;

   // prepeare expected calls
   EXPECT_CALL( m_factory, createTimer() ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( *m_ethernetBus_p, bHasValidMacAddress() ).WillOnce( ::testing::Return( false ) );

   // create DoIP_Protocol instance
   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   protocol_p->vSetStaticVIN( m_vinArray, 17U );

   // Create instance of ConfigurationManager with configuration for the dynamic VIN factory method
   bool originalSettingOf_ConfigurationManager_useMockSingleton { ukernel::MockConfigurationManager::useMockSingleton };
   bool originalSettingOf_ConfigurationManager_preventSingletonCreation { ukernel::MockConfigurationManager::preventSingletonCreation };

   ukernel::MockConfigurationManager::useMockSingleton         = false;
   ukernel::MockConfigurationManager::preventSingletonCreation = false;
   std::unique_ptr<ukernel::ConfigurationItem> configItemDoIp_up { std::make_unique<ukernel::ConfigurationItem>( "DoIP" ) };

   ASSERT_EQ( DIA_SUCCESS, configItemDoIp_up->setAttributeByID( "DynamicVinFactoryMethodName", std::string( "TestFactoryMethodName" ) ) );

   // Create instance of ConfigurationManager with configuration for the dynamic VIN factory method
   std::unique_ptr<ukernel::Configuration> testConfig_up { std::make_unique<ukernel::Configuration>( "TestConfig" ) };

   ASSERT_EQ( DIA_SUCCESS, testConfig_up->addConfigItem( configItemDoIp_up ) );
   ukernel::ConfigurationManager* configurationManager_p { ukernel::getInstanceOfConfigurationManager() };

   configurationManager_p->addConfiguration( "TestConfig", std::move( testConfig_up ) );

   // Call the VID message preparation to verify the output message
   uint8_t testMessageBuffer[41U] {};

   protocol_p->vVehicleIdentification_PrepareMessage( testMessageBuffer );

   // check the result
   for( uint8_t i { 0U }; i < 17U; ++i )
   {
      EXPECT_EQ( m_vinArray[i], testMessageBuffer[8U + i] );
   }

   // cleanup and restore original state of MockConfigurationManager and MockMicroCore
   delete protocol_p;
   protocol_p = nullptr;

   ukernel::UTreleaseInstanceOfConfigurationManager();
   ukernel::MockConfigurationManager::useMockSingleton         = originalSettingOf_ConfigurationManager_useMockSingleton;
   ukernel::MockConfigurationManager::preventSingletonCreation = originalSettingOf_ConfigurationManager_preventSingletonCreation;

   // restore the mock
   setMicroCoreFunctionPointers( m_orgCreateInstanceOfMicroCore_fp, m_orgGetInstanceOfMicroCore_fp, m_orgReleaseInstanceOfMicroCore_fp );
}

/// Description:
///    Test functionality of vGetActiveVIN() with invalid configuration
///
/// Expected result:
///    verify that static Vehicle identification value is used while preparing the VID messages.
TEST_F( DoIP_Protocol_UT, vGetActiveVIN_InvalidConfiguration )
{
   EXPECT_CALL( m_factory, createTimer() ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( *m_ethernetBus_p, bHasValidMacAddress() ).WillOnce( ::testing::Return( false ) );

   // create DoIP_Protocol instance
   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   protocol_p->vSetStaticVIN( m_vinArray, 17U );

   // Create instance of ConfigurationManager with configuration for the dynamic VIN factory method
   std::unique_ptr<ukernel::Configuration> testConfig_up { std::make_unique<ukernel::Configuration>( "TestConfig" ) };

   ukernel::ConfigurationManager* configurationManager_p { ukernel::getInstanceOfConfigurationManager() };

   configurationManager_p->addConfiguration( "TestConfig", std::move( testConfig_up ) );

   // Call the VID message preparation to verify the output message
   uint8_t testMessageBuffer[41U] {};

   protocol_p->vVehicleIdentification_PrepareMessage( testMessageBuffer );

   // check the result
   for( uint8_t i { 0U }; i < 17U; ++i )
   {
      EXPECT_EQ( m_vinArray[i], testMessageBuffer[8U + i] );
   }

   delete protocol_p;
   protocol_p = nullptr;

   ukernel::UTreleaseInstanceOfConfigurationManager();
}

/// Description:
///    Test functionality of isConfirmationRequired()
///
/// Expected result:
///    verify that function returns the value true.
TEST_F( DoIP_Protocol_UT, isConfirmationRequired )
{
   // As implementation of isAuthorizationRequired from DoIP_ServerCfg.h always returns true and hence test case with false value checking can not be added for now.
   bool l_bIsConfirmationRequired { true };

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   bool returnVal { protocol_p->isConfirmationRequired() };

   EXPECT_EQ( l_bIsConfirmationRequired, returnVal );
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Test functionality of isAuthorizationRequired()
///
/// Expected result:
///    verify that function returns the value false.
TEST_F( DoIP_Protocol_UT, isAuthorizationRequired )
{
   // As implementation of isAuthorizationRequired from DoIP_ServerCfg.h always returns false and hence test case with true value checking can not be added for now.
   bool l_bIsAuthorizationRequired { false };

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   bool returnVal { protocol_p->isAuthorizationRequired() };

   EXPECT_EQ( l_bIsAuthorizationRequired, returnVal );
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Test functionality of useOemSpecificRoutingActRespBytes_true()
///
/// Expected result:
///    verify that function returns the configured value m_bUseOemSpecificRoutingActRespBytes. Validate when value is set to true.
TEST_F( DoIP_Protocol_UT, useOemSpecificRoutingActRespBytes_true )
{
   m_localCfg.m_bUseOemSpecificRoutingActRespBytes = true;

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   bool returnVal = protocol_p->useOemSpecificRoutingActRespBytes();

   EXPECT_EQ( m_localCfg.m_bUseOemSpecificRoutingActRespBytes, returnVal );
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Test functionality of useOemSpecificRoutingActRespBytes_false()
///
/// Expected result:
///    verify that function returns the configured value m_bUseOemSpecificRoutingActRespBytes. Validate when value is set to false.
TEST_F( DoIP_Protocol_UT, useOemSpecificRoutingActRespBytes_false )
{
   m_localCfg.m_bUseOemSpecificRoutingActRespBytes = false;

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   bool returnVal = protocol_p->useOemSpecificRoutingActRespBytes();

   EXPECT_EQ( m_localCfg.m_bUseOemSpecificRoutingActRespBytes, returnVal );
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Test functionality of useGIDVINStatusByte_true()
///
/// Expected result:
///    verify that function returns the configured value m_bUseGIDVINStatusByte. Validate when value is set to true.
TEST_F( DoIP_Protocol_UT, useGIDVINStatusByte_true )
{
   m_localCfg.m_bUseGIDVINStatusByte = true;

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   bool returnVal = protocol_p->useGIDVINStatusByte();

   EXPECT_EQ( m_localCfg.m_bUseGIDVINStatusByte, returnVal );
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Test functionality of useGIDVINStatusByte_false()
///
/// Expected result:
///    verify that function returns the configured value m_bUseGIDVINStatusByte. Validate when value is set to false.
TEST_F( DoIP_Protocol_UT, useGIDVINStatusByte_false )
{
   m_localCfg.m_bUseGIDVINStatusByte = false;

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   bool returnVal = protocol_p->useGIDVINStatusByte();

   EXPECT_EQ( m_localCfg.m_bUseGIDVINStatusByte, returnVal );
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Test functionality of bRegister(), poGetDoIPServer() and bRemove()
///
/// Expected result:
///    This test case checks the coverage and return value of the bRegister(), poGetDoIPServer() and bRemove().
TEST_F( DoIP_Protocol_UT, bRegister_bRemove_poGetDoIPServer )
{
   m_localCfg.m_bUseGIDVINStatusByte = false;

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   bool returnVal = protocol_p->bRegister( m_mockDoiPServer_p );

   EXPECT_EQ( true, returnVal );
   returnVal = protocol_p->bRegister( m_mockDoiPServer_p );
   EXPECT_EQ( false, returnVal );
   DoIPServerBase* lpDoIPServerRes = protocol_p->poGetDoIPServer();

   EXPECT_EQ( m_mockDoiPServer_p, lpDoIPServerRes );
   returnVal = protocol_p->bRemove( m_mockDoiPServer_p );
   EXPECT_EQ( true, returnVal );
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Test functionality of bRemove(). (Negative Test Case)
///
/// Expected result:
///    This test case checks functionality when there is not any registered server. As no any server is there, bRemove shall return false.
TEST_F( DoIP_Protocol_UT, bRemove )
{
   m_localCfg.m_bUseGIDVINStatusByte = false;

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   bool returnVal = protocol_p->bRemove( m_mockDoiPServer_p );

   EXPECT_EQ( false, returnVal );
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Test functionality of vLocalIpAddrAssignmentChg(). (Negative Test Case)
///
/// Expected result:
///    Testing functionality when amIOwner() function returns false. As this is void function and hence this test case is added only for coverage purpose and validation can not be performed.
TEST_F( DoIP_Protocol_UT, vLocalIpAddrAssignmentChg_1 )
{
   sockaddr_in  IPv4Addr;
   sockaddr_in  IPv4_bcastAddr;
   sockaddr_in6 IPv6Addr;

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   m_ethernetBus_p->mLock.m_setAmIOwnerUT = false;

   /*As, vLocalIpAddrAssignmentChg is void function and does not return in case of getLock().amIOwner() return false,
      This test case does not validate output. This test case is for coverage*/
   protocol_p->vLocalIpAddrAssignmentChg( false, IPv4Addr, IPv4_bcastAddr, IPv6Addr );
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Test functionality of vLocalIpAddrAssignmentChg(). (Negative Test Case)
///
/// Expected result:
///    Testing functionality when amIOwner() function returns true. setEnableTickTimer() function shall be invoked.
TEST_F( DoIP_Protocol_UT, vLocalIpAddrAssignmentChg_2 )
{
   sockaddr_in  IPv4Addr;
   sockaddr_in  IPv4_bcastAddr;
   sockaddr_in6 IPv6Addr;

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   m_ethernetBus_p->mLock.m_setAmIOwnerUT = true;
   memset( &IPv4Addr, 0, sizeof( sockaddr_in ) );
   memset( &IPv4_bcastAddr, 0, sizeof( sockaddr_in ) );
   IPv4Addr.sin_addr.s_addr       = 0xC0101001U;
   IPv4Addr.sin_family            = AF_INET;
   IPv4_bcastAddr.sin_addr.s_addr = INADDR_BROADCAST;
   IPv4_bcastAddr.sin_family      = AF_INET;
   EXPECT_CALL( *m_ethernetBus_p, setEnableTickTimer( false ) );
   protocol_p->vLocalIpAddrAssignmentChg( false, IPv4Addr, IPv4_bcastAddr, IPv6Addr );
   delete protocol_p;
   protocol_p = nullptr;

   if( nullptr != m_ethernetBus_p )
   {
      delete m_ethernetBus_p;
      m_ethernetBus_p = nullptr;
   }
}

/// Description:
///    Test functionality of vLocalIpAddrAssignmentChg().
///
/// Expected result:
///    This test case checks when status is connected and validates setEnableTickTimer() and bHasValidMacAddress() functions are getting invoked.
TEST_F( DoIP_Protocol_UT, vLocalIpAddrAssignmentChg_3 )
{
   sockaddr_in  IPv4Addr;
   sockaddr_in  IPv4_bcastAddr;
   sockaddr_in6 IPv6Addr;

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   m_ethernetBus_p->mLock.m_setAmIOwnerUT = true;
   IPv4Addr.sin_addr.s_addr               = 0x011010C0U;
   IPv4Addr.sin_family                    = AF_INET;
   IPv4_bcastAddr.sin_addr.s_addr         = 0xFFFFFFFFU;
   IPv4_bcastAddr.sin_family              = AF_INET;
   EXPECT_CALL( *m_ethernetBus_p, setEnableTickTimer( true ) );
   EXPECT_CALL( *m_ethernetBus_p, bHasValidMacAddress() ).WillOnce( ::testing::Return( false ) );
   protocol_p->vLocalIpAddrAssignmentChg( true, IPv4Addr, IPv4_bcastAddr, IPv6Addr );
   delete protocol_p;
   protocol_p = nullptr;

   if( nullptr != m_ethernetBus_p )
   {
      delete m_ethernetBus_p;
      m_ethernetBus_p = nullptr;
   }
}

/// Description:
///    Test functionality of vDeleteThread().
///    Call vDeleteThread() with , doipThread = nullptr
///
/// Expected result:
///    This test case for the coverage of the vDeleteThread. This test case is only for coverage and as this is void function, validation can not be performed.
TEST_F( DoIP_Protocol_UT, vDeleteThread )
{
   DoIP_IThread* doIPThread_p { nullptr };

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   //function is called for increasing the coverage and since it is void no EXPECT_EQ is possible
   protocol_p->vDeleteThread( doIPThread_p );
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Test functionality of vDeleteThread().
///    Call vDeleteThread() with , doipThread != nullptr
///
/// Expected result:
///    This test case for the coverage of the vDeleteThread. This test case is only for coverage and as this is void function, validation can not be performed.
TEST_F( DoIP_Protocol_UT, vDeleteThread_success )
{
   DoIP_IThread* doIPThread_p { new Mock_DoIP_Thread };

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, doIPThread_p );
   ASSERT_NE( nullptr, protocol_p );
   //function is called for increasing the coverage and since it is void no EXPECT_EQ is possible
   protocol_p->vDeleteThread( doIPThread_p );
   delete protocol_p;
   protocol_p = nullptr;
   delete doIPThread_p;
   doIPThread_p = nullptr;
}

/// Description:
///    Call bAcceptNextConnectionTCP() with oFactory.createConnection() returning NULL
///
///
/// Expected result:
///    No Exceptions occurred
///    mock functions are called
TEST_F( DoIP_Protocol_UT, bAcceptNextConnectionTCP_createConnection_failed )
{
   MockDoIPSocket* mockSocket_p { new MockDoIPSocket() };
   auto            protocol_up { std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, mockSocket_p );
   ASSERT_NE( nullptr, protocol_up );

   protocol_up->m_socketTcpServer_p = mockSocket_p;
   EXPECT_CALL( *mockSocket_p, accept( _, _ ) ).WillOnce( Return( 0 ) );
   protocol_up->bAcceptNextConnectionTCP();

   // cleanup
   protocol_up.reset( nullptr );

   delete mockSocket_p;
   mockSocket_p = nullptr;
}

/// Description:
///    Call bAcceptNextConnectionTCP() with oFactory.createConnection() returning not NULL
///
///
/// Expected result:
///    No Exceptions occurred
///    mock functions are called
TEST_F( DoIP_Protocol_UT, bAcceptNextConnectionTCP_createConnection_success )
{
   MockDoIPSocket* mockSocket_p { new MockDoIPSocket() };
   auto            protocol_up { std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, mockSocket_p );
   ASSERT_NE( nullptr, protocol_up );

   protocol_up->m_socketTcpServer_p = mockSocket_p;

   struct sockaddr_in remoteaddrIn;   //client address

   remoteaddrIn.sin_addr.s_addr = 0x011010C0U;
   remoteaddrIn.sin_family      = AF_INET;
   struct sockaddr* remoteaddr { (struct sockaddr*) &remoteaddrIn };

   EXPECT_CALL( *mockSocket_p, accept( _, _ ) ).WillOnce( testing::DoAll( testing::SetArgPointee<0>( *remoteaddr ), Return( 0 ) ) );

   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).WillOnce( Return( new Mock_DoIP_Thread ) );
   Mock_DoIP_Connection* doIPConnection_p { new Mock_DoIP_Connection( m_factory, *protocol_up, m_socket_p ) };

   ASSERT_NE( nullptr, doIPConnection_p );

   EXPECT_CALL( m_factory, createConnection( _, _ ) ).WillOnce( Return( doIPConnection_p ) );
   protocol_up->bAcceptNextConnectionTCP();

   // cleanup
   protocol_up.reset( nullptr );

   delete doIPConnection_p;
   doIPConnection_p = nullptr;
   delete mockSocket_p;
   mockSocket_p = nullptr;
}

/// Description:
///    Test functionality of bAcceptNextConnectionTCP().
///
/// Expected result:
///    This test case for the coverage of the bAcceptNextConnectionTCP. This test case is only for coverage and as this is void function, validation can not be performed.
TEST_F( DoIP_Protocol_UT, bAcceptNextConnectionTCP_2 )
{
   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   protocol_p->bAcceptNextConnectionTCP();
   delete protocol_p;
   protocol_p = nullptr;
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DoIP_Protocol_UT::bAcceptNextConnectionTCP_Multicast_Broadcast
///    :id: TS_UT_DoIP_Protocol_UT_bAcceptNextConnectionTCP_Multicast_Broadcast
///    :status: accepted
///    :tests: DoIP-031, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that TCP connection ignores packets with multi- or broadcast address as the source IP address.
///
///    Procedure
///    ~~~~~~~~~
///
///    Set multi- or broadcast address for client IP address.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns false
///
///    Test Steps
///    ----------
///
///    1. Set multi- or broadcast address for client IP address.
///    2. Call bAcceptNextConnectionTCP() and verify that the function returns false.
///
///@endverbatim
TEST_F( DoIP_Protocol_UT, bAcceptNextConnectionTCP_Multicast_Broadcast )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "010203040506";
   auto            protocol_up { std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg ) };
   MockDoIPSocket* mockSocket_p { new MockDoIPSocket() };

   protocol_up->m_socketTcpServer_p = mockSocket_p;

   struct sockaddr_in remoteaddr; //client address

   /*
    * Assign the client socket structure as broadcast address
    */
   memset( (char*) &remoteaddr, 0, sizeof( remoteaddr ) );
   remoteaddr.sin_family      = AF_INET;
   remoteaddr.sin_port        = htons( 5555 );;
   remoteaddr.sin_addr.s_addr = htonl( INADDR_BROADCAST );

   struct sockaddr* tmp { (struct sockaddr*) &remoteaddr };

   EXPECT_CALL( *mockSocket_p, accept( _, _ ) ).Times( 1 ).WillOnce(
      testing::DoAll( testing::SetArgPointee<0>( *tmp ), Return( 10 ) ) );

   ASSERT_FALSE( protocol_up->bAcceptNextConnectionTCP() );

   /*
    * Assign the client socket structure as one multicast address in range 224.0.0.0 to 239.255.255.255
    */
   remoteaddr.sin_addr.s_addr = inet_addr( "224.0.0.0" );
   EXPECT_CALL( *mockSocket_p, accept( _, _ ) ).Times( 1 ).WillOnce(
      testing::DoAll( testing::SetArgPointee<0>( *tmp ), Return( 10 ) ) );

   ASSERT_FALSE( protocol_up->bAcceptNextConnectionTCP() );

   /*
    * Assign the client socket structure as one multicast address in range 224.0.0.0 to 239.255.255.255
    */
   remoteaddr.sin_addr.s_addr = inet_addr( "239.255.255.255" );
   EXPECT_CALL( *mockSocket_p, accept( _, _ ) ).Times( 1 ).WillOnce(
      testing::DoAll( testing::SetArgPointee<0>( *tmp ), Return( 10 ) ) );

   ASSERT_FALSE( protocol_up->bAcceptNextConnectionTCP() );

   /*
    * Assign the client socket structure as not multicast nor broadcast address
    */
   remoteaddr.sin_addr.s_addr = inet_addr( "240.0.0.0" );
   EXPECT_CALL( *mockSocket_p, accept( _, _ ) ).Times( 1 ).WillOnce(
      testing::DoAll( testing::SetArgPointee<0>( *tmp ), Return( 10 ) ) );

   ASSERT_TRUE( protocol_up->bAcceptNextConnectionTCP() );

   // cleanup
   protocol_up.reset( nullptr );

   delete mockSocket_p;
   mockSocket_p = nullptr;
}

/// Description:
///    Test functionality of bCheckHeader().
///
/// Expected result:
///    This test case checks the behavior of the function for all the invalid header conditions as well as valid header condition and validates the function return values and NACK code.
TEST_F( DoIP_Protocol_UT, bCheckHeader_1 )
{
   uint8_t respCode;

   m_localCfg.eid = "010203040506";

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   m_udpBuffer[0] = 0x00U;
   m_udpBuffer[1] = 0xFDU;
   m_udpBuffer[2] = 0x01U;
   m_udpBuffer[3] = 0x40U;
   m_udpBuffer[4] = 0x00U;
   m_udpBuffer[5] = 0x00U;
   m_udpBuffer[6] = 0x00U;
   m_udpBuffer[7] = 0x00U;
   bool retVal = protocol_p->bCheckHeader( m_udpBuffer, respCode, false );

   EXPECT_EQ( DOIP_GA_RESPCODE_INVALID_PROTOCOL, respCode );
   EXPECT_EQ( false, retVal );

   m_udpBuffer[0] = 0x02U;
   m_udpBuffer[1] = 0xFDU;
   m_udpBuffer[2] = 0x05U;
   m_udpBuffer[3] = 0x00U;
   m_udpBuffer[4] = 0x00U;
   m_udpBuffer[5] = 0x00U;
   m_udpBuffer[6] = 0x00U;
   m_udpBuffer[7] = 0x00U;
   retVal         = protocol_p->bCheckHeader( m_udpBuffer, respCode, false );
   EXPECT_EQ( DOIP_GA_RESPCODE_PAYLOAD_TYPE_UNSUPPORTED, respCode );
   EXPECT_EQ( false, retVal );

   m_udpBuffer[0] = 0x02U;
   m_udpBuffer[1] = 0xFDU;
   m_udpBuffer[2] = 0x05U;
   m_udpBuffer[3] = 0x00U;
   m_udpBuffer[4] = 0x0CU;
   m_udpBuffer[5] = 0x00U;
   m_udpBuffer[6] = 0x00U;
   m_udpBuffer[7] = 0x00U;
   retVal         = protocol_p->bCheckHeader( m_udpBuffer, respCode, true );
   EXPECT_EQ( DOIP_GA_RESPCODE_INVALID_PAYLOAD_LENGTH_TYPE, respCode );
   EXPECT_EQ( false, retVal );

   respCode       = 0;
   m_udpBuffer[0] = 0x02U;
   m_udpBuffer[1] = 0xFDU;
   m_udpBuffer[2] = 0x01U;
   m_udpBuffer[3] = 0x40U;
   m_udpBuffer[4] = 0x00U;
   m_udpBuffer[5] = 0x00U;
   m_udpBuffer[6] = 0x00U;
   m_udpBuffer[7] = 0x00U;
   retVal         = protocol_p->bCheckHeader( m_udpBuffer, respCode, false );
   EXPECT_EQ( DOIP_DM_ACKCODE_SUCCESS, respCode );
   EXPECT_EQ( true, retVal );
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Test functionality of bCheckHeader().
///
/// Expected result:
///    This test case checks the behavior of the function for all the invalid header conditions as well as valid header condition and validates the function return values and NACK code.
TEST_F( DoIP_Protocol_UT, bCheckHeader_2 )
{
   uint8_t respCode;

   m_localCfg.eid = "010203040506";

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   bool retVal { protocol_p->bCheckHeader( 0x00U, 0xFDU, 0x0001U, 0x0000U, respCode, false ) };

   EXPECT_EQ( DOIP_GA_RESPCODE_INVALID_PROTOCOL, respCode );
   EXPECT_EQ( false, retVal );

   retVal = protocol_p->bCheckHeader( 0x02U, 0xFDU, 0x0001U, 0x0000U, respCode, true );
   EXPECT_EQ( DOIP_GA_RESPCODE_PAYLOAD_TYPE_UNSUPPORTED, respCode );
   EXPECT_EQ( false, retVal );

   retVal = protocol_p->bCheckHeader( 0x02U, 0xFDU, 0x0001U, 256U, respCode, false );
   EXPECT_EQ( DOIP_GA_RESPCODE_EXCEEDS_MAX_REQ_BYTES, respCode );
   EXPECT_EQ( false, retVal );

   retVal = protocol_p->bCheckHeader( 0x02U, 0xFD, 0x8001, 1048598U, respCode, true );
   EXPECT_EQ( DOIP_GA_RESPCODE_EXCEEDS_MAX_REQ_BYTES, respCode );
   EXPECT_EQ( false, retVal );

   retVal = protocol_p->bCheckHeader( 0x02U, 0xFDU, 0x0005U, 13U, respCode, true );
   EXPECT_EQ( DOIP_GA_RESPCODE_INVALID_PAYLOAD_LENGTH_TYPE, respCode );
   EXPECT_EQ( false, retVal );

   respCode = 0x00U;
   retVal   = protocol_p->bCheckHeader( 0x02U, 0xFDU, 0x0005U, 11U, respCode, true );
   EXPECT_EQ( 0x00U, respCode );
   EXPECT_EQ( true, retVal );
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Test functionality of bCheckVersionInfo().
///
/// Expected result:
///    This test case checks the behavior of the function for different protocol versions and inverse protocol versions for different payload lengths and validated the function return value.
TEST_F( DoIP_Protocol_UT, bCheckVersionInfo )
{
   m_localCfg.eid = "010203040506";

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   bool retVal { protocol_p->bCheckVersionInfo( 0x00U, 0xFDU, 0x0000U ) };

   EXPECT_EQ( false, retVal );

   retVal = protocol_p->bCheckVersionInfo( 0x01U, 0xFEU, 0x0001U );
   EXPECT_EQ( false, retVal );

   retVal = protocol_p->bCheckVersionInfo( 0x02U, 0xFDU, 0x0002U );
   EXPECT_EQ( true, retVal );

   retVal = protocol_p->bCheckVersionInfo( 0xFFU, 0x00U, 0x0003U );
   EXPECT_EQ( true, retVal );

   retVal = protocol_p->bCheckVersionInfo( 0xFFU, 0x00U, 0x0005U );
   EXPECT_EQ( false, retVal );

   retVal = protocol_p->bCheckVersionInfo( 0x02U, 0xFDU, 0x0005U );
   EXPECT_EQ( true, retVal );
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Test functionality of bCheckPayloadType().
///
/// Expected result:
///    This test case checks the behavior of the function for all the  valid payload types as well as invalid payload types. Test case validates the return value for the respective cases.
TEST_F( DoIP_Protocol_UT, bCheckPayloadType )
{
   m_localCfg.eid = "010203040506";

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   bool retVal { protocol_p->bCheckPayloadType( 0x0001U, true ) };

   EXPECT_EQ( false, retVal );

   retVal = protocol_p->bCheckPayloadType( 0x0005U, true );
   EXPECT_EQ( true, retVal );

   retVal = protocol_p->bCheckPayloadType( 0x0008U, true );
   EXPECT_EQ( true, retVal );

   retVal = protocol_p->bCheckPayloadType( 0x0000U, true );
   EXPECT_EQ( true, retVal );

   retVal = protocol_p->bCheckPayloadType( 0x0001U, false );
   EXPECT_EQ( true, retVal );

   retVal = protocol_p->bCheckPayloadType( 0x0002U, false );
   EXPECT_EQ( true, retVal );

   retVal = protocol_p->bCheckPayloadType( 0x0003U, false );
   EXPECT_EQ( true, retVal );

   retVal = protocol_p->bCheckPayloadType( 0x4001U, false );
   EXPECT_EQ( true, retVal );

   retVal = protocol_p->bCheckPayloadType( 0x4003U, false );
   EXPECT_EQ( true, retVal );

   retVal = protocol_p->bCheckPayloadType( 0x0000U, false );
   EXPECT_EQ( DOIP_CFG_GenericHeaderIgnoreInvalidUDP, retVal );

   retVal = protocol_p->bCheckPayloadType( 0x0004U, false );
   EXPECT_EQ( DOIP_CFG_GenericHeaderIgnoreInvalidUDP, retVal );

   retVal = protocol_p->bCheckPayloadType( 0x4002U, false );
   EXPECT_EQ( DOIP_CFG_GenericHeaderIgnoreInvalidUDP, retVal );

   retVal = protocol_p->bCheckPayloadType( 0x4004U, false );
   EXPECT_EQ( DOIP_CFG_GenericHeaderIgnoreInvalidUDP, retVal );

   retVal = protocol_p->bCheckPayloadType( 0x0005U, false );
   EXPECT_EQ( false, retVal );

   retVal = protocol_p->bCheckPayloadType( 0x8001U, false );
   EXPECT_EQ( false, retVal );
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Test functionality of bCheckPayloadLength().
///
/// Expected result:
///    This test case checks the behavior of the function for valid and invalid payload length for respective payload types. The the payload types are covered under this test case.
TEST_F( DoIP_Protocol_UT, bCheckPayloadLength )
{
   m_localCfg.eid = "010203040506";

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   bool retVal = protocol_p->bCheckPayloadLength( 0x0001U, 0x0001U );

   EXPECT_EQ( false, retVal );
   retVal = protocol_p->bCheckPayloadLength( 0x0001U, 0x0000U );
   EXPECT_EQ( true, retVal );

   retVal = protocol_p->bCheckPayloadLength( 0x0005U, 0x0008U );
   EXPECT_EQ( false, retVal );
   retVal = protocol_p->bCheckPayloadLength( 0x0005U, 0x0007U );
   EXPECT_EQ( true, retVal );
   retVal = protocol_p->bCheckPayloadLength( 0x0005U, 0x000BU );
   EXPECT_EQ( true, retVal );

   retVal = protocol_p->bCheckPayloadLength( 0x0008U, 0x0003U );
   EXPECT_EQ( false, retVal );
   retVal = protocol_p->bCheckPayloadLength( 0x0008U, 0x0002U );
   EXPECT_EQ( true, retVal );

   retVal = protocol_p->bCheckPayloadLength( 0x8001U, 0x0003U );
   EXPECT_EQ( false, retVal );
   retVal = protocol_p->bCheckPayloadLength( 0x8001U, 0x0006U );
   EXPECT_EQ( true, retVal );

   retVal = protocol_p->bCheckPayloadLength( 0x0002U, 0x0003U );
   EXPECT_EQ( false, retVal );
   retVal = protocol_p->bCheckPayloadLength( 0x0002U, 0x0006U );
   EXPECT_EQ( true, retVal );

   retVal = protocol_p->bCheckPayloadLength( 0x0003U, 0x0003U );
   EXPECT_EQ( false, retVal );
   retVal = protocol_p->bCheckPayloadLength( 0x0003U, 0x0011U );
   EXPECT_EQ( true, retVal );

   retVal = protocol_p->bCheckPayloadLength( 0x4001U, 0x0003U );
   EXPECT_EQ( false, retVal );
   retVal = protocol_p->bCheckPayloadLength( 0x4001U, 0x0000U );
   EXPECT_EQ( true, retVal );

   retVal = protocol_p->bCheckPayloadLength( 0x4003U, 0x0003U );
   EXPECT_EQ( false, retVal );
   retVal = protocol_p->bCheckPayloadLength( 0x4003U, 0x0000U );
   EXPECT_EQ( true, retVal );

   //Default case shall return false
   //retVal = protocol_p->bCheckPayloadLength(0x0000U, 0x0003U);
   //EXPECT_EQ(false, retVal);
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Test functionality of Rxindication() for EntityStatus Message.
///
/// Expected result:
///    This test case checks for coverage of RxIndication() for the case of EntityStatus message.
// This test case is added for test coverage. For functional validation, code changes will be required and hence can not be validated for now
// TO DO: Validation of the functionality after making implementation changes
TEST_F( DoIP_Protocol_UT, vRxIndication_EntityStatus )
{
   sockaddr_in     IPv4Addr;
   MockDoIPSocket* mockSocket_p { new MockDoIPSocket() };

   ASSERT_NE( nullptr, mockSocket_p );

   IPv4Addr.sin_addr.s_addr = 0x011010C0U;
   IPv4Addr.sin_family      = AF_INET;
   m_localCfg.eid           = "010203040506";

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );

   //to increase coverage of vSendMessage()
   protocol_p->m_socketUdp_p = mockSocket_p;
   EXPECT_CALL( *mockSocket_p, sendto( _, _, _, _, _ ) ).WillOnce( Return( 1 ) );

   /* Entity Status Message*/
   m_udpBuffer[0] = 0x02U;
   m_udpBuffer[1] = 0xFDU;
   m_udpBuffer[2] = 0x40U;
   m_udpBuffer[3] = 0x01U;
   m_udpBuffer[4] = 0x00U;
   m_udpBuffer[5] = 0x00U;
   m_udpBuffer[6] = 0x00U;
   m_udpBuffer[7] = 0x00U;
   protocol_p->vRxIndication( m_udpBuffer, 8U, IPv4Addr );
   delete protocol_p;
   protocol_p = nullptr;
   delete mockSocket_p;
   mockSocket_p = nullptr;
}

TEST_F( DoIP_Protocol_UT, vRxIndication_EntityStatus_WithMeasuringPoints )
{
   bool measuringActive { ukernel::Profiler::isActivated() };

   if( measuringActive )
   {
      ukernel::Profiler::deactivate();
   }
   else
   {
      ukernel::Profiler::activate();
   }

   sockaddr_in     IPv4Addr;
   MockDoIPSocket* mockSocket_p { new MockDoIPSocket() };

   ASSERT_NE( nullptr, mockSocket_p );

   IPv4Addr.sin_addr.s_addr = 0x011010C0U;
   IPv4Addr.sin_family      = AF_INET;
   m_localCfg.eid           = "010203040506";

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );

   //to increase coverage of vSendMessage()
   protocol_p->m_socketUdp_p = mockSocket_p;
   EXPECT_CALL( *mockSocket_p, sendto( _, _, _, _, _ ) ).WillOnce( Return( 1 ) );

   /* Entity Status Message*/
   m_udpBuffer[0U] = 0x02U;
   m_udpBuffer[1U] = 0xFDU;
   m_udpBuffer[2U] = 0x40U;
   m_udpBuffer[3U] = 0x01U;
   m_udpBuffer[4U] = 0x00U;
   m_udpBuffer[5U] = 0x00U;
   m_udpBuffer[6U] = 0x00U;
   m_udpBuffer[7U] = 0x00U;
   protocol_p->vRxIndication( m_udpBuffer, 8U, IPv4Addr );
   delete protocol_p;
   protocol_p = nullptr;
   delete mockSocket_p;
   mockSocket_p = nullptr;

   // set to original values
   if( measuringActive )
   {
      ukernel::Profiler::activate();
   }
   else
   {
      ukernel::Profiler::deactivate();
   }
}

/// Description:
///    Test functionality of Rxindication() for Vehicle Identification Message.
///
/// Expected result:
///    This test case checks for coverage of RxIndication() for the case of Vehicle Identification message.
// This test case is added for test coverage. For functional validation, code changes will be required and hence can not be validated for now
// TO DO: Validation of the functionality after making implementation changes
TEST_F( DoIP_Protocol_UT, vRxIndication_VID )
{
   sockaddr_in IPv4Addr;
   uint8_t     EID[6] = { 0x06U, 0x05U, 0x04U, 0x03U, 0x02U, 0x01U };

   IPv4Addr.sin_addr.s_addr = 0x011010C0U;
   IPv4Addr.sin_family      = AF_INET;
   m_localCfg.gid           = "010203040506";

   EXPECT_CALL( *m_ethernetBus_p, bHasValidMacAddress() ).WillOnce( ::testing::Return( true ) );
   EXPECT_CALL( *m_ethernetBus_p, pu8GetMacAddress() ).WillOnce( ::testing::Return( EID ) );
   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   /* Vehicle Identification Message*/
   m_udpBuffer[0] = 0x02U;
   m_udpBuffer[1] = 0xFDU;
   m_udpBuffer[2] = 0x00U;
   m_udpBuffer[3] = 0x01U;
   m_udpBuffer[4] = 0x00U;
   m_udpBuffer[5] = 0x00U;
   m_udpBuffer[6] = 0x00U;
   m_udpBuffer[7] = 0x00U;
   protocol_p->vRxIndication( m_udpBuffer, 8U, IPv4Addr );
   delete protocol_p;
   protocol_p = nullptr;

   if( nullptr != m_ethernetBus_p )
   {
      delete m_ethernetBus_p;
      m_ethernetBus_p = nullptr;
   }
}

/// Description:
///    Test functionality of Rxindication() for Power Mode Message.
///
/// Expected result:
///    This test case checks for coverage of RxIndication() for the case of Power Mode message.
// This test case is added for test coverage. For functional validation, code changes will be required and hence can not be validated for now
// TO DO: Validation of the functionality after making implementation changes
TEST_F( DoIP_Protocol_UT, vRxIndication_PowerMode )
{
   sockaddr_in IPv4Addr;

   IPv4Addr.sin_addr.s_addr = 0x011010C0U;
   IPv4Addr.sin_family      = AF_INET;
   m_localCfg.eid           = "010203040506";

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   /* Power Mode Information Message*/
   m_udpBuffer[0] = 0x02U;
   m_udpBuffer[1] = 0xFDU;
   m_udpBuffer[2] = 0x40U;
   m_udpBuffer[3] = 0x03U;
   m_udpBuffer[4] = 0x00U;
   m_udpBuffer[5] = 0x00U;
   m_udpBuffer[6] = 0x00U;
   m_udpBuffer[7] = 0x00U;
   protocol_p->vRxIndication( m_udpBuffer, 8U, IPv4Addr );
   delete protocol_p;
   protocol_p = nullptr;
}


/// Description:
///    Test functionality of Rxindication() for Power Mode Message.
///
/// Expected result:
///    This test case checks for coverage of RxIndication() for the case of Power Mode message.
// This test case is added for test coverage. For functional validation, code changes will be required and hence can not be validated for now
// TO DO: Validation of the functionality after making implementation changes
TEST_F( DoIP_Protocol_UT, vRxIndication_PowerMode_coverage )
{
   sockaddr_in IPv4Addr;

   IPv4Addr.sin_addr.s_addr = 0x011010C0U;
   IPv4Addr.sin_family      = AF_INET;
   m_localCfg.eid           = "010203040506";

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );

   //to increase coverage of vPowermode_HandleRequest()
   bool returnVal { protocol_p->bRegister( m_mockDoiPServer_p ) };

   EXPECT_EQ( true, returnVal );

   /* Power Mode Information Message*/
   m_udpBuffer[0] = 0x02U;
   m_udpBuffer[1] = 0xFDU;
   m_udpBuffer[2] = 0x40U;
   m_udpBuffer[3] = 0x03U;
   m_udpBuffer[4] = 0x00U;
   m_udpBuffer[5] = 0x00U;
   m_udpBuffer[6] = 0x00U;
   m_udpBuffer[7] = 0x00U;

   protocol_p->vRxIndication( m_udpBuffer, 8U, IPv4Addr );
   returnVal = protocol_p->bRemove( m_mockDoiPServer_p );
   EXPECT_EQ( true, returnVal );
   delete protocol_p;
   protocol_p = nullptr;
}

/// Description:
///    Test functionality of Rxindication() for Vehicle Identification Message.
///
/// Expected result:
///    This test case checks for coverage of RxIndication() for the case of Vehicle Identification message with Entity ID.
// This test case is added for test coverage. For functional validation, code changes will be required and hence can not be validated for now
// TO DO: Validation of the functionality after making implementation changes
TEST_F( DoIP_Protocol_UT, vRxIndication_VIDwithEID )
{
   sockaddr_in IPv4Addr;
   uint8_t     EID[6] = { 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };

   IPv4Addr.sin_addr.s_addr = 0x011010C0U;
   IPv4Addr.sin_family      = AF_INET;
   m_localCfg.gid           = "060504030201";

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   /* Vehicle Identification with EID */
   m_udpBuffer[0]  = 0x02U;
   m_udpBuffer[1]  = 0xFDU;
   m_udpBuffer[2]  = 0x00U;
   m_udpBuffer[3]  = 0x02U;
   m_udpBuffer[4]  = 0x00U;
   m_udpBuffer[5]  = 0x00U;
   m_udpBuffer[6]  = 0x00U;
   m_udpBuffer[7]  = 0x06U;
   m_udpBuffer[8]  = 0x01U;
   m_udpBuffer[9]  = 0x02U;
   m_udpBuffer[10] = 0x03U;
   m_udpBuffer[11] = 0x04U;
   m_udpBuffer[12] = 0x05U;
   m_udpBuffer[13] = 0x06U;
   EXPECT_CALL( *m_ethernetBus_p, bHasValidMacAddress() ).Times( 2 ).WillOnce( ::testing::Return( true ) )
   .WillOnce( ::testing::Return( true ) );
   EXPECT_CALL( *m_ethernetBus_p, pu8GetMacAddress() ).Times( 2 ).WillOnce( ::testing::Return( EID ) )
   .WillOnce( ::testing::Return( EID ) );
   protocol_p->vRxIndication( m_udpBuffer, 14U, IPv4Addr );
   delete protocol_p;
   protocol_p = nullptr;

   if( nullptr != m_ethernetBus_p )
   {
      delete m_ethernetBus_p;
      m_ethernetBus_p = nullptr;
   }
}

/// Description:
///    Test functionality of Rxindication() for Vehicle Identification Message.
///
/// Expected result:
///    This test case checks for coverage of RxIndication() for the case of Vehicle Identification message with Vehicle Identification number.
// This test case is added for test coverage. For functional validation, code changes will be required and hence can not be validated for now
// TO DO: Validation of the functionality after making implementation changes
TEST_F( DoIP_Protocol_UT, vRxIndication_VIDwithVIN )
{
   sockaddr_in IPv4Addr;
   uint8_t     EID[6] = { 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U };

   IPv4Addr.sin_addr.s_addr          = 0x011010C0U;
   IPv4Addr.sin_family               = AF_INET;
   m_localCfg.gid                    = "010203040506";
   m_localCfg.m_bUseGIDVINStatusByte = true;

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   /* Vehicle Identification with VIN */
   m_udpBuffer[0]  = 0x02U;
   m_udpBuffer[1]  = 0xFDU;
   m_udpBuffer[2]  = 0x00U;
   m_udpBuffer[3]  = 0x03U;
   m_udpBuffer[4]  = 0x00U;
   m_udpBuffer[5]  = 0x00U;
   m_udpBuffer[6]  = 0x00U;
   m_udpBuffer[7]  = 0x11U;
   m_udpBuffer[8]  = 0x01U;
   m_udpBuffer[9]  = 0x02U;
   m_udpBuffer[10] = 0x03U;
   m_udpBuffer[11] = 0x04U;
   m_udpBuffer[12] = 0x05U;
   m_udpBuffer[13] = 0x06U;
   m_udpBuffer[14] = 0x07U;
   m_udpBuffer[15] = 0x08U;
   m_udpBuffer[16] = 0x09U;
   m_udpBuffer[17] = 0x01U;
   m_udpBuffer[18] = 0x02U;
   m_udpBuffer[19] = 0x03U;
   m_udpBuffer[20] = 0x04U;
   m_udpBuffer[21] = 0x05U;
   m_udpBuffer[22] = 0x06U;
   m_udpBuffer[23] = 0x07U;
   m_udpBuffer[24] = 0x08U;
   protocol_p->vSetStaticVIN( m_vinArray, 17U );
   EXPECT_CALL( *m_ethernetBus_p, bHasValidMacAddress() ).WillOnce( ::testing::Return( true ) );
   EXPECT_CALL( *m_ethernetBus_p, pu8GetMacAddress() ).WillOnce( ::testing::Return( EID ) );
   protocol_p->vRxIndication( m_udpBuffer, 25U, IPv4Addr );
   delete protocol_p;
   protocol_p = nullptr;

   if( nullptr != m_ethernetBus_p )
   {
      delete m_ethernetBus_p;
      m_ethernetBus_p = nullptr;
   }
}

/// Description:
///    Test functionality of Rxindication() for Invalid Message reception. (Negative Test case)
///
/// Expected result:
///    This test case checks for coverage of RxIndication() for the case of Invalid message reception.
// This test case is added for test coverage. For functional validation, code changes will be required and hence can not be validated for now
// TO DO: Validation of the functionality after making implementation changes
TEST_F( DoIP_Protocol_UT, vRxIndication_InvalidConditions )
{
   sockaddr_in IPv4Addr;

   IPv4Addr.sin_addr.s_addr = 0x011010C0U;
   IPv4Addr.sin_family      = AF_INET;
   m_localCfg.eid           = "010203040506";

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   /* Invalid Protocol Version */
   m_udpBuffer[0] = 0x00U;
   m_udpBuffer[1] = 0xFDU;
   protocol_p->vRxIndication( m_udpBuffer, 8U, IPv4Addr );
   /* Invalid length of the message */
   m_udpBuffer[0] = 0x02U;
   m_udpBuffer[1] = 0xFDU;
   m_udpBuffer[2] = 0x80U;
   m_udpBuffer[3] = 0x01U;
   protocol_p->vRxIndication( m_udpBuffer, 4U, IPv4Addr );
   delete protocol_p;
   protocol_p = nullptr;

   if( nullptr != m_ethernetBus_p )
   {
      delete m_ethernetBus_p;
      m_ethernetBus_p = nullptr;
   }
}

/// Description:
///    Test functionality of Rxindication() for Messages which need to be ignored by DOIP module. (Negative Test case)
///
/// Expected result:
///    This test case checks for coverage of RxIndication() for the case of messages which need to be discarded by DOIP Module i.e. Generic Header Negative ACk Message, Vehicle Identification response, Power mode response and Entity Status response message.
// This test case is added for test coverage. For functional validation, code changes will be required and hence can not be validated for now
// TO DO: Validation of the functionality after making implementation changes
TEST_F( DoIP_Protocol_UT, vRxIndication_MessageToBeIgnored )
{
   sockaddr_in IPv4Addr;

   IPv4Addr.sin_addr.s_addr = 0x011010C0U;
   IPv4Addr.sin_family      = AF_INET;
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "010203040506";

   DoIP_Protocol* protocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_p );
   /* Reception of Generic Header Negative Acknowledge Message */
   m_udpBuffer[0] = 0x02U;
   m_udpBuffer[1] = 0xFDU;
   m_udpBuffer[2] = 0x00U;
   m_udpBuffer[3] = 0x00U;
   m_udpBuffer[4] = 0x00U;
   m_udpBuffer[5] = 0x00U;
   m_udpBuffer[6] = 0x00U;
   m_udpBuffer[7] = 0x01U;
   m_udpBuffer[8] = 0x01U;
   protocol_p->vRxIndication( m_udpBuffer, 9U, IPv4Addr );
   /* Reception of Vehicle Identification Response Message */
   m_udpBuffer[0] = 0x02U;
   m_udpBuffer[1] = 0xFDU;
   m_udpBuffer[2] = 0x00U;
   m_udpBuffer[3] = 0x04U;
   m_udpBuffer[4] = 0x00U;
   m_udpBuffer[5] = 0x00U;
   m_udpBuffer[6] = 0x00U;
   m_udpBuffer[7] = 0x21U;
   /*If Vehicle Identification Response Message is received, DoIP module will ignore it and hence 8-40 bytes will not be considered */
   protocol_p->vRxIndication( m_udpBuffer, 41U, IPv4Addr );
   /* Reception of Entity status Response Message */
   m_udpBuffer[0] = 0x02U;
   m_udpBuffer[1] = 0xFDU;
   m_udpBuffer[2] = 0x40U;
   m_udpBuffer[3] = 0x02U;
   m_udpBuffer[4] = 0x00U;
   m_udpBuffer[5] = 0x00U;
   m_udpBuffer[6] = 0x00U;
   m_udpBuffer[7] = 0x07U;
   /*If Vehicle Identification Response Message is received, DoIP module will ignore it and hence 8-15 bytes will not be considered */
   protocol_p->vRxIndication( m_udpBuffer, 15U, IPv4Addr );
   /* Reception of Diagnostic Power mode information Response Message */
   m_udpBuffer[0] = 0x02U;
   m_udpBuffer[1] = 0xFDU;
   m_udpBuffer[2] = 0x40U;
   m_udpBuffer[3] = 0x04U;
   m_udpBuffer[4] = 0x00U;
   m_udpBuffer[5] = 0x00U;
   m_udpBuffer[6] = 0x00U;
   m_udpBuffer[7] = 0x01U;
   /*If Vehicle Identification Response Message is received, DoIP module will ignore it and hence 8th byte will not be considered */
   protocol_p->vRxIndication( m_udpBuffer, 9U, IPv4Addr );
   delete protocol_p;
   protocol_p = nullptr;

   if( nullptr != m_ethernetBus_p )
   {
      delete m_ethernetBus_p;
      m_ethernetBus_p = nullptr;
   }
}

/// Description:
///    test the functionality of FindConnection when Socket is found and bRemove is true.
///
/// Expected result:
///    the DoIP_Connection is removed from DoIP_Connections
TEST_F( DoIP_Protocol_UT, FindConnection_iSocket_Found_bRemove_true )
{
   auto protocol = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).WillOnce( ::testing::Return( new Mock_DoIP_Thread ) );
   auto lpDoIPConnection = std::make_unique<Mock_DoIP_Connection>( m_factory, *protocol, m_socket_p );

   protocol->getDoIP_Connections().push_back( lpDoIPConnection.get() );

   int  iSocket { 1 };
   bool bRemove { true };

   EXPECT_CALL( *(Mock_DoIP_Connection*) ( lpDoIPConnection.get() ), iGetSocket() ).WillRepeatedly( Return( 1 ) );
   protocol->FindConnection( iSocket, bRemove );
   EXPECT_EQ( true, protocol->getDoIP_Connections().empty() );
}

/// Description:
///    test the functionality of FindConnection when Socket is found and bRemove is false.
///
/// Expected result:
///    the DoIP_Connection is still in DoIP_Connections list
TEST_F( DoIP_Protocol_UT, FindConnection_iSocket_Found_bRemove_false )
{
   auto protocol = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).WillOnce( ::testing::Return( new Mock_DoIP_Thread ) );
   auto lpDoIPConnection = std::make_unique<Mock_DoIP_Connection>( m_factory, *protocol, m_socket_p );

   protocol->getDoIP_Connections().push_back( lpDoIPConnection.get() );

   int  iSocket { 1 };
   bool bRemove { false };

   EXPECT_CALL( *(Mock_DoIP_Connection*) ( lpDoIPConnection.get() ), iGetSocket() ).WillRepeatedly( Return( 1 ) );
   protocol->FindConnection( iSocket, bRemove );
   EXPECT_EQ( false, protocol->getDoIP_Connections().empty() );
}

/// Description:
///    test the functionality of FindConnection when Socket is not found
///
/// Expected result:
///    the DoIP_Connection is removed from DoIP_Connections
TEST_F( DoIP_Protocol_UT, FindConnection_iSocket_Not_Found )
{
   auto protocol = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).WillOnce( ::testing::Return( new Mock_DoIP_Thread ) );
   auto lpDoIPConnection = std::make_unique<Mock_DoIP_Connection>( m_factory, *protocol, m_socket_p );

   protocol->getDoIP_Connections().push_back( lpDoIPConnection.get() );

   int  iSocket = 1;
   bool bRemove = true;

   EXPECT_CALL( *(Mock_DoIP_Connection*) ( lpDoIPConnection.get() ), iGetSocket() ).WillRepeatedly( Return( 2 ) );
   protocol->FindConnection( iSocket, bRemove );
   EXPECT_EQ( false, protocol->getDoIP_Connections().empty() );
}

/// Description:
///    test the functionality of bIsSourceAddressRegisteredToOtherConnection
///
/// Expected result:
///    Return true
TEST_F( DoIP_Protocol_UT, bIsSourceAddressRegisteredToOtherConnection_OK )
{
   auto protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   EXPECT_CALL( *m_socket_p, getFd() ).WillRepeatedly( ::testing::Return( 1 ) );
   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).WillOnce( ::testing::Return( new Mock_DoIP_Thread ) );
   DoIP_Connection* lpDoIPConnection { new Mock_DoIP_Connection( m_factory, *protocol_up, m_socket_p ) };
   uint16_t         sourceAddr = 0x0102U;
   DoIP_Connection* poOther    = nullptr;

   protocol_up->getDoIP_Connections().push_back( lpDoIPConnection );
   EXPECT_CALL( *(Mock_DoIP_Connection*) ( lpDoIPConnection ), bConnectionIsActive() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(Mock_DoIP_Connection*) ( lpDoIPConnection ), u16GetTesterAddress() ).WillRepeatedly( Return( sourceAddr ) );
   EXPECT_CALL( *(Mock_DoIP_Connection*) ( lpDoIPConnection ), bCheckRoutingActivationRegistrationStatus( _ ) ).WillRepeatedly( Return( true ) );
   EXPECT_EQ( true, protocol_up->bIsSourceAddressRegisteredToOtherConnection( nullptr, sourceAddr, &poOther ) );

   // cleanup
   protocol_up.reset( nullptr );

   delete lpDoIPConnection;
   lpDoIPConnection = nullptr;
}

/// Description:
///    test the functionality of notifyAliveCheckResult
///
/// Expected result:
///    notifyAliveCheckResult will be called
TEST_F( DoIP_Protocol_UT, notifyAliveCheckResult_OK )
{
   auto protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   EXPECT_CALL( *m_socket_p, getFd() ).WillRepeatedly( ::testing::Return( 1 ) );
   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).WillOnce( ::testing::Return( new Mock_DoIP_Thread ) );
   DoIP_Connection* lpDoIPConnection { new Mock_DoIP_Connection( m_factory, *protocol_up, m_socket_p ) };
   uint16_t         sourceAddr { 0x0102U };

   protocol_up->getDoIP_Connections().push_back( lpDoIPConnection );
   EXPECT_CALL( *(Mock_DoIP_Connection*) ( lpDoIPConnection ), bConnectionIsActive() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(Mock_DoIP_Connection*) ( lpDoIPConnection ), u16GetTesterAddress() ).WillRepeatedly( Return( sourceAddr ) );
   EXPECT_CALL( *(Mock_DoIP_Connection*) ( lpDoIPConnection ), bCheckRoutingActivationRegistrationStatus( _ ) ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(Mock_DoIP_Connection*) ( lpDoIPConnection ), onAliveCheckResult( _, _ ) ).Times( 1 );
   protocol_up->notifyAliveCheckResult( nullptr, sourceAddr, true );

   // cleanup
   protocol_up.reset( nullptr );

   delete lpDoIPConnection;
   lpDoIPConnection = nullptr;
}

/// Description:
///    test the functionality of bIsSourceAddressNotYetRegistered when it is already registered
///
/// Expected result:
///    return false
TEST_F( DoIP_Protocol_UT, bIsSourceAddressNotYetRegistered_Registered )
{
   auto protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   EXPECT_CALL( *m_socket_p, getFd() ).WillRepeatedly( ::testing::Return( 1 ) );
   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).WillOnce( ::testing::Return( new Mock_DoIP_Thread ) );
   DoIP_Connection* lpDoIPConnection { new Mock_DoIP_Connection( m_factory, *protocol_up, m_socket_p ) };
   uint16_t         sourceAddr { 0x0102U };

   protocol_up->getDoIP_Connections().push_back( lpDoIPConnection );
   EXPECT_CALL( *(Mock_DoIP_Connection*) ( lpDoIPConnection ), bConnectionIsActive() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *(Mock_DoIP_Connection*) ( lpDoIPConnection ), u16GetTesterAddress() ).WillRepeatedly( Return( sourceAddr ) );
   EXPECT_CALL( *(Mock_DoIP_Connection*) ( lpDoIPConnection ), bCheckRoutingActivationRegistrationStatus( _ ) ).WillRepeatedly( Return( true ) );
   EXPECT_EQ( false, protocol_up->bIsSourceAddressNotYetRegistered( sourceAddr ) );

   // cleanup
   protocol_up.reset( nullptr );

   delete lpDoIPConnection;
   lpDoIPConnection = nullptr;
}

/// Description:
///    Call Interface methods to satisfy code coverage.
///
/// Expected result:
///    No return values
TEST_F( DoIP_Protocol_UT, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   auto    protocol                 = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );
   uint8_t AuthenticationResData[4] = { 0x01U, 0x02U, 0x03U, 0x04U };

   EXPECT_CALL( *m_socket_p, getFd() ).WillRepeatedly( ::testing::Return( 1 ) );
   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).WillOnce( ::testing::Return( new Mock_DoIP_Thread ) );
   DoIP_Connection* lpDoIPConnection { new Mock_DoIP_Connection( m_factory, *protocol, m_socket_p ) };

   protocol->getDoIP_Connections().push_back( lpDoIPConnection );
   EXPECT_CALL( *(Mock_DoIP_Connection*) ( lpDoIPConnection ), vTraceStackDump() ).Times( 1 );
   protocol->vTraceStackDump();
   EXPECT_CALL( *(Mock_DoIP_Connection*) ( lpDoIPConnection ), vRoutingActivationAuthenticationResp( _, _ ) ).Times( 1 );
   protocol->vRoutingActivationAuthenticationResp( true, AuthenticationResData );
   protocol->getDoIP_Connections().push_back( nullptr );
   EXPECT_CALL( *(Mock_DoIP_Connection*) ( lpDoIPConnection ), vConnectionClose() ).Times( 1 );
   EXPECT_CALL( *(Mock_DoIP_Connection*) ( lpDoIPConnection ), join() ).Times( 1 );
   protocol->vConnectionCloseAll(); // this function will delete the lpDoIPConnection, no delete is needed.
}


/// Description:
///    Call bReadNextFrameUDP, set mock socket->recvfrom to return value>0
///
///
/// Expected result:
///    bReadNextFrameUDP returns true
///    mock socket->recvfrom called
///    mock socket->getFd called
TEST_F( DoIP_Protocol_UT, bReadNextFrameUDP_success )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "010203040506";

   auto            protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );
   MockDoIPSocket* mockSocket_p { new MockDoIPSocket() };

   ASSERT_NE( nullptr, protocol_up );
   ASSERT_NE( nullptr, mockSocket_p );


   struct sockaddr_in remoteaddr;   //client address

   remoteaddr.sin_addr.s_addr = 0x011010C0U;
   remoteaddr.sin_family      = AF_INET;
   struct sockaddr* tmp { (struct sockaddr*) &remoteaddr };

   EXPECT_CALL( *mockSocket_p, recvfrom( _, _, _, _, _ ) ).Times( 1 ).WillOnce(
      testing::DoAll( testing::SetArgPointee<3>( *tmp ), Return( 12 ) )
      );
   ASSERT_TRUE( protocol_up->bReadNextFrameUDP( mockSocket_p ) );

   // cleanup
   protocol_up.reset( nullptr );

   delete mockSocket_p;
   mockSocket_p = nullptr;
}

/// Description:
///    Call bReadNextFrameUDP, set mock socket->recvfrom to return 0
///
///
/// Expected result:
///    bReadNextFrameUDP returns false
///    mock socket->recvfrom called
///    mock socket->getFd called
TEST_F( DoIP_Protocol_UT, bReadNextFrameUDP_failed )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "010203040506";
   auto            protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );
   MockDoIPSocket* mockSocket_p { new MockDoIPSocket() };

   ASSERT_NE( nullptr, protocol_up );
   ASSERT_NE( nullptr, mockSocket_p );

   EXPECT_CALL( *mockSocket_p, recvfrom( _, _, _, _, _ ) ).Times( 1 ).WillOnce( Return( 0 ) );
   ASSERT_FALSE( protocol_up->bReadNextFrameUDP( mockSocket_p ) );

   // cleanup
   protocol_up.reset( nullptr );

   delete mockSocket_p;
   mockSocket_p = nullptr;
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: DoIP_Protocol_UT::bReadNextFrameUDP_Multicast_Broadcast
///    :id: TS_UT_DoIP_Protocol_UT_bReadNextFrameUDP_Multicast_Broadcast
///    :status: accepted
///    :tests: DoIP-031, [[tr_link_pubif_testspec()]]
///    :tags: test_req_based
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that UDP connection ignores packets with multi- or broadcast address as the source IP address.
///
///    Procedure
///    ~~~~~~~~~
///
///    Set multi- or broadcast address for client IP address.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Verify that the function returns false
///
///    Test Steps
///    ----------
///
///    1. Set multi- or broadcast address for client IP address.
///    2. Call bReadNextFrameUDP() and verify that the function returns false.
///
///@endverbatim
TEST_F( DoIP_Protocol_UT, bReadNextFrameUDP_Multicast_Broadcast )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "010203040506";
   auto            protocol_up { std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg ) };
   MockDoIPSocket* mockSocket_p { new MockDoIPSocket() };

   struct sockaddr_in remoteaddr; //client address

   /*
    * Bind to the proper port number with the IP address
    * specified as INADDR_ANY.
    */
   memset( reinterpret_cast<char*>( &remoteaddr ), 0, sizeof( remoteaddr ) );
   remoteaddr.sin_family      = AF_INET;
   remoteaddr.sin_port        = htons( 5555 );;
   remoteaddr.sin_addr.s_addr = htonl( INADDR_BROADCAST );

   struct sockaddr* tmp { reinterpret_cast<struct sockaddr*>( &remoteaddr ) };

   EXPECT_CALL( *mockSocket_p, recvfrom( _, _, _, _, _ ) ).Times( 1 ).WillOnce(
      testing::DoAll( testing::SetArgPointee<3>( *tmp ), Return( 10 ) ) );
   ASSERT_FALSE( protocol_up->bReadNextFrameUDP( mockSocket_p ) );

   /*
    * Assign the client socket structure as one multicast address in range 224.0.0.0 to 239.255.255.255
    */
   remoteaddr.sin_addr.s_addr = inet_addr( "224.0.0.0" );
   EXPECT_CALL( *mockSocket_p, recvfrom( _, _, _, _, _ ) ).Times( 1 ).WillOnce(
      testing::DoAll( testing::SetArgPointee<3>( *tmp ), Return( 10 ) ) );
   ASSERT_FALSE( protocol_up->bReadNextFrameUDP( mockSocket_p ) );

   /*
    * Assign the client socket structure as one multicast address in range 224.0.0.0 to 239.255.255.255
    */
   remoteaddr.sin_addr.s_addr = inet_addr( "239.255.255.255" );
   EXPECT_CALL( *mockSocket_p, recvfrom( _, _, _, _, _ ) ).Times( 1 ).WillOnce(
      testing::DoAll( testing::SetArgPointee<3>( *tmp ), Return( 10 ) ) );
   ASSERT_FALSE( protocol_up->bReadNextFrameUDP( mockSocket_p ) );

   /*
    * Assign the client socket structure as not multicast nor broadcast address
    */
   remoteaddr.sin_addr.s_addr = inet_addr( "240.0.0.0" );
   EXPECT_CALL( *mockSocket_p, recvfrom( _, _, _, _, _ ) ).Times( 1 ).WillOnce(
      testing::DoAll( testing::SetArgPointee<3>( *tmp ), Return( 10 ) ) );
   ASSERT_TRUE( protocol_up->bReadNextFrameUDP( mockSocket_p ) );

   // cleanup
   protocol_up.reset( nullptr );

   delete mockSocket_p;
   mockSocket_p = nullptr;
}

/// Description:
///    Call pvTCPServerThread with nullptr
///
/// Expected result:
///    pvTCPServerThread returns nullptr
TEST_F( DoIP_Protocol_UT, pvTCPServerThread )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "010203040506";

   auto           protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );
   DoIP_Protocol* testprotocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   ASSERT_NE( nullptr, protocol_up );
   ASSERT_NE( nullptr, testprotocol_p );

   MockDoIPSocket* mockSocket_p { new MockDoIPSocket() };

   ASSERT_NE( nullptr, mockSocket_p );
   testprotocol_p->m_socketTcpServer_p = mockSocket_p;


   struct sockaddr_in remoteaddr;   //client address

   remoteaddr.sin_addr.s_addr = 0x011010C0U;
   remoteaddr.sin_family      = AF_INET;
   struct sockaddr* tmp { (struct sockaddr*) &remoteaddr };

   EXPECT_CALL( *mockSocket_p, accept( _, _ ) ).Times( 2 )
   .WillOnce( testing::DoAll( testing::SetArgPointee<0>( *tmp ), Return( 0 ) ) )
   .WillOnce( testing::DoAll( testing::SetArgPointee<0>( *tmp ), Return( -1 ) ) );
   ASSERT_EQ( nullptr, protocol_up->pvTCPServerThread( testprotocol_p ) );

   // cleanup
   protocol_up.reset( nullptr );

   delete mockSocket_p;
   mockSocket_p = nullptr;
   delete testprotocol_p;
   testprotocol_p = nullptr;
}


/// Description:
///    Call onEvent( TimeoutVehicleAnnouncement&)
///    set m_localCfg.vehicle_Announcement_Repetition = 3
///    to test if( DoIPUDPDiscoveryCounter >= m_vehicleAnnouncementRepetition ) is false
///
/// Expected result:
///    onEvent tested for if( DoIPUDPDiscoveryCounter >= m_vehicleAnnouncementRepetition ) fails
TEST_F( DoIP_Protocol_UT, events_TimeoutVehicleAnnouncement_case1 )
{
   m_localCfg.portNumber                      = m_port;
   m_localCfg.localTargetSA                   = m_targetAddress;
   m_localCfg.eid                             = "010203040506";
   m_localCfg.vehicle_Announcement_Repetition = 3;

   auto protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   ASSERT_NE( nullptr, protocol_up );

   DoIP_Protocol::TimeoutVehicleAnnouncement testobj1;

   EXPECT_CALL( *m_ethernetBus_p, bIsListenToAllDevicesRequested() ).Times( 1 ).WillRepeatedly( ::testing::Return( true ) );
   protocol_up->onEvent( testobj1 );
}

/// Description:
///    Call onEvent( TimeoutVehicleAnnouncement&)
///    set m_localCfg.vehicle_Announcement_Repetition = 1
///    to test if( DoIPUDPDiscoveryCounter >= m_vehicleAnnouncementRepetition ) is true
///
/// Expected result:
///    onEvent tested for if( DoIPUDPDiscoveryCounter >= m_vehicleAnnouncementRepetition ) pass
TEST_F( DoIP_Protocol_UT, events_TimeoutVehicleAnnouncement_case2 )
{
   m_localCfg.portNumber                      = m_port;
   m_localCfg.localTargetSA                   = m_targetAddress;
   m_localCfg.eid                             = "010203040506";
   m_localCfg.vehicle_Announcement_Repetition = 1;

   auto protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   ASSERT_NE( nullptr, protocol_up );

   DoIP_Protocol::TimeoutVehicleAnnouncement testobj1;

   EXPECT_CALL( *m_ethernetBus_p, bIsListenToAllDevicesRequested() ).Times( 1 ).WillRepeatedly( ::testing::Return( true ) );
   protocol_up->onEvent( testobj1 );
}


/// Description:
///    Call vOpenUDP()
///    depending on vehicle_Announcement_Repetition we expect different behaviour
///    vehicle_Announcement_Repetition == 0 --> no call of bIsListenToAllDevicesRequested is expected
///                                         --> m_timerVehicleAnnouncement is not started
///
/// Expected result:
///    no call on bIsListenToAllDevicesRequested and m_timerVehicleAnnouncement is not started
TEST_F( DoIP_Protocol_UT, vOpenUDP_Repetition0 )
{
   m_localCfg.portNumber                      = m_port;
   m_localCfg.localTargetSA                   = m_targetAddress;
   m_localCfg.eid                             = "010203040506";
   m_localCfg.vehicle_Announcement_Repetition = 0;

   EXPECT_CALL( m_factory, createTimer() ).Times( 1 ).WillRepeatedly( ::testing::Return( nullptr ) );

   auto protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   ASSERT_NE( nullptr, protocol_up );

   EXPECT_CALL( *m_ethernetBus_p, bIsListenToAllDevicesRequested() ).Times( 0 ).WillRepeatedly( ::testing::Return( true ) );

   protocol_up->vOpenUDP();
   // check that timer is not started, since vehicle_Announcement_Repetition == 0
   EXPECT_FALSE( protocol_up->m_timerVehicleAnnouncement.isRunning() );
}

/// Description:
///    Call vOpenUDP()
///    depending on vehicle_Announcement_Repetition we expect different behaviour
///    vehicle_Announcement_Repetition == 1 --> one call of bIsListenToAllDevicesRequested is expected
///                                         --> m_timerVehicleAnnouncement is not started
///
/// Expected result:
///    one call of bIsListenToAllDevicesRequested and m_timerVehicleAnnouncement is not started
TEST_F( DoIP_Protocol_UT, vOpenUDP_Repetition1 )
{
   m_localCfg.portNumber                      = m_port;
   m_localCfg.localTargetSA                   = m_targetAddress;
   m_localCfg.eid                             = "010203040506";
   m_localCfg.vehicle_Announcement_Repetition = 1;

   EXPECT_CALL( m_factory, createTimer() ).Times( 1 ).WillRepeatedly( ::testing::Return( nullptr ) );
   auto protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   ASSERT_NE( nullptr, protocol_up );

   EXPECT_CALL( *m_ethernetBus_p, bIsListenToAllDevicesRequested() ).Times( 1 ).WillRepeatedly( ::testing::Return( true ) );

   protocol_up->vOpenUDP();
   // check that timer is not started, since vehicle_Announcement_Repetition == 1
   EXPECT_FALSE( protocol_up->m_timerVehicleAnnouncement.isRunning() );
}


/// Description:
///    Call vOpenUDP()
///    depending on vehicle_Announcement_Repetition we expect different behaviour
///    vehicle_Announcement_Repetition == 2 --> one call of bIsListenToAllDevicesRequested is expected
///                                         --> m_timerVehicleAnnouncement is started
///
/// Expected result:
///    one call of bIsListenToAllDevicesRequested and m_timerVehicleAnnouncement is started
TEST_F( DoIP_Protocol_UT, vOpenUDP_Repetition2 )
{
   m_localCfg.portNumber                      = m_port;
   m_localCfg.localTargetSA                   = m_targetAddress;
   m_localCfg.eid                             = "010203040506";
   m_localCfg.vehicle_Announcement_Repetition = 2;

   EXPECT_CALL( m_factory, createTimer() ).Times( 1 ).WillRepeatedly( ::testing::Return( nullptr ) );
   auto protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   ASSERT_NE( nullptr, protocol_up );

   EXPECT_CALL( *m_ethernetBus_p, bIsListenToAllDevicesRequested() ).Times( 1 ).WillRepeatedly( ::testing::Return( true ) );

   protocol_up->vOpenUDP();
   // check that timer is started, since vehicle_Announcement_Repetition == 2
   EXPECT_TRUE( protocol_up->m_timerVehicleAnnouncement.isRunning() );
}


/// Description:
///    Call onEvent( EventConnectionDead&)
///    store Mock_DoIP_Connection into oDoIP_Connections
///    test when DoIP_Connection->isDead() is true
///
/// Expected result:
///    DoIP_Connection->isDead() is called
///    DoIP_Connection->join() is called
///    stored Mock_DoIP_Connection ptr is deleted from oDoIP_Connections
///    oDoIP_Connections list is empty
TEST_F( DoIP_Protocol_UT, events_EventConnection_Dead_true )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "010203040506";

   auto                               protocol_up { std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg ) };
   DoIP_Protocol::EventConnectionDead testobj1;

   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).Times( 1 ).WillRepeatedly( ::testing::Return( new Mock_DoIP_Thread ) );
   Mock_DoIP_Connection* lpDoIPConnection1_p { new Mock_DoIP_Connection( m_factory, *protocol_up, m_socket_p ) };

   ASSERT_NE( nullptr, protocol_up );
   ASSERT_NE( nullptr, lpDoIPConnection1_p );

   protocol_up->getDoIP_Connections().push_back( lpDoIPConnection1_p );

   EXPECT_EQ( 1, protocol_up->getDoIP_Connections().size() );

   EXPECT_CALL( *lpDoIPConnection1_p, isDead() ).Times( 1 ).WillOnce( Return( true ) );
   EXPECT_CALL( *lpDoIPConnection1_p, join() ).Times( 1 );

   protocol_up->onEvent( testobj1 );

   EXPECT_EQ( 0, protocol_up->getDoIP_Connections().size() );

   // lpDoIPConnection1_p will be deleted inside event() ,so it is not deleted here
   lpDoIPConnection1_p = nullptr;
}

/// Description:
///    Call onEvent( EventConnectionDead&)
///    store Mock_DoIP_Connection into oDoIP_Connections
///    test when DoIP_Connection->isDead() is false
///
/// Expected result:
///    DoIP_Connection->isDead() is called
///    stored Mock_DoIP_Connection ptr is not deleted from oDoIP_Connections
///    oDoIP_Connections list is not empty
TEST_F( DoIP_Protocol_UT, events_EventConnection_Dead_false )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "010203040506";

   auto                               protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );
   DoIP_Protocol::EventConnectionDead testobj1;

   EXPECT_CALL( m_factory, createThread( "DoIP@TCP" ) ).Times( 1 ).WillRepeatedly( ::testing::Return( new Mock_DoIP_Thread ) );
   Mock_DoIP_Connection* lpDoIPConnection1_p { new Mock_DoIP_Connection( m_factory, *protocol_up, m_socket_p ) };

   ASSERT_NE( nullptr, protocol_up );
   ASSERT_NE( nullptr, lpDoIPConnection1_p );

   protocol_up->getDoIP_Connections().push_back( lpDoIPConnection1_p );

   EXPECT_EQ( 1, protocol_up->getDoIP_Connections().size() );

   EXPECT_CALL( *lpDoIPConnection1_p, isDead() ).Times( 1 ).WillOnce( Return( false ) );

   protocol_up->onEvent( testobj1 );

   EXPECT_EQ( 1, protocol_up->getDoIP_Connections().size() );

   // cleanup
   delete lpDoIPConnection1_p;
   lpDoIPConnection1_p = nullptr;
}

/// Description:
///    Call onEvent( TimeoutCheckIP&)
///    test for case  if(bIsIPv4AllocatedPre && oEthBus.bIsIPv4Allocated()) is true
///
/// Expected result:
///    ethernetbus->bIsIPv4Allocated() is called and returned true
///    bIsIPv4Allocated->checkIPAssignment() called
TEST_F( DoIP_Protocol_UT, events_TimeoutCheckIP_success )
{
   m_localCfg.portNumber                      = m_port;
   m_localCfg.localTargetSA                   = m_targetAddress;
   m_localCfg.eid                             = "010203040506";
   m_localCfg.vehicle_Announcement_Repetition = 1;

   auto protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   ASSERT_NE( nullptr, protocol_up );

   DoIP_Protocol::TimeoutCheckIP testobj1;

   EXPECT_CALL( *m_ethernetBus_p, bIsIPv4Allocated() ).Times( 2 ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *m_ethernetBus_p, checkIPAssignment() ).Times( 1 );

   protocol_up->onEvent( testobj1 );
}

/// Description:
///    Call onEvent( TimeoutCheckIP&)
///    test for case  if(bIsIPv4AllocatedPre && oEthBus.bIsIPv4Allocated()) is false
///    case bIsIPv4AllocatedPre is false
///
/// Expected result:
///    ethernetbus->bIsIPv4Allocated() is called and returned false
///    bIsIPv4Allocated->checkIPAssignment() called
TEST_F( DoIP_Protocol_UT, events_TimeoutCheckIP_bIsIPv4AllocatedPre_fail_check )
{
   m_localCfg.portNumber                      = m_port;
   m_localCfg.localTargetSA                   = m_targetAddress;
   m_localCfg.eid                             = "010203040506";
   m_localCfg.vehicle_Announcement_Repetition = 1;

   auto protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   ASSERT_NE( nullptr, protocol_up );

   DoIP_Protocol::TimeoutCheckIP testobj1;

   EXPECT_CALL( *m_ethernetBus_p, bIsIPv4Allocated() ).Times( 1 ).WillOnce( Return( false ) );
   EXPECT_CALL( *m_ethernetBus_p, checkIPAssignment() ).Times( 1 );

   protocol_up->onEvent( testobj1 );
}

/// Description:
///    Call onEvent( TimeoutCheckIP&)
///    test for case  if(bIsIPv4AllocatedPre && oEthBus.bIsIPv4Allocated()) is false
///    case bIsIPv4AllocatedPre is true, oEthBus.bIsIPv4Allocated() is false
///
/// Expected result:
///    ethernetbus->bIsIPv4Allocated() is called and returned false
///    bIsIPv4Allocated->checkIPAssignment() called
TEST_F( DoIP_Protocol_UT, events_TimeoutCheckIP_bIsIPv4Allocated_fail_check )
{
   m_localCfg.portNumber                      = m_port;
   m_localCfg.localTargetSA                   = m_targetAddress;
   m_localCfg.eid                             = "010203040506";
   m_localCfg.vehicle_Announcement_Repetition = 1;

   auto protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   ASSERT_NE( nullptr, protocol_up );

   DoIP_Protocol::TimeoutCheckIP testobj1;

   EXPECT_CALL( *m_ethernetBus_p, bIsIPv4Allocated() ).Times( 2 ).WillOnce( Return( true ) ).WillOnce( Return( false ) );
   EXPECT_CALL( *m_ethernetBus_p, checkIPAssignment() ).Times( 1 );

   protocol_up->onEvent( testobj1 );
}

/// Description:
///    pvUDPReadThread call bReadNextFrameUDP()
///    mock socket->recvfrom to return 0
///
///
/// Expected result:
///    bReadNextFrameUDP returns false
///    mock socket->recvfrom called
///    mock socket->getFd called
TEST_F( DoIP_Protocol_UT, pvUDPReadThread )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "010203040506";

   MockDoIPSocket* mockSocket_p { new MockDoIPSocket() };
   DoIP_Protocol*  tempprotocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   auto protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   tempprotocol_p->m_socketUdp_p = mockSocket_p;

   ASSERT_NE( nullptr, protocol_up );
   ASSERT_NE( nullptr, mockSocket_p );

   EXPECT_CALL( *mockSocket_p, recvfrom( _, _, _, _, _ ) ).Times( 2 ).WillOnce( Return( 2 ) ).WillOnce( Return( 0 ) );

   ASSERT_EQ( nullptr, protocol_up->pvUDPReadThread( tempprotocol_p ) );

   // cleanup
   protocol_up.reset( nullptr );

   delete tempprotocol_p;
   tempprotocol_p = nullptr;
   delete mockSocket_p;
   mockSocket_p = nullptr;
}

/// Description:
///    Call pvUDPBroadcastThread to satisfy code coverage.
///    pvUDPBroadcastThread call bReadNextFrameUDP()
///    mock socket->recvfrom to return 0
///
///
/// Expected result:
///    bReadNextFrameUDP returns false
///    mock socket->recvfrom called
///    mock socket->getFd called
TEST_F( DoIP_Protocol_UT, pvUDPBroadcastThread )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "010203040506";

   MockDoIPSocket* mockSocket_p { new MockDoIPSocket() };

   DoIP_Protocol* tempprotocol_p { new DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg ) };

   auto protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   tempprotocol_p->m_socketUdpBcast_p = mockSocket_p;

   ASSERT_NE( nullptr, protocol_up );
   ASSERT_NE( nullptr, mockSocket_p );

   EXPECT_CALL( *mockSocket_p, recvfrom( _, _, _, _, _ ) ).Times( 2 ).WillOnce( Return( 2 ) ).WillOnce( Return( 0 ) );

   ASSERT_EQ( nullptr, protocol_up->pvUDPBroadcastThread( tempprotocol_p ) );

   // cleanup
   protocol_up.reset( nullptr );

   delete mockSocket_p;
   mockSocket_p = nullptr;
   delete tempprotocol_p;
   tempprotocol_p = nullptr;
}

/// Description:
///    Test is to increase structural coverage
///    Call vStartServers() with sockets as nullptr
///
///
/// Expected result:
///    No Exceptions occurred
TEST_F( DoIP_Protocol_UT, vStartServers_nullptr_check )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "010203040506";

   auto protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   protocol_up->m_socketUdp_p       = nullptr;
   protocol_up->m_socketUdpBcast_p  = nullptr;
   protocol_up->m_socketTcpServer_p = nullptr;

   protocol_up->vStartServers();
}

/// Description:
///    Test is to increase structural coverage
///    Call vStartServers() with sockets->getFd() returns other than -1
///
///
/// Expected result:
///    No Exceptions occurred
TEST_F( DoIP_Protocol_UT, vStartServers_getFd_fail_check )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "010203040506";

   MockDoIPSocket* mockSocket_p { new MockDoIPSocket() };

   auto protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   protocol_up->m_socketUdp_p       = mockSocket_p;
   protocol_up->m_socketUdpBcast_p  = mockSocket_p;
   protocol_up->m_socketTcpServer_p = mockSocket_p;

   EXPECT_CALL( *mockSocket_p, getFd() ).Times( 3 ).WillRepeatedly( Return( 0 ) );

   protocol_up->vStartServers();

   // cleanup
   protocol_up.reset( nullptr );

   delete mockSocket_p;
   mockSocket_p = nullptr;
}

/// Description:
///    Test is to increase structural coverage
///    Call vStartServers() with m_socketUdp_p->create() returns < 0
///    for vStartUDPServer, vStartUDPBroadcastServer, vStartTCPServer
///
///
/// Expected result:
///    No Exceptions occurred
///    mock functions are called
TEST_F( DoIP_Protocol_UT, vStartServers_socket_open_failed )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "010203040506";

   MockDoIPSocket* mockSocket_p { new MockDoIPSocket() };
   auto            protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   protocol_up->m_socketUdp_p       = mockSocket_p;
   protocol_up->m_socketUdpBcast_p  = mockSocket_p;
   protocol_up->m_socketTcpServer_p = mockSocket_p;

   EXPECT_CALL( *mockSocket_p, getFd() ).Times( 3 ).WillRepeatedly( Return( -1 ) );

   EXPECT_CALL( *mockSocket_p, create( _, _, _ ) ).Times( 3 ).WillRepeatedly( Return( -1 ) );

   protocol_up->vStartServers();

   // cleanup
   protocol_up.reset( nullptr );

   delete mockSocket_p;
   mockSocket_p = nullptr;
}

/// Description:
///    Test is to increase structural coverage
///    Call vStartServers() with m_socketUdp_p->bind() returns < 0
///    for vStartUDPServer, vStartUDPBroadcastServer, vStartTCPServer
///
///
/// Expected result:
///    No Exceptions occurred
///    mock functions are called
TEST_F( DoIP_Protocol_UT, vStartServers_socket_bind_failed )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "010203040506";

   MockDoIPSocket* mockSocket_p { new MockDoIPSocket() };
   auto            protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   ASSERT_NE( nullptr, mockSocket_p );
   ASSERT_NE( nullptr, protocol_up );

   protocol_up->m_socketUdp_p       = mockSocket_p;
   protocol_up->m_socketUdpBcast_p  = mockSocket_p;
   protocol_up->m_socketTcpServer_p = mockSocket_p;

   EXPECT_CALL( *mockSocket_p, getFd() ).Times( 3 ).WillRepeatedly( Return( -1 ) );

   EXPECT_CALL( *mockSocket_p, create( _, _, _ ) ).Times( 3 ).WillRepeatedly( Return( 0 ) );

   EXPECT_CALL( *mockSocket_p, setsockopt( _, _, _, _ ) ).WillRepeatedly( Return( -1 ) );

   EXPECT_CALL( *mockSocket_p, bind( _, _ ) ).Times( 3 ).WillRepeatedly( Return( -1 ) );

   protocol_up->vStartServers();

   // cleanup
   protocol_up.reset( nullptr );

   delete mockSocket_p;
   mockSocket_p = nullptr;
}

/// Description:
///    Test is to increase structural coverage
///    Call vStartServers() with , createThread returning nullptr
///    for vStartUDPServer, vStartUDPBroadcastServer, vStartTCPServer
///
///
/// Expected result:
///    No Exceptions occurred
///    mock functions are called
TEST_F( DoIP_Protocol_UT, vStartServers_createThread_nullptr_check )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "010203040506";

   MockDoIPSocket* mockSocket_p { new MockDoIPSocket() };
   auto            protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   ASSERT_NE( nullptr, mockSocket_p );
   ASSERT_NE( nullptr, protocol_up );

   protocol_up->m_socketUdp_p       = mockSocket_p;
   protocol_up->m_socketUdpBcast_p  = mockSocket_p;
   protocol_up->m_socketTcpServer_p = mockSocket_p;

   EXPECT_CALL( *mockSocket_p, getFd() ).Times( 3 ).WillRepeatedly( Return( -1 ) );

   EXPECT_CALL( *mockSocket_p, create( _, _, _ ) ).Times( 3 ).WillRepeatedly( Return( 0 ) );

   EXPECT_CALL( *mockSocket_p, setsockopt( _, _, _, _ ) ).Times( 8 ).WillRepeatedly( Return( -1 ) );

   EXPECT_CALL( *mockSocket_p, bind( _, _ ) ).Times( 3 ).WillRepeatedly( Return( 0 ) );

   //listen() on m_socketTcpServer_p from vStartTCPServer()
   EXPECT_CALL( *mockSocket_p, listen( _ ) ).WillOnce( Return( 0 ) );

   EXPECT_CALL( m_factory, createThread( _ ) ).Times( 3 ).WillRepeatedly( Return( nullptr ) );

   protocol_up->vStartServers();

   // cleanup
   protocol_up.reset( nullptr );

   delete mockSocket_p;
   mockSocket_p = nullptr;
}

/// Description:
///    Test is to increase structural coverage
///    Call vStartServers() with , thread->start returns false
///    for vStartUDPServer, vStartUDPBroadcastServer, vStartTCPServer
///
///
/// Expected result:
///    No Exceptions occurred
///    mock functions are called
TEST_F( DoIP_Protocol_UT, vStartServers_thread_not_started_check )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "010203040506";

   MockDoIPSocket* mockSocket_p { new MockDoIPSocket() };
   auto            protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   ASSERT_NE( nullptr, mockSocket_p );
   ASSERT_NE( nullptr, protocol_up );

   protocol_up->m_socketUdp_p       = mockSocket_p;
   protocol_up->m_socketUdpBcast_p  = mockSocket_p;
   protocol_up->m_socketTcpServer_p = mockSocket_p;

   EXPECT_CALL( *mockSocket_p, getFd() ).Times( 3 ).WillRepeatedly( Return( -1 ) );

   EXPECT_CALL( *mockSocket_p, create( _, _, _ ) ).Times( 3 ).WillRepeatedly( Return( 0 ) );
   EXPECT_CALL( *mockSocket_p, setsockopt( _, _, _, _ ) ).Times( 8 ).WillRepeatedly( Return( -1 ) );
   EXPECT_CALL( *mockSocket_p, bind( _, _ ) ).Times( 3 ).WillRepeatedly( Return( 0 ) );

   //listen() on m_socketTcpServer_p from vStartTCPServer()
   EXPECT_CALL( *mockSocket_p, listen( _ ) ).WillOnce( Return( 0 ) );

   Mock_DoIP_Thread* mockThread_p { new Mock_DoIP_Thread };

   ASSERT_NE( nullptr, mockThread_p );
   EXPECT_CALL( *mockThread_p, start( _, _ ) ).Times( 3 ).WillRepeatedly( Return( false ) );
   EXPECT_CALL( m_factory, createThread( _ ) ).Times( 3 ).WillRepeatedly( Return( mockThread_p ) );

   protocol_up->vStartServers();

   // cleanup
   protocol_up.reset( nullptr );

   delete mockThread_p;
   mockThread_p = nullptr;
   delete mockSocket_p;
   mockSocket_p = nullptr;
}

/// Description:
///    Test is to increase structural coverage
///    Call vStartServers() with , thread->start returns true
///    for vStartUDPServer, vStartUDPBroadcastServer, vStartTCPServer
///
///
/// Expected result:
///    No Exceptions occurred
///    mock functions are called
TEST_F( DoIP_Protocol_UT, vStartServers_thread_started_check )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "010203040506";

   MockDoIPSocket* mockSocket_p { new MockDoIPSocket() };
   auto            protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   ASSERT_NE( nullptr, mockSocket_p );
   ASSERT_NE( nullptr, protocol_up );

   protocol_up->m_socketUdp_p       = mockSocket_p;
   protocol_up->m_socketUdpBcast_p  = mockSocket_p;
   protocol_up->m_socketTcpServer_p = mockSocket_p;

   EXPECT_CALL( *mockSocket_p, getFd() ).Times( 3 ).WillRepeatedly( Return( -1 ) );

   EXPECT_CALL( *mockSocket_p, create( _, _, _ ) ).Times( 3 ).WillRepeatedly( Return( 0 ) );
   EXPECT_CALL( *mockSocket_p, setsockopt( _, _, _, _ ) ).Times( 8 ).WillRepeatedly( Return( -1 ) );
   EXPECT_CALL( *mockSocket_p, bind( _, _ ) ).Times( 3 ).WillRepeatedly( Return( 0 ) );

   //listen() on m_socketTcpServer_p from vStartTCPServer()
   EXPECT_CALL( *mockSocket_p, listen( _ ) ).WillOnce( Return( 0 ) );

   Mock_DoIP_Thread* mockThread_p { new Mock_DoIP_Thread };

   ASSERT_NE( nullptr, mockThread_p );
   EXPECT_CALL( *mockThread_p, start( _, _ ) ).Times( 3 ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( m_factory, createThread( _ ) ).Times( 3 ).WillRepeatedly( Return( mockThread_p ) );

   protocol_up->vStartServers();

   // cleanup
   protocol_up.reset( nullptr );

   delete mockThread_p;
   mockThread_p = nullptr;
   delete mockSocket_p;
   mockSocket_p = nullptr;
}

/// Description:
///    Test is to increase structural coverage
///    Call vStartServers() with , m_socketTcpServer_p->listen() returns < 0
///    for vStartTCPServer
///
///
/// Expected result:
///    No Exceptions occurred
///    mock functions are called
TEST_F( DoIP_Protocol_UT, vStartServers_vStartTCPServer_listen_failed )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "010203040506";

   MockDoIPSocket* mockSocket_p { new MockDoIPSocket() };
   auto            protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   ASSERT_NE( nullptr, mockSocket_p );
   ASSERT_NE( nullptr, protocol_up );

   protocol_up->m_socketUdp_p       = mockSocket_p;
   protocol_up->m_socketUdpBcast_p  = mockSocket_p;
   protocol_up->m_socketTcpServer_p = mockSocket_p;

   EXPECT_CALL( *mockSocket_p, getFd() ).Times( 3 ).WillRepeatedly( Return( -1 ) );

   EXPECT_CALL( *mockSocket_p, create( _, _, _ ) ).Times( 3 ).WillRepeatedly( Return( 0 ) );

   EXPECT_CALL( *mockSocket_p, setsockopt( _, _, _, _ ) ).WillRepeatedly( Return( -1 ) );

   EXPECT_CALL( *mockSocket_p, bind( _, _ ) ).Times( 3 ).WillRepeatedly( Return( 0 ) );

   //listen() on m_socketTcpServer_p from vStartTCPServer()
   EXPECT_CALL( *mockSocket_p, listen( _ ) ).WillOnce( Return( -1 ) );

   EXPECT_CALL( m_factory, createThread( _ ) ).Times( 2 ).WillRepeatedly( Return( nullptr ) );

   protocol_up->vStartServers();

   // cleanup
   protocol_up.reset( nullptr );

   delete mockSocket_p;
   mockSocket_p = nullptr;
}

/// Description:
///    Call sendVehicleAnnouncementMsgOnAllNetworkDevices_AllDevices and do not inform all devices.
///
/// Expected result:
///    No Exceptions occurred
TEST_F( DoIP_Protocol_UT, sendVehicleAnnouncementMsgOnAllNetworkDevices_notAllDevices )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "010203040506";

   MockDoIPSocket* mockSocket_p { new MockDoIPSocket() };

   auto protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   protocol_up->m_socketUdp_p       = mockSocket_p;
   protocol_up->m_socketUdpBcast_p  = mockSocket_p;
   protocol_up->m_socketTcpServer_p = mockSocket_p;

   EXPECT_CALL( *m_ethernetBus_p, bIsListenToAllDevicesRequested() ).WillOnce( ::testing::Return( false ) );

   protocol_up->sendVehicleAnnouncementMsgOnAllNetworkDevices();

   // cleanup
   protocol_up.reset( nullptr );

   delete mockSocket_p;
   mockSocket_p = nullptr;
}

/// Description:
///    Call sendVehicleAnnouncementMsgOnAllNetworkDevices_AllDevices and inform all devices.
///
/// Expected result:
///    No Exceptions occurred
TEST_F( DoIP_Protocol_UT, sendVehicleAnnouncementMsgOnAllNetworkDevices_allDevices )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "010203040506";

   MockDoIPSocket* mockSocket_p { new MockDoIPSocket() };

   auto protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg );

   protocol_up->m_socketUdp_p       = mockSocket_p;
   protocol_up->m_socketUdpBcast_p  = mockSocket_p;
   protocol_up->m_socketTcpServer_p = mockSocket_p;

   EXPECT_CALL( *m_ethernetBus_p, bIsListenToAllDevicesRequested() ).WillOnce( ::testing::Return( true ) );

   protocol_up->sendVehicleAnnouncementMsgOnAllNetworkDevices();

   // cleanup
   protocol_up.reset( nullptr );

   delete mockSocket_p;
   mockSocket_p = nullptr;
}

/// Description:
///    Call sendVehicleAnnouncementMsgOnAllNetworkDevices_AllDevices and try to inform listener but
///    use "lo" as device name.
///
/// Expected result:
///    No Exceptions occurred
TEST_F( DoIP_Protocol_UT, sendVehicleAnnouncementMsgOnAllNetworkDevices_allDevicesLoopback )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "010203040506";

   MockDoIPSocket* mockSocket_p { new MockDoIPSocket() };

   Mock_tclEthernetBus* ethernetbusTmp { new Mock_tclEthernetBus( m_busNumber, "lo" ) };
   auto                 protocol_up = std::make_unique<StubDoIP_Protocol>( m_factory, *ethernetbusTmp, m_localCfg );

   protocol_up->m_socketUdp_p       = mockSocket_p;
   protocol_up->m_socketUdpBcast_p  = mockSocket_p;
   protocol_up->m_socketTcpServer_p = mockSocket_p;

   EXPECT_CALL( *ethernetbusTmp, bIsListenToAllDevicesRequested() ).WillOnce( ::testing::Return( true ) );

   protocol_up->sendVehicleAnnouncementMsgOnAllNetworkDevices();

   // cleanup
   protocol_up.reset( nullptr );

   delete ethernetbusTmp;
   ethernetbusTmp = nullptr;

   delete mockSocket_p;
   mockSocket_p = nullptr;
}

// This test is for coverage of void DoIP_Protocol::vConnectionCloseAll()
// for the case that m_socketTcpServer_p is nullptr
TEST_F( DoIP_Protocol_UT, vConnectionCloseAll_m_socketTcpServer_p_nullptr )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "123456789012";
   auto protocol_up { std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg ) };

   protocol_up->m_socketTcpServer_p = nullptr;
   protocol_up->vConnectionCloseAll();
   protocol_up.reset( nullptr );
}

// This test is for coverage of void DoIP_Protocol::vConnectionCloseAll()
// for the case that m_socketUdp_p is nullptr
TEST_F( DoIP_Protocol_UT, vConnectionCloseAll_m_socketUdp_p_nullptr )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "123456789012";
   auto protocol_up { std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg ) };

   protocol_up->m_socketUdp_p = nullptr;
   protocol_up->vConnectionCloseAll();
   protocol_up.reset( nullptr );
}

// This test is for coverage of void DoIP_Protocol::vConnectionCloseAll()
// for the case that m_socketUdpBcast_p is nullptr
TEST_F( DoIP_Protocol_UT, vConnectionCloseAll_m_socketUdpBcast_p_nullptr )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "123456789012";
   auto protocol_up { std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg ) };

   protocol_up->m_socketUdpBcast_p = nullptr;
   protocol_up->vConnectionCloseAll();
   protocol_up.reset( nullptr );
}

TEST_F( DoIP_Protocol_UT, getNodeAddress )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "123456789012";
   auto protocol_up { std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg ) };

   EXPECT_EQ( m_targetAddress, protocol_up->getNodeAddress() );
   protocol_up.reset( nullptr );
}

TEST_F( DoIP_Protocol_UT, getMaxTesterConnections_PropertyManagerReturnInRange )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "123456789012";
   auto protocol_up { std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg ) };

   props::MockPropertyManager* propertyManager_p { (props::MockPropertyManager*) props::getInstanceOfPropertyManager() };

   ASSERT_NE( nullptr, propertyManager_p );

   EXPECT_CALL( *propertyManager_p, getProperty( dia::props::DIA_PROP_MAX_TESTER_CONNECTIONS, testing::An<props::tPropBackendU8&>() ) ).WillOnce( testing::Invoke( fakePropertyMaxTesterConnectionsRangeOk ) );

   EXPECT_EQ( 1U, protocol_up->getMaxTesterConnections() );
   EXPECT_EQ( 1U, protocol_up->getMaxTesterConnections() ); // second call will not use property anymore and provide the same value again

   props::releaseInstanceOfPropertyManager();
   propertyManager_p = nullptr;
   protocol_up.reset( nullptr );
}

TEST_F( DoIP_Protocol_UT, getMaxTesterConnections_PropertyManagerReturnOutOfRange )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "123456789012";
   auto protocol_up { std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg ) };

   props::MockPropertyManager* propertyManager_p { (props::MockPropertyManager*) props::getInstanceOfPropertyManager() };

   ASSERT_NE( nullptr, propertyManager_p );

   EXPECT_CALL( *propertyManager_p, getProperty( dia::props::DIA_PROP_MAX_TESTER_CONNECTIONS, testing::An<props::tPropBackendU8&>() ) ).WillOnce( testing::Invoke( fakePropertyMaxTesterConnectionsOutOfRange ) );

   EXPECT_EQ( 255U, protocol_up->getMaxTesterConnections() );
   EXPECT_EQ( 255U, protocol_up->getMaxTesterConnections() ); // second call will not use property anymore and provide the same value again

   props::releaseInstanceOfPropertyManager();
   propertyManager_p = nullptr;
   protocol_up.reset( nullptr );
}

TEST_F( DoIP_Protocol_UT, getMaxTesterConnections_PropertyManagerReturn_DIA_FAILED )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "123456789012";
   auto protocol_up { std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg ) };

   props::MockPropertyManager* propertyManager_p { (props::MockPropertyManager*) props::getInstanceOfPropertyManager() };

   ASSERT_NE( nullptr, propertyManager_p );

   EXPECT_CALL( *propertyManager_p, getProperty( dia::props::DIA_PROP_MAX_TESTER_CONNECTIONS, testing::An<props::tPropBackendU8&>() ) ).WillOnce( testing::Invoke( fakePropertyMaxTesterConnectionsReturnFailed ) );

   EXPECT_EQ( 255U, protocol_up->getMaxTesterConnections() );
   EXPECT_EQ( 255U, protocol_up->getMaxTesterConnections() ); // second call will not use property anymore and provide the same value again

   props::releaseInstanceOfPropertyManager();
   propertyManager_p = nullptr;
   protocol_up.reset( nullptr );
}

TEST_F( DoIP_Protocol_UT, variousFunctionsWithShutdownFlag_true )
{
   DoIP_Protocol::setShutdownFlag( true );
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "123456789012";
   auto protocol_up { std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg ) };

   protocol_up->vStartServers();
   protocol_up->vStartUDPServer();
   protocol_up->vStartUDPBroadcastServer();
   protocol_up->vStartTCPServer();
   EXPECT_EQ( nullptr, protocol_up->pvTCPServerThread( nullptr ) );
   EXPECT_EQ( nullptr, protocol_up->pvUDPReadThread( nullptr ) );
   EXPECT_EQ( nullptr, protocol_up->pvUDPBroadcastThread( nullptr ) );

   protocol_up.reset( nullptr );
   DoIP_Protocol::setShutdownFlag( false );
}

TEST_F( DoIP_Protocol_UT, variousFunctionsWith_DoIp_Connections_nullptr )
{
   DoIP_Protocol::setShutdownFlag( true );
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "123456789012";
   auto protocol_up { std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg ) };

   uint16_t sourceAddr { 0U };

   protocol_up->getDoIP_Connections().push_back( nullptr );

   protocol_up->vTraceStackDump();
   protocol_up->vRoutingActivationAuthenticationResp( true, nullptr );
   EXPECT_FALSE( protocol_up->bIsSourceAddressRegisteredToOtherConnection( nullptr, sourceAddr, nullptr ) );
   protocol_up->notifyAliveCheckResult( nullptr, sourceAddr, true );
   EXPECT_TRUE( protocol_up->bIsSourceAddressNotYetRegistered( sourceAddr ) );

   DoIP_Protocol::EventConnectionDead evt;

   protocol_up->onEvent( evt );

   protocol_up.reset( nullptr );
   DoIP_Protocol::setShutdownFlag( false );
}

TEST_F( DoIP_Protocol_UT, bReadNextFrameUDPWith_Socket_nullptr )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "123456789012";
   auto protocol_up { std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg ) };

   sockaddr_in remoteAddr;

   // f_buffer is nullptr
   protocol_up->sendUdp( nullptr, 0U, remoteAddr );

   EXPECT_DEATH(
         {
            EXPECT_FALSE( protocol_up->bReadNextFrameUDP( nullptr ) );
         },
      "" );

   protocol_up.reset( nullptr );
}

TEST_F( DoIP_Protocol_UT, bAcceptNextConnectionTCPWith_Socket_nullptr )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "123456789012";
   auto protocol_up { std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg ) };

   protocol_up->m_socketTcpServer_p = nullptr;

   EXPECT_DEATH(
         {
            EXPECT_FALSE( protocol_up->bAcceptNextConnectionTCP() );
         },
      "" );

   protocol_up.reset( nullptr );
}

TEST_F( DoIP_Protocol_UT, vStartTCPServerWith_Socket_nullptr )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "123456789012";
   auto protocol_up { std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg ) };

   protocol_up->m_socketTcpServer_p = nullptr;

   EXPECT_DEATH(
         {
            protocol_up->vStartTCPServer();
         },
      "" );

   protocol_up.reset( nullptr );
}

TEST_F( DoIP_Protocol_UT, vStartUDPBroadcastServerWith_Socket_nullptr )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "123456789012";
   auto protocol_up { std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg ) };

   protocol_up->m_socketUdpBcast_p = nullptr;

   EXPECT_DEATH(
         {
            protocol_up->vStartUDPBroadcastServer();
         },
      "" );

   protocol_up.reset( nullptr );
}

TEST_F( DoIP_Protocol_UT, vStartUDPServerWith_Socket_nullptr )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "123456789012";
   auto protocol_up { std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg ) };

   protocol_up->m_socketUdp_p = nullptr;

   EXPECT_DEATH(
         {
            protocol_up->vStartUDPServer();
         },
      "" );

   protocol_up.reset( nullptr );
}

TEST_F( DoIP_Protocol_UT, vSendMessageWith_Socket_nullptr )
{
   m_localCfg.portNumber    = m_port;
   m_localCfg.localTargetSA = m_targetAddress;
   m_localCfg.eid           = "123456789012";
   auto protocol_up { std::make_unique<StubDoIP_Protocol>( m_factory, *m_ethernetBus_p, m_localCfg ) };

   protocol_up->m_socketUdp_p = nullptr;

   EXPECT_DEATH(
         {
            protocol_up->vSendMessage( 0U );
         },
      "" );

   protocol_up.reset( nullptr );
}

} // namespace doip

} // namespace dia
