/*!
 * \file
 *
 * \brief      unit test for RoutingActivationStatemachine
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// product headers
#include "DoIP_RoutingActivationStatemachine.h"
#include "mocks/mock_DoIP_Connection.h"
#include "mocks/mock_DoIP_Factory.h"
#include "mocks/mock_DoIP_Protocol.h"
#include "mocks/mock_DoIP_Socket.h"
#include "mocks/mock_DoIP_EthernetBus.h"
#include "mocks/mock_DoIP_RoutingActivationStatemachine.h"
#include "mocks/mock_DoIP_Thread.h"

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>

using ::testing::_;
using ::testing::Mock;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::Invoke;

namespace dia {

namespace doip {

class RoutingActivationStatemachine_UT
   : public ::testing::Test
{
protected:
   virtual void SetUp()
   {
   }

   virtual void TearDown()
   {
   }
};

// This test is for coverage of DoIP_RoutingActivationStatemachine::vFsmRxHandleRequest( void* )
// for the case that m_connection_p is a nullptr
TEST_F( RoutingActivationStatemachine_UT, vFsmRxHandleRequest_m_connection_p_is_nullptr )
{
   Mock_DoIP_Thread* mockDoIPThread_p { new Mock_DoIP_Thread() };

   Mock_DoIP_Factory mockDoIPFactory;

   EXPECT_CALL( mockDoIPFactory, createTimer() );
   EXPECT_CALL( mockDoIPFactory, createThread( _ ) ).WillRepeatedly( ::testing::Return( mockDoIPThread_p ) );
   Mock_tclEthernetBus                     mockEthernetBus( 0U, "eth0" );
   DoIPLocalCfg                            localCfg;
   Mock_DoIP_Protocol                      mockDoIPProtocol( mockDoIPFactory, mockEthernetBus, localCfg );
   Mock_DoIP_Socket*                       mockDoIPSocket_p { new Mock_DoIP_Socket() };
   Mock_DoIP_Connection                    mockDoIPConnection( mockDoIPFactory, mockDoIPProtocol, mockDoIPSocket_p );
   Mock_DoIP_RoutingActivationStatemachine routingActivationStatemachine( &mockDoIPConnection );

   routingActivationStatemachine.access_m_connection_p() = nullptr;
   routingActivationStatemachine.vFsmRxHandleRequest( nullptr );
}

// This test is for coverage of DoIP_RoutingActivationStatemachine::vFsmRxHandleRequest( void* )
// for the use case that our connection is registered to another SA
TEST_F( RoutingActivationStatemachine_UT, vFsmRxHandleRequest_2 )
{
   Mock_DoIP_Thread* mockDoIPThread_p { new Mock_DoIP_Thread() };

   Mock_DoIP_Factory mockDoIPFactory;

   EXPECT_CALL( mockDoIPFactory, createTimer() );
   EXPECT_CALL( mockDoIPFactory, createThread( _ ) ).WillRepeatedly( ::testing::Return( mockDoIPThread_p ) );
   Mock_tclEthernetBus mockEthernetBus( 0U, "eth0" );
   DoIPLocalCfg        localCfg;
   Mock_DoIP_Protocol  mockDoIPProtocol( mockDoIPFactory, mockEthernetBus, localCfg );
   Mock_DoIP_Socket*   mockDoIPSocket_p { new Mock_DoIP_Socket() };

   EXPECT_CALL( *mockDoIPSocket_p, getFd() ).WillRepeatedly( ::testing::Return( 1 ) );
   Mock_DoIP_Connection                    mockDoIPConnection( mockDoIPFactory, mockDoIPProtocol, mockDoIPSocket_p );
   Mock_DoIP_RoutingActivationStatemachine routingActivationStatemachine( &mockDoIPConnection );

   DoIP_ActiveTesterCfg& activeTesterCfgRef { mockDoIPConnection.access_m_activeTesterCfg() };

   activeTesterCfgRef.setTesterAddr( 1234U );
   activeTesterCfgRef.setIsAddressValid( true );
   routingActivationStatemachine.access_m_receivedMessage().setTesterAddress( 1234U );
   routingActivationStatemachine.access_m_testerAddress() = 5678U;

   EXPECT_CALL( mockDoIPConnection, bIsRoutingActivationTypeSupported( _ ) ).WillOnce( Return( true ) );

   routingActivationStatemachine.vFsmRxHandleRequest( nullptr );
}

// for the use case that SA is used in another connection
// (if case)
TEST_F( RoutingActivationStatemachine_UT, vFsmRxHandleRequest_3 )
{
   Mock_DoIP_Thread* mockDoIPThread_1_p { new Mock_DoIP_Thread() };
   Mock_DoIP_Thread* mockDoIPThread_2_p { new Mock_DoIP_Thread() };

   Mock_DoIP_Factory mockDoIPFactory;

   EXPECT_CALL( mockDoIPFactory, createTimer() );
   EXPECT_CALL( mockDoIPFactory, createThread( _ ) ).WillOnce( ::testing::Return( mockDoIPThread_1_p ) ).WillOnce( ::testing::Return( mockDoIPThread_2_p ) );
   Mock_tclEthernetBus mockEthernetBus( 0U, "eth0" );
   DoIPLocalCfg        localCfg;
   Mock_DoIP_Protocol  mockDoIPProtocol( mockDoIPFactory, mockEthernetBus, localCfg );
   Mock_DoIP_Socket*   mockDoIPSocket_p { new Mock_DoIP_Socket() };

   EXPECT_CALL( *mockDoIPSocket_p, getFd() ).WillRepeatedly( ::testing::Return( 1 ) );
   Mock_DoIP_Connection                    mockDoIPConnection( mockDoIPFactory, mockDoIPProtocol, mockDoIPSocket_p );
   Mock_DoIP_RoutingActivationStatemachine routingActivationStatemachine( &mockDoIPConnection );

   DoIP_ActiveTesterCfg& activeTesterCfgRef { mockDoIPConnection.access_m_activeTesterCfg() };

   activeTesterCfgRef.setTesterAddr( 1234U );
   activeTesterCfgRef.setIsAddressValid( true );
   routingActivationStatemachine.access_m_receivedMessage().setTesterAddress( 1234U );
   routingActivationStatemachine.access_m_testerAddress() = 1234U;

   Mock_DoIP_Socket* mockDoIPSocket2_p { new Mock_DoIP_Socket() };
   DoIP_Connection   mockOtherDoIPConnection( mockDoIPFactory, mockDoIPProtocol, mockDoIPSocket2_p );

   EXPECT_CALL( mockDoIPConnection, bIsRoutingActivationTypeSupported( _ ) ).WillOnce( Return( true ) );

   EXPECT_CALL( mockDoIPProtocol, bIsSourceAddressRegisteredToOtherConnection( _, _, _ ) )
   .WillOnce( Invoke( [&mockOtherDoIPConnection](DoIP_Connection* /*f_connection_p*/, uint16_t const /*f_sourceAddr*/, DoIP_Connection** f_connection_pp)
         {
            *f_connection_pp = &mockOtherDoIPConnection;

            return true;
         } ) );

   routingActivationStatemachine.setState( DoIP_RoutingActivationStatemachine::State::received );

   routingActivationStatemachine.vFsmRxHandleRequest( nullptr );
}

