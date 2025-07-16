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
 * \copyright (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_MOCKMULTIPLEREADFSM_H_
#define DIA_MOCKMULTIPLEREADFSM_H_

#include "dia_MultipleReadFSM.h"
#include "gmock/gmock.h" // Brings in Google Mock.

namespace dia_MultipleReadFSM {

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
};

} // namespace dia_MultipleReadFSM

#endif /* DIA_MOCKMULTIPLEREADFSM_H_ */
