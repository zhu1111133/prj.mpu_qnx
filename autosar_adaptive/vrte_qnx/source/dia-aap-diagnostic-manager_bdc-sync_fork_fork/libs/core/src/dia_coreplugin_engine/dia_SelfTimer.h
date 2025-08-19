/*!
 * \file
 *
 * \brief      This file contains generic declaration and definition of a timer.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_PLUGIN_ENGINE_DIA_SELF_TIMER_H_INCLUDED
#define DIA_PLUGIN_ENGINE_DIA_SELF_TIMER_H_INCLUDED

#include "dia_SelfMsg.h"
#include <dia_ITimerListener.h>

namespace dia {

namespace engine {

template<class CLSTARGET, class MSG>
class SelfTimer
   : public ukernel::ITimerListener
{
public:
   struct MsgTimeout
   {
      MsgTimeout( uint32_t f_Index )
         : mIndex( f_Index )
      {
      }

      uint32_t mIndex { 0U };
   };

   SelfTimer( CLSTARGET* f_Target, ukernel::RefCounter& f_RefCounter )
      : mRefCounter( f_RefCounter ),
        mTarget( f_Target )
   {
      DIA_TR_SCOPE();

      /*
         don't use reference here, it is not sure that f_RefCounter is already fully constructed.
       */
      m_Timer.createTimer();
      m_Timer.addTimerListener( this );
   }

   ~SelfTimer()
   {
      DIA_TR_SCOPE();
      m_Timer.removeTimerListener( this );

      if( nullptr != mRefCounterVal )
      {
         // time has been used. decrement refCounterVal ...
         mRefCounterVal->decrement();

         // .. and check if there are users left
         if( mRefCounterVal->isOrphan() )
         {
            // if not, deleted refCounterVal
            delete mRefCounterVal;
            mRefCounterVal = nullptr;
         }
      }
      (void) m_Timer.deleteTimer();
   }

   void stop()
   {
      mExpectedIndex++;
      (void) m_Timer.setTime( 0, 0 );
   }

   void start( uint32_t f_Msec, uint32_t f_PeriodMsec = 0U )
   {
      DIA_TR_INF( "f_Msec=%u", f_Msec );

      if( nullptr == mRefCounterVal )
      {
         // first start of timer. increment refCounterVal.
         // like this we make sure, that refCounterVal does not get deleted
         mRefCounterVal = mRefCounter.getVal();
         mRefCounter.increment();
      }

      mExpectedIndex++;
      mPeriodMsec = f_PeriodMsec;
      (void) m_Timer.setTime( 0, 0 );
      (void) m_Timer.setTime( f_Msec, mPeriodMsec );
   }

   // callback for system-timer:
   // is called in context of timer-thread, send event to self to handle is in correct thread context
   void vOnTimerElapsed( ukernel::TimerID /* f_Id */ )
   {
      DIA_TR_SCOPE();

      MsgTimeout msg( mExpectedIndex );
      SelfMsg<SelfTimer<CLSTARGET, MSG>, SelfTimer<CLSTARGET, MSG>::MsgTimeout>::createAndPost( this, mRefCounterVal, &SelfTimer<CLSTARGET, MSG>::onTimeoutEvent, msg );
   }

   // callback for timeout-event we send to ourself
   tDiaResult onTimeoutEvent( MsgTimeout f_Msg )
   {
      DIA_TR_SCOPE();
      DIA_TR_INF( "mExpectedIndex=%u msg->mIndex=%u", mExpectedIndex, f_Msg.mIndex );

      if( mExpectedIndex != f_Msg.mIndex )
      {
         // if mExpectedIndex ischanged  timer has been stopped of restarted while event was in queue
         return DIA_SUCCESS;
      }

      MSG            targetMsg;
      uint32_t const expectedIndexPre = mExpectedIndex;

      mTarget->onTimeout( &targetMsg );

      if( ( expectedIndexPre == mExpectedIndex ) && mPeriodMsec )
      {
         // timer has not been stopped or restarted and we have a periodical timer:
         mExpectedIndex++;
      }

      return DIA_SUCCESS;
   }

private:
   MSG                                 m_Msg;
   ukernel::Timer                      m_Timer;
   ukernel::RefCounter&                mRefCounter;
   ukernel::RefCounter::RefCounterVal* mRefCounterVal = nullptr;
   CLSTARGET*                          mTarget        = nullptr;
   uint32_t                            mExpectedIndex = 0U;
   uint32_t                            mPeriodMsec    = 0U;
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_DIA_SELF_TIMER_H_INCLUDED
