/*!
 * \file
 *
 * \brief      UT for IDoIPChannelListener Class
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

namespace dia {

namespace doip {

// ----------------------------------------------------------------------------------------------------------------- //

class IDoIPChannelListener_UT
   : public ::testing::Test,
     public BasicSetup
{
public:
   virtual void SetUp();
   virtual void TearDown();

public:
   std::shared_ptr<IDoIPChannelListenerStub> m_TestObj { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void IDoIPChannelListener_UT::SetUp()
{
   BasicSetup::init();
   DoIPLocalCfg localCfg;

   localCfg.doIpProtocolVersion                  = m_DOIP_PROTOCOL_VERSION;
   localCfg.doIpProtocolVersionInv               = m_DOIP_PROTOCOL_VERSION_INV;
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
   m_connection_p = new DoIP_Connection( m_factory, *m_protocol_p, m_socket_p );
   ASSERT_NE( nullptr, m_connection_p );
   m_TestObj = std::make_shared<IDoIPChannelListenerStub>();
   ASSERT_NE( nullptr, m_TestObj );
}

// ----------------------------------------------------------------------------------------------------------------- //

void IDoIPChannelListener_UT::TearDown()
{
   BasicSetup::deinit();
   delete m_connection_p;
   m_connection_p = nullptr;
   delete m_protocol_p;
   m_protocol_p = nullptr;
   delete m_ethernetBus_p;
   m_ethernetBus_p = nullptr;
   m_TestObj       = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test rxStartOfReception of class IDoIPChannelListener.
///
/// Expected result:
///    Verify that 0 is returned.
TEST_F( IDoIPChannelListener_UT, rxStartOfReception )
{
   DoIPChannel channel_obj( *m_connection_p, m_targetAddress, *m_TestObj );
   uint32_t    len = 0U;

   ASSERT_EQ( 0U, m_TestObj->rxStartOfReception( channel_obj, len ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test vTxConfirmation of class IDoIPChannelListener.
///
/// Expected result:
///    Function definition is empty.
TEST_F( IDoIPChannelListener_UT, vTxConfirmation )
{
   DoIPChannel channel_obj( *m_connection_p, m_targetAddress, *m_TestObj );

   m_TestObj->vTxConfirmation( channel_obj, true );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test vRxError of class IDoIPChannelListener.
///
/// Expected result:
///    Function definition is empty.
TEST_F( IDoIPChannelListener_UT, vRxError )
{
   DoIPChannel channel_obj( *m_connection_p, m_targetAddress, *m_TestObj );

   m_TestObj->vRxError( channel_obj, 0x00 );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace doip

} // namespace dia
