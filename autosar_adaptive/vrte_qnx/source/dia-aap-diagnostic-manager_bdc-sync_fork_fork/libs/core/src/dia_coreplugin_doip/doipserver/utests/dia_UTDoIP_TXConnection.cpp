/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * This file contains UnitTests (UT) for the TXConnection.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <DoIP_TXConnection.h>

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>

namespace dia {

namespace doip {

class TxConnection_UT
   : public ::testing::Test
{
public:
   void SetUp()
   {
   }

   void TearDown()
   {
   }
};

class TXConnectionAdapter
   : public TxConnection
{
public:
   TXConnectionAdapter( std::string const& f_name, DoIP_Connection* f_connection_p, uint32_t const f_tcpMaxMessageSize )
      : TxConnection( f_name, f_connection_p, f_tcpMaxMessageSize )
   {
   }

   void vFsmHandleMessages( void* pArg ) override
   {
      TxConnection::vFsmHandleMessages( pArg );
   }

   void vFsmPrepareTxMessage( void* pArg ) override
   {
      TxConnection::vFsmPrepareTxMessage( pArg );
   }

   bool bFsmIsErrorOccurred( void* pArg ) override
   {
      return TxConnection::bFsmIsErrorOccurred( pArg );
   }

   void set_m_isSetupDone( bool value )
   {
      m_isSetupDone = value;
   }
};

// This test is for coverage of void TxConnection::vFsmHandleMessages( void* /* pArg */ )
// for the case that m_connection_p  is a nullptr
TEST_F( TxConnection_UT, vFsmHandleMessages_m_connection_nullptr )
{
   //std::string const& f_name, DoIP_Connection* f_connection_p, uint32_t const f_tcpMaxMessageSize
   TXConnectionAdapter txConnection( "UTTxConnection", nullptr, 0U );

   txConnection.vFsmHandleMessages( nullptr );
   EXPECT_TRUE( txConnection.bFsmIsErrorOccurred( nullptr ) );
}

// This test is for coverage of void TxConnection::vFsmPrepareTxMessage( void* pArg )
// for the case that pArg is a nullptr
TEST_F( TxConnection_UT, vFsmPrepareTxMessage_pArg_nullptr )
{
   //std::string const& f_name, DoIP_Connection* f_connection_p, uint32_t const f_tcpMaxMessageSize
   TXConnectionAdapter txConnection( "UTTxConnection", nullptr, 0U );

   txConnection.vFsmPrepareTxMessage( nullptr );
   EXPECT_TRUE( txConnection.bFsmIsErrorOccurred( nullptr ) );
}

// This test is for coverage of tDiaResult TxConnection::acceptEvent( DoIP_TXConnectionFSM::FsmEvent event, void* pArg, tDiaResult /*initialErrorCode*/ )
// for the case that m_fsm_p is a nullptr
TEST_F( TxConnection_UT, acceptEvent_m_fsm_nullptr )
{
   //std::string const& f_name, DoIP_Connection* f_connection_p, uint32_t const f_tcpMaxMessageSize
   TXConnectionAdapter txConnection( "UTTxConnection", nullptr, 0U );

   txConnection.acceptEvent( DoIP_TXConnectionFSM::FsmEvent::evPrepareTxMessage, nullptr, DIA_E_FSM_NOT_AVAILABLE );
   EXPECT_TRUE( txConnection.bFsmIsErrorOccurred( nullptr ) );
}

// This test is for coverage of getState() for the case that m_fsm_p is a nullptr
TEST_F( TxConnection_UT, getState_m_fsm_nullptr )
{
   //std::string const& f_name, DoIP_Connection* f_connection_p, uint32_t const f_tcpMaxMessageSize
   TXConnectionAdapter txConnection( "UTTxConnection", nullptr, 0U );

   EXPECT_STREQ( "N/A", txConnection.getState() );
}

// This test is for coverage of TxConnection::setup() for the case that m_isSetupDone is true
TEST_F( TxConnection_UT, setup_m_isSetupDone_true )
{
   //std::string const& f_name, DoIP_Connection* f_connection_p, uint32_t const f_tcpMaxMessageSize
   TXConnectionAdapter txConnection( "UTTxConnection", nullptr, 0U );

   txConnection.set_m_isSetupDone( true );
   EXPECT_EQ( DIA_SUCCESS, txConnection.setup() );
}

} // namespace doip

} // namespace dia
