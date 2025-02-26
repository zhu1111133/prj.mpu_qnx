/*!
 * \file
 *
 * \brief      unit test for DoIP_Server
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "mock/mock_types.h"
#include "gtest/gtest.h"

#include "ut_basicSetup.h"

#include <string>
#include "mock/mock_ethernetbus.h"

using ::testing::Return;

namespace dia {

namespace doip {

class DoIP_Server_UT
   : public ::testing::Test,
     public BasicSetup
{
public:

protected:
   void SetUp() override
   {
      DIA_TR_INF( "TestDoIP_Server setup called. " );
      BasicSetup::init();
      m_busNumber                                     = 0x0AU;
      m_localCfg.portNumber                           = m_port;
      m_localCfg.localTargetSA                        = m_targetAddress;
      m_localCfg.aliveCheckResponseTimeout            = m_aliveCheckResponseTimeout;
      m_localCfg.generalInactivityTime                = m_generalInactivityTime;
      m_localCfg.initialInactivityTime                = m_initialInactivityTime;
      m_localCfg.initialVehicleAnnouncementTime       = m_initialVehicleAnnouncementTime;
      m_localCfg.vehicleAnnouncementInterval          = m_vehicleAnnouncementInterval;
      m_localCfg.vehicle_Announcement_Repetition      = m_vehicleAnnouncementRepetition;
      m_localCfg.tcpBufferSize                        = m_tcpBufferSize;
      m_localCfg.tcpMaxRequestSize                    = m_tcpMaxRequestSize;
      m_localCfg.udpBufferSize                        = m_udpBufferSize;
      m_localCfg.m_bUseGIDVINStatusByte               = false;
      m_localCfg.m_bUseOemSpecificRoutingActRespBytes = true;
      m_localAddr                                     = 0U;
      //ethernetbus = new Mock_tclEthernetBus(mBusNumber, mEthDeviceName);
   }
};

class DoIP_ServerStub
   : public DoIPServerBase
{
public:
   DoIP_ServerStub( tclEthernetBus* poBus, uint16_t u16LocalAddr, char const acVIN[], uint8_t u8VINlen )
      : DoIPServerBase( poBus, u16LocalAddr, acVIN, u8VINlen )
   {
   }

   uint8_t u8GetBusNumber() override
   {
      return DoIPServerBase::u8GetBusNumber();
   }

   void vAddDoIPChannel( DoIP_Channel* poChan ) override
   {
      (void) poChan;
   }

   void vRemoveDoIPChannel( DoIP_Channel* poChan ) override
   {
      (void) poChan;
   }

   void vPowerModeResponse( uint8_t powerState ) override
   {
      DoIPServerBase::vPowerModeResponse( powerState );
   }

   void vPowerModeRequest() override
   {
   }

   void vRoutingActivationAuthenticationReq( uint16_t sourceAddr,
                                             uint8_t activationType, uint8_t* AuthenticationReqData ) override
   {
      (void) sourceAddr;
      (void) activationType;
      (void) AuthenticationReqData;
   }

   void vRoutingActivationAuthenticationResp( bool Authentified, uint8_t* AuthenticationResData ) override
   {
      DoIPServerBase::vRoutingActivationAuthenticationResp( Authentified, AuthenticationResData );
   }

   ~DoIP_ServerStub() override
   {
   }
};

/// Description:
///    Verify the functionality of the constructor call
///
/// Expected result:
///    validate that pointer is not null and points to the object of DoIP_Server.
TEST_F( DoIP_Server_UT, init )
{
   DoIP_ServerStub* doipServer = new DoIP_ServerStub( m_ethernetBus_p, m_localAddr, (const char*) m_vinArray, 17U );

   ASSERT_NE( nullptr, doipServer );
   EXPECT_CALL( *m_ethernetBus_p, bRemove( doipServer ) ).WillOnce( Return( true ) );
   delete doipServer;
   doipServer = nullptr;

   if( nullptr != m_ethernetBus_p )
   {
      delete m_ethernetBus_p;
      m_ethernetBus_p = nullptr;
   }
}

/// Description:
///    Verify the functionality of the u8GetBusNumber
///
/// Expected result:
///    validate that function returns the valid bus number value.
TEST_F( DoIP_Server_UT, u8GetBusNumber )
{
   DoIP_ServerStub* doipServer = new DoIP_ServerStub( m_ethernetBus_p, m_localAddr, (const char*) m_vinArray, 17U );

   ASSERT_NE( nullptr, doipServer );
   EXPECT_EQ( m_ethernetBus_p->cu8BusNumber, doipServer->u8GetBusNumber() );
   EXPECT_CALL( *m_ethernetBus_p, bRemove( doipServer ) ).WillOnce( Return( true ) );
   delete doipServer;
   doipServer = nullptr;

   if( nullptr != m_ethernetBus_p )
   {
      delete m_ethernetBus_p;
      m_ethernetBus_p = nullptr;
   }
}

/// Description:
///    Test the vPowerModeResponse() with valid DoIP_Protocol pointer.
///
/// Expected result:
///    Validate that Power Mode response gets forwarded to Protocol Class.
TEST_F( DoIP_Server_UT, vPowerModeResponse_1 )
{
   Mock_DoIP_Protocol* protocol = new Mock_DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg );

   ASSERT_NE( nullptr, protocol );
   DoIP_ServerStub* doipServer = new DoIP_ServerStub( m_ethernetBus_p, m_localAddr, (const char*) m_vinArray, 17U );

   ASSERT_NE( nullptr, doipServer );

   EXPECT_CALL( *m_ethernetBus_p, poGetDoIPProtocol() ).WillOnce( Return( protocol ) )
   .WillOnce( Return( protocol ) );
   EXPECT_CALL( *protocol, vPowerModeResponse( 0x01 ) );
   doipServer->vPowerModeResponse( 0x01 );

   EXPECT_CALL( *m_ethernetBus_p, bRemove( doipServer ) ).WillOnce( Return( true ) );
   delete doipServer;
   doipServer = nullptr;
   delete protocol;
   protocol = nullptr;

   if( nullptr != m_ethernetBus_p )
   {
      delete m_ethernetBus_p;
      m_ethernetBus_p = nullptr;
   }
}

/// Description:
///    Test the vPowerModeResponse() with DoIP_Protocol pointer as null pointer (Negative Test Case).
///
/// Expected result:
///    This test case is for coverage purpose and as function is void, can not be validated the functionality.
TEST_F( DoIP_Server_UT, vPowerModeResponse_2 )
{
   DoIP_ServerStub* doipServer = new DoIP_ServerStub( m_ethernetBus_p, m_localAddr, (const char*) m_vinArray, 17U );

   ASSERT_NE( nullptr, doipServer );

   EXPECT_CALL( *m_ethernetBus_p, poGetDoIPProtocol() ).WillOnce( Return( nullptr ) );
   doipServer->vPowerModeResponse( 0x01 );

   EXPECT_CALL( *m_ethernetBus_p, bRemove( doipServer ) ).WillOnce( Return( true ) );
   delete doipServer;
   doipServer = nullptr;

   if( nullptr != m_ethernetBus_p )
   {
      delete m_ethernetBus_p;
      m_ethernetBus_p = nullptr;
   }
}

/// Description:
///    Test the vRoutingActivationAuthenticationResp() with valid DoIP_Protocol pointer.
///
/// Expected result:
///    Validate that RoutingActivation Authentication response gets forwarded to Protocol Class.
TEST_F( DoIP_Server_UT, vRoutingActivationAuthenticationResp_1 )
{
   uint8_t             AuthenticationResData[4] = { 0x01U, 0x02U, 0x03U, 0x04U };
   Mock_DoIP_Protocol* protocol                 = new Mock_DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg );

   ASSERT_NE( nullptr, protocol );
   DoIP_ServerStub* doipServer = new DoIP_ServerStub( m_ethernetBus_p, m_localAddr, (const char*) m_vinArray, 17U );

   ASSERT_NE( nullptr, doipServer );

   EXPECT_CALL( *m_ethernetBus_p, poGetDoIPProtocol() ).WillOnce( Return( protocol ) )
   .WillOnce( Return( protocol ) );
   EXPECT_CALL( *protocol, vRoutingActivationAuthenticationResp( true, AuthenticationResData ) );
   doipServer->vRoutingActivationAuthenticationResp( true, AuthenticationResData );

   EXPECT_CALL( *m_ethernetBus_p, bRemove( doipServer ) ).WillOnce( Return( true ) );
   delete doipServer;
   doipServer = nullptr;
   delete protocol;
   protocol = nullptr;

   if( nullptr != m_ethernetBus_p )
   {
      delete m_ethernetBus_p;
      m_ethernetBus_p = nullptr;
   }
}

/// Description:
///    Test the vRoutingActivationAuthenticationResp() with DoIP_Protocol pointer as null pointer (Negative Test Case).
///
/// Expected result:
///    Validate the poGetDoIPProtocol() shall be invoked to get the protocol instance and it shall return nullpointer to test the functionality. As function is void, can not be validated the functionality.
TEST_F( DoIP_Server_UT, vRoutingActivationAuthenticationResp_2 )
{
   uint8_t AuthenticationResData[4] = { 0x01U, 0x02U, 0x03U, 0x04U };

   DoIP_ServerStub* doipServer = new DoIP_ServerStub( m_ethernetBus_p, m_localAddr, (const char*) m_vinArray, 17U );

   ASSERT_NE( nullptr, doipServer );

   EXPECT_CALL( *m_ethernetBus_p, poGetDoIPProtocol() ).WillOnce( Return( nullptr ) );
   doipServer->vRoutingActivationAuthenticationResp( true, AuthenticationResData );

   EXPECT_CALL( *m_ethernetBus_p, bRemove( doipServer ) ).WillOnce( Return( true ) );
   delete doipServer;
   doipServer = nullptr;

   if( nullptr != m_ethernetBus_p )
   {
      delete m_ethernetBus_p;
      m_ethernetBus_p = nullptr;
   }
}

} // namespace doip

} // namespace dia
