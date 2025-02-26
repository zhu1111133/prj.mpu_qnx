/*!
 * \file
 *
 * \brief      unit test for DoIP_Connection without basic setup
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// project header
#include <dia_DoIP.h>
#include "mocks/mock_DoIP_Protocol.h"
#include "mocks/mock_DoIP_Server.h"
#include "mocks/mock_DoIP_Factory.h"
#include "mocks/mock_DoIP_Channel.h"
#include "mocks/mock_DoIP_Connection.h"
#include "mocks/mock_DoIP_EthernetBus.h"
#include "mocks/mock_DoIP_Socket.h"
#include "mocks/mock_DoIP_Thread.h"

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>

using ::testing::_;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;

namespace dia {

namespace doip {

class TestDoIpConnection
   : public DoIP_Connection
{
public:
   TestDoIpConnection( DoIP_Factory& f_factory_r, DoIP_Protocol& f_server_r, DoIP_Socket* f_socket_p )
      : DoIP_Connection( f_factory_r, f_server_r, f_socket_p )
   {
   }

   DoIP_RXConnectionStatemachine & getRX()
   {
      DIA_TR_SCOPE();

      return m_RX;
   }
};

class DoIpConnectionReal_UT
   : public ::testing::Test
{
public:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }
};

// ------------------------------------------------------------------------------------------------

// This test is for coverage of getDoIPServer()
TEST_F( DoIpConnectionReal_UT, getDoIPServer )
{
   DoIPLocalCfg        localCfg;
   Mock_tclEthernetBus mockBus( 1U, "dummy" );

   Mock_DoIP_Thread* mockThread_p { new Mock_DoIP_Thread() };

   Mock_DoIP_Factory mockFactory;

   EXPECT_CALL( mockFactory, createTimer() );
   EXPECT_CALL( mockFactory, createThread( _ ) ).WillRepeatedly( Return( mockThread_p ) );

   DoIPServerBase* doipServer_p { new Mock_DoIP_Server( &mockBus, 0U, "", 0U ) };

   Mock_DoIP_Protocol mockProtocol( mockFactory, mockBus, localCfg );

   EXPECT_CALL( mockProtocol, poGetDoIPServer() ).WillRepeatedly( Return( doipServer_p ) );

   Mock_DoIP_Socket* mockSocket_p { new Mock_DoIP_Socket() };

   EXPECT_CALL( *mockSocket_p, getFd() ).WillRepeatedly( Return( 1 ) );

   DoIP_Connection connection( mockFactory, mockProtocol, mockSocket_p );

   EXPECT_EQ( doipServer_p, connection.getDoIPServer() );

   delete doipServer_p;
   doipServer_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

// Test adding and removing tester from active request list
TEST_F( DoIpConnectionReal_UT, vHandleRxMsgComplete )
{
   DoIPLocalCfg        localCfg;
   Mock_tclEthernetBus mockBus( 1U, "dummy" );
   Mock_DoIP_Thread*   mockThread_p { new Mock_DoIP_Thread() };
   Mock_DoIP_Factory   mockFactory;

   EXPECT_CALL( mockFactory, createTimer() );
   EXPECT_CALL( mockFactory, createThread( _ ) ).WillRepeatedly( Return( mockThread_p ) );

   DoIPServerBase*    doipServer_p { new Mock_DoIP_Server( &mockBus, 0U, "", 0U ) };
   Mock_DoIP_Protocol mockProtocol( mockFactory, mockBus, localCfg );

   EXPECT_CALL( mockProtocol, poGetDoIPServer() ).WillRepeatedly( Return( doipServer_p ) );

   Mock_DoIP_Socket* mockSocket_p { new Mock_DoIP_Socket() };

   EXPECT_CALL( *mockSocket_p, getFd() ).WillRepeatedly( Return( 1 ) );

   TestDoIpConnection connection( mockFactory, mockProtocol, mockSocket_p );

   connection.getRX().getPayloadBuffer().setType( DOIP_PAYLOAD_TYPE_DIAG_MSG );
   // adding Tester to repo
   connection.vHandleRxMsgComplete();
   // trying to add Tester to repo twice
   connection.vHandleRxMsgComplete();

   uint8_t const dummyMsgSize { 10U };
   uint8_t*      data_p { new uint8_t[dummyMsgSize + DOIP_HEADER_SIZE]() };

   DoIP_ServerUtils::setU16( &data_p[DOIP_MSG_POS_PAYLOAD_TYPE], DOIP_PAYLOAD_TYPE_DIAG_MSG );
   DoIP_ServerUtils::setU32( &data_p[DOIP_MSG_POS_PAYLOAD_LENGTH], dummyMsgSize );

   EXPECT_CALL( *mockSocket_p, send( _, _ ) ).WillRepeatedly( Return( dummyMsgSize + DOIP_HEADER_SIZE ) );

   // remove tester which is in active list
   connection.bSendMessage( data_p, true );
   // remove tester which is not in active list
   connection.bSendMessage( data_p, true );

   delete doipServer_p;
   doipServer_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of getCurrentChannel()
TEST_F( DoIpConnectionReal_UT, getCurrentChannelConst )
{
   class MyTestClass
   {
public:
      MyTestClass()
         : m_mockThread_p{ new Mock_DoIP_Thread() },
           m_mockBus( 1U, "dummy" ),
           m_mockSocket_p{ new Mock_DoIP_Socket() }
      {
         EXPECT_CALL( m_mockFactory, createTimer() );
         m_mockProtocol_p = new Mock_DoIP_Protocol( m_mockFactory, m_mockBus, m_localCfg ),
         EXPECT_CALL( m_mockFactory, createThread( _ ) ).WillRepeatedly( Return( m_mockThread_p ) );
         EXPECT_CALL( *m_mockSocket_p, getFd() ).WillRepeatedly( Return( 1 ) );

         m_connection_p = new DoIP_Connection( m_mockFactory, *m_mockProtocol_p, m_mockSocket_p );
      }

      ~MyTestClass()
      {
         delete m_connection_p;
         m_connection_p = nullptr;
         delete m_mockProtocol_p;
         m_mockProtocol_p = nullptr;
      }

      DoIP_Channel const* getCurrentChannelConst() const
      {
         return static_cast<DoIP_Connection const*>( m_connection_p )->getCurrentChannel();
      }

private:
      DoIPLocalCfg        m_localCfg;
      Mock_DoIP_Thread*   m_mockThread_p { nullptr };
      Mock_tclEthernetBus m_mockBus;
      Mock_DoIP_Factory   m_mockFactory;
      Mock_DoIP_Protocol* m_mockProtocol_p { nullptr };
      Mock_DoIP_Socket*   m_mockSocket_p { nullptr };
      DoIP_Connection*    m_connection_p { nullptr };
   };

   MyTestClass testObject;

   EXPECT_EQ( nullptr, testObject.getCurrentChannelConst() );
}

} // namespace doip

} // namespace dia
