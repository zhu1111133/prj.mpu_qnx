/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2013-2020 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_DIA_MOCK_TIMERLISTENER_H_INCLUDED
#define DIA_UCORE_DIA_MOCK_TIMERLISTENER_H_INCLUDED

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_ITimerListener.h>

using namespace testing;

class Timer;

namespace dia {

namespace ukernel {

class MockTimerListener
   : public ITimerListener
{
public:
   //! this is the only class constructor subclasses can use
   MockTimerListener( void )
   {
   }

   //! class destructor
   virtual ~MockTimerListener()
   {
   }

   MOCK_METHOD1( vOnTimerElapsed, void (TimerID f_Id) );
};

} // namespace ukernel

} // namespace dia
#endif // DIA_UCORE_DIA_MOCK_TIMERLISTENER_H_INCLUDED
