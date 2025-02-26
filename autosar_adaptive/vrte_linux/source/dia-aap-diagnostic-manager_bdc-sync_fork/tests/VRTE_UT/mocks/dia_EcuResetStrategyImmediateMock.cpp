/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup
 *
 * \copyright  (c) 2018-2020 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#include "dia_EcuResetStrategyImmediate.h"
#include <dia_LockScope.h>
#include "dia_EngineUds.h"
#include "dia_ServiceHandlerGenericECUReset.h"
#include "dia_CommChannelDoIP.h"

namespace dia {

namespace ecureset {

EcuResetStrategyImmediate::EcuResetStrategyImmediate( const std::string& f_name, ResetType f_resetType )
   : EcuResetStrategy( f_name, f_resetType ),
     mpFSM{ nullptr },
     mErrorCode{ DIA_E_NO_ERROR },
     mSyncObj( f_name )
{
   DIA_TR_SCOPE();
   EcuResetStrategyImmediate::initialize();
}

EcuResetStrategyImmediate::~EcuResetStrategyImmediate()
{
   delete mpFSM;
   mpFSM = nullptr;
}

void EcuResetStrategyImmediate::initialize()
{
   DIA_TR_SCOPE();
   ukernel::LockScope mScopeLock( mSyncObj );

   if( mpFSM )
   {
      // we initialize the state machine exactly once after creation
      return;
   }

   // create the state machine object
   if( !( dia_EcuResetImmediateFSM::Fsm::createFSM( &mpFSM, this ) ) )
   {
      DIA_TR_INF( "### STATE MACHINE INITIALIZATION FAILED ###" );

      return;
   }

   mErrorCode = DIA_E_NO_ERROR;
}

//-----------------------------------------------------------------------------

tDiaResult EcuResetStrategyImmediate::acceptEvent( dia_EcuResetImmediateFSM::FsmEvent event, void* pArg, tDiaResult initialErrorCode )
{
   DIA_TR_SCOPE();
   ukernel::LockScope mScopeLock( mSyncObj );
   tDiaResult         returnValue = DIA_E_FSM_NOT_AVAILABLE;

   if( mpFSM )
   {
      mErrorCode = initialErrorCode;
      DIA_TR_INF( "dia::EcuResetStrategyImmediate::acceptEvent - State (before): %s (%p), Event = %s", mpFSM->getStateName(), mpFSM, dia_EcuResetImmediateFSM::getEventName( event ) );
      mpFSM->acceptEvent( event, pArg );
      DIA_TR_INF( "dia::EcuResetStrategyImmediate::acceptEvent - State (after): %s", mpFSM->getStateName() );
      returnValue = mErrorCode;
   }

   return returnValue;
}

void EcuResetStrategyImmediate::vFsmPreProcessReset( void* /*f_pArg*/ )
{
   DIA_TR_SCOPE();
   mErrorCode = acceptEvent( dia_EcuResetImmediateFSM::evPreProcessingDone, nullptr, DIA_E_NO_ERROR );
}

void EcuResetStrategyImmediate::vOnEcuResetCancel()
{
   DIA_TR_SCOPE();
   mErrorCode = acceptEvent( dia_EcuResetImmediateFSM::evCancel, nullptr, DIA_E_NO_ERROR );

   if( DIA_SUCCESS != mErrorCode )
   {
      DIA_TR_WRN( "acceptEvent failed!" );
   }
}

void EcuResetStrategyImmediate::vFsmInitializeProcessing( void* /*f_pArg*/ )
{
   DIA_TR_SCOPE();

   engine::DiagSessionUds* pDiagSessionUDS = engine::getInstanceOfDiagSessionUDS();

   if( pDiagSessionUDS )
   {
      pDiagSessionUDS->getConversation()->setActivityStatus( false );
   }
}

tDiaResult EcuResetStrategyImmediate::handleRequest()
{
   DIA_TR_SCOPE();
   mErrorCode = acceptEvent( dia_EcuResetImmediateFSM::evResetRequested, nullptr, DIA_E_NO_ERROR );

   return DIA_SUCCESS;
}

void EcuResetStrategyImmediate::vFsmSendResponse( void* /*f_pArg*/ )
{
   DIA_TR_SCOPE();
   ServiceHandlerGenericECUReset::onSendResponse( mErrorCode, shared_from_this() );
}

void EcuResetStrategyImmediate::onTxConfirmation()
{
   DIA_TR_SCOPE();

   mErrorCode = acceptEvent( dia_EcuResetImmediateFSM::evTxConfirmation, nullptr, DIA_E_NO_ERROR );

   if( DIA_SUCCESS != mErrorCode )
   {
      DIA_TR_WRN( "EcuResetStrategyImmediate::onTxConfirmation -- acceptEvent failed!" );
   }
}

void EcuResetStrategyImmediate::vFsmSendCancellationConfirmed( void* /*f_pArg*/ )
{
   DIA_TR_SCOPE();
   ServiceHandlerGenericECUReset::onSendCancellationConfirmed( shared_from_this() );
}

void EcuResetStrategyImmediate::vFsmFinalizePreProcessing( void* /*f_pArg*/ )
{
   DIA_TR_SCOPE();
}

void EcuResetStrategyImmediate::vFsmFinalizeProcessing( void* /*f_pArg*/ )
{
   DIA_TR_SCOPE();
}

void EcuResetStrategyImmediate::vFsmInitializePreProcessing( void* /*f_pArg*/ )
{
   DIA_TR_SCOPE();
}

void EcuResetStrategyImmediate::vFsmProcessReset( void* /*f_pArg*/ )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "##### FORWARDING ECURESET REQUEST #####" );
   mErrorCode = acceptEvent( dia_EcuResetImmediateFSM::evProcessingDone, nullptr, DIA_E_NO_ERROR );
}

void EcuResetStrategyImmediate::vFsmCancelProcessing( void* /*f_pArg*/ )
{
   DIA_TR_SCOPE();

   mErrorCode = acceptEvent( dia_EcuResetImmediateFSM::evProcessingCanceled, nullptr, DIA_E_NO_ERROR );
}

//---------------------------FSM methods-----------------------------

} // namespace ecureset

} // namespace dia
