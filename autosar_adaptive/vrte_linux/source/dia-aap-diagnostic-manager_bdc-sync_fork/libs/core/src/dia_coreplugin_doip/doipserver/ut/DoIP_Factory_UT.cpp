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
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "mock/mock_types.h"
#include "gtest/gtest.h"
#include "mock/mock_DoIP_Protocol.h"
#include "mock/mock_DoIP_Server.h"
#include "mock/mock_DoIP_Factory.h"
#include "mock/mock_ethernetbus.h"
#include "mock/mock_DoIP_Socket.h"
#include "mock/mock_DoIP_Channel.h"
#include "mock/mock_DoIP_Connection.h"
#include "ut_basicSetup.h"
#include "DoIP_Factory.h"

using ::testing::Return;

namespace dia {

namespace doip {

class DoIP_Factory_UT
   : public ::testing::Test,
     public BasicSetup
{
protected:
   void SetUp() override
   {
      BasicSetup::init();
      m_ethernetBus_p = new Mock_tclEthernetBus( m_busNumber, m_ethDeviceName );
   }

   void TearDown() override
   {
      BasicSetup::deinit();
   }
};

class stubDoIP_Factory
   : public DoIP_Factory
{
public:
   DoIP_IThread* createThread( std::string const& /*threadName*/ = "DoIP" )
   {
      return new Mock_DoIP_Thread();
   }

   DoIP_Channel* createChannel( DoIP_Connection& oConn, DoIP_ChannelType /*type*/,
                                uint8_t /*busNumber*/, uint16_t /*testerSA*/, uint16_t targetSA,
                                uint32_t /*baseaddr*/, uint8_t /*addrext*/ )
   {
      return new Mock_DoIP_Channel( oConn, targetSA );
   }

   virtual ~stubDoIP_Factory()
   {
   }
};

/// Description:
///    Test the createProtocol()
///
/// Expected result:
///    Verify that valid protocol pointer is returned.
TEST_F( DoIP_Factory_UT, createProtocol )
{
   DoIPLocalCfg localCfg;

   localCfg.portNumber                           = m_port;
   localCfg.localTargetSA                        = m_targetAddress;
   localCfg.aliveCheckResponseTimeout            = m_aliveCheckResponseTimeout;
   localCfg.generalInactivityTime                = m_generalInactivityTime;
   localCfg.initialInactivityTime                = m_initialInactivityTime;
   localCfg.initialVehicleAnnouncementTime       = m_initialVehicleAnnouncementTime;
   localCfg.vehicleAnnouncementInterval          = m_vehicleAnnouncementInterval;
   localCfg.vehicle_Announcement_Repetition      = m_vehicleAnnouncementRepetition;
   localCfg.tcpBufferSize                        = m_tcpBufferSize;
   localCfg.tcpMaxRequestSize                    = m_tcpMaxRequestSize;
   localCfg.udpBufferSize                        = m_udpBufferSize;
   localCfg.m_bUseGIDVINStatusByte               = false;
   localCfg.m_bUseOemSpecificRoutingActRespBytes = true;
   stubDoIP_Factory factory_obj;
   DoIP_Protocol*   protocol_ptr = factory_obj.createProtocol( *m_ethernetBus_p,
                                                               localCfg );

   ASSERT_NE( nullptr, protocol_ptr );
   delete protocol_ptr;
   protocol_ptr = nullptr;
}

/// Description:
///    Test the createConnection()
///
/// Expected result:
///    Verify that valid connection pointer is returned.
TEST_F( DoIP_Factory_UT, createConnection )
{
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
   localCfg.tcpMaxRequestSize                    = m_tcpMaxRequestSize;
   localCfg.udpBufferSize                        = m_udpBufferSize;
   DIA_TR_INF( "createConnection" );
   m_protocol_p = new Mock_DoIP_Protocol( m_factory, *m_ethernetBus_p, localCfg );
   stubDoIP_Factory factory_obj;

   m_connection_p = factory_obj.createConnection( *m_protocol_p, m_socket_p );
   ASSERT_NE( nullptr, m_connection_p );
}

/// Description:
///    Test the createSocket()
///
/// Expected result:
///    Verify that valid socket pointer is returned.
TEST_F( DoIP_Factory_UT, createSocket )
{
   stubDoIP_Factory factory_obj;
   DoIP_Socket*     socket_ptr = factory_obj.createSocket();

   ASSERT_NE( nullptr, socket_ptr );
   delete socket_ptr;
   socket_ptr = nullptr;
}

/// Description:
///    Test the createTimer()
///
/// Expected result:
///    Verify that valid Timer pointer is returned.
TEST_F( DoIP_Factory_UT, createTimer )
{
   stubDoIP_Factory factory_obj;
   DoIP_OsTimer*    timer_ptr = factory_obj.createTimer();

   ASSERT_NE( nullptr, timer_ptr );
   delete timer_ptr;
   timer_ptr = nullptr;
}

} // namespace doip

} // namespace dia
