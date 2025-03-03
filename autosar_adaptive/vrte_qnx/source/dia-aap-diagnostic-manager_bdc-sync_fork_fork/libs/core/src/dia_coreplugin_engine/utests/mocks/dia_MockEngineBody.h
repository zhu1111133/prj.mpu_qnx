/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2014-2019 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_MOCKENGINEBODY_H_
#define DIA_MOCKENGINEBODY_H_

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_EngineBody.h>

namespace dia {

namespace engine {

class dia_MockEngineBody
   : public EngineBody
{
public:
   dia_MockEngineBody( void );

   dia_MockEngineBody( /*const*/ Engine& engine );

   ~dia_MockEngineBody() override
   {
   }

   MOCK_METHOD0( setup, tDiaResult() );
   MOCK_METHOD1( vOnTimerElapsed, void ( ukernel::TimerID f_Id ) );
};

} // namespace engine

} // namespace dia
#endif /* DIA_MOCKENGINEBODY_H_ */