// for the use case that SA is used in another connection
// (else case)
TEST_F( RoutingActivationStatemachine_UT, vFsmRxHandleRequest_4 )
{
   Mock_DoIP_Thread* mockDoIPThread_1_p { new Mock_DoIP_Thread() };
   Mock_DoIP_Thread* mockDoIPThread_2_p { new Mock_DoIP_Thread() };

   Mock_DoIP_Factory mockDoIPFactory;

   EXPECT_CALL( mockDoIPFactory, createTimer() );
   EXPECT_CALL( mockDoIPFactory, createThread( _ ) ).WillOnce( ::testing::Return( mockDoIPThread_1_p ) ).WillOnce( ::testing::Return( mockDoIPThread_2_p ) );
   Mock_tclEthernetBus mockEthernetBus( 0U, "eth0" );
   DoIPLocalCfg        localCfg;
   Mock_DoIP_Protocol  mockDoIPProtocol( mockDoIPFactory, mockEthernetBus, localCfg );
   Mock_DoIP_Socket*   mockDoIPSocket_p { new Mock_DoIP_Socket() };

   EXPECT_CALL( *mockDoIPSocket_p, getFd() ).WillRepeatedly( ::testing::Return( 1 ) );
   Mock_DoIP_Connection                    mockDoIPConnection( mockDoIPFactory, mockDoIPProtocol, mockDoIPSocket_p );
   Mock_DoIP_RoutingActivationStatemachine routingActivationStatemachine( &mockDoIPConnection );

   DoIP_ActiveTesterCfg& activeTesterCfgRef { mockDoIPConnection.access_m_activeTesterCfg() };

   activeTesterCfgRef.setTesterAddr( 1234U );
   activeTesterCfgRef.setIsAddressValid( true );
   routingActivationStatemachine.access_m_receivedMessage().setTesterAddress( 1234U );
   routingActivationStatemachine.access_m_testerAddress() = 1234U;

   Mock_DoIP_Socket* mockDoIPSocket2_p { new Mock_DoIP_Socket() };

   EXPECT_CALL( *mockDoIPSocket2_p, getFd() ).WillRepeatedly( ::testing::Return( 1 ) );
   DoIP_Connection mockOtherDoIPConnection( mockDoIPFactory, mockDoIPProtocol, mockDoIPSocket2_p );

   EXPECT_CALL( mockDoIPConnection, bIsRoutingActivationTypeSupported( _ ) ).WillOnce( Return( true ) );

   EXPECT_CALL( mockDoIPProtocol, bIsSourceAddressRegisteredToOtherConnection( _, _, _ ) )
   .WillOnce( Invoke( [&mockOtherDoIPConnection](DoIP_Connection* /*f_connection_p*/, uint16_t const /*f_sourceAddr*/, DoIP_Connection** f_connection_pp)
         {
            *f_connection_pp = &mockOtherDoIPConnection;

            return true;
         } ) );

   routingActivationStatemachine.setState( DoIP_RoutingActivationStatemachine::State::invalid );

   routingActivationStatemachine.vFsmRxHandleRequest( nullptr );
}

