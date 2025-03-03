/*!
 * \file
 *
 * \brief      UT for DoIPChannelFactory Class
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

class DoIPChannelFactory_UT
   : public ::testing::Test,
     public BasicSetup
{
public:
   DoIPChannelFactory* m_TestObj;
   DoIPLocalCfg        m_localCfg;
   DoIPChannelFactory_UT()
   {
      m_TestObj = nullptr;
   }

   ~DoIPChannelFactory_UT()
   {
   }

   virtual void SetUp();
   virtual void TearDown();
};

void DoIPChannelFactory_UT::SetUp()
{
   BasicSetup::init();
   m_localCfg.portNumber                           = m_port;
   m_localCfg.localTargetSA                        = m_targetAddress;
   m_localCfg.m_bUseGIDVINStatusByte               = false;
   m_localCfg.m_bUseOemSpecificRoutingActRespBytes = true;
   m_localCfg.aliveCheckResponseTimeout            = m_aliveCheckResponseTimeout;
   m_localCfg.generalInactivityTime                = m_generalInactivityTime;
   m_localCfg.initialInactivityTime                = m_initialInactivityTime;
   m_localCfg.initialVehicleAnnouncementTime       = m_initialVehicleAnnouncementTime;
   m_localCfg.vehicleAnnouncementInterval          = m_vehicleAnnouncementInterval;
   m_localCfg.vehicle_Announcement_Repetition      = m_vehicleAnnouncementRepetition;
   m_localCfg.tcpBufferSize                        = m_tcpBufferSize;
   m_localCfg.tcpMaxMessageSize                    = m_tcpMaxMessageSize;
   m_localCfg.udpBufferSize                        = m_udpBufferSize;

   EXPECT_CALL( m_factory, createThread( m_tcpRcvThreadName ) ).WillOnce(
      ::testing::Return( m_tcpRcvThread_p ) );

   m_ethernetBus_p = new Mock_tclEthernetBus( m_busNumber, m_ethDeviceName );
   ASSERT_NE( nullptr, m_ethernetBus_p );
   m_protocol_p = new Mock_DoIP_Protocol( m_factory, *m_ethernetBus_p, m_localCfg );
   ASSERT_NE( nullptr, m_protocol_p );
   m_connection_p = new Mock_DoIP_Connection( m_factory, *m_protocol_p, m_socket_p );
   ASSERT_NE( nullptr, m_connection_p );
   m_TestObj = new DoIPChannelFactory();
   ASSERT_NE( nullptr, m_TestObj );
}

void DoIPChannelFactory_UT::TearDown()
{
   delete m_TestObj;
   m_TestObj = nullptr;
   BasicSetup::deinit();
}

/// Description:
///    Test registerCreator of class DoIPChannelFactory.
///
/// Expected result:
///    Nothing to verify.
TEST_F( DoIPChannelFactory_UT, registerCreator )
{
   IDoIPChannelCreatorMock IDoIPChannelCreatorMock_obj;

   m_TestObj->registerCreator( &IDoIPChannelCreatorMock_obj );
}

/// Description:
///    Test createChannel of class DoIPChannelFactory for negative scenario.
///
/// Expected result:
///    Verify that nullptr is returned.
TEST_F( DoIPChannelFactory_UT, createChannel_nullptr )
{
   const DoIPChannelCreationParams DoIPChannelCreationParams_obj { *m_connection_p,
                                                                   DOIP_LOCAL, m_localCfg.busNumber, 0xA, 0xB, 0, 0 };
   IDoIPChannelCreatorMock IDoIPChannelCreatorMock_obj;

   m_TestObj->registerCreator( &IDoIPChannelCreatorMock_obj ); //setup
   EXPECT_CALL( IDoIPChannelCreatorMock_obj, fits( DoIPChannelCreationParams_obj.type, DoIPChannelCreationParams_obj.testerSA, DoIPChannelCreationParams_obj.targetSA ) ).WillOnce(
      ::testing::Return( true ) );
   EXPECT_CALL( IDoIPChannelCreatorMock_obj, createChannel( ::testing::_ ) ).WillOnce(
      ::testing::Return( nullptr ) );
   ASSERT_EQ( nullptr, m_TestObj->createChannel( DoIPChannelCreationParams_obj ) );
}

/// Description:
///    Test createChannel of class DoIPChannelFactory for positive scenario.
///
/// Expected result:
///    Verify that valid pointer is returned.
TEST_F( DoIPChannelFactory_UT, createChannel )
{
   Mock_DoIP_Channel               chan( *m_connection_p, m_targetAddress );
   const DoIPChannelCreationParams DoIPChannelCreationParams_obj { *m_connection_p,
                                                                   DOIP_LOCAL, m_localCfg.busNumber, 0xA, 0xB, 0, 0 };
   IDoIPChannelCreatorMock IDoIPChannelCreatorMock_obj;

   m_TestObj->registerCreator( &IDoIPChannelCreatorMock_obj ); //setup
   EXPECT_CALL( IDoIPChannelCreatorMock_obj, fits( DoIPChannelCreationParams_obj.type, DoIPChannelCreationParams_obj.testerSA, DoIPChannelCreationParams_obj.targetSA ) ).WillOnce(
      ::testing::Return( true ) );
   EXPECT_CALL( IDoIPChannelCreatorMock_obj, createChannel( ::testing::_ ) ).WillOnce(
      ::testing::Return( &chan ) );
   ASSERT_EQ( &chan, m_TestObj->createChannel( DoIPChannelCreationParams_obj ) );
}

} // namespace doip

} // namespace dia
