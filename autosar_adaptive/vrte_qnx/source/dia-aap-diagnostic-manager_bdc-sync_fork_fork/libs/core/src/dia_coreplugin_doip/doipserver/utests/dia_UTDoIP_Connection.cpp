/*!
 * \file
 *
 * \brief      unit test for DoIP_Connection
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
#include <dia_MockMessage.h>

#include "DoIP_Connection.h"
#include "DoIP_Types.h"
#include "doipcommon/DoIP_RoutingActivation.h"
#include "DoIP_RoutingActivationStatemachine.h"
#include "dia_UTbasicSetup.h"
#include "mocks/mock_DoIP_Protocol.h"
#include "mocks/mock_DoIP_Server.h"
#include "mocks/mock_DoIP_Factory.h"
#include "mocks/mock_DoIP_EthernetBus.h"
#include "mocks/mock_DoIP_Socket.h"
#include "mocks/mock_DoIP_Channel.h"
#include "mocks/mock_DoIP_Lock.h"
#include "dia_utUtils.h"
#include "dia_Profiler.h"

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>

using ::testing::_;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

namespace dia {

namespace doip {

class DoIpConnectionAdapter
   : public DoIP_Connection
{
public:
   //! class destructor
   ~DoIpConnectionAdapter() override
   {
      DIA_TR_SCOPE();
   }

   DoIpConnectionAdapter( DoIP_Factory& factory, DoIP_Protocol& protocol, DoIP_Socket* pSocket )
      : DoIP_Connection( factory, protocol, pSocket )
   {
      DIA_TR_SCOPE();
   }

   SocketConnectionState const & getSocketConnectionState() const
   {
      DIA_TR_SCOPE();

      return m_socketConnectionState;
   }

   void setSocketConnectionState( SocketConnectionState const f_value )
   {
      DIA_TR_SCOPE();
      m_socketConnectionState = f_value;
   }

   void vConnectionOpen()
   {
      DIA_TR_SCOPE();
      DoIP_Connection::vConnectionOpen();
   }

   void* s_tcpReadThread( void* f_parent_p )
   {
      DIA_TR_SCOPE();

      return DoIP_Connection::s_tcpReadThread( f_parent_p );
   }

   bool readNextFrameTcp()
   {
      DIA_TR_SCOPE();

      return DoIP_Connection::readNextFrameTcp();
   }

   DoIP_RoutingActivationStatemachine & getRA()
   {
      DIA_TR_SCOPE();

      return m_RA;
   }

   DoIP_RXConnectionStatemachine & getRX()
   {
      DIA_TR_SCOPE();

      return m_RX;
   }

   std::shared_ptr<TxConnection> & getTX()
   {
      DIA_TR_SCOPE();

      return m_txConnection_sp;
   }

   DoIP_AliveCheckStatemachine & getAC()
   {
      DIA_TR_SCOPE();

      return m_AC;
   }

   void vOpenTCP()
   {
      DIA_TR_SCOPE();
      DoIP_Connection::vOpenTCP();
   }

   void vCloseTCP()
   {
      DIA_TR_SCOPE();
      DoIP_Connection::vCloseTCP();
   }

   void vHandleRxMsgComplete()
   {
      DIA_TR_SCOPE();
      DoIP_Connection::vHandleRxMsgComplete();
   }

   void vHandleRxRoutingActivationRequest()
   {
      DIA_TR_SCOPE();
      DoIP_Connection::vHandleRxRoutingActivationRequest();
   }

   void vHandleRxAliveCheckResp()
   {
      DIA_TR_SCOPE();
      DoIP_Connection::vHandleRxAliveCheckResp();
   }

   void setActiveTesterCfg( DoIP_ActiveTesterCfg const& f_value )
   {
      DIA_TR_SCOPE();
      m_activeTesterCfg = f_value;
   }

   void addActiveChannel( DoIP_Channel* f_channel_p )
   {
      DIA_TR_SCOPE();
      m_activeChannels.push_back( f_channel_p );
   }

   bool bRemove( DoIP_Channel* f_channel_p )
   {
      DIA_TR_SCOPE();

      return DoIP_Connection::bRemove( f_channel_p );
   }

   void clearActiveChannels()
   {
      DIA_TR_SCOPE();
      DoIP_Connection::m_activeChannels.clear();
   }

   bool isActiveChannelsEmpty() const
   {
      DIA_TR_SCOPE();

      return m_activeChannels.empty();
   }

   void setTcpReadThread( DoIP_IThread* f_value_p )
   {
      DIA_TR_SCOPE();
      m_tcpReadThread_p = f_value_p;
   }

   void setCurrentChannel( DoIP_Channel* f_value_p )
   {
      DIA_TR_SCOPE();
      m_currentChannel_p = f_value_p;
   }

   DoIP_Channel* getCurrentChannel()
   {
      DIA_TR_SCOPE();

      return m_currentChannel_p;
   }

   uint8_t u8CheckDiagMsgHeader()
   {
      DIA_TR_SCOPE();

      return DoIP_Connection::u8CheckDiagMsgHeader();
   }

   bool bCheckTaConfiguration()
   {
      DIA_TR_SCOPE();

      return DoIP_Connection::bCheckTaConfiguration();
   }

   bool bCheckTaAtConfiguration()
   {
      DIA_TR_SCOPE();

      return DoIP_Connection::bCheckTaAtConfiguration();
   }

   void vDiagnosticMessageAcknowledgeTxConfirmation()
   {
      DIA_TR_SCOPE();
      DoIP_Connection::vDiagnosticMessageAcknowledgeTxConfirmation();
   }

   void vGenericAcknowledgeTxConfirmation()
   {
      DIA_TR_SCOPE();
      DoIP_Connection::vGenericAcknowledgeTxConfirmation();
   }

   void vDiagnosticMessageTxConfirmation()
   {
      DIA_TR_SCOPE();
      DoIP_Connection::vDiagnosticMessageTxConfirmation();
   }

   void vRoutingActivationTxConfirmation()
   {
      DIA_TR_SCOPE();
      DoIP_Connection::vRoutingActivationTxConfirmation();
   }

   void vAliveCheckRxHandle()
   {
      DIA_TR_SCOPE();
      DoIP_Connection::vAliveCheckRxHandle();
   }

   bool bAliveCheckIsActive()
   {
      DIA_TR_SCOPE();

      return DoIP_Connection::bAliveCheckIsActive();
   }

   void vAliveCheckTxPrepareRequest()
   {
      DIA_TR_SCOPE();

      return DoIP_Connection::vAliveCheckTxPrepareRequest();
   }

   void vAliveCheckRequest()
   {
      DIA_TR_SCOPE();
      DoIP_Connection::vAliveCheckRequest();
   }

   void vConnectionCloseInternal( bool isSoConModeChg )
   {
      DIA_TR_SCOPE();
      DoIP_Connection::vConnectionCloseInternal( isSoConModeChg );
   }

   void setActiveRouteCfg( DoIP_ActiveRouteCfg const& f_value )
   {
      DIA_TR_SCOPE();
      m_activeRouteCfg = f_value;
   }

   void vRoutingActivationPrepareResponse( uint8_t f_responseCode, const uint8_t* f_oem_p )
   {
      DIA_TR_SCOPE();
      DoIP_Connection::vRoutingActivationPrepareResponse( f_responseCode, f_oem_p );
   }

   void vHandleMessagesTx()
   {
      DIA_TR_SCOPE();
      DoIP_Connection::vHandleMessagesTx();
   }

   DoIP_Timer<DoIP_Connection, TimeoutAliveCheck> & getTimerAliveCheck()
   {
      DIA_TR_SCOPE();

      return m_timerAliveCheck;
   }

   DoIP_Timer<DoIP_Connection, TimeoutInactivity> & getTimerInactivity()
   {
      DIA_TR_SCOPE();

      return m_timerInactivity;
   }

   DoIP_Timer<DoIP_Connection, TimeoutRoutingActivationPoll> & getTimerRouteActivationPoll()
   {
      DIA_TR_SCOPE();

      return m_timerRoutingActivationPoll;
   }

   DoIP_Timer<DoIP_Connection, TimeoutHandleMessages> & getTimerHandleMessages()
   {
      DIA_TR_SCOPE();

      return m_timerHandleMessages;
   }

   void setSocket( DoIP_Socket* f_socket_p )
   {
      // Note that the socket is not closed or deleted, because the function is only used for a temporary change
      DIA_TR_SCOPE();

      if( f_socket_p != m_socket_p )
      {
         m_socket_p = f_socket_p;
      }
   }

   static void* mock_s_tcpReadThread( void* f_parent_p )
   {
      return DoIP_Connection::s_tcpReadThread( f_parent_p );
   }
};

class TestConnection_UT
   : public ::testing::Test,
     public BasicSetup
{
protected:
   DoIpConnectionAdapter* m_connectionAdapter_p { nullptr };
   Mock_DoIP_Connection*  m_mockConnection_p { nullptr };


   void SetUp() override
   {
      DIA_TR_SCOPE();

      BasicSetup::init();
      ON_CALL( *m_socket_p, read( ::testing::_, ::testing::_ ) ).WillByDefault( ::testing::Invoke( this, &TestConnection_UT::fakeRead ) );
      ON_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).WillByDefault( ::testing::Invoke( this, &TestConnection_UT::fakeSend ) );
   }

   void TearDown() override
   {
      DIA_TR_SCOPE();
      BasicSetup::deinit();
   }

   void initLocalConfig( DoIPLocalCfg& f_config, uint32_t const f_tcpBufferSize, uint32_t const f_tcpMaxMessageSize ) const
   {
      DIA_TR_SCOPE();

      DIA_TR_INF( "tcpBufferSize = %u", f_tcpBufferSize );
      DIA_TR_INF( "tcpMaxMessageSize = %u", f_tcpMaxMessageSize );

      f_config.doIpProtocolVersion                  = m_DOIP_PROTOCOL_VERSION;
      f_config.doIpProtocolVersionInv               = m_DOIP_PROTOCOL_VERSION_INV;
      f_config.portNumber                           = m_port;
      f_config.localTargetSA                        = m_targetAddress;
      f_config.aliveCheckResponseTimeout            = m_aliveCheckResponseTimeout;
      f_config.generalInactivityTime                = m_generalInactivityTime;
      f_config.initialInactivityTime                = m_initialInactivityTime;
      f_config.initialVehicleAnnouncementTime       = m_initialVehicleAnnouncementTime;
      f_config.vehicleAnnouncementInterval          = m_vehicleAnnouncementInterval;
      f_config.vehicle_Announcement_Repetition      = m_vehicleAnnouncementRepetition;
      f_config.tcpBufferSize                        = f_tcpBufferSize;
      f_config.tcpMaxMessageSize                    = f_tcpMaxMessageSize;
      f_config.udpBufferSize                        = m_udpBufferSize;
      f_config.m_bUseGIDVINStatusByte               = false;
      f_config.m_bUseOemSpecificRoutingActRespBytes = true;
   }

   void initProtocol( DoIPLocalCfg const& f_config )
   {
      m_protocol_p = new Mock_DoIP_Protocol( m_factory, *m_ethernetBus_p, f_config );
      ASSERT_NE( nullptr, m_protocol_p );
      ON_CALL( *m_protocol_p, rGetTesterCfg( ::testing::_ ) ).WillByDefault( ::testing::Invoke( this, &TestConnection_UT::fakeGetTesterConfig ) );
   }

   void initFactory()
   {
      EXPECT_CALL( m_factory, createThread( m_tcpRcvThreadName ) ).WillRepeatedly( ::testing::Return( m_tcpRcvThread_p ) );
   }

   void initTcpReadThread()
   {
      ON_CALL( ::testing::Const( *m_tcpRcvThread_p ), getName() ).WillByDefault( ::testing::ReturnRef( m_tcpRcvThreadName ) );
   }

   void initConnection()
   {
      m_connection_p = new DoIpConnectionAdapter( m_factory, *m_protocol_p, m_socket_p );
      ASSERT_NE( nullptr, m_connection_p );
   }

   void initMockConnection()
   {
      m_mockConnection_p = new Mock_DoIP_Connection( m_factory, *m_protocol_p, m_socket_p );
      ASSERT_NE( nullptr, m_mockConnection_p );
   }

   void initConnectionAdapter()
   {
      m_connectionAdapter_p = static_cast<DoIpConnectionAdapter*>( m_connection_p );
      ASSERT_NE( nullptr, m_connectionAdapter_p );
   }

   void initMockConnectionAdapter()
   {
      m_connectionAdapter_p = (DoIpConnectionAdapter*) ( m_mockConnection_p );
      ASSERT_NE( nullptr, m_connectionAdapter_p );
   }

   void createConnection( uint32_t const f_tcpBufferSize = s_defaultTcpBufferSize, uint32_t const f_tcpMaxMessageSize = s_defaultTcpMaxMessageSize )
   {
      DIA_TR_SCOPE();

      DoIPLocalCfg localCfg;

      initLocalConfig( localCfg, f_tcpBufferSize, f_tcpMaxMessageSize );
      initProtocol( localCfg );
      initFactory();
      initTcpReadThread();
      initConnection();
      initConnectionAdapter();

      ASSERT_NE( nullptr, m_connection_p );
      ASSERT_NE( nullptr, m_socket_p );
      ASSERT_NE( nullptr, m_connectionAdapter_p );
   }

   void createMockConnection( uint32_t const f_tcpBufferSize = s_defaultTcpBufferSize, uint32_t const f_tcpMaxMessageSize = s_defaultTcpMaxMessageSize )
   {
      DoIPLocalCfg localCfg;

      initLocalConfig( localCfg, f_tcpBufferSize, f_tcpMaxMessageSize );
      initProtocol( localCfg );
      initFactory();
      initTcpReadThread();
      initMockConnection();
      initMockConnectionAdapter();

      ASSERT_NE( nullptr, m_mockConnection_p );
      ASSERT_NE( nullptr, m_socket_p );
      ASSERT_NE( nullptr, m_connectionAdapter_p );
   }

   void deleteConnection()
   {
      DIA_TR_SCOPE();

      Mock::VerifyAndClearExpectations( m_protocol_p );
      Mock::VerifyAndClearExpectations( &m_factory );
      Mock::VerifyAndClearExpectations( m_tcpRcvThread_p );

      delete m_protocol_p;
      m_protocol_p = nullptr;

      m_connectionAdapter_p = nullptr;

      delete m_connection_p;
      m_connection_p = nullptr;

      ASSERT_EQ( nullptr, m_connection_p );
      ASSERT_EQ( nullptr, m_connectionAdapter_p );
      ASSERT_EQ( nullptr, m_protocol_p );
   }

   void deleteMockConnection()
   {
      DIA_TR_SCOPE();

      Mock::VerifyAndClearExpectations( m_protocol_p );
      Mock::VerifyAndClearExpectations( &m_factory );
      Mock::VerifyAndClearExpectations( m_tcpRcvThread_p );

      delete m_protocol_p;
      m_protocol_p = nullptr;

      m_connectionAdapter_p = nullptr;

      delete m_mockConnection_p;
      m_mockConnection_p = nullptr;

      ASSERT_EQ( nullptr, m_protocol_p );
      ASSERT_EQ( nullptr, m_connectionAdapter_p );
      ASSERT_EQ( nullptr, m_mockConnection_p );
   }

   void checkConnectionState( DoIP_Connection::SocketConnectionState const f_state )
   {
      DIA_TR_SCOPE();
      EXPECT_EQ( f_state, m_connectionAdapter_p->getSocketConnectionState() );
   }

   void openConnection()
   {
      DIA_TR_SCOPE();
      checkConnectionState( DoIP_Connection::SocketConnectionState::offline );
      EXPECT_CALL( *m_socket_p, getFd() ).WillRepeatedly( ::testing::Return( 1 ) );
      EXPECT_CALL( *m_socket_p, getsockopt( SOL_SOCKET, SO_ERROR, ::testing::_, ::testing::_ ) ).WillRepeatedly( ::testing::Return( 0 ) );
      EXPECT_CALL( *m_socket_p, setsockopt( IPPROTO_TCP, TCP_NODELAY, ::testing::_, ::testing::_ ) ).WillRepeatedly( ::testing::Return( 0 ) );
      EXPECT_CALL( *m_tcpRcvThread_p, setStackSize( ::testing::_ ) );
      EXPECT_CALL( *m_tcpRcvThread_p, start( _, m_connection_p ) ).WillOnce( ::testing::Return( true ) );
      m_connectionAdapter_p->vConnectionOpen();
      checkConnectionState( DoIP_Connection::SocketConnectionState::online );
   }

   void activateRoute()
   {
      DIA_TR_SCOPE();
      RoutingActivationRequest request;

      request.m_testerAddress  = m_testerAddress;
      request.m_activationType = DOIP_ROUTING_ACTIVATION_TYPE_DEFAULT;
      request.m_hasOem         = true;
      EXPECT_CALL( *m_protocol_p, isConfirmationRequired() ).WillRepeatedly( ::testing::Return( true ) );
      EXPECT_CALL( *m_protocol_p, isAuthorizationRequired() ).WillRepeatedly( ::testing::Return( false ) );

      DoipHeader doipHeader( &request );

      m_readReturn = SocketReturn( &doipHeader );
      EXPECT_CALL( *m_protocol_p, bCheckHeader( m_DOIP_PROTOCOL_VERSION, m_DOIP_PROTOCOL_VERSION_INV, DOIP_PAYLOAD_TYPE_ROUTING_ACTIVATION_REQ, 11, ::testing::_, true ) ).WillRepeatedly( ::testing::Return( true ) );

      DIA_TR_INF( "call readNextFrameTcp 1" );
      m_connectionAdapter_p->readNextFrameTcp();
      resetFakeReadCurIndex();
      DIA_TR_INF( "readNextFrameTcp 1 DONE" );

      m_readReturn = SocketReturn( &request );
      EXPECT_CALL( *m_protocol_p, bIsSourceAddressNotYetRegistered( m_testerAddress ) ).WillRepeatedly( ::testing::Return( true ) );

      RoutingActivationResponse expectMsg;

      expectMsg.m_hasOem        = true;
      expectMsg.m_testerAddress = m_testerAddress;
      expectMsg.m_targetAddress = m_targetAddress;
      expectMsg.m_responseCode  = DOIP_RA_RESPCODE_SUCCESS;

      m_channel = new Mock_DoIP_Channel( *m_connection_p, m_targetAddress );
      ON_CALL( *m_channel, vRxIndication( ::testing::_, ::testing::_ ) ).WillByDefault( ::testing::Invoke( this, &TestConnection_UT::fakeRxIndication ) );
      SocketReturn sendReturn = SocketReturn( &expectMsg );

      m_sendReturns.push_back( &sendReturn );
      EXPECT_CALL( *m_protocol_p, getNodeAddress() ).WillRepeatedly( ::testing::Return( m_targetAddress ) );
      //      EXPECT_CALL(factory, createChannel(::testing::Ref(*m_connection_p), DOIP_LOCAL, mBusNumber, m_testerAddress, m_targetAddress, 0, 0)).Times(1).WillOnce(::testing::Return(m_channel));
      EXPECT_CALL( m_factory, createChannel( ::testing::Ref( *m_connection_p ), DOIP_LOCAL, m_busNumber, m_testerAddress, m_targetAddress, 0, 0 ) ).Times( 1 ).WillOnce( ::testing::Return( m_channel ) );
      DIA_TR_INF( "calling vTraceStackDump" );

      DIA_TR_INF( "CALL readNextFrameTcp 2" );
      m_connectionAdapter_p->readNextFrameTcp();
      resetFakeReadCurIndex();
      DIA_TR_INF( "bReadNextFrameTCP2 check DOIP_ROUTINGACTIVATION_RECEIVED DONE" );

      m_connectionAdapter_p->vTraceStackDump();
      EXPECT_EQ( DoIP_RoutingActivationStatemachine::State::idle, m_connectionAdapter_p->getRA().getState() );
      bool res = m_connectionAdapter_p->bConnectionIsActive();

      EXPECT_EQ( true, res );
   }

   void sendDiagnosticMessageReq( bool const f_loop_bReadNextFrameTCP = false )
   {
      DIA_TR_SCOPE();

      DiagnosticMessage request;

      request.mSrcAddress = m_testerAddress;
      request.mDstAddress = m_targetAddress;
      request.mUserData   = m_userDataReq;

      DoipHeader doipHeader( &request );

      m_readReturn = SocketReturn( &doipHeader );

      DiagnosticMessageAck expectMsg;

      expectMsg.m_testerAddress = m_testerAddress;
      expectMsg.m_targetAddress = m_targetAddress;
      expectMsg.mAckCode        = DOIP_DM_ACKCODE_SUCCESS;

      SocketReturn sendReturn = SocketReturn( &expectMsg );

      m_sendReturns.push_back( &sendReturn );

      EXPECT_CALL( *m_protocol_p, bCheckHeader( m_DOIP_PROTOCOL_VERSION, m_DOIP_PROTOCOL_VERSION_INV, request.getPayloadType(), request.getLen(), ::testing::_, true ) ).WillRepeatedly( ::testing::Return( true ) );

      DIA_TR_INF( "call readNextFrameTcp for doip-header" );
      m_connectionAdapter_p->readNextFrameTcp();
      resetFakeReadCurIndex();

      m_readReturn = SocketReturn( &request );
      DIA_TR_INF( "call readNextFrameTcp for diagnostic message" );

      EXPECT_CALL( *m_channel, rxStartOfReception( (uint32_t) m_userDataReq.size() ) ).Times( 1 ).WillOnce( ::testing::Return( m_userDataReq.size() ) );

      if( f_loop_bReadNextFrameTCP )
      {
         // call readNextFrameTcp() until the complete fake socket content was read
         while( m_connectionAdapter_p->readNextFrameTcp() )
         {
         }
      }
      else
      {
         // call readNextFrameTcp() only once
         m_connectionAdapter_p->readNextFrameTcp();
      }

      m_connectionAdapter_p->vTraceStackDump();
      bool res = m_connectionAdapter_p->bConnectionIsActive();

      if( f_loop_bReadNextFrameTCP )
      {
         //! expect that m_connection_p was closed because of readNextFrameTcp() - loop above
         EXPECT_EQ( false, res );
      }
      else
      {
         //! expect that m_connection_p was not closed
         EXPECT_EQ( true, res );
      }
   }

   void sendDiagnosticMessageReqErrorSDU()
   {
      DIA_TR_SCOPE();

      DiagnosticMessage request;

      request.mSrcAddress = m_testerAddress;
      request.mDstAddress = m_targetAddress;
      request.mUserData   = m_userDataReq;

      DoipHeader doipHeader( &request );

      m_readReturn = SocketReturn( &doipHeader );

      DiagnosticMessageNack expectMsg;

      expectMsg.m_testerAddress = m_testerAddress;
      expectMsg.m_targetAddress = m_targetAddress;
      expectMsg.m_nackCode      = DOIP_DM_NACKCODE_MSG_TOO_LARGE;

      SocketReturn sendReturn = SocketReturn( &expectMsg );

      m_sendReturns.push_back( &sendReturn );

      EXPECT_CALL( *m_protocol_p, bCheckHeader( m_DOIP_PROTOCOL_VERSION, m_DOIP_PROTOCOL_VERSION_INV, request.getPayloadType(), request.getLen(), ::testing::_, true ) ).WillRepeatedly( ::testing::Return( true ) );

      DIA_TR_INF( "call readNextFrameTcp for doip-header" );
      m_connectionAdapter_p->readNextFrameTcp();
      resetFakeReadCurIndex();

      m_readReturn = SocketReturn( &request );
      DIA_TR_INF( "call readNextFrameTcp for diagnostic message" );

      EXPECT_CALL( *m_channel, rxStartOfReception( (uint32_t) m_userDataReq.size() ) ).Times( 1 ).WillOnce( ::testing::Return( m_userDataReq.size() - 5 ) );

      (void) m_connectionAdapter_p->readNextFrameTcp();

      resetFakeReadCurIndex();

      m_connectionAdapter_p->vTraceStackDump();

      EXPECT_EQ( true, m_connectionAdapter_p->bConnectionIsActive() );
   }

   void sendDiagnosticMessageRsp()
   {
      DIA_TR_SCOPE();

      DiagnosticMessage response;

      response.mSrcAddress = m_targetAddress;
      response.mDstAddress = m_testerAddress;
      response.mUserData   = m_userDataRsp;

      SocketReturn sendReturn = SocketReturn( &response );

      m_sendReturns.push_back( &sendReturn );

      DIA_TR_INF( "call bChannel_Transmit" );
      std::shared_ptr<std::vector<uint8_t>> data { std::make_shared<std::vector<uint8_t>>( m_userDataRsp ) };
      std::shared_ptr<ukernel::Message>     msgTx { std::make_shared<ukernel::Message>() };

      msgTx->assignData( data );
      msgTx->setPropertyUInt64( static_cast<std::string>( "TesterAddress" ), m_testerAddress );
      msgTx->setPropertyUInt64( static_cast<std::string>( "TargetAddress" ), m_targetAddress );

      m_connectionAdapter_p->bChannel_Transmit( m_channel, msgTx );

      DIA_TR_INF( "call readNextFrameTcp for diagnostic message" );
      //      EXPECT_CALL(*m_channel, getNodeAddress()).WillRepeatedly(::testing::Return(m_targetAddress));      EXPECT_CALL(factory, createChannel(m_connection_p, DOIP_LOCAL, mBusNumber, m_testerAddress, m_targetAddress, 0, 0)).Times(1).WillOnce(::testing::Return(m_channel));

      m_connectionAdapter_p->vTraceStackDump();
      bool res = m_connectionAdapter_p->bConnectionIsActive();

      EXPECT_EQ( true, res );
   }

   static ssize_t myFakeSend( const void* /*buf*/, size_t len )
   {
      DIA_TR_SCOPE();

      return len;
   }
};

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( TestConnection_UT, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   createConnection();
   openConnection();

   m_connectionAdapter_p->vOpenTCP();
   m_connection_p->DoIP_Connection::u16GetTesterAddress();
}