// for the use case that SA is used in another connection
// (nullptr case)
TEST_F( RoutingActivationStatemachine_UT, vFsmRxHandleRequest_5 )
{
   Mock_DoIP_Thread* mockDoIPThread_1_p { new Mock_DoIP_Thread() };
   Mock_DoIP_Thread* mockDoIPThread_2_p { new Mock_DoIP_Thread() };

   Mock_DoIP_Factory mockDoIPFactory;

   EXPECT_CALL( mockDoIPFactory, createTimer() );
   EXPECT_CALL( mockDoIPFactory, createThread( _ ) ).WillOnce( ::testing::Return( mockDoIPThread_1_p ) ).WillOnce( ::testing::Return( mockDoIPThread_2_p ) );
   Mock_tclEthernetBus mockEthernetBus( 0U, "eth0" );
   DoIPLocalCfg        localCfg;
   Mock_DoIP_Protocol  mockDoIPProtocol( mockDoIPFactory, mockEthernetBus, localCfg );
   Mock_DoIP_Socket*   mockDoIPSocket_p { new Mock_DoIP_Socket() };

   EXPECT_CALL( *mockDoIPSocket_p, getFd() ).WillRepeatedly( ::testing::Return( 1 ) );
   Mock_DoIP_Connection                    mockDoIPConnection( mockDoIPFactory, mockDoIPProtocol, mockDoIPSocket_p );
   Mock_DoIP_RoutingActivationStatemachine routingActivationStatemachine( &mockDoIPConnection );

   DoIP_ActiveTesterCfg& activeTesterCfgRef { mockDoIPConnection.access_m_activeTesterCfg() };

   activeTesterCfgRef.setTesterAddr( 1234U );
   activeTesterCfgRef.setIsAddressValid( true );
   routingActivationStatemachine.access_m_receivedMessage().setTesterAddress( 1234U );
   routingActivationStatemachine.access_m_testerAddress() = 1234U;

   Mock_DoIP_Socket* mockDoIPSocket2_p { new Mock_DoIP_Socket() };

   EXPECT_CALL( *mockDoIPSocket2_p, getFd() ).WillRepeatedly( ::testing::Return( 1 ) );
   DoIP_Connection mockOtherDoIPConnection( mockDoIPFactory, mockDoIPProtocol, mockDoIPSocket2_p );

   EXPECT_CALL( mockDoIPConnection, bIsRoutingActivationTypeSupported( _ ) ).WillOnce( Return( true ) );

   EXPECT_CALL( mockDoIPProtocol, bIsSourceAddressRegisteredToOtherConnection( _, _, _ ) )
   .WillOnce( Invoke( [](DoIP_Connection* /*f_connection_p*/, uint16_t const /*f_sourceAddr*/, DoIP_Connection** f_connection_pp)
         {
            if( nullptr != f_connection_pp )
            {
               *f_connection_pp = nullptr;
            }

            return true;
         } ) );

   routingActivationStatemachine.setState( DoIP_RoutingActivationStatemachine::State::received );

   routingActivationStatemachine.vFsmRxHandleRequest( nullptr );
}

