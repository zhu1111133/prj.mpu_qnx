/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mocks
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef TESTS_VRTE_UT_MOCKS_DIAG_SESSION_H_
#define TESTS_VRTE_UT_MOCKS_DIAG_SESSION_H_

#include "gmock/gmock.h"
#include <dia_DiagSession.h>
#include <dia_Timer.h>

using namespace dia::engine;
using namespace dia;

class MockDiagSession
{
public:
   //mock methods
   MOCK_CONST_METHOD0( bIsServiceActive, bool() );
   MOCK_CONST_METHOD0( vEmit, ukernel::Event * ( ) );
   MOCK_METHOD1( setDiagnosisMessageBuffer, tDiaResult( EventReqRx& ) );
   MOCK_METHOD0( deleteDiagnosisMessageBuffer, void() );
   MOCK_METHOD1( deleteDiagnosisMessageBuffer, void ( ukernel::TimerID ) );
   MOCK_METHOD1( vOnTimerElapsed, void ( ukernel::TimerID ) );
};

MockDiagSession* mockDiagSessionptr { nullptr };

namespace dia {

namespace engine {

DiagSession::DiagSession()
{
}

DiagSession::DiagSession( UID const f_InstanceID )
{
   (void) f_InstanceID;
}

DiagSession::~DiagSession()
{
}

bool DiagSession::bIsServiceActive() const
{
   if( nullptr == mockDiagSessionptr )
   {
      std::cerr << "Initialize mockDiagSessionptr!" << std::endl;

      return false;
   }

   return mockDiagSessionptr->bIsServiceActive();
}

void DiagSession::vOnTimerElapsed( ukernel::TimerID f_Id )
{
   if( nullptr == mockDiagSessionptr )
   {
      std::cerr << "Initialize mockDiagSessionptr!" << std::endl;

      return;
   }
   mockDiagSessionptr->vOnTimerElapsed( f_Id );
}

} // namespace engine

//stubs
namespace ukernel {

Timer::Timer()
   : m_syncObj( "dummy" )
{
}

tDiaResult Timer::deleteTimer()
{
   tDiaResult retCode { DIA_SUCCESS };

   return retCode;
}

tDiaResult Timer::createTimer()
{
   tDiaResult retCode { DIA_SUCCESS };

   return retCode;
}

tDiaResult Timer::setTime( uint32_t msec, uint32_t msecInterval )
{
   (void) msec;
   (void) msecInterval;
   tDiaResult retCode { DIA_SUCCESS };

   return retCode;
}

tDiaResult Timer::addTimerListener( ITimerListener* pListener )
{
   (void) pListener;
   tDiaResult retCode { DIA_SUCCESS };

   return retCode;
}

tDiaResult Timer::removeTimerListener( const ITimerListener* pListener )
{
   (void) pListener;
   tDiaResult retCode { DIA_SUCCESS };

   return retCode;
}

void Timer::vOnAlarm()
{
}

void Timer::vTimerThreadFunc( union sigval f_SigVal )
{
   (void) f_SigVal;
}

void Timer::fillTimeSpec( struct timespec& f_TimeValue, uint64_t const f_Msec )
{
   (void) f_TimeValue;
   (void) f_Msec;
}

uint64_t Timer::timeSpecToMs( timespec const& f_Spec )
{
   (void) f_Spec;
   uint64_t retCode { 0U };

   return retCode;
}

uint64_t Timer::getClockMs()
{
   uint64_t retCode { 0U };

   return retCode;
}

void Timer::handleTimerCreateError() const
{
}

void Timer::handleTimerSetTimeError() const
{
}

void Timer::handleTimerDeleteError() const
{
}

struct itimerspec Timer::convertToTimerSpec( uint64_t const f_Msec, uint64_t const f_MsecInterval )
{
   (void) f_Msec;
   (void) f_MsecInterval;
   struct itimerspec returnValue {};

   return returnValue;
}

bool Timer::isArmed() const
{
   return false;
}

}

} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_DIAG_SESSION_H_
