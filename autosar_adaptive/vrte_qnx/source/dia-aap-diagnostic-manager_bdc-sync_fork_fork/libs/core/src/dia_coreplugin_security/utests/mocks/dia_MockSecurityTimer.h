/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security_UT
 *
 * \copyright  (c) 2016-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_MOCKSECURITYTIMER_H_
#define DIA_MOCKSECURITYTIMER_H_

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_SecurityTimer.h>

namespace dia {

namespace security {

class SecurityTimerClient;

//-----------------------------------------------------------------------------

class MockSecurityTimer
   : public SecurityTimer
{
   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( MockSecurityTimer );

public:
   MOCK_METHOD0( setup, tDiaResult() );
   MOCK_METHOD0( tearDown, tDiaResult() );

   MOCK_METHOD2( setTiming, void (uint32_t timeout, uint32_t cycleValue) );
   MOCK_METHOD2( setTime, tDiaResult( uint32_t timeout, uint32_t cycleValue ) );

   MOCK_METHOD0( start, tDiaResult() );
   MOCK_METHOD0( stop, tDiaResult() );

   MOCK_METHOD1( addTimerClient, tDiaResult( std::shared_ptr<SecurityTimerClient> pClient ) );
   MOCK_METHOD1( removeTimerClient, tDiaResult( std::shared_ptr<SecurityTimerClient> pClient ) );

   MOCK_METHOD0( vOnAlarm, void() );

   size_t mock_getNumberOfTimerClients( void ) const
   {
      return this->mClientRep.size();
   }

   tDiaResult mock_removeTimerClient( std::shared_ptr<SecurityTimerClient> pClient )
   {
      return SecurityTimer::removeTimerClient( pClient );
   }

   void mock_setRunning( void )
   {
      mIsActive = true;
   }

   tDiaResult mock_stop( void )
   {
      return SecurityTimer::stop();
   }

protected:
   MockSecurityTimer( void )
   {
   }

   virtual ~MockSecurityTimer()
   {
   }

public:
   static bool preventSingletonCreation;
   static bool useMockSingleton;
};

extern SecurityTimer* UTgetInstanceOfSecurityTimer();
extern void UTreleaseInstanceOfSecurityTimer();

} // namespace security

} // namespace dia

#endif /* DIA_MOCKSECURITYTIMER_H_ */
