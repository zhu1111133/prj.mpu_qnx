/*!
 * \file
 *
 * \brief      UT for DoIPServer Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include <map>
#include <memory>
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <dia_DoIP.h>
#include <dia_CommChannelDoIP.h>
#include "doipserver/utests/dia_UTbasicSetup.h"
#include "doipserver/DoIP_IThread.h"
#include <dia_MockDoIP.h>
#include <iostream>
#include <cstdio>

namespace dia {

namespace doip {

class DoIPServer_UT
   : public ::testing::Test,
     public BasicSetup
{
public:
   DoIPServer_UT()
   {
      m_diagDoIP = nullptr;
      m_TestObj  = nullptr;
      m_channel  = nullptr;
   }

   ~DoIPServer_UT()
   {
   }

   virtual void SetUp();
   virtual void TearDown();

public:
   DoIP*                       m_diagDoIP;
   DoIP_Channel*               m_channel;
   std::shared_ptr<DoIPServer> m_TestObj;
};

void DoIPServer_UT::SetUp()
{
   BasicSetup::init();
   m_diagDoIP = new DoIP;
   DoIPLocalCfg localCfg;

   localCfg.portNumber                           = m_port;
   localCfg.localTargetSA                        = m_targetAddress;
   localCfg.m_bUseGIDVINStatusByte               = false;
   localCfg.m_bUseOemSpecificRoutingActRespBytes = true;
   localCfg.aliveCheckResponseTimeout            = m_aliveCheckResponseTimeout;
   localCfg.generalInactivityTime                = m_generalInactivityTime;
   localCfg.initialInactivityTime                = m_initialInactivityTime;
   localCfg.initialVehicleAnnouncementTime       = m_initialVehicleAnnouncementTime;
   localCfg.vehicleAnnouncementInterval          = m_vehicleAnnouncementInterval;
   localCfg.vehicle_Announcement_Repetition      = m_vehicleAnnouncementRepetition;
   localCfg.tcpBufferSize                        = m_tcpBufferSize;
   localCfg.tcpMaxMessageSize                    = m_tcpMaxMessageSize;
   localCfg.udpBufferSize                        = m_udpBufferSize;

   EXPECT_CALL( m_factory, createThread( m_tcpRcvThreadName ) ).WillOnce(
      ::testing::Return( m_tcpRcvThread_p ) );

   m_ethernetBus_p = new Mock_tclEthernetBus( m_busNumber, m_ethDeviceName );
   ASSERT_NE( nullptr, m_ethernetBus_p );
   m_protocol_p = new Mock_DoIP_Protocol( m_factory, *m_ethernetBus_p, localCfg );
   ASSERT_NE( nullptr, m_protocol_p );
   m_connection_p = new Mock_DoIP_Connection( m_factory, *m_protocol_p, m_socket_p );
   ASSERT_NE( nullptr, m_connection_p );
   m_channel = new Mock_DoIP_Channel( *m_connection_p, m_targetAddress );
   ASSERT_NE( nullptr, m_channel );
   m_TestObj = std::make_shared<DoIPServer>( m_diagDoIP, m_ethernetBus_p, localCfg );
   ASSERT_NE( nullptr, m_TestObj );
}

void DoIPServer_UT::TearDown()
{
   m_TestObj = nullptr;
   delete m_channel;
   m_channel = nullptr;
   delete m_diagDoIP;
   BasicSetup::deinit();
}

/// Description:
///    Test vAddDoIPChannel of class DoIPServer.
///
/// Expected result:
///    Nothing to verify.
TEST_F( DoIPServer_UT, vAddDoIPChannel )
{
   m_TestObj->vAddDoIPChannel( m_channel );
}

/// Description:
///    Test vRemoveDoIPChannel of class DoIPServer.
///
/// Expected result:
///    Nothing to verify.
TEST_F( DoIPServer_UT, vRemoveDoIPChannel )
{
   m_TestObj->vRemoveDoIPChannel( m_channel );
}

/// Description:
///    Test vPowerModeRequest of class DoIPServer.
///
/// Expected result:
///    Verify the expected calls.
TEST_F( DoIPServer_UT, vPowerModeRequest )
{
   EXPECT_CALL( *m_ethernetBus_p, poGetDoIPProtocol() ).Times( 2 ).WillRepeatedly(
      ::testing::Return( m_protocol_p ) );
   EXPECT_CALL( *m_protocol_p, vPowerModeResponse( 0x01 ) );
   m_TestObj->vPowerModeRequest();
}

/// Description:
///    Test vRoutingActivationAuthenticationReq of class DoIPServer.
///
/// Expected result:
///    Verify the expected calls.
TEST_F( DoIPServer_UT, vRoutingActivationAuthenticationReq )
{
   uint16_t sourceAddr               = 0x0A;
   uint8_t  activationType           = 0x00;
   uint8_t  AuthenticationReqData[3] = { 1, 2, 3 };

   EXPECT_CALL( *m_ethernetBus_p, poGetDoIPProtocol() ).Times( 2 ).WillRepeatedly(
      ::testing::Return( m_protocol_p ) );
   EXPECT_CALL( *m_protocol_p,
                vRoutingActivationAuthenticationResp( true, AuthenticationReqData ) );
   m_TestObj->vRoutingActivationAuthenticationReq( sourceAddr, activationType,
                                                   AuthenticationReqData );
}

} // namespace doip

} // namespace dia
