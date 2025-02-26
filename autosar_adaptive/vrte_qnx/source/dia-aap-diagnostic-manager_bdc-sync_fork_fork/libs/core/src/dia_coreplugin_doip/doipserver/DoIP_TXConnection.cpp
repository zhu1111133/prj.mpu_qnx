/*!
 * \file
 *
 * \brief      FSM for processing transmitted messages.
 *
 * \details    shall substitute DoIP_TXConnectionStatemachine in the future
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "DoIP_TXConnection.h"
#include "DoIP_Connection.h"

// 3rd library headers

// C++ standard library headers

namespace dia {

namespace doip {

TxConnection::TxConnection( std::string const& f_name, DoIP_Connection* f_connection_p, uint32_t const f_tcpMaxMessageSize )
   : ukernel::Object(),
     ObjectWithUID( f_name ),
     DoIP_TXConnectionFSM::FsmBehaviour(),
     m_syncObj( f_name ),
     m_connection_p( f_connection_p )
{
   DIA_TR_SCOPE();
   m_buffer.init( f_tcpMaxMessageSize );
}

//-----------------------------------------------------------------------------

TxConnection::~TxConnection()
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

tDiaResult TxConnection::setup()
{
   DIA_TR_SCOPE();

   // we setup the object only once
   if( m_isSetupDone )
   {
      DIA_TR_INF( "Already set up. Returning ..." );

      return DIA_SUCCESS;
   }

   // create the state machine object
   if( !( DoIP_TXConnectionFSM::Fsm::createFSM( &m_fsm_p, this ) ) )
   {
      DIA_TR_ERR( "State machine initialization failed" );

      return DIA_FAILED;
   }

   // install trace callbacks
   m_fsm_p->setOnProcessEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "TxConnection-FSM: process event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   // Defer is currently not used in the fsm, therefore this part can not be covered with a UT.
   // You could activate the code when defer would be used in the future.
   // m_fsm_p->setOnDeferEventCallback(
   //    []( const std::string& evName, const std::string& stateName )
   //       {
   //          DIA_TR_LAMBDA_MIN( "TxConnection-FSM: defer event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
   //       }
   //    );
   m_fsm_p->setOnTriggerEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "TxConnection-FSM: trigger event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );

   m_isSetupDone = true;

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult TxConnection::tearDown()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

void TxConnection::vFsmHandleError( void* /* pArg */ )
{
   DIA_TR_SCOPE();
   m_errorOccurred = false;
}

//-----------------------------------------------------------------------------

void TxConnection::vFsmHandleMessages( void* /* pArg */ )
{
   DIA_TR_SCOPE();
   m_errorOccurred = false;

   if( nullptr == m_connection_p )
   {
      DIA_TR_FAT( "m_connection_p is nullptr" );
      m_errorOccurred = true;

      return;
   }

   DIA_TR_INF( "send TX.txBuffer" );

   if( m_connection_p->bSendMessage( m_buffer.get(), true ) )
   {
      m_connection_p->vSetGeneralInactivity(); // keep connection alive for some further time
   }
   else
   {
      m_errorOccurred = true;
   }
}

//-----------------------------------------------------------------------------

void TxConnection::vFsmPrepareTxMessage( void* pArg )
{
   DIA_TR_SCOPE();
   m_errorOccurred = false;

   if( nullptr == pArg )
   {
      m_errorOccurred = true;

      return;
   }

   PrepareTxMessageParam* param { static_cast<PrepareTxMessageParam*>( pArg ) };

   DIA_TR_INF( "payloadType: %u  payloadLength: %u   targetAddr: %u   testerAddr: %u",
               param->m_payloadData_p, param->m_payloadLength, param->m_targetAddress, param->m_testerAddress );

   m_buffer.prepareTxMessage( param->m_payloadData_p, param->m_payloadLength, param->m_targetAddress, param->m_testerAddress );
}

//-----------------------------------------------------------------------------

bool TxConnection::bFsmIsErrorOccurred( void* /* pArg */ )
{
   return m_errorOccurred;
}

//-----------------------------------------------------------------------------

tDiaResult TxConnection::acceptEvent( DoIP_TXConnectionFSM::FsmEvent event, void* pArg, tDiaResult /*initialErrorCode*/ )
{
   DIA_TR_SCOPE();
   ukernel::LockScope mScopeLock( m_syncObj );
   tDiaResult         returnValue = DIA_E_FSM_NOT_AVAILABLE;

   if( nullptr != m_fsm_p )
   {
      m_fsm_p->acceptEvent( event, pArg );
   }
   else
   {
      m_errorOccurred = true;
   }

   return returnValue;
}

// TBC ...

} // namespace doip

} // namespace dia