// TBC...
// for the use case 'check if SA is used in own/current connection or if SA is free'
TEST_F( RoutingActivationStatemachine_UT, vFsmRxHandleRequest_6 )
{
   Mock_DoIP_Thread* mockDoIPThread_1_p { new Mock_DoIP_Thread() };
   Mock_DoIP_Thread* mockDoIPThread_2_p { new Mock_DoIP_Thread() };

   Mock_DoIP_Factory mockDoIPFactory;

   EXPECT_CALL( mockDoIPFactory, createTimer() );
   EXPECT_CALL( mockDoIPFactory, createThread( _ ) ).WillOnce( ::testing::Return( mockDoIPThread_1_p ) ).WillOnce( ::testing::Return( mockDoIPThread_2_p ) );
   Mock_tclEthernetBus mockEthernetBus( 0U, "eth0" );
   DoIPLocalCfg        localCfg;
   Mock_DoIP_Protocol  mockDoIPProtocol( mockDoIPFactory, mockEthernetBus, localCfg );
   Mock_DoIP_Socket*   mockDoIPSocket_p { new Mock_DoIP_Socket() };

   EXPECT_CALL( *mockDoIPSocket_p, getFd() ).WillRepeatedly( ::testing::Return( 1 ) );
   Mock_DoIP_Connection                    mockDoIPConnection( mockDoIPFactory, mockDoIPProtocol, mockDoIPSocket_p );
   Mock_DoIP_RoutingActivationStatemachine routingActivationStatemachine( &mockDoIPConnection );

   DoIP_ActiveTesterCfg& activeTesterCfgRef { mockDoIPConnection.access_m_activeTesterCfg() };

   activeTesterCfgRef.setTesterAddr( 1234U );
   activeTesterCfgRef.setIsAddressValid( true );
   routingActivationStatemachine.access_m_receivedMessage().setTesterAddress( 1234U );
   routingActivationStatemachine.access_m_receivedMessage().setActivationType( 12U );
   routingActivationStatemachine.access_m_testerAddress() = 1234U;
   routingActivationStatemachine.access_m_type()          = 34U;
   routingActivationStatemachine.access_m_status()        = DOIP_RA_STATUS_ROUTE_REGISTERED;

   Mock_DoIP_Socket* mockDoIPSocket2_p { new Mock_DoIP_Socket() };

   EXPECT_CALL( *mockDoIPSocket2_p, getFd() ).WillRepeatedly( ::testing::Return( 1 ) );
   DoIP_Connection mockOtherDoIPConnection( mockDoIPFactory, mockDoIPProtocol, mockDoIPSocket2_p );

   EXPECT_CALL( mockDoIPConnection, bIsRoutingActivationTypeSupported( _ ) ).WillOnce( Return( true ) );

   EXPECT_CALL( mockDoIPProtocol, bIsSourceAddressRegisteredToOtherConnection( _, _, _ ) )
   .WillOnce( Invoke( [](DoIP_Connection* /*f_connection_p*/, uint16_t const /*f_sourceAddr*/, DoIP_Connection** f_connection_pp)
         {
            if( nullptr != f_connection_pp )
            {
               *f_connection_pp = nullptr;
            }

            return false;
         } ) );
   EXPECT_CALL( mockDoIPConnection, isAuthorizationRequired() ).WillOnce( Return( true ) );

   routingActivationStatemachine.vFsmRxHandleRequest( nullptr );
}

} // namespace doip

} // namespace dia
