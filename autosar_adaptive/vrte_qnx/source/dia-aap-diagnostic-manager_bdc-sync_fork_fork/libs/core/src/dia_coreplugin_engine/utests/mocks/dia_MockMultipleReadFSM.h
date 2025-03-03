/*!
 * \file
 *
 * \brief     Mock to dia_MultipleReadFSM::Fsm
 *
 * \details
 *
 * \component Diagnostics
 *
 * \ingroup   dia_coreplugin_engine_UT
 *
 * \copyright (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_ENGINE_DIA_MOCK_MULTIPLE_READ_FSM_H_INCLUDED
#define DIA_COREPLUGIN_ENGINE_DIA_MOCK_MULTIPLE_READ_FSM_H_INCLUDED
// project headers
#include "dia_MultipleReadFSM.h"

// 3rd library headers
#include "gmock/gmock.h" // Brings in Google Mock.

// C++ standard library headers


namespace dia {

namespace engine {

namespace dia_MultipleReadFSM {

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

   MOCK_METHOD( void, vFsmCancelProcessing, ( void* ) );
   MOCK_METHOD( void, vFsmEvaluateResponse, ( void* ) );
   MOCK_METHOD( void, vFsmPrepareProcessing, ( void* ) );
   MOCK_METHOD( void, vFsmProcessDID, ( void* ) );
   MOCK_METHOD( void, vFsmReset, ( void* ) );
   MOCK_METHOD( void, vFsmSendResponse, ( void* ) );
   MOCK_METHOD( void, vFsmSetErrCode_Timeout, ( void* ) );
   MOCK_METHOD( void, vFsmSetNextDID, ( void* ) );
   MOCK_METHOD( void, vFsmStartProcessingTimer, ( void* ) );
   MOCK_METHOD( void, vFsmStopProcessingTimer, ( void* ) );

   MOCK_METHOD( bool, bIsProcessingComplete, ( void* ) );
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

   MOCK_METHOD( const char*, getStateName, ( ), ( const, override ) );
   MOCK_METHOD( bool, init, ( void* ) );
   MOCK_METHOD( void, acceptEvent, ( FsmEvent, void* ) );
   MOCK_METHOD( void, reset, ( ), ( override ) );
};

} // namespace dia_MultipleReadFSM

} // namespace engine

} // namespace dia

#endif // DIA_COREPLUGIN_ENGINE_DIA_MOCK_MULTIPLE_READ_FSM_H_INCLUDED
