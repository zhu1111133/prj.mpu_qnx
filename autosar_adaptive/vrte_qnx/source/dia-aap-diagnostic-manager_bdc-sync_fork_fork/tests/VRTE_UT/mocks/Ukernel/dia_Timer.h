//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_UKERNEL_DIA_TIMER_H_
#define TESTS_VRTE_UT_MOCKS_UKERNEL_DIA_TIMER_H_

#include "gmock/gmock.h"
#include <mock_delegatee.h>

#include <dia_types.h>

namespace dia {

namespace ukernel {

using TimerID = uint32_t;
class ITimerListener;

class TimerMock
   : public MockDelegatee<TimerMock>
{
public:
   static inline const char* GetMockName()
   {
      return "TimerMock";
   }

   static TimerMock& GetDelegatee()
   {
      return MockDelegatee<TimerMock>::GetDelegatee();
   }

   MOCK_METHOD( TimerID, getID, ( ) );
   MOCK_METHOD( tDiaResult, createTimer, ( ) );
   MOCK_METHOD( tDiaResult, deleteTimer, ( ) );
   MOCK_METHOD( tDiaResult, addTimerListener, ( ITimerListener * f_pListener ) );
   MOCK_METHOD( tDiaResult, removeTimerListener, ( ITimerListener * f_pListener ) );
   MOCK_METHOD( tDiaResult, setTime, ( uint32_t milliSecs, uint32_t interval ) );
   MOCK_METHOD( tDiaResult, restart, ( uint32_t const milliSecs ) );
   MOCK_METHOD( bool, isArmed, ( ) );
};

class Timer
{
public:
   Timer() = default;

   virtual ~Timer() = default;

   TimerID getID()
   {
      return TimerMock::GetDelegatee().getID();
   }

   tDiaResult createTimer()
   {
      return TimerMock::GetDelegatee().createTimer();
   }

   tDiaResult deleteTimer()
   {
      return TimerMock::GetDelegatee().deleteTimer();
   }

   tDiaResult addTimerListener( ITimerListener* f_pListener )
   {
      return TimerMock::GetDelegatee().addTimerListener( f_pListener );
   }

   tDiaResult removeTimerListener( ITimerListener* f_pListener )
   {
      return TimerMock::GetDelegatee().removeTimerListener( f_pListener );
   }

   tDiaResult setTime( uint32_t milliSecs, uint32_t interval )
   {
      return TimerMock::GetDelegatee().setTime( milliSecs, interval );
   }

   tDiaResult restart( uint32_t milliSecs )
   {
      return TimerMock::GetDelegatee().restart( milliSecs );
   }

   bool isArmed()
   {
      return TimerMock::GetDelegatee().isArmed();
   }
};

} // namespace ukernel

} // namespace dia

#endif // include protection
