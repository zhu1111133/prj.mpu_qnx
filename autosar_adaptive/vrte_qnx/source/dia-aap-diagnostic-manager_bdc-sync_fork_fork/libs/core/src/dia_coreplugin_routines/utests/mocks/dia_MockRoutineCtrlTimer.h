/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines_UT
 *
 * \copyright  (c) 2014 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_MOCKROUTINECTRLTIMER_H_
#define DIA_MOCKROUTINECTRLTIMER_H_

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_RoutineCtrlTimer.h>

namespace dia {

namespace routines {

class MockRoutineCtrlTimer
   : public RoutineCtrlTimer
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockRoutineCtrlTimer );

public:
   MOCK_METHOD2( start, tDiaResult( uint32_t timeoutValue, uint32_t cycleValue ) );
//   MOCK_METHOD1(start, tDiaResult (uint32_t timeoutValue));
//   MOCK_METHOD0(start, tDiaResult (void));
   MOCK_METHOD0( stop, tDiaResult( void ) );
   MOCK_CONST_METHOD0( bIsRunning, bool (void) );
   MOCK_METHOD1( addTimerClient, tDiaResult( std::shared_ptr<RoutineCtrlTimerClient> pClient ) );
   MOCK_METHOD1( removeTimerClient, tDiaResult( std::shared_ptr<RoutineCtrlTimerClient> pClient ) );
   MOCK_METHOD0( vOnAlarm, void (void) );

protected:
   // don't use this methods directly. Use the factory methods instead
   MockRoutineCtrlTimer( void )
   {
   }

   virtual ~MockRoutineCtrlTimer()
   {
   }

public:
   static bool preventSingletonCreation;
   static bool useMockSingleton;
};

extern RoutineCtrlTimer* UTgetInstanceOfRoutineCtrlTimer();
extern void UTreleaseInstanceOfRoutineCtrlTimer();

} // namespace routines

} // namespace dia

#endif /* DIA_MOCKROUTINECTRLTIMER_H_ */
