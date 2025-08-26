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
 * \copyright  (c) 2018-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_ECURESETSTRATEGY_IMMEDIATE__
#define __INCLUDED_DIA_ECURESETSTRATEGY_IMMEDIATE__

#include <dia_core.h>
#include <dia_EcuResetStrategy.h>
#include <dia_EcuResetImmediateFSM.h>
#include <dia_Lock.h>


namespace dia {

namespace ecureset {

class EcuResetStrategyImmediate
   : public EcuResetStrategy,
     protected dia_EcuResetImmediateFSM::FsmBehaviour
{
public:
   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( EcuResetStrategyImmediate );

   //! this is the only class constructor subclasses can use
   EcuResetStrategyImmediate( const std::string& f_name, ResetType f_resetType );

   //! class destructor
   ~EcuResetStrategyImmediate() override;

   //
   // overloaded methods from EcuResetStrategy base class. Request will be handled by internal state machine. this method will trigger the FSM.
   //
   tDiaResult handleRequest( void ) override;

   //! initialize the FSM
   virtual void initialize();

   virtual tDiaResult acceptEvent( dia_EcuResetImmediateFSM::FsmEvent event, void* pArg, tDiaResult initialErrorCode );

   //! When the Txconfirmation is obtained from tester the postprocessing state is entered.This in turn triggers the actual ECUReset
   void onTxConfirmation() override;

   //! Provide FSM evCancel event.
   void vOnEcuResetCancel() override;

protected:
   // FSM actions
   void vFsmCheckConditions( void* /*pArg*/ ) override
   {
      DIA_TR_SCOPE();
   }

   void vFsmFinalizePreProcessing( void* pArg ) override;
   void vFsmFinalizeProcessing( void* pArg ) override;

   void vFsmInitialize( void* /*pArg*/ ) override
   {
      DIA_TR_SCOPE();
   }

   void vFsmInitializePreProcessing( void* pArg ) override;
   void vFsmInitializeProcessing( void* pArg ) override;
   void vFsmPreProcessReset( void* pArg ) override;

   void vFsmProcessReset( void* pArg ) override;

   void vFsmCancelProcessing( void* pArg ) override;

   void vFsmSendCancellationConfirmed( void* pArg ) override;

   void vFsmSendResponse( void* pArg ) override;

   void vFsmSetErrorConditionsNotMatched( void* /*pArg*/ ) override
   {
      DIA_TR_SCOPE();
   }

   // FSM guards
   bool bFsmAreConditionsMatched( void* /*pArg*/ ) override
   {
      DIA_TR_SCOPE();

      return mAreConditionsMatched;
   }

   bool bFsmIsConditionCheckRequired( void* /*pArg*/ ) override
   {
      DIA_TR_SCOPE();

      return mIsConditionCheckRequired;
   }

protected:
   dia_EcuResetImmediateFSM::Fsm* mpFSM;                       //!< pointer to the FSM object
   tDiaResult                     mErrorCode = DIA_E_NO_ERROR; //!< error information for an action is reported in the following variable
   ukernel::Lock                  mSyncObj;                    //!< synchronization lock object.

   bool mAreConditionsMatched     = true;
   bool mIsConditionCheckRequired = false;
};

} // namespace ecureset

} // namespace dia
#endif /* __INCLUDED_DIA_ECURESETSTRATEGY_IMMEDIATE__ */
