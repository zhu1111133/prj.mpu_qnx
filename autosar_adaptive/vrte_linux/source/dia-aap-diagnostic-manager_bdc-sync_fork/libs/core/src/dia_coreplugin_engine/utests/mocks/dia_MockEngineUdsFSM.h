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
 * \copyright (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_MOCKENGINEUDSFSM_H_
#define DIA_MOCKENGINEUDSFSM_H_

#include "dia_EngineUdsFSM.h"
#include "gmock/gmock.h" // Brings in Google Mock.

namespace dia {

namespace engine {

namespace dia_EngineUdsFSM {

class dia_MockFsm
   : public Fsm
{
public:
   dia_MockFsm( void )
   {
   }

   ~dia_MockFsm() override
   {
   }

   MOCK_METHOD2( acceptEvent, void ( FsmEvent, void* ) );
   MOCK_CONST_METHOD0( getStateName, const char* ( ) );
};

} // namespace dia_EngineUdsFSM

} // namespace engine

} // namespace dia

#endif /* DIA_MOCKENGINEUDSFSM_H_ */
