/*!
 * \file       dia_MockResponseOnEventTimer.h
 *
 * \brief      Mock for the ResponseOnEventTimer 
 *
 * \details    Mock for the ResponseOnEventTimer 
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_roe_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_PLUGIN_ROE_MOCK_ROE_TIMER_H_INCLUDED
#define DIA_PLUGIN_ROE_MOCK_ROE_TIMER_H_INCLUDED

#include <dia_ResponseOnEventTimer.h>

#include "gmock/gmock.h"  // Brings in Google Mock.

namespace dia {

namespace roe {

class MockResponseOnEventTimer
   : /* public ukernel::Timer */ public ResponseOnEventTimer
{
public:
   MockResponseOnEventTimer()
      : ResponseOnEventTimer()
   {
   }

   MOCK_METHOD( tDiaResult, addTimerListener, ( ukernel::ITimerListener* f_listener_p ), ( override ) );
   MOCK_METHOD( tDiaResult, removeTimerListener, ( const ukernel::ITimerListener* f_listener_p ), ( override ) );
};


} // namespace roe

} // namespace dia

#endif // DIA_PLUGIN_ROE_MOCK_ROE_TIMER_H_INCLUDED
