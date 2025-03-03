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
 * \copyright  (c) 2023 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DOIP_DOIP_TX_CONNECTION_H_INCLUDED
#define DIA_PLUGIN_DOIP_DOIP_TX_CONNECTION_H_INCLUDED

// project headers
#include <dia_core.h>
#include <dia_ObjectWithUID.h>
#include <dia_Lock.h>
#include <dia_LockScope.h>
#include "DoIP_TXConnectionFSM.h"
#include "DoIP_Buffer.h"

// 3rd library headers

// C++ standard library headers

namespace dia {

namespace doip {

class PrepareTxMessageParam
{
public:
   PrepareTxMessageParam( uint8_t const* const f_payloadData, size_t const f_payloadLength, uint16_t const f_targetAddress, uint16_t const f_testerAddress )
      : m_payloadData_p( f_payloadData ),
        m_payloadLength( f_payloadLength ),
        m_targetAddress( f_targetAddress ),
        m_testerAddress( f_testerAddress )
   {
   }

   uint8_t const* const m_payloadData_p { nullptr };
   size_t const         m_payloadLength { 0U };
   uint16_t const       m_targetAddress { 0U };
   uint16_t const       m_testerAddress { 0U };
};

class DoIP_Connection;

class TxConnection
   : public ukernel::ObjectWithUID,
     public DoIP_TXConnectionFSM::FsmBehaviour
{
public:
   TxConnection( std::string const& f_name, DoIP_Connection* f_connection_p, uint32_t const f_tcpMaxRequestSize );

   ~TxConnection() override;

   tDiaResult setup();
   tDiaResult tearDown();

   virtual tDiaResult acceptEvent( DoIP_TXConnectionFSM::FsmEvent event, void* pArg, tDiaResult initialErrorCode );

   const char* getState() const
   {
      if( nullptr != m_fsm_p )
      {
         return m_fsm_p->getStateName();
      }

      return "N/A";
   }

   inline bool isInStateIdle() const
   {
      return( 0 == std::strcmp( "idle", m_fsm_p->getStateName() ) );
   }

   inline bool isInStateReadyToSend() const
   {
      return( 0 == std::strcmp( "readyToSend", m_fsm_p->getStateName() ) );
   }

protected:
   // FSM methods
   void vFsmHandleError( void* pArg ) override;
   void vFsmHandleMessages( void* pArg ) override;
   void vFsmPrepareTxMessage( void* pArg ) override;

   // Guard methods
   bool bFsmIsErrorOccured( void* pArg ) override;

private:
   bool                       m_isSetupDone { false };
   ukernel::Lock              m_syncObj;         //!< synchronization lock object.
   DoIP_TXConnectionFSM::Fsm* m_fsm_p { nullptr };

   bool             m_errorOccured { false };
   TransmitBuffer   m_buffer { TransmitBuffer() };
   DoIP_Connection* m_connection_p { nullptr };
};

} // namespace doip

} // namespace dia

#endif // DIA_PLUGIN_DOIP_DOIP_TX_CONNECTION_H_INCLUDED
