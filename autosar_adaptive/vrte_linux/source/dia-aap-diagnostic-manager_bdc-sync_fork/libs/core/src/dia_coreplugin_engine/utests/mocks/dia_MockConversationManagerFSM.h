/*!
 * \file
 *
 * \brief     Mock to dia_ConversationManagerFSM::Fsm
 *
 * \details
 *
 * \component Diagnostics
 *
 * \ingroup   dia_coreplugin_engine_UT
 *
 * \copyright (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_MOCKCONVERSATIONMANAGER_H_
#define DIA_MOCKCONVERSATIONMANAGER_H_

#include "dia_ConversationManagerFSM.h"
#include "gmock/gmock.h" // Brings in Google Mock.

namespace dia {

namespace engine {

namespace dia_ConversationManagerFSM {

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

} // namespace dia_ConversationManagerFSM

} // namespace engine

} // namespace dia

#endif /* DIA_MOCKCONVERSATIONMANAGER_H_ */
