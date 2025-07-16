/*!
 * \file
 *
 * \brief      ECU Reset Strategy Immediate
 *
 * \details    ECU Reset Strategy Immediate
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_EcuResetStrategyImmediate.h"
#include <dia_LockScope.h>
#include "dia_EngineUds.h"
#include "dia_ServiceHandlerGenericECUReset.h"
#include "dia_EngineManager.h"

namespace dia {

namespace ecureset {

//-----------------------------------------------------------------------------

EcuResetStrategyImmediate::EcuResetStrategyImmediate( const std::string& f_Name, ResetType f_ResetType )
   : ukernel::Object(),
     EcuResetStrategy( f_Name, f_ResetType ),
     dia_EcuResetImmediateFSM::FsmBehaviour(),
     mpFSM{ nullptr },
     mErrorCode{ DIA_E_NO_ERROR },
     mSyncObj( f_Name )
{
   DIA_TR_SCOPE();
   EcuResetStrategyImmediate::initialize();
}

//-----------------------------------------------------------------------------

EcuResetStrategyImmediate::~EcuResetStrategyImmediate()
{
   delete mpFSM;
   mpFSM = nullptr;
}

//-----------------------------------------------------------------------------

void EcuResetStrategyImmediate::initialize()
{
   DIA_TR_SCOPE();
   ukernel::LockScope mScopeLock( mSyncObj );

   if( nullptr != mpFSM )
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

   // install trace callbacks
   mpFSM->setOnProcessEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_MIN( "EcuResetStrategyImmediate-FSM: process event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   mpFSM->setOnDeferEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_MIN( "EcuResetStrategyImmediate-FSM: defer event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   mpFSM->setOnTriggerEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_MIN( "EcuResetStrategyImmediate-FSM: trigger event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );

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
      DIA_TR_INF( "State (before): %s (%p), Event = %s", mpFSM->getStateName(), mpFSM, dia_EcuResetImmediateFSM::getEventName( event ) );
      mpFSM->acceptEvent( event, pArg );
      DIA_TR_INF( "State (after): %s", mpFSM->getStateName() );
      returnValue = mErrorCode;
   }

   return returnValue;
}

//-----------------------------------------------------------------------------

void EcuResetStrategyImmediate::vFsmPreProcessReset( void* /*f_pArg*/ )
{
   DIA_TR_SCOPE();
   mErrorCode = acceptEvent( dia_EcuResetImmediateFSM::evPreProcessingDone, nullptr, DIA_E_NO_ERROR );
}

//-----------------------------------------------------------------------------

void EcuResetStrategyImmediate::vOnEcuResetCancel()
{
   DIA_TR_SCOPE();
   mErrorCode = acceptEvent( dia_EcuResetImmediateFSM::evCancel, nullptr, DIA_E_NO_ERROR );

   if( DIA_SUCCESS != mErrorCode )
   {
      DIA_TR_WRN( "acceptEvent failed!" );
   }
}

//-----------------------------------------------------------------------------

void EcuResetStrategyImmediate::vFsmInitializeProcessing( void* /*f_pArg*/ )
{
   DIA_TR_SCOPE();

   auto               engineMgr_p = engine::getInstanceOfEngineManager();
   engine::EngineUds* engineUds_p { nullptr };

   if( ( nullptr != engineMgr_p ) && ( DIA_SUCCESS == engineMgr_p->queryEngineUdsServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engineUds_p ) ) && ( nullptr != engineUds_p ) )
   {
      if( nullptr != engineUds_p->getConversation() )
      {
         engineUds_p->getConversation()->setActivityStatus( false );
      }
   }
}

//-----------------------------------------------------------------------------

tDiaResult EcuResetStrategyImmediate::handleRequest()
{
   DIA_TR_SCOPE();
   mErrorCode = acceptEvent( dia_EcuResetImmediateFSM::evResetRequested, nullptr, DIA_E_NO_ERROR );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

void EcuResetStrategyImmediate::vFsmSendResponse( void* /*f_pArg*/ )
{
   DIA_TR_SCOPE();
   ServiceHandlerGenericECUReset::onSendResponse( mErrorCode, shared_from_this() );
}

//-----------------------------------------------------------------------------

void EcuResetStrategyImmediate::onTxConfirmation()
{
   DIA_TR_SCOPE();

   mErrorCode = acceptEvent( dia_EcuResetImmediateFSM::evTxConfirmation, nullptr, DIA_E_NO_ERROR );

   if( DIA_SUCCESS != mErrorCode )
   {
      DIA_TR_WRN( "acceptEvent failed!" );
   }
}

//-----------------------------------------------------------------------------

void EcuResetStrategyImmediate::vFsmSendCancellationConfirmed( void* /*f_pArg*/ )
{
   DIA_TR_SCOPE();
   ServiceHandlerGenericECUReset::onSendCancellationConfirmed( shared_from_this() );
}

//-----------------------------------------------------------------------------

void EcuResetStrategyImmediate::vFsmFinalizePreProcessing( void* /*f_pArg*/ )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

void EcuResetStrategyImmediate::vFsmFinalizeProcessing( void* /*f_pArg*/ )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

void EcuResetStrategyImmediate::vFsmInitializePreProcessing( void* /*f_pArg*/ )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

void EcuResetStrategyImmediate::vFsmProcessReset( void* /*f_pArg*/ )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "##### FORWARDING ECURESET REQUEST #####" );
   mErrorCode = acceptEvent( dia_EcuResetImmediateFSM::evProcessingDone, nullptr, DIA_E_NO_ERROR );
}

//-----------------------------------------------------------------------------

void EcuResetStrategyImmediate::vFsmCancelProcessing( void* /*f_pArg*/ )
{
   DIA_TR_SCOPE();
   mErrorCode = acceptEvent( dia_EcuResetImmediateFSM::evProcessingCanceled, nullptr, DIA_E_NO_ERROR );
}

//---------------------------FSM methods-----------------------------

} // namespace ecureset

} // namespace dia
