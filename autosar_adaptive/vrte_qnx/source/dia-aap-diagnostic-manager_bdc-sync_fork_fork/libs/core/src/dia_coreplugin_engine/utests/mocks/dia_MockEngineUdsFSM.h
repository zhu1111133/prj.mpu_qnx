/*!
 * \file
 *
 * \brief     Mock to dia_EngineUdsFSM::Fsm
 *
 * \details
 *
 * \component Diagnostics
 *
 * \ingroup   dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_ENGINE_DIA_MOCK_ENGINE_UDS_FSM_H_INCLUDED
#define DIA_COREPLUGIN_ENGINE_DIA_MOCK_ENGINE_UDS_FSM_H_INCLUDED
// project headers
#include "dia_EngineUdsFSM.h"

// 3rd library headers
#include "gmock/gmock.h" // Brings in Google Mock.

// C++ standard library headers


namespace dia {

namespace engine {

namespace dia_EngineUdsFSM {

class MockFsmBehaviour
   : public FsmBehaviour
{
public:
   MockFsmBehaviour()
      : FsmBehaviour()
   {
   }

   ~MockFsmBehaviour() override
   {
   }

   MOCK_METHOD( void, vFsmAdoptRequest, ( void* ) );
   MOCK_METHOD( void, vFsmCancelProcessing, ( void* ) );
   MOCK_METHOD( void, vFsmCancelValidation, ( void* ) );
   MOCK_METHOD( void, vFsmCleanupProcessing, ( void* ) );
   MOCK_METHOD( void, vFsmConfirmationFailed, ( void* ) );
   MOCK_METHOD( void, vFsmConfirmationReceived, ( void* ) );
   MOCK_METHOD( void, vFsmConfirmationTimeout, ( void* ) );
   MOCK_METHOD( void, vFsmDispatchInternalMsg, ( void* ) );
   MOCK_METHOD( void, vFsmFinalizeValidation, ( void* ) );
   MOCK_METHOD( void, vFsmHandleValidationFailure, ( void* ) );
   MOCK_METHOD( void, vFsmIgnoreRequest, ( void* ) );
   MOCK_METHOD( void, vFsmInitConversation, ( void* ) );
   MOCK_METHOD( void, vFsmInitRx, ( void* ) );
   MOCK_METHOD( void, vFsmInitValidation, ( void* ) );
   MOCK_METHOD( void, vFsmNopAction, ( void* ) );
   MOCK_METHOD( void, vFsmPostProcessingTimeout, ( void* ) );
   MOCK_METHOD( void, vFsmPrepareProcessing, ( void* ) );
   MOCK_METHOD( void, vFsmProcessingTimeout, ( void* ) );
   MOCK_METHOD( void, vFsmResetRx, ( void* ) );
   MOCK_METHOD( void, vFsmSendResponse, ( void* ) );
   MOCK_METHOD( void, vFsmSetDiagActive, ( void* ) );
   MOCK_METHOD( void, vFsmSetDiagInactive, ( void* ) );
   MOCK_METHOD( void, vFsmStartConfirmationTimer, ( void* ) );
   MOCK_METHOD( void, vFsmStartConversation, ( void* ) );
   MOCK_METHOD( void, vFsmStartNextValidation, ( void* ) );
   MOCK_METHOD( void, vFsmStartPostProcessing, ( void* ) );
   MOCK_METHOD( void, vFsmStartPostProcessingTimer, ( void* ) );
   MOCK_METHOD( void, vFsmStartProcessing, ( void* ) );
   MOCK_METHOD( void, vFsmStartProcessingTimer, ( void* ) );
   MOCK_METHOD( void, vFsmStartTests, ( void* ) );
   MOCK_METHOD( void, vFsmStartValidationTimer, ( void* ) );
   MOCK_METHOD( void, vFsmStopConfirmationTimer, ( void* ) );
   MOCK_METHOD( void, vFsmStopPostProcessingTimer, ( void* ) );
   MOCK_METHOD( void, vFsmStopProcessingTimer, ( void* ) );
   MOCK_METHOD( void, vFsmStopValidationTimer, ( void* ) );
   MOCK_METHOD( void, vFsmValidationComplete, ( void* ) );
   MOCK_METHOD( void, vFsmValidationTimeout, ( void* ) );
   MOCK_METHOD( bool, bFsmIsCanceled, ( void* ) );
   MOCK_METHOD( bool, bFsmIsServiceInternal, ( void* ) );
   MOCK_METHOD( bool, bFsmIsValidationComplete, ( void* ) );
   MOCK_METHOD( bool, bFsmIsServiceAccepted, ( void* ) );
   MOCK_METHOD( bool, bFsmIsConversationValid, ( void* ) );
};

class MockFsm
   : public Fsm
{
public:
   MockFsm( FsmBehaviour* f_behaviour_p )
      : Fsm( f_behaviour_p )
   {
   }

   ~MockFsm() override
   {
   }

   MOCK_METHOD( void, acceptEvent, ( FsmEvent, void* ) );
   MOCK_METHOD( bool, init, ( void* ) );
   MOCK_METHOD( const char*, getStateName, ( ), ( const, override ) );
   MOCK_METHOD( void, reset, ( ), ( override ) );
};

} // namespace dia_EngineUdsFSM

} // namespace engine

} // namespace dia

#endif // DIA_COREPLUGIN_ENGINE_DIA_MOCK_ENGINE_UDS_FSM_H_INCLUDED