TEST_F( TestConnection_UT, createConnection_OK )
{
   createConnection();
}

TEST_F( TestConnection_UT, vConnectionOpen_OK )
{
   createConnection();
   openConnection();
}

TEST_F( TestConnection_UT, routingActivation_OK )
{
   createConnection();
   openConnection();
   activateRoute();
}

TEST_F( TestConnection_UT, routingActivation_InvalidRoute )
{
   createConnection();
   openConnection();

   RoutingActivationRequest request;

   request.m_testerAddress  = m_testerAddress;
   request.m_activationType = 9;
   request.m_hasOem         = true;

   DoipHeader doipHeader( &request );

   m_readReturn = SocketReturn( &doipHeader );
   EXPECT_CALL( *m_protocol_p, bCheckHeader( m_DOIP_PROTOCOL_VERSION, m_DOIP_PROTOCOL_VERSION_INV, DOIP_PAYLOAD_TYPE_ROUTING_ACTIVATION_REQ, 11, ::testing::_, true ) ).WillRepeatedly( ::testing::Return( true ) );

   m_connectionAdapter_p->readNextFrameTcp();
   resetFakeReadCurIndex();

   m_readReturn = SocketReturn( &request );
   EXPECT_CALL( *m_protocol_p, bIsSourceAddressNotYetRegistered( m_testerAddress ) ).WillRepeatedly( ::testing::Return( true ) );

   RoutingActivationResponse expectMsg;

   expectMsg.m_hasOem        = true;
   expectMsg.m_testerAddress = m_testerAddress;
   expectMsg.m_targetAddress = m_targetAddress;
   expectMsg.m_responseCode  = DOIP_RA_RESPCODE_UNKNOWN_TYPE;

   SocketReturn sendReturn = SocketReturn( &expectMsg );

   m_sendReturns.push_back( &sendReturn );
   EXPECT_CALL( *m_protocol_p, getNodeAddress() ).WillRepeatedly( ::testing::Return( m_targetAddress ) );

   m_connectionAdapter_p->readNextFrameTcp();
   resetFakeReadCurIndex();

   EXPECT_EQ( DoIP_RoutingActivationStatemachine::State::idle, m_connectionAdapter_p->getRA().getState() );

   // commented out line with EXPECT_CALL(*socket,..., mock for close() will be called in readNextFrameTcp() (can be checked with debugger)
   // nevertheless GoogleTest doesn't recognize the call
   //EXPECT_CALL(*socket, close()).Times(1).WillOnce(::testing::Return(0));
   bool const res = m_connectionAdapter_p->bConnectionIsActive();

   EXPECT_FALSE( res );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vHandleRxRoutingActivationRequest() when payloadLength is DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_REQ_7
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vHandleRxRoutingActivationRequest_PayloadLengthActReq7 )
{
   createConnection();
   m_connectionAdapter_p->getRX().getPayloadBuffer().setLength( DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_REQ_7 );
   m_connectionAdapter_p->getRA().setState( DoIP_RoutingActivationStatemachine::State::idle );

   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 0 ) );

   m_connectionAdapter_p->vHandleRxRoutingActivationRequest();
   EXPECT_EQ( false, m_connectionAdapter_p->getRA().getReceivedMessage().getHasOem() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( TestConnection_UT, diagnosticMessageReq_OK )
{
   createConnection();
   openConnection();
   activateRoute();
   sendDiagnosticMessageReq();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( TestConnection_UT, diagnosticMessageReq_OK_withMeasuringPoint )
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

   createConnection();
   openConnection();
   activateRoute();
   sendDiagnosticMessageReq();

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

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( TestConnection_UT, diagnosticMessageRsp_OK )
{
   createConnection();
   openConnection();
   activateRoute();
   sendDiagnosticMessageReq();
   sendDiagnosticMessageRsp();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( TestConnection_UT, diagnosticMessageRspMultiFrame_OK )
{
   uint32_t const             tcpBufferSize { 20U };    // tcpBufferSize = 20 for forcing read on socket with multiple frames
   std::vector<uint8_t> const request { 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U, 0x07U, 0x08U, 0x09U, 0x0AU, 0x0BU, 0x0CU, 0x0DU, 0x0EU, 0x0FU, 0x10U,
                                        0x11U, 0x12U, 0x13U, 0x14U, 0x15U, 0x16U, 0x17U, 0x18U, 0x19U, 0x1AU, 0x1BU, 0x1CU, 0x1DU, 0x1EU, 0x1FU, 0x20U };

   setUserDataRequest( request );

   createConnection( tcpBufferSize );
   openConnection();
   activateRoute();

   sendDiagnosticMessageReq( true );    // call readNextFrameTcp() in a loop
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( TestConnection_UT, diagnosticMessageReq_ErrorSDULength )
{
   uint32_t const             tcpBufferSize { 50U };
   uint32_t const             tcpMaxMessageSize { 30U };    // tcpMaxMessageSize = 30 for forcing NACK because message is too huge
   std::vector<uint8_t> const request { 0x01U, 0x02U, 0x03U, 0x04U, 0x05U, 0x06U, 0x07U, 0x08U, 0x09U, 0x0AU, 0x0BU, 0x0CU, 0x0DU, 0x0EU, 0x0FU, 0x10U,
                                        0x11U, 0x12U, 0x13U, 0x14U, 0x15U, 0x16U, 0x17U, 0x18U, 0x19U, 0x1AU, 0x1BU, 0x1CU, 0x1DU, 0x1EU, 0x1FU, 0x20U };

   setUserDataRequest( request );

   createConnection( tcpBufferSize, tcpMaxMessageSize );
   openConnection();
   activateRoute();
   sendDiagnosticMessageReqErrorSDU();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vTraceStackDump when ActiveTesterCfg is invalid
///
/// Expected result:
///    Return valid pointer to DoIPServer
TEST_F( TestConnection_UT, vTraceStackDump_InvalidTesterCfg )
{
   createConnection();
   DoIP_ActiveTesterCfg testCfg;

   m_connectionAdapter_p->setActiveTesterCfg( testCfg );

   m_connectionAdapter_p->vTraceStackDump();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successful execution of poGetDoIPServer
///
/// Expected result:
///    Return valid pointer to DoIPServer
TEST_F( TestConnection_UT, poGetDoIPServer_Success )
{
   createConnection();
   EXPECT_CALL( *m_protocol_p, poGetDoIPServer() ).Times( 1 ).WillOnce( ::testing::Return( m_mockDoiPServer_p ) );

   EXPECT_EQ( m_mockDoiPServer_p, m_connectionAdapter_p->poGetDoIPServer() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successful execution of bRemove
///
/// Expected result:
///    Return true
TEST_F( TestConnection_UT, bRemove_Success )
{
   createConnection();
   openConnection();
   activateRoute();
   m_connectionAdapter_p->addActiveChannel( m_channel );

   EXPECT_EQ( true, m_connectionAdapter_p->bRemove( m_channel ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successful execution of vConnectionOpen when m_connection_p is already online
///
/// Expected result:
///    Connection state shall still be online
TEST_F( TestConnection_UT, vConnectionOpen_ConnectionOnline )
{
   createConnection();
   openConnection();

   checkConnectionState( DoIP_Connection::SocketConnectionState::online );
   m_connectionAdapter_p->vConnectionOpen();
   checkConnectionState( DoIP_Connection::SocketConnectionState::online );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vConnectionOpen when TCP socket has errors
///
/// Expected result:
///    Connection state offline
TEST_F( TestConnection_UT, vConnectionOpen_TcpSocketError )
{
   createConnection();
   checkConnectionState( DoIP_Connection::SocketConnectionState::offline );

   EXPECT_CALL( *m_socket_p, getFd() ).WillRepeatedly( ::testing::Return( 1 ) );
   EXPECT_CALL( *m_socket_p, getsockopt( SOL_SOCKET, SO_ERROR, ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 1 ) );

   m_connectionAdapter_p->vConnectionOpen();
   checkConnectionState( DoIP_Connection::SocketConnectionState::offline );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vConnectionOpen when getsockopt and threadstart fail
///
/// Expected result:
///    Connection state offline
TEST_F( TestConnection_UT, vConnectionOpen_getsockoptStartFail )
{
   createConnection();
   checkConnectionState( DoIP_Connection::SocketConnectionState::offline );

   EXPECT_CALL( *m_socket_p, getFd() ).WillRepeatedly( ::testing::Return( 1 ) );
   EXPECT_CALL( *m_socket_p, getsockopt( SOL_SOCKET, SO_ERROR, ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 0 ) );
   EXPECT_CALL( *m_socket_p, setsockopt( IPPROTO_TCP, TCP_NODELAY, ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( -1 ) );
   EXPECT_CALL( *m_tcpRcvThread_p, setStackSize( DoIP_Connection::TCPSOCKET_LISTENER_STACKSIZE + m_tcpBufferSize ) );
   EXPECT_CALL( *m_tcpRcvThread_p, start( _, m_connection_p ) ).Times( 1 ).WillOnce( ::testing::Return( false ) );

   m_connectionAdapter_p->vConnectionOpen();
   checkConnectionState( DoIP_Connection::SocketConnectionState::offline );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vConnectionOpen when m_tcpReadThread_p is NULL
///
/// Expected result:
///    Connection state offline
TEST_F( TestConnection_UT, vConnectionOpen_TCPReadThreadNullptr )
{
   createConnection();
   checkConnectionState( DoIP_Connection::SocketConnectionState::offline );
   m_connectionAdapter_p->setTcpReadThread( nullptr );

   EXPECT_CALL( *m_socket_p, getFd() ).WillRepeatedly( ::testing::Return( 1 ) );
   EXPECT_CALL( *m_socket_p, getsockopt( SOL_SOCKET, SO_ERROR, ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 0 ) );
   EXPECT_CALL( *m_socket_p, setsockopt( IPPROTO_TCP, TCP_NODELAY, ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 0 ) );

   m_connectionAdapter_p->vConnectionOpen();
   checkConnectionState( DoIP_Connection::SocketConnectionState::offline );

   m_connectionAdapter_p->setTcpReadThread( m_tcpRcvThread_p );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vConnectionClose when m_socket_p->shutdown fails
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vConnectionClose_SocketShutdownFail )
{
   createConnection();
   openConnection();

   EXPECT_CALL( *m_socket_p, getFd() ).WillRepeatedly( ::testing::Return( 1 ) );
   EXPECT_CALL( *m_socket_p, shutdown( ::testing::_ ) ).Times( 2 ).WillRepeatedly( ::testing::Return( 1 ) );

   m_connectionAdapter_p->vConnectionClose();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successful execution of vCloseTCP
///
/// Expected result:
///    Current m_channel is nullptr
TEST_F( TestConnection_UT, vCloseTCP_Success )
{
   createConnection();
   openConnection();
   activateRoute();

   m_connectionAdapter_p->setCurrentChannel( m_channel );
   m_connectionAdapter_p->vCloseTCP();
   EXPECT_EQ( nullptr, m_connectionAdapter_p->getCurrentChannel() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of handle messages when bSendMessage fails
///
/// Expected result:
///    RX.state == DOIP_TCP_IDLE and TX.txState == DOIP_CHANNEL_TX_READY2SEND
TEST_F( TestConnection_UT, vHandleMessages_SendMessageFail )
{
   createConnection();
   uint8_t testData[20] = { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U };

   testData[DOIP_MSG_POS_PAYLOAD_TYPE]       = 0xFFU;
   testData[DOIP_MSG_POS_PAYLOAD_TYPE + 1]   = 0xFFU;
   testData[DOIP_MSG_POS_PAYLOAD_LENGTH + 3] = 8U;
   m_connectionAdapter_p->getRX().setState( DoIP_RXConnectionStatemachine::State::readyToSend );
   DiagnosticMessage expectMsg;
   SocketReturn      sendReturn = SocketReturn( &expectMsg );

   m_sendReturns.push_back( &sendReturn );
   // bring m_txConnection_sp to state readyToSend   
   ASSERT_NE( nullptr, m_connectionAdapter_p->getTX() );
   // the next acceptEvent brings TX from state idle->lock->readyToSend via evPrepareTxMessage   
   // and sets testData into the internal buffer   
   m_connectionAdapter_p->getTX()->acceptEvent( DoIP_TXConnectionFSM::FsmEvent::evLock, &testData, DIA_SUCCESS );
   EXPECT_TRUE( m_connectionAdapter_p->getTX()->isInStateReadyToSend() );
   EXPECT_EQ( DIA_SUCCESS, m_connectionAdapter_p->getRX().getAckBuffer().copyIntoBuffer( testData, 20, 0 ) );
   // make bSendMessage fail   
   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 2 ).WillRepeatedly( ::testing::Return( 0 ) );
   m_connectionAdapter_p->getRX().vFsmHandleMessages( nullptr );
   m_connectionAdapter_p->vHandleMessagesTx();
   EXPECT_EQ( DoIP_RXConnectionStatemachine::State::idle, m_connectionAdapter_p->getRX().getState() );
   EXPECT_TRUE( m_connectionAdapter_p->getTX()->isInStateReadyToSend() );
}

// ----------------------------------------------------------------------------------------------------------------- //
/// Description:
///    Test execution of handle messages when bSendMessage succeeds
///
/// Expected result:
///    RX.state == DOIP_TCP_RX_RECEIVING, TX.txState == DOIP_CHANNEL_TX_IDLE and RX.getPayloadType() == DOIP_PAYLOAD_TYPE_GENERIC_HEADER_NACK
TEST_F( TestConnection_UT, vHandleMessages_SendMessageSuccess )
{
   createConnection();
   uint8_t testData[20U] = { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U };

   testData[DOIP_MSG_POS_PAYLOAD_TYPE]        = 0xFFU;
   testData[DOIP_MSG_POS_PAYLOAD_TYPE + 1U]   = 0xFFU;
   testData[DOIP_MSG_POS_PAYLOAD_LENGTH + 3U] = 8U;

   DiagnosticMessage expectMsg;

   // expectMsg.parse( testData, 12U );
   SocketReturn sendReturn = SocketReturn( &expectMsg );

   m_sendReturns.push_back( &sendReturn );
   // bring m_txConnection_sp to state readyToSend   
   ASSERT_NE( nullptr, m_connectionAdapter_p->getTX() );
   // the next acceptEvent brings TX from state idle->lock->readyToSend via evPrepareTxMessage   
   // and sets testData into the internal buffer   
   m_connectionAdapter_p->getTX()->acceptEvent( DoIP_TXConnectionFSM::FsmEvent::evLock, &testData, DIA_SUCCESS );
   EXPECT_TRUE( m_connectionAdapter_p->getTX()->isInStateReadyToSend() );
   EXPECT_EQ( DIA_SUCCESS, m_connectionAdapter_p->getRX().getAckBuffer().copyIntoBuffer( testData, 20, 0 ) );
   m_connectionAdapter_p->getRX().setState( DoIP_RXConnectionStatemachine::State::readyToSend );
   m_connectionAdapter_p->getRX().setNextReadLen( 1U );
   // make bSendMessage succeed   
   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 2 ).WillOnce( ::testing::Return( 16U ) ).WillOnce( ::testing::Return( 12U ) );
   m_connectionAdapter_p->getRX().vFsmHandleMessages( nullptr );
   m_connectionAdapter_p->vHandleMessagesTx();
   EXPECT_EQ( DoIP_RXConnectionStatemachine::State::receiving, m_connectionAdapter_p->getRX().getState() );
   EXPECT_EQ( DOIP_PAYLOAD_TYPE_GENERIC_HEADER_NACK, m_connectionAdapter_p->getRX().getPayloadBuffer().getType() );
   EXPECT_TRUE( m_connectionAdapter_p->getTX()->isInStateIdle() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of bSendMessage when PayloadType is DOIP_PAYLOAD_TYPE_GENERIC_HEADER_NACK
///
/// Expected result:
///    Return true
TEST_F( TestConnection_UT, bSendMessage_PayloadTypeGenHeaderNack )
{
   createConnection();
   uint8_t testData[20] = { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U };

   testData[DOIP_MSG_POS_PAYLOAD_TYPE]       = ( ( DOIP_PAYLOAD_TYPE_GENERIC_HEADER_NACK & 0xFF00U ) >> 8 );
   testData[DOIP_MSG_POS_PAYLOAD_TYPE + 1]   = ( DOIP_PAYLOAD_TYPE_GENERIC_HEADER_NACK & 0x00FFU );
   testData[DOIP_MSG_POS_PAYLOAD_LENGTH + 3] = 8U;

   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 16 ) );

   EXPECT_EQ( true, m_connectionAdapter_p->bSendMessage( testData, false ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of bSendMessage when PayloadType is DOIP_PAYLOAD_TYPE_DIAG_MSG_NACK
///
/// Expected result:
///    Return true
TEST_F( TestConnection_UT, bSendMessage_PayloadTypeDiagMsgNack )
{
   createConnection();
   uint8_t testData[20] = { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U };

   testData[DOIP_MSG_POS_PAYLOAD_TYPE]       = ( ( DOIP_PAYLOAD_TYPE_DIAG_MSG_NACK & 0xFF00U ) >> 8 );
   testData[DOIP_MSG_POS_PAYLOAD_TYPE + 1]   = ( DOIP_PAYLOAD_TYPE_DIAG_MSG_NACK & 0x00FFU );
   testData[DOIP_MSG_POS_PAYLOAD_LENGTH + 3] = 8U;

   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 16 ) );

   EXPECT_EQ( true, m_connectionAdapter_p->bSendMessage( testData, false ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of bSendMessage with P2PeakMeasurement
///
/// Expected result:
///    Return true
TEST_F( TestConnection_UT, bSendMessage_PeakMeasurement )
{
   createConnection();
   uint8_t testData[20] = { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U };

   testData[DOIP_MSG_POS_PAYLOAD_TYPE]       = 0xFFU;
   testData[DOIP_MSG_POS_PAYLOAD_TYPE + 1]   = 0xFFU;
   testData[DOIP_MSG_POS_PAYLOAD_LENGTH + 3] = 8U;
   testData[12]                              = 0x7FU;
   testData[13]                              = 0x55U;
   testData[14]                              = 0x78U;

   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 16 ) );

   EXPECT_EQ( true, m_connectionAdapter_p->bSendMessage( testData, false ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of bSendMessage when m_socket_p->send fails
///
/// Expected result:
///    Return false
TEST_F( TestConnection_UT, bSendMessage_SocketSendFail )
{
   createConnection();
   uint8_t testData[20] = { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U };

   testData[DOIP_MSG_POS_PAYLOAD_TYPE]       = 0xFFU;
   testData[DOIP_MSG_POS_PAYLOAD_TYPE + 1]   = 0xFFU;
   testData[DOIP_MSG_POS_PAYLOAD_LENGTH + 3] = 8U;

   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 0 ) );

   EXPECT_EQ( false, m_connectionAdapter_p->bSendMessage( testData, false ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of bSendMessage when m_socket_p->send fails and it is a diag message
///
/// Expected result:
///    Return false
TEST_F( TestConnection_UT, bSendMessage_SocketSendFailDiagMessage )
{
   createConnection();
   uint8_t testData[20] = { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U };

   testData[DOIP_MSG_POS_PAYLOAD_TYPE]       = 0xFFU;
   testData[DOIP_MSG_POS_PAYLOAD_TYPE + 1]   = 0xFFU;
   testData[DOIP_MSG_POS_PAYLOAD_LENGTH + 3] = 8U;
   m_connectionAdapter_p->setCurrentChannel( nullptr );

   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 0 ) );

   EXPECT_EQ( false, m_connectionAdapter_p->bSendMessage( testData, true ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of bSendMessage when m_socket_p->send fails, it is a diag message and m_currentChannel_p is not NULL
///
/// Expected result:
///    Return false
TEST_F( TestConnection_UT, bSendMessage_SocketSendFailDiagMessageCurrentChannelNotNull )
{
   createConnection();
   openConnection();
   activateRoute();
   uint8_t testData[20] = { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U };

   testData[DOIP_MSG_POS_PAYLOAD_TYPE]       = 0xFFU;
   testData[DOIP_MSG_POS_PAYLOAD_TYPE + 1]   = 0xFFU;
   testData[DOIP_MSG_POS_PAYLOAD_LENGTH + 3] = 8U;
   m_connectionAdapter_p->setCurrentChannel( m_channel );

   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 0 ) );

   EXPECT_EQ( false, m_connectionAdapter_p->bSendMessage( testData, true ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of bChannel_Transmit() when ActiveRouteCfg is not valid
///
/// Expected result:
///    Return false
TEST_F( TestConnection_UT, bChannelTransmit_ActiveRouteCfgInvalid )
{
   createConnection();
   openConnection();
   //activateRoute( );
   m_channel = new Mock_DoIP_Channel( *m_connection_p, m_targetAddress );
   std::vector<uint8_t> testData { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U };

   std::shared_ptr<std::vector<uint8_t>> data { std::make_shared<std::vector<uint8_t>>( testData ) };
   std::shared_ptr<ukernel::Message>     msgTx { std::make_shared<ukernel::Message>() };

   msgTx->assignData( data );
   msgTx->setPropertyUInt64( static_cast<std::string>( "TesterAddress" ), m_testerAddress );
   msgTx->setPropertyUInt64( static_cast<std::string>( "TargetAddress" ), m_targetAddress );

   m_ethernetBus_p->mLock.m_setAmIOwnerUT = true;

   EXPECT_EQ( false, m_connectionAdapter_p->bChannel_Transmit( m_channel, msgTx ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of bChannel_Transmit() when txState is not IDLE
///
/// Expected result:
///    Return false
TEST_F( TestConnection_UT, bChannelTransmit_TxStateNotIdle )
{
   createConnection();
   openConnection();
   activateRoute();
   std::vector<uint8_t> testData { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U };

   std::shared_ptr<std::vector<uint8_t>> data { std::make_shared<std::vector<uint8_t>>( testData ) };
   std::shared_ptr<ukernel::Message>     msgTx { std::make_shared<ukernel::Message>() };

   msgTx->assignData( data );
   msgTx->setPropertyUInt64( static_cast<std::string>( "TesterAddress" ), m_testerAddress );
   msgTx->setPropertyUInt64( static_cast<std::string>( "TargetAddress" ), m_targetAddress );

   m_ethernetBus_p->mLock.m_setAmIOwnerUT = true;

   DiagnosticMessage expectMsg;
   SocketReturn      sendReturn = SocketReturn( &expectMsg );

   m_sendReturns.push_back( &sendReturn );
   // bring m_txConnection_sp to state readyToSend
   ASSERT_NE( nullptr, m_connectionAdapter_p->getTX() );
   // the next acceptEvent brings TX from state idle->lock->readyToSend via evPrepareTxMessage
   // and sets testData into the internal buffer
   m_connectionAdapter_p->getTX()->acceptEvent( DoIP_TXConnectionFSM::FsmEvent::evLock, &testData, DIA_SUCCESS );

   //m_connectionAdapter->getTX()->setState( DoIP_TXConnectionStatemachine::State::readyToSend );

   EXPECT_EQ( false, m_connectionAdapter_p->bChannel_Transmit( m_channel, msgTx ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of bChannel_Transmit() when given length is too big
///
/// Expected result:
///    Return false
TEST_F( TestConnection_UT, bChannelTransmit_lengthTooBig )
{
   createConnection();
   openConnection();
   activateRoute();

   m_ethernetBus_p->mLock.m_setAmIOwnerUT = true;
   mockMessagePtr                         = std::make_shared<MockMessage>();
   EXPECT_EQ( false, m_connectionAdapter_p->bChannel_Transmit( m_channel, mockMessagePtr ) );
   mockMessagePtr = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of bChannel_Transmit() when m_channel is busy
///
/// Expected result:
///    Return true
TEST_F( TestConnection_UT, DISABLED_bChannelTransmit_ChannelBusy )
{
   createConnection();
   openConnection();
   activateRoute();
   std::vector<uint8_t> testData { 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U, 0U };

   testData[DOIP_MSG_POS_PAYLOAD_TYPE]        = 0xFFU;
   testData[DOIP_MSG_POS_PAYLOAD_TYPE + 1U]   = 0xFFU;
   testData[DOIP_MSG_POS_PAYLOAD_LENGTH + 3U] = 8U;
   m_ethernetBus_p->mLock.m_setAmIOwnerUT     = true;

   std::shared_ptr<std::vector<uint8_t>> data { std::make_shared<std::vector<uint8_t>>( testData ) };
   std::shared_ptr<ukernel::Message>     msgTx { std::make_shared<ukernel::Message>() };

   msgTx->assignData( data );
   msgTx->setPropertyUInt64( static_cast<std::string>( "TesterAddress" ), m_testerAddress );
   msgTx->setPropertyUInt64( static_cast<std::string>( "TargetAddress" ), m_targetAddress );

   Mock_DoIP_Channel* testChannel { new Mock_DoIP_Channel( *m_connection_p, m_targetAddress ) };

   m_connectionAdapter_p->setCurrentChannel( testChannel );

   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 16 ) );

   EXPECT_EQ( true, m_connectionAdapter_p->bChannel_Transmit( m_channel, msgTx ) );

   delete testChannel;
   testChannel = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vHandleRxDoipHeader() when bCheckHeader fails
///
/// Expected result:
///    RX.state shall be set to DOIP_TCP_RX_READY2SEND
TEST_F( TestConnection_UT, DISABLED_vHandleRxDoipHeader_CheckHeaderFail )
{
   createConnection();
   m_connectionAdapter_p->getRX().getRxBuffer().set( DOIP_MSG_POS_PAYLOAD_TYPE, 0U );
   m_connectionAdapter_p->getRX().getRxBuffer().set( DOIP_MSG_POS_PAYLOAD_TYPE + 1U, 0U );
   m_connectionAdapter_p->getRX().getRxBuffer().set( DOIP_MSG_POS_PAYLOAD_LENGTH + 3U, 8U );
   m_connectionAdapter_p->getRX().getRxBuffer().set( DOIP_MSG_POS_PROTOCOL_VERSION, 0U );
   m_connectionAdapter_p->getRX().getRxBuffer().set( DOIP_MSG_POS_INV_PROTOCOL_VERSION, 0U );

   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 0 ) );

   m_connectionAdapter_p->getRX().vFsmHandleRxDoipHeaderInStateIdle( nullptr );
   m_connectionAdapter_p->getRX().setState( DoIP_RXConnectionStatemachine::State::receiving );
   m_connectionAdapter_p->getRX().vFsmHandleRxDoipHeaderInStateReceiving( nullptr );
   m_connectionAdapter_p->getRX().vFsmHandleMessages( nullptr );
   m_connectionAdapter_p->vHandleMessagesTx();

   EXPECT_EQ( DoIP_RXConnectionStatemachine::State::readyToSend, m_connectionAdapter_p->getRX().getState() );
   EXPECT_EQ( DOIP_GA_RESPCODE_INVALID_PROTOCOL, m_connectionAdapter_p->getRX().getAckBuffer().get()[DOIP_MSG_POS_CONTENT] );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vHandleRxMsgComplete() when payloadType is DOIP_PAYLOAD_TYPE_ALIVE_CHECK_RESP
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vHandleRxPayloadIndication_AliveCheckResp )
{
   createConnection();
   openConnection();
   activateRoute();
   m_connectionAdapter_p->getRX().getPayloadBuffer().setType( DOIP_PAYLOAD_TYPE_ALIVE_CHECK_RESP );
   m_connectionAdapter_p->getRX().setState( DoIP_RXConnectionStatemachine::State::lock );
   m_connectionAdapter_p->vHandleRxMsgComplete();
   m_connectionAdapter_p->getRX().setState( DoIP_RXConnectionStatemachine::State::idle );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vHandleRxMsgComplete() when payloadType is invalid
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vHandleRxPayloadIndication_InvalidPayloadType )
{
   createConnection();
   openConnection();
   activateRoute();
   m_connectionAdapter_p->getRX().getPayloadBuffer().setType( DOIP_PAYLOAD_TYPE_INVALID );
   m_connectionAdapter_p->getRX().setState( DoIP_RXConnectionStatemachine::State::lock );
   m_connectionAdapter_p->vHandleRxMsgComplete();
   m_connectionAdapter_p->getRX().setState( DoIP_RXConnectionStatemachine::State::idle );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vHandleRxRoutingActivationRequest() when payloadLength is invalid
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vHandleRxRoutingActivationRequest_InvalidPayloadLength )
{
   createConnection();
   m_connectionAdapter_p->getRX().getPayloadBuffer().setLength( DOIP_PAYLOAD_LENGTH_ROUTING_ACTIVATION_RESP_9 );
   m_connectionAdapter_p->vHandleRxRoutingActivationRequest();
}


// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vHandleRxAliveCheckResp() when payloadLength is DOIP_PAYLOAD_LENGTH_ALIVE_CHECK_RESP
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vHandleRxAliveCheckResp_PayloadLengthAliveCheckResp )
{
   createConnection();
   m_connectionAdapter_p->getRX().getPayloadBuffer().setLength( DOIP_PAYLOAD_LENGTH_ALIVE_CHECK_RESP );
   m_connectionAdapter_p->vHandleRxAliveCheckResp();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vFsmHandleRxDiagMsg() when u8CheckDiagMsgHeader fails
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vFsmHandleRxDiagMsg_CheckDiagMsgHeaderFail )
{
   createConnection();
   openConnection();
   activateRoute();
   // make sure that u8CheckDiagMsgHeader() fails
   // RX.m_diagMsgSourceAddress = 0x0055;
   m_connectionAdapter_p->getRX().getPayloadBuffer().set( 0U, 0x00U );
   m_connectionAdapter_p->getRX().getPayloadBuffer().set( 1U, 0x55U );
   m_connectionAdapter_p->getRA().setTesterAddress( 0x00AAU );

   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 0 ) );

   m_connectionAdapter_p->getRX().vFsmHandleRxDiagMsg( nullptr );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vFsmHandleRxDiagMsg() when the request's PDU size exceeds the target m_channel's max PDU size
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vFsmHandleRxDiagMsg_MaxPduSizeExceeded )
{
   createConnection();
   openConnection();
   activateRoute();
   // make sure that u8CheckDiagMsgHeader() succeeds
   // RX.m_diagMsgSourceAddress = 0x0055;
   m_connectionAdapter_p->getRX().getPayloadBuffer().set( 0U, 0x00U );
   m_connectionAdapter_p->getRX().getPayloadBuffer().set( 1U, 0x55U );
   // RX.m_diagMsgTargetAddress = 0x747;
   m_connectionAdapter_p->getRX().getPayloadBuffer().set( 2U, 0x07U );
   m_connectionAdapter_p->getRX().getPayloadBuffer().set( 3U, 0x47U );
   m_connectionAdapter_p->getRA().setTesterAddress( 0x0055U );
   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_ROUTE_REGISTERED | DOIP_RA_STATUS_ROUTE_ACTIVE );

   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 0 ) );

   m_connectionAdapter_p->getRX().vFsmHandleRxDiagMsg( nullptr );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of u8CheckDiagMsgHeader() when routing activation is invalid
///
/// Expected result:
///    Return DOIP_DM_NACKCODE_INVALID_SA
TEST_F( TestConnection_UT, u8CheckDiagMsgHeader_InvalidSa )
{
   createConnection();
   openConnection();
   activateRoute();
   m_connectionAdapter_p->getRX().setDiagMsgSourceAddress( 0x0055U );
   m_connectionAdapter_p->getRA().setTesterAddress( 0x00AAU );

   EXPECT_EQ( DOIP_DM_NACKCODE_INVALID_SA, m_connectionAdapter_p->u8CheckDiagMsgHeader() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of u8CheckDiagMsgHeader() when TaConfiguration is invalid
///
/// Expected result:
///    Return DOIP_DM_NACKCODE_UNKNOWN_TA
TEST_F( TestConnection_UT, u8CheckDiagMsgHeader_TaConfigurationInvalid )
{
   createConnection();
   openConnection();
   activateRoute();

   m_connectionAdapter_p->getRX().setDiagMsgSourceAddress( 0x0055U );
   m_connectionAdapter_p->getRA().setTesterAddress( 0x0055U );
   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_ROUTE_REGISTERED | DOIP_RA_STATUS_ROUTE_ACTIVE );
   m_connectionAdapter_p->getRX().setDiagMsgTargetAddress( 0xFFFFU );

   EXPECT_EQ( DOIP_DM_NACKCODE_UNKNOWN_TA, m_connectionAdapter_p->u8CheckDiagMsgHeader() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of u8CheckDiagMsgHeader() when payload length is too big
///
/// Expected result:
///    Return DOIP_DM_NACKCODE_MSG_TOO_LARGE
TEST_F( TestConnection_UT, u8CheckDiagMsgHeader_payloadLengthTooBig )
{
   createConnection();
   openConnection();
   activateRoute();

   m_connectionAdapter_p->getRX().setDiagMsgSourceAddress( 0x0055U );
   m_connectionAdapter_p->getRA().setTesterAddress( 0x0055U );
   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_ROUTE_REGISTERED | DOIP_RA_STATUS_ROUTE_ACTIVE );
   m_connectionAdapter_p->getRX().setDiagMsgTargetAddress( 0x747U );

   m_connectionAdapter_p->getRX().getPayloadBuffer().setLength( m_tcpMaxMessageSize );
   EXPECT_EQ( DOIP_DM_NACKCODE_MSG_TOO_LARGE, m_connectionAdapter_p->u8CheckDiagMsgHeader() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of u8CheckDiagMsgHeader() when bCheckTaAtConfiguration returns false
///
/// Expected result:
///    Return DOIP_DM_NACKCODE_MSG_TOO_LARGE
TEST_F( TestConnection_UT, u8CheckDiagMsgHeader_TaAtConfigurationFalse )
{
   createConnection();
   openConnection();
   activateRoute();
   m_connectionAdapter_p->getRX().setDiagMsgSourceAddress( 0x0055U );
   m_connectionAdapter_p->getRA().setTesterAddress( 0x0055U );
   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_ROUTE_REGISTERED | DOIP_RA_STATUS_ROUTE_ACTIVE );
   m_connectionAdapter_p->getRX().setDiagMsgTargetAddress( 0x747U );

   Mock_DoIP_Channel* testChannel = new Mock_DoIP_Channel( *m_connection_p, 0x0000U );

   m_connectionAdapter_p->clearActiveChannels();
   m_connectionAdapter_p->addActiveChannel( testChannel );
   EXPECT_EQ( DOIP_DM_NACKCODE_TA_UNREACHABLE, m_connectionAdapter_p->u8CheckDiagMsgHeader() );

   // make sure no objects are leaked
   m_connectionAdapter_p->clearActiveChannels();
   m_connectionAdapter_p->addActiveChannel( m_channel );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of bCheckTaConfiguration() when no route is active
///
/// Expected result:
///    Return false
TEST_F( TestConnection_UT, bCheckTaConfiguration_noRouteActive )
{
   createConnection();
   EXPECT_EQ( false, m_connectionAdapter_p->bCheckTaConfiguration() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of bCheckTaAtConfiguration() when no m_channel is active
///
/// Expected result:
///    Return false
TEST_F( TestConnection_UT, bCheckTaAtConfiguration_noChannelActive )
{
   createConnection();
   EXPECT_EQ( false, m_connectionAdapter_p->bCheckTaConfiguration() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vDiagnosticMessageAcknowledgeTxConfirmation() in case DOIP_DM_NACKCODE_INVALID_SA
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vDiagnosticMessageAcknowledgeTxConfirmation_NackInvalidSa )
{
   createConnection();
   // set response code
   m_connectionAdapter_p->getRX().getAckBuffer().set( DOIP_MSG_POS_CONTENT + 4U, DOIP_DM_NACKCODE_INVALID_SA );

   m_connectionAdapter_p->vDiagnosticMessageAcknowledgeTxConfirmation();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vDiagnosticMessageAcknowledgeTxConfirmation() in case DOIP_DM_ACKCODE_SUCCESS when m_currentChannel_p is NULL
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vDiagnosticMessageAcknowledgeTxConfirmation_AckSuccessCurrentChannelNull )
{
   createConnection();
   // set response code
   m_connectionAdapter_p->getRX().getAckBuffer().set( DOIP_MSG_POS_CONTENT + 4U, DOIP_DM_ACKCODE_SUCCESS );

   m_connectionAdapter_p->vDiagnosticMessageAcknowledgeTxConfirmation();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vDiagnosticMessageAcknowledgeTxConfirmation() in case DOIP_DM_NACKCODE_TP_ERROR when m_currentChannel_p is NULL
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vDiagnosticMessageAcknowledgeTxConfirmation_NackTpErrorCurrentChannelNull )
{
   createConnection();
   // set response code
   m_connectionAdapter_p->getRX().getAckBuffer().set( DOIP_MSG_POS_CONTENT + 4U, DOIP_DM_NACKCODE_TP_ERROR );

   m_connectionAdapter_p->vDiagnosticMessageAcknowledgeTxConfirmation();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vDiagnosticMessageAcknowledgeTxConfirmation() in case DOIP_DM_NACKCODE_TP_ERROR when m_currentChannel_p is valid
///
/// Expected result:
///    m_currentChannel_p shall be set to NULL
TEST_F( TestConnection_UT, vDiagnosticMessageAcknowledgeTxConfirmation_NackTpErrorCurrentChannelValid )
{
   createConnection();
   openConnection();
   activateRoute();
   // set response code
   m_connectionAdapter_p->getRX().getAckBuffer().set( DOIP_MSG_POS_CONTENT + 4U, DOIP_DM_NACKCODE_TP_ERROR );
   m_connectionAdapter_p->setCurrentChannel( m_channel );

   m_connectionAdapter_p->vDiagnosticMessageAcknowledgeTxConfirmation();
   EXPECT_EQ( nullptr, m_connectionAdapter_p->getCurrentChannel() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vDiagnosticMessageAcknowledgeTxConfirmation() in case default/dd>dd>None
///
TEST_F( TestConnection_UT, vDiagnosticMessageAcknowledgeTxConfirmation_DefaultCase )
{
   createConnection();
   // set response code
   m_connectionAdapter_p->getRX().getAckBuffer().set( DOIP_MSG_POS_CONTENT + 4U, DOIP_DM_NACKCODE_UNKNOWN_NET );

   m_connectionAdapter_p->vDiagnosticMessageAcknowledgeTxConfirmation();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vDiagnosticMessageAcknowledgeTxConfirmation() in whenn m_nextReadLen is not 0
///
/// Expected result:
///    RX.state is unchanged
TEST_F( TestConnection_UT, vDiagnosticMessageAcknowledgeTxConfirmation_NextReadLenNotZero )
{
   createConnection();
   // set response code
   m_connectionAdapter_p->getRX().getAckBuffer().set( DOIP_MSG_POS_CONTENT + 4U, DOIP_DM_ACKCODE_SUCCESS );
   m_connectionAdapter_p->getRX().setState( DoIP_RXConnectionStatemachine::State::receiving );
   m_connectionAdapter_p->getRX().setNextReadLen( 0x01U );

   m_connectionAdapter_p->vDiagnosticMessageAcknowledgeTxConfirmation();
   EXPECT_EQ( DoIP_RXConnectionStatemachine::State::receiving, m_connectionAdapter_p->getRX().getState() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vGenericAcknowledgeTxConfirmation() when response code is DOIP_GA_RESPCODE_INVALID_PROTOCOL
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vGenericAcknowledgeTxConfirmation_RespCodeInvalidProtocol )
{
   createConnection();
   m_connectionAdapter_p->getRX().getAckBuffer().set( DOIP_MSG_POS_CONTENT, DOIP_GA_RESPCODE_INVALID_PROTOCOL );

   m_connectionAdapter_p->vGenericAcknowledgeTxConfirmation();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vGenericAcknowledgeTxConfirmation() when response code is DOIP_GA_RESPCODE_INVALID_PAYLOAD_LENGTH_TYPE
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vGenericAcknowledgeTxConfirmation_RespCodeInvalidLengthType )
{
   createConnection();
   m_connectionAdapter_p->getRX().getAckBuffer().set( DOIP_MSG_POS_CONTENT, DOIP_GA_RESPCODE_INVALID_PAYLOAD_LENGTH_TYPE );

   m_connectionAdapter_p->vGenericAcknowledgeTxConfirmation();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vGenericAcknowledgeTxConfirmation() in default case when m_nextReadLen is not zero
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vGenericAcknowledgeTxConfirmation_DfltCaseNextReadLenNotZero )
{
   createConnection();
   m_connectionAdapter_p->getRX().getAckBuffer().set( DOIP_MSG_POS_CONTENT, DOIP_GA_RESPCODE_EXCEEDS_MAX_REQ_BYTES );
   m_connectionAdapter_p->getRX().setNextReadLen( 1U );

   m_connectionAdapter_p->vGenericAcknowledgeTxConfirmation();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vGenericAcknowledgeTxConfirmation() in default case when m_nextReadLen is zero
///
/// Expected result:
///    RX.state shall be set to IDLE
TEST_F( TestConnection_UT, vGenericAcknowledgeTxConfirmation_DfltCaseNextReadLenZero )
{
   createConnection();
   m_connectionAdapter_p->getRX().getAckBuffer().set( DOIP_MSG_POS_CONTENT, DOIP_GA_RESPCODE_EXCEEDS_MAX_REQ_BYTES );
   m_connectionAdapter_p->getRX().setNextReadLen( 0U );
   m_connectionAdapter_p->getRX().setState( DoIP_RXConnectionStatemachine::State::readyToSend );

   m_connectionAdapter_p->vGenericAcknowledgeTxConfirmation();
   EXPECT_EQ( m_connectionAdapter_p->getRX().getState(), DoIP_RXConnectionStatemachine::State::idle );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vDiagnosticMessageTxConfirmation() when m_currentChannel_p is NULL
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vDiagnosticMessageTxConfirmation_CurrentChannelNULL )
{
   createConnection();
   m_connectionAdapter_p->vDiagnosticMessageTxConfirmation();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vFsmRxHandleRequest()
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vFsmRxHandleRequest )
{
   createConnection();
   openConnection();
   activateRoute();

   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).WillOnce( ::testing::Return( 0 ) );

   m_connectionAdapter_p->getRA().vFsmRxHandleRequest( nullptr );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of all cases in vRoutingActivationTxConfirmation()
///
/// Expected result:
///    routingActivationState shall be updated correctly
TEST_F( TestConnection_UT, vRoutingActivationTxConfirmation_AllCases )
{
   createConnection();

   m_connectionAdapter_p->getRA().setState( DoIP_RoutingActivationStatemachine::State::invalid );
   m_connectionAdapter_p->getRA().getBuffer()[DOIP_HEADER_SIZE + 4U] = DOIP_RA_RESPCODE_AUTH_FAILED;
   m_connectionAdapter_p->vRoutingActivationTxConfirmation();
   EXPECT_EQ( DoIP_RoutingActivationStatemachine::State::idle, m_connectionAdapter_p->getRA().getState() );

   m_connectionAdapter_p->getRA().setState( DoIP_RoutingActivationStatemachine::State::invalid );
   m_connectionAdapter_p->getRA().getBuffer()[DOIP_HEADER_SIZE + 4U] = DOIP_RA_RESPCODE_CONF_FAILED;
   m_connectionAdapter_p->vRoutingActivationTxConfirmation();
   EXPECT_EQ( DoIP_RoutingActivationStatemachine::State::idle, m_connectionAdapter_p->getRA().getState() );

   m_connectionAdapter_p->getRA().setState( DoIP_RoutingActivationStatemachine::State::invalid );
   m_connectionAdapter_p->getRA().getBuffer()[DOIP_HEADER_SIZE + 4U] = DOIP_RA_RESPCODE_SUCCESS;
   m_connectionAdapter_p->vRoutingActivationTxConfirmation();
   EXPECT_EQ( DoIP_RoutingActivationStatemachine::State::idle, m_connectionAdapter_p->getRA().getState() );

   m_connectionAdapter_p->getRA().setState( DoIP_RoutingActivationStatemachine::State::invalid );
   m_connectionAdapter_p->getRA().getBuffer()[DOIP_HEADER_SIZE + 4U] = DOIP_RA_RESPCODE_CONF_PENDING;
   m_connectionAdapter_p->vRoutingActivationTxConfirmation();
   EXPECT_EQ( DoIP_RoutingActivationStatemachine::State::pending, m_connectionAdapter_p->getRA().getState() );

   m_connectionAdapter_p->getRA().setState( DoIP_RoutingActivationStatemachine::State::invalid );
   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_ROUTE_REG_MASK | DOIP_RA_STATUS_ROUTE_ACTIVE_MASK );
   m_connectionAdapter_p->getRA().getBuffer()[DOIP_HEADER_SIZE + 4U] = DOIP_RA_RESPCODE_UNKNOWN_SA;
   m_connectionAdapter_p->vRoutingActivationTxConfirmation();
   EXPECT_EQ( 0x00U, m_connectionAdapter_p->getRA().getRAStatus() );

   m_connectionAdapter_p->getRA().setState( DoIP_RoutingActivationStatemachine::State::invalid );
   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_ROUTE_REG_MASK | DOIP_RA_STATUS_ROUTE_ACTIVE_MASK );
   m_connectionAdapter_p->getRA().getBuffer()[DOIP_HEADER_SIZE + 4U] = DOIP_RA_RESPCODE_NO_FREE_SOCKET;
   m_connectionAdapter_p->vRoutingActivationTxConfirmation();
   EXPECT_EQ( 0x00U, m_connectionAdapter_p->getRA().getRAStatus() );

   m_connectionAdapter_p->getRA().setState( DoIP_RoutingActivationStatemachine::State::invalid );
   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_ROUTE_REG_MASK | DOIP_RA_STATUS_ROUTE_ACTIVE_MASK );
   m_connectionAdapter_p->getRA().getBuffer()[DOIP_HEADER_SIZE + 4U] = DOIP_RA_RESPCODE_CONNECTION_IN_USE;
   m_connectionAdapter_p->vRoutingActivationTxConfirmation();
   EXPECT_EQ( 0x00U, m_connectionAdapter_p->getRA().getRAStatus() );

   m_connectionAdapter_p->getRA().setState( DoIP_RoutingActivationStatemachine::State::invalid );
   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_ROUTE_REG_MASK | DOIP_RA_STATUS_ROUTE_ACTIVE_MASK );
   m_connectionAdapter_p->getRA().getBuffer()[DOIP_HEADER_SIZE + 4U] = DOIP_RA_RESPCODE_SA_IN_USE;
   m_connectionAdapter_p->vRoutingActivationTxConfirmation();
   EXPECT_EQ( 0x00U, m_connectionAdapter_p->getRA().getRAStatus() );

   m_connectionAdapter_p->getRA().setState( DoIP_RoutingActivationStatemachine::State::invalid );
   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_ROUTE_REG_MASK | DOIP_RA_STATUS_ROUTE_ACTIVE_MASK );
   m_connectionAdapter_p->getRA().getBuffer()[DOIP_HEADER_SIZE + 4U] = DOIP_RA_RESPCODE_UNKNOWN_TYPE;
   m_connectionAdapter_p->vRoutingActivationTxConfirmation();
   EXPECT_EQ( 0x00U, m_connectionAdapter_p->getRA().getRAStatus() );

   m_connectionAdapter_p->getRA().setState( DoIP_RoutingActivationStatemachine::State::invalid );
   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_ROUTE_REG_MASK | DOIP_RA_STATUS_ROUTE_ACTIVE_MASK );
   m_connectionAdapter_p->getRA().getBuffer()[DOIP_HEADER_SIZE + 4U] = 0xFFU;
   m_connectionAdapter_p->vRoutingActivationTxConfirmation();
   EXPECT_EQ( 0x00U, m_connectionAdapter_p->getRA().getRAStatus() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vFsmRoutingActivationPollResults(nullptr) when Authorization and Confirmation are required
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vRoutingActivationPollResults_AuthReqConfReq )
{
   createConnection();
   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_AUTH_NOT_CHECKED );

   EXPECT_CALL( *m_protocol_p, isAuthorizationRequired() ).Times( 1 ).WillOnce( ::testing::Return( true ) );
   EXPECT_CALL( *m_protocol_p, isConfirmationRequired() ).Times( 1 ).WillOnce( ::testing::Return( true ) );

   m_connectionAdapter_p->getRA().vFsmRoutingActivationPollResults( nullptr );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vFsmRoutingActivationPollResults(nullptr) when Auth status is pending
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vRoutingActivationPollResults_AuthPending )
{
   createConnection();
   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_AUTH_PENDING );

   EXPECT_CALL( *m_protocol_p, isAuthorizationRequired() ).Times( 1 ).WillOnce( ::testing::Return( true ) );
   EXPECT_CALL( *m_protocol_p, isConfirmationRequired() ).Times( 1 ).WillOnce( ::testing::Return( true ) );

   m_connectionAdapter_p->getRA().vFsmRoutingActivationPollResults( nullptr );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vFsmRoutingActivationPollResults(nullptr) when Auth status is failed
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vRoutingActivationPollResults_AuthFailed )
{
   createConnection();
   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_AUTH_FAILED );

   EXPECT_CALL( *m_protocol_p, isAuthorizationRequired() ).Times( 1 ).WillOnce( ::testing::Return( true ) );
   EXPECT_CALL( *m_protocol_p, isConfirmationRequired() ).Times( 1 ).WillOnce( ::testing::Return( true ) );
   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 0 ) );

   m_connectionAdapter_p->getRA().vFsmRoutingActivationPollResults( nullptr );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vFsmRoutingActivationPollResults(nullptr) when Conf status is failed
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vRoutingActivationPollResults_ConfFailed )
{
   createConnection();
   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_CONF_FAILED );

   EXPECT_CALL( *m_protocol_p, isAuthorizationRequired() ).Times( 1 ).WillOnce( ::testing::Return( true ) );
   EXPECT_CALL( *m_protocol_p, isConfirmationRequired() ).Times( 1 ).WillOnce( ::testing::Return( true ) );
   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 0 ) );

   m_connectionAdapter_p->getRA().vFsmRoutingActivationPollResults( nullptr );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vFsmRoutingActivationPollResults(nullptr) when no Authentication and Confirmation are required
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vRoutingActivationPollResults_NoAuthNoConf )
{
   createConnection();

   EXPECT_CALL( *m_protocol_p, isAuthorizationRequired() ).Times( 1 ).WillOnce( ::testing::Return( false ) );
   EXPECT_CALL( *m_protocol_p, isConfirmationRequired() ).Times( 1 ).WillOnce( ::testing::Return( false ) );
   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 0 ) );

   m_connectionAdapter_p->getRA().vFsmRoutingActivationPollResults( nullptr );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vFsmRoutingActivationPollResults(nullptr) when Confirmation is required and Auth is successful
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vRoutingActivationPollResults_ConfReqAuthSuccess )
{
   createConnection();

   EXPECT_CALL( *m_protocol_p, isAuthorizationRequired() ).Times( 1 ).WillOnce( ::testing::Return( false ) );
   EXPECT_CALL( *m_protocol_p, isConfirmationRequired() ).Times( 1 ).WillOnce( ::testing::Return( true ) );
   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 0 ) );

   m_connectionAdapter_p->getRA().vFsmRoutingActivationPollResults( nullptr );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vFsmRoutingActivationPollResults(nullptr) when Confirmation is required and Auth is successful and activation type is supported
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vRoutingActivationPollResults_ConfReqAuthSuccessActTypeSup )
{
   createConnection();
   openConnection();
   activateRoute();
   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_CONF_FAILED );

   EXPECT_CALL( *m_protocol_p, isAuthorizationRequired() ).Times( 1 ).WillOnce( ::testing::Return( false ) );
   EXPECT_CALL( *m_protocol_p, isConfirmationRequired() ).Times( 1 ).WillOnce( ::testing::Return( true ) );
   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 0 ) );

   m_connectionAdapter_p->getRA().vFsmRoutingActivationPollResults( nullptr );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vFsmRoutingActivationPollResults(nullptr) when Confirmation is required, Auth is successful, activation type is supported< and Conf is not checked
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vRoutingActivationPollResults_ConfReqAuthSuccessActTypeSupConfNotChecked )
{
   createConnection();
   openConnection();
   activateRoute();
   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_CONF_NOT_CHECKED );

   EXPECT_CALL( *m_protocol_p, isAuthorizationRequired() ).Times( 1 ).WillOnce( ::testing::Return( false ) );
   EXPECT_CALL( *m_protocol_p, isConfirmationRequired() ).Times( 2 ).WillOnce( ::testing::Return( true ) ).WillOnce( ::testing::Return( false ) );
   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 0 ) );

   m_connectionAdapter_p->getRA().vFsmRoutingActivationPollResults( nullptr );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successful execution of bIsSourceAddressRegistered()
///
/// Expected result:
///    Return true
TEST_F( TestConnection_UT, bIsSourceAddressRegistered_Success )
{
   createConnection();
   m_connectionAdapter_p->getRA().setTesterAddress( 0x0055U );
   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_ROUTE_REGISTERED );

   EXPECT_EQ( true, m_connectionAdapter_p->getRA().isSourceAddressRegistered( 0x0055U ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vCheckRoutingAuthentication() when TesterCfg is invalid
///
/// Expected result:
///    Activation status is set to pending
TEST_F( TestConnection_UT, vCheckRoutingAuthentication_TesterCfgInvalid )
{
   createConnection();
   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_AUTH_NOT_CHECKED );

   m_connectionAdapter_p->getRA().vCheckRoutingAuthentication( 0x00U, 0x00U );
   EXPECT_EQ( DOIP_RA_STATUS_AUTH_PENDING, m_connectionAdapter_p->getRA().getRAStatus() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vCheckRoutingAuthentication() when bAuthRequ is false
///
/// Expected result:
///    Activation status is set to received
TEST_F( TestConnection_UT, vCheckRoutingAuthentication_bAuthRequFalse )
{
   createConnection();
   openConnection();
   activateRoute();
   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_AUTH_NOT_CHECKED );

   m_connectionAdapter_p->getRA().vCheckRoutingAuthentication( 0x00U, 0x00U );
   EXPECT_EQ( DOIP_RA_STATUS_AUTH_SUCCESS, m_connectionAdapter_p->getRA().getRAStatus() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vCheckRoutingAuthentication() when bAuthRequ is true
///
/// Expected result:
///    Activation status is set to received
TEST_F( TestConnection_UT, vCheckRoutingAuthentication_bAuthRequTrue )
{
   BasicSetup::setAuthRequTrue();
   createConnection();
   openConnection();
   activateRoute();
   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_AUTH_NOT_CHECKED );

   m_connectionAdapter_p->getRA().vCheckRoutingAuthentication( 0x00U, 0x00U );
   EXPECT_EQ( DOIP_RA_STATUS_AUTH_FAILED, m_connectionAdapter_p->getRA().getRAStatus() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vCheckRoutingAuthentication() when bAuthRequ is true
///
/// Expected result:
///    Activation status is set to received
// TEST_F(TestConnection, vCheckRoutingAuthentication_bAuthRequFalse2)
// {
//    DoIP_RoutingActivationCfg testRoutingCfg;
//    testRoutingCfg.bAuthRequ = true;
//    DoIP_TesterCfg testerCfg;
//    testerCfg.oRouteActCfg[0] = testRoutingCfg;
//    m_testerCfgsMap[0x00] = testerCfg;
//    createConnection( );
//    openConnection( );
//    activateRoute( );
//    m_connectionAdapter->getRA().m_status  = DOIP_RA_STATUS_AUTH_NOT_CHECKED;


//    // DoIP_ActiveTesterCfg testActiveTesterCfg( 0x00, testerCfg );

//    //EXPECT_CALL( *protocol, rGetTesterCfg( ::testing::_ ) ).Times( 2 ).WillRepeatedly( ::testing::Return( testActiveTesterCfg ) );

//    m_connectionAdapter->getRA().vCheckRoutingAuthentication( 0x00, 0x00 );
//    EXPECT_EQ( DOIP_ROUTINGACTIVATION_RECEIVED, m_connectionAdapter->getRA().m_status );
// }

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vRoutingActivationAuthenticationResp() when Auth status is not pending
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vRoutingActivationAuthenticationResp_AuthNotPending )
{
   createConnection();
   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_AUTH_NOT_CHECKED );

   m_connectionAdapter_p->vRoutingActivationAuthenticationResp( false, nullptr );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vRoutingActivationAuthenticationResp() when Authentified is true
///
/// Expected result:
///    m_oemBufferResp is set correctly
TEST_F( TestConnection_UT, vRoutingActivationAuthenticationResp_Authentified )
{
   createConnection();
   uint8_t testData[4] = { 0x01U, 0x02U, 0x03U, 0x04U };

   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_AUTH_PENDING );

   m_connectionAdapter_p->vRoutingActivationAuthenticationResp( true, testData );
   EXPECT_EQ( DOIP_RA_STATUS_AUTH_SUCCESS, m_connectionAdapter_p->getRA().getRAStatus() );
   EXPECT_EQ( 0x01U, m_connectionAdapter_p->getRA().getOemBufferResp()[0U] );
   EXPECT_EQ( 0x02U, m_connectionAdapter_p->getRA().getOemBufferResp()[1U] );
   EXPECT_EQ( 0x03U, m_connectionAdapter_p->getRA().getOemBufferResp()[2U] );
   EXPECT_EQ( 0x04U, m_connectionAdapter_p->getRA().getOemBufferResp()[3U] );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vRoutingActivationAuthenticationResp() when Authentified is false
///
/// Expected result:
///    m_oemBufferResp is set correctly
TEST_F( TestConnection_UT, vRoutingActivationAuthenticationResp_NotAuthentified )
{
   createConnection();
   uint8_t testData[4] = { 0x01U, 0x02U, 0x03U, 0x04U };

   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_AUTH_PENDING );

   m_connectionAdapter_p->vRoutingActivationAuthenticationResp( false, testData );
   EXPECT_EQ( DOIP_RA_STATUS_AUTH_FAILED, m_connectionAdapter_p->getRA().getRAStatus() );
   EXPECT_EQ( 0x01U, m_connectionAdapter_p->getRA().getOemBufferResp()[0U] );
   EXPECT_EQ( 0x02U, m_connectionAdapter_p->getRA().getOemBufferResp()[1U] );
   EXPECT_EQ( 0x03U, m_connectionAdapter_p->getRA().getOemBufferResp()[2U] );
   EXPECT_EQ( 0x04U, m_connectionAdapter_p->getRA().getOemBufferResp()[3U] );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successful execution of vSetRoutingActivationAuthenticationStatus()
///
/// Expected result:
///    Authentication status shall be set correctly
TEST_F( TestConnection_UT, vSetRoutingActivationAuthenticationStatus_Success )
{
   createConnection();

   m_connectionAdapter_p->getRA().setRAAuthenticationStatus( DOIP_RA_STATUS_AUTH_SUCCESS );
   EXPECT_EQ( DOIP_RA_STATUS_AUTH_SUCCESS, m_connectionAdapter_p->getRA().getRAStatus() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successful execution of bCheckRoutingActivationAuthenticationStatus()
///
/// Expected result:
///    Return true
TEST_F( TestConnection_UT, bCheckRoutingActivationAuthenticationStatus_Success )
{
   createConnection();

   m_connectionAdapter_p->getRA().setRAAuthenticationStatus( DOIP_RA_STATUS_AUTH_SUCCESS );
   EXPECT_EQ( true, m_connectionAdapter_p->getRA().checkRAAuthenticationStatus( DOIP_RA_STATUS_AUTH_SUCCESS ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successful execution of iGetSocket()
///
/// Expected result:
///    Return result of getFd()
TEST_F( TestConnection_UT, iGetSocket_Success )
{
   createConnection();

   EXPECT_CALL( *m_socket_p, getFd() ).WillRepeatedly( ::testing::Return( 0x01U ) );

   EXPECT_EQ( 0x01U, m_connectionAdapter_p->iGetSocket() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of onAliveCheckResult when sourceAdress differs from testerAddress()
///
/// Expected result:
///    None()
TEST_F( TestConnection_UT, onAliveCheckResult_AdressDiffers )
{
   createConnection();
   m_connectionAdapter_p->getRA().getReceivedMessage().setTesterAddress( 0x55U );

   m_connectionAdapter_p->onAliveCheckResult( 0xAAU, false );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of onAliveCheckResult when routingActivationState is not DOIP_ROUTINGACTIVATION_WAIT4ALIVECHECK
///
/// Expected result:
///    None()
TEST_F( TestConnection_UT, onAliveCheckResult_ActivationStateNotWaitAliveCheck )
{
   createConnection();
   m_connectionAdapter_p->getRA().getReceivedMessage().setTesterAddress( 0xAAU );
   m_connectionAdapter_p->getRA().setState( DoIP_RoutingActivationStatemachine::State::idle );

   m_connectionAdapter_p->onAliveCheckResult( 0xAAU, false );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of onAliveCheckResult when isAlive is false
///
/// Expected result:
///    None()
TEST_F( TestConnection_UT, onAliveCheckResult_isAliveFalse )
{
   createConnection();
   m_connectionAdapter_p->getRA().getReceivedMessage().setTesterAddress( 0xAAU );
   m_connectionAdapter_p->getRA().setState( DoIP_RoutingActivationStatemachine::State::waitForAliveCheck );

   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 0 ) );

   m_connectionAdapter_p->onAliveCheckResult( 0xAAU, false );
   EXPECT_EQ( DoIP_RoutingActivationStatemachine::State::received, m_connectionAdapter_p->getRA().getState() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of onAliveCheckResult when isAlive is true
///
/// Expected result:
///    None()
TEST_F( TestConnection_UT, onAliveCheckResult_isAliveTrue )
{
   createConnection();
   m_connectionAdapter_p->getRA().getReceivedMessage().setTesterAddress( 0xAAU );
   m_connectionAdapter_p->getRA().setState( DoIP_RoutingActivationStatemachine::State::waitForAliveCheck );

   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 0 ) );

   m_connectionAdapter_p->onAliveCheckResult( 0xAAU, true );
   EXPECT_EQ( DoIP_RoutingActivationStatemachine::State::waitForAliveCheck, m_connectionAdapter_p->getRA().getState() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test successful execution of vAliveCheckTxPrepareRequest
///
/// Expected result:
///    Header information is set correctly()
TEST_F( TestConnection_UT, vAliveCheckTxPrepareRequest_Success )
{
   createConnection();

   m_connectionAdapter_p->vAliveCheckTxPrepareRequest();
   EXPECT_EQ( DOIP_PAYLOAD_TYPE_ALIVE_CHECK_REQ, m_connectionAdapter_p->getAC().getBuffer().get( DOIP_MSG_POS_PAYLOAD_TYPE + 1U ) );
   EXPECT_EQ( DOIP_PAYLOAD_LENGTH_ALIVE_CHECK_REQ, m_connectionAdapter_p->getAC().getBuffer().get( DOIP_MSG_POS_PAYLOAD_LENGTH + 3U ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vAliveCheckRxHandle when source adress is registered
///
/// Expected result:
///    alive check state is set to idle()
TEST_F( TestConnection_UT, vAliveCheckRxHandle_SourceAdressRegistered )
{
   createConnection();
   m_connectionAdapter_p->getRA().setTesterAddress( 0x0055U );
   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_ROUTE_REGISTERED );
   m_connectionAdapter_p->getAC().getBuffer().set( DOIP_MSG_POS_CONTENT, 0x00U );
   m_connectionAdapter_p->getAC().getBuffer().set( DOIP_MSG_POS_CONTENT + 1U, 0x55U );
   m_connectionAdapter_p->getAC().setState( DoIP_AliveCheckStatemachine::State::received );

   m_connectionAdapter_p->vAliveCheckRxHandle();
   EXPECT_EQ( DoIP_AliveCheckStatemachine::State::idle, m_connectionAdapter_p->getAC().getState() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of bAliveCheckIsActive when alive check state is idle
///
/// Expected result:
///    Return false
TEST_F( TestConnection_UT, bAliveCheckIsActive_checkStateIdle )
{
   createConnection();
   m_connectionAdapter_p->getAC().setState( DoIP_AliveCheckStatemachine::State::idle );

   EXPECT_EQ( false, m_connectionAdapter_p->bAliveCheckIsActive() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vAliveCheckRequest when bAliveCheckIsActive returns true
///
/// Expected result:
///    alive check state is unchanged
TEST_F( TestConnection_UT, vAliveCheckRequest_aliveCheckActive )
{
   createConnection();
   m_connectionAdapter_p->getAC().setState( DoIP_AliveCheckStatemachine::State::requested );

   m_connectionAdapter_p->vAliveCheckRequest();
   EXPECT_EQ( DoIP_AliveCheckStatemachine::State::requested, m_connectionAdapter_p->getAC().getState() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vAliveCheckRequest when bSendMessage fails
///
/// Expected result:
///    alive check state is unchanged
TEST_F( TestConnection_UT, vAliveCheckRequest_sendMessageFails )
{
   createConnection();
   m_connectionAdapter_p->getAC().setState( DoIP_AliveCheckStatemachine::State::idle );

   // make bSendMessage fail
   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 0 ) );

   m_connectionAdapter_p->vAliveCheckRequest();
   EXPECT_EQ( DoIP_AliveCheckStatemachine::State::idle, m_connectionAdapter_p->getAC().getState() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of vAliveCheckRequest when bSendMessage succeeds
///
/// Expected result:
///    alive check state is changed to DoIP_AliveCheck::State::waitForResponse
TEST_F( TestConnection_UT, vAliveCheckRequest_sendMessageSuccess )
{
   createConnection();
   m_connectionAdapter_p->getAC().setState( DoIP_AliveCheckStatemachine::State::idle );

   // make bSendMessage succeed
   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 8U ) );

   m_connectionAdapter_p->vAliveCheckRequest();
   EXPECT_EQ( DoIP_AliveCheckStatemachine::State::waitForResponse, m_connectionAdapter_p->getAC().getState() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of onEvent(TimeoutAliveCheck)
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, onEvent_TimeoutAliveCheck )
{
   createConnection();
   m_connectionAdapter_p->getTimerAliveCheck().execute();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of onEvent(TimeoutInactivity)
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, onEvent_TimeoutInactivity )
{
   createConnection();
   m_connectionAdapter_p->getTimerInactivity().execute();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of onEvent(TimeoutRoutingActivationPoll)
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, onEvent_TimeoutRoutingActivationPoll )
{
   createConnection();
   m_connectionAdapter_p->getRA().setState( DoIP_RoutingActivationStatemachine::State::idle );
   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 0 ) );
   m_connectionAdapter_p->getTimerRouteActivationPoll().execute();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of onEvent(TimeoutRoutingActivationPoll) when activation state is pending
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, onEvent_TimeoutRoutingActivationPollActStatePending )
{
   createConnection();
   m_connectionAdapter_p->getRA().setState( DoIP_RoutingActivationStatemachine::State::pending );
   EXPECT_CALL( *m_socket_p, send( ::testing::_, ::testing::_ ) ).Times( 1 ).WillOnce( ::testing::Return( 0 ) );
   m_connectionAdapter_p->getTimerRouteActivationPoll().execute();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of onEvent(TimeoutHandleMessages)
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, onEvent_TimeoutHandleMessages )
{
   createConnection();
   m_connectionAdapter_p->setSocketConnectionState( DoIP_Connection::SocketConnectionState::online );
   m_connectionAdapter_p->getTimerHandleMessages().execute();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test execution of onEvent(TimeoutHandleMessages) when m_connection_p is not active
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, onEvent_TimeoutHandleMessagesStateOffline )
{
   createConnection();
   m_connectionAdapter_p->setSocketConnectionState( DoIP_Connection::SocketConnectionState::offline );
   m_connectionAdapter_p->getTimerHandleMessages().execute();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Changes for increasing structural coverage
///
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, OnlyForCodeCoverageNoUTValue_destr )
{
   // testing doip::m_connection_p destr call when TX and RX buffers are nullptr
   createConnection();
   deleteConnection();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Changes for increasing structural coverage
///
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, bRemove_nullptr_check )
{
   createConnection();

   Mock_DoIP_Channel* doipchannel1_p { new Mock_DoIP_Channel( *m_connection_p, 0x001U ) };

   Mock_DoIP_Channel* doipchannel2_p { new Mock_DoIP_Channel( *m_connection_p, 0x001U ) };

   m_connectionAdapter_p->addActiveChannel( doipchannel1_p );

   ASSERT_EQ( false, m_connectionAdapter_p->bRemove( doipchannel2_p ) );
   ASSERT_EQ( true, m_connectionAdapter_p->bRemove( doipchannel1_p ) );

   ASSERT_TRUE( m_connectionAdapter_p->isActiveChannelsEmpty() );

   deleteConnection();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Changes for increasing structural coverage
///
///
/// Expected result:
///    None
TEST_F( TestConnection_UT, vConnectionCloseInternal_check )
{
   createConnection();
   m_connectionAdapter_p->setSocketConnectionState( DoIP_Connection::SocketConnectionState::onlineCloseRequested );

   EXPECT_CALL( *m_socket_p, shutdown( _ ) ).Times( 2 ).WillRepeatedly( Return( 0 ) );
   EXPECT_CALL( *m_socket_p, close() ).Times( 2 ).WillRepeatedly( Return( 0 ) );
   m_connectionAdapter_p->vConnectionCloseInternal( true );

   m_connectionAdapter_p->setSocketConnectionState( DoIP_Connection::SocketConnectionState::onlineSyncCloseRequested );
   m_connectionAdapter_p->vConnectionCloseInternal( true );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Changes for increasing structural coverage
///    remaining else case is tested
///
///
/// Expected result:
///    expected mock calls are called
///    No crash
TEST_F( TestConnection_UT, bChannel_Transmit_OnlyForStructuralCoverageNoUTValue )
{
   createConnection();

   Mock_DoIP_Connection* mockconnection_p { new Mock_DoIP_Connection( m_factory, *m_protocol_p, m_socket_p ) };
   Mock_DoIP_Channel*    doipchannel1_p { new Mock_DoIP_Channel( *mockconnection_p, 0x001 ) };

   DoIP_RoutingActivationCfg tempStruct;

   m_connectionAdapter_p->setActiveRouteCfg( DoIP_ActiveRouteCfg( 0, tempStruct ) );

   m_ethernetBus_p->mLock.m_setAmIOwnerUT = true;

   EXPECT_CALL( *m_socket_p, send( _, _ ) ).Times( 1 ).WillOnce( ::testing::Invoke( TestConnection_UT::myFakeSend ) );

   EXPECT_CALL( *doipchannel1_p, vTxConfirmation( _ ) ).Times( 1 );

   std::vector<uint8_t> testData { 0U, 0U, 0U };

   std::shared_ptr<std::vector<uint8_t>> data { std::make_shared<std::vector<uint8_t>>( testData ) };
   std::shared_ptr<ukernel::Message>     msgTx { std::make_shared<ukernel::Message>() };

   msgTx->assignData( data );
   msgTx->setPropertyUInt64( static_cast<std::string>( "TesterAddress" ), m_testerAddress );
   msgTx->setPropertyUInt64( static_cast<std::string>( "TargetAddress" ), m_targetAddress );

   ASSERT_EQ( true, m_connectionAdapter_p->bChannel_Transmit( doipchannel1_p, msgTx ) );

   // cleanup
   delete doipchannel1_p;
   doipchannel1_p = nullptr;

   // \todo Check: commenting in the following lines leads to segmentation fault
   //delete mockconnection_p;
   //mockconnection_p = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Changes for increasing structural coverage
///    vFsmHandleRxDiagMsg checked for m_currentChannel_p == nullptr
///
///
/// Expected result:
///    expected mocks are called
///    No crash
TEST_F( TestConnection_UT, vFsmHandleRxDiagMsg_OnlyForStructuralCoverageNoUTValueFalse )
{
   createConnection();

   EXPECT_CALL( *m_socket_p, send( _, _ ) ).Times( 1 ).WillOnce( Return( 1 ) );

   m_connectionAdapter_p->getRX().vFsmHandleRxDiagMsg( nullptr );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Changes for increasing structural coverage
///    vFsmHandleRxDiagMsg checked for m_currentChannel_p == nullptr
///
///
/// Expected result:
///    expected mocks are called
///    No crash
TEST_F( TestConnection_UT, vFsmHandleRxDiagMsg_OnlyForStructuralCoverageNoUTValueTrue )
{
   createConnection();

   EXPECT_CALL( *m_socket_p, send( _, _ ) ).Times( 1 ).WillOnce( Return( 1 ) );

   m_connectionAdapter_p->getRX().vFsmHandleRxDiagMsg( nullptr );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( TestConnection_UT, vFsmHandleRxDiagMsg_startOfReceptionFailed_OnlyForStructuralCoverageNoUTValueTrue )
{
   createConnection();

   EXPECT_CALL( *m_socket_p, send( _, _ ) ).Times( 1 ).WillOnce( Return( 1 ) );

   Mock_DoIP_Channel* doipchannel_p { new Mock_DoIP_Channel( *m_connection_p, 0x001U ) };

   m_connectionAdapter_p->setCurrentChannel( doipchannel_p );
   m_connectionAdapter_p->getCurrentChannel()->m_startOfReceptionSucceeded = false;
   m_connectionAdapter_p->getRX().vFsmHandleRxDiagMsg( nullptr );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Changes for increasing structural coverage
///    vDiagnosticMessageTxConfirmation is tested for case if(nullptr != m_currentChannel_p) is true
///
///
/// Expected result:
///    expected mocks are called
///    No crash
TEST_F( TestConnection_UT, vDiagnosticMessageTxConfirmation_OnlyForStructuralCoverageNoUTValue )
{
   createConnection();

   Mock_DoIP_Channel* doipchannel1_p { new Mock_DoIP_Channel( *m_connection_p, 0x001U ) };

   m_connectionAdapter_p->setCurrentChannel( doipchannel1_p );
   EXPECT_CALL( *doipchannel1_p, vTxConfirmation( _ ) ).Times( 1 );

   m_connectionAdapter_p->vDiagnosticMessageTxConfirmation();

   delete doipchannel1_p;
   doipchannel1_p = nullptr;

   deleteConnection();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Changes for increasing structural coverage
///    vRoutingActivationPrepareResponse is tested for case protocol->useOemSpecificRoutingActRespBytes() returns false
///
/// Expected result:
///    expected mocks are called
///    No crash
TEST_F( TestConnection_UT, vRoutingActivationPrepareResponse_OnlyForStructuralCoverageNoUTValue )
{
   createConnection();

   EXPECT_CALL( *m_socket_p, send( _, _ ) ).Times( 1 ).WillOnce( Return( 1 ) );

   m_connectionAdapter_p->vRoutingActivationPrepareResponse( 0, nullptr );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Changes for increasing structural coverage
///    isDead is called
///
/// Expected result:
///    expected mocks are called
///    No crash
TEST_F( TestConnection_UT, isDead_OnlyForStructuralCoverageNoUTValue )
{
   createConnection();

   ASSERT_EQ( true, m_connectionAdapter_p->isDead() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Changes for increasing structural coverage
///    join is called
///
/// Expected result:
///    expected mocks are called
///    No crash
TEST_F( TestConnection_UT, join_OnlyForStructuralCoverageNoUTValue )
{
   createConnection();

   EXPECT_CALL( *m_tcpRcvThread_p, join() ).Times( 1 );
   m_connectionAdapter_p->join();
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Changes for increasing structural coverage
///    m_connectionAdapter->routingActivation.m_status is set to 0x01
///    bCheckRoutingActivationRegistrationStatus(0x00) is called
///
/// Expected result:
///    expected mocks are called
///    No crash
TEST_F( TestConnection_UT, bCheckRoutingActivationRegistrationStatus_OnlyForStructuralCoverageNoUTValue )
{
   createConnection();

   m_connectionAdapter_p->getRA().setRAStatus( DOIP_RA_STATUS_AUTH_SUCCESS );

   ASSERT_TRUE( m_connectionAdapter_p->bCheckRoutingActivationRegistrationStatus( 0x00 ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Changes for increasing structural coverage
///    s_tcpReadThread is called
///
/// Expected result:
///    expected mocks are called
///    No crash
TEST_F( TestConnection_UT, pvTCPReadThread_OnlyForStructuralCoverageNoUTValue )
{
   MockDoipLock mockLockRef;

   EXPECT_CALL( mockLockRef, lock() ).WillRepeatedly( ::testing::Return( true ) );
   EXPECT_CALL( mockLockRef, unlock() ).WillRepeatedly( ::testing::Return( true ) );

   createMockConnection();

   EXPECT_CALL( *m_socket_p, getFd() ).WillRepeatedly( Return( 1 ) );
   EXPECT_CALL( *m_socket_p, close() ).WillRepeatedly( Return( 0 ) );
   EXPECT_CALL( *m_mockConnection_p, getLock() ).WillRepeatedly( ::testing::ReturnRef( mockLockRef ) );
   EXPECT_CALL( *m_socket_p, read( _, _ ) ).Times( 1 ).WillRepeatedly( Return( 8 ) );
   EXPECT_CALL( *m_socket_p, shutdown( _ ) ).Times( 1 ).WillRepeatedly( Return( 0 ) );

   m_connectionAdapter_p->setSocketConnectionState( DoIP_Connection::SocketConnectionState::onlineSyncCloseRequested );
   m_connectionAdapter_p->getRX().setState( DoIP_RXConnectionStatemachine::State::lock );

   ASSERT_EQ( nullptr, m_connectionAdapter_p->s_tcpReadThread( m_mockConnection_p ) );

   deleteMockConnection();
}

// This test is for coverage of getActiveRouteCfg()
TEST_F( TestConnection_UT, getActiveRouteCfg )
{
   createConnection();

   uint8_t                   route { 22U };
   DoIP_RoutingActivationCfg tempStruct;
   DoIP_ActiveRouteCfg       activeRouteCfg( route, tempStruct );

   m_connectionAdapter_p->setActiveRouteCfg( activeRouteCfg );
   auto const& activeRouteCfg_2 = m_connectionAdapter_p->getActiveRouteCfg();

   EXPECT_EQ( route, activeRouteCfg_2.getRoute() );
}

// This test is for coverage of getCurrentChannel()
TEST_F( TestConnection_UT, getCurrentChannel )
{
   createConnection();

   Mock_DoIP_Channel* doipchannel_p { new Mock_DoIP_Channel( *m_connection_p, 0x001U ) };

   m_connectionAdapter_p->setCurrentChannel( doipchannel_p );
   auto const& currentChannel = m_connectionAdapter_p->getCurrentChannel();

   EXPECT_EQ( doipchannel_p, currentChannel );
   delete doipchannel_p;
   doipchannel_p = nullptr;
}

TEST_F( TestConnection_UT, constructor_withNullptr )
{
   EXPECT_DEATH(
         {
            auto connection_p { std::make_shared<DoIpConnectionAdapter>( m_factory, *m_protocol_p, nullptr ) };
         },
      "" );
}

TEST_F( TestConnection_UT, bRemove_withParameterNullptr )
{
   EXPECT_DEATH(
         {
            EXPECT_FALSE( m_connection_p->bRemove( nullptr ) );
         },
      "" );
}

TEST_F( TestConnection_UT, s_tcpReadThread_withParameterNullptr )
{
   EXPECT_DEATH(
         {
            EXPECT_EQ( nullptr, DoIpConnectionAdapter::mock_s_tcpReadThread( nullptr ) );
         },
      "" );
}

TEST_F( TestConnection_UT, vConnectionOpen_withSocketNullptr )
{
   createConnection();
   DoIP_Socket* socket_p { m_socket_p };

   m_connectionAdapter_p->setSocket( nullptr );

   EXPECT_DEATH(
         {
            m_connectionAdapter_p->vConnectionOpen();
         },
      "" );
   m_connectionAdapter_p->setSocket( socket_p );
}

TEST_F( TestConnection_UT, vConnectionCloseInternal_withSocketNullptr )
{
   createConnection();
   DoIP_Socket* socket_p { m_socket_p };

   m_connectionAdapter_p->setSocket( nullptr );
   EXPECT_DEATH(
         {
            m_connectionAdapter_p->vConnectionCloseInternal( false );
         },
      "" );
   m_connectionAdapter_p->setSocket( socket_p );
}

TEST_F( TestConnection_UT, bSendMessage_withSocketNullptr )
{
   createConnection();
   DoIP_Socket* socket_p { m_socket_p };

   m_connectionAdapter_p->setSocket( nullptr );
   EXPECT_DEATH(
         {
            EXPECT_FALSE( m_connectionAdapter_p->bSendMessage( nullptr, false ) );
         },
      "" );
   m_connectionAdapter_p->setSocket( socket_p );
}

TEST_F( TestConnection_UT, bChannel_Transmit_withSocketNullptr )
{
   createConnection();
   DoIP_Socket* socket_p { m_socket_p };

   m_connectionAdapter_p->setSocket( nullptr );
   EXPECT_DEATH(
         {
            EXPECT_FALSE( m_connectionAdapter_p->bChannel_Transmit( nullptr, std::make_shared<ukernel::Message>() ) );
         },
      "" );
   m_connectionAdapter_p->setSocket( socket_p );
}

TEST_F( TestConnection_UT, iGetSocket_withSocketNullptr )
{
   createConnection();
   DoIP_Socket* socket_p { m_socket_p };

   m_connectionAdapter_p->setSocket( nullptr );
   EXPECT_DEATH(
         {
            EXPECT_EQ( -1, m_connectionAdapter_p->iGetSocket() );
         },
      "" );
   m_connectionAdapter_p->setSocket( socket_p );
}

TEST_F( TestConnection_UT, readNBytes_withSocketNullptr )
{
   createConnection();
   DoIP_Socket* socket_p { m_socket_p };

   m_connectionAdapter_p->setSocket( nullptr );
   EXPECT_DEATH(
         {
            EXPECT_EQ( -1, m_connectionAdapter_p->readNBytes( nullptr, 0U ) );
         },
      "" );
   m_connectionAdapter_p->setSocket( socket_p );
}

TEST_F( TestConnection_UT, bCheckTaAtConfiguration_EmptyActiveChannels )
{
   createConnection();
   EXPECT_FALSE( m_connectionAdapter_p->bCheckTaAtConfiguration() );
}

} // namespace doip

} // namespace dia
