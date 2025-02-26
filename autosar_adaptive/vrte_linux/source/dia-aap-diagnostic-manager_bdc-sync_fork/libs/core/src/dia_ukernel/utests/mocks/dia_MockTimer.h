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
#ifndef DIA_UCORE_DIA_MOCK_TIMER_H_INCLUDED
#define DIA_UCORE_DIA_MOCK_TIMER_H_INCLUDED

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_Timer.h>

using namespace testing;

namespace dia {

namespace ukernel {

class MockTimer
{
public:
   //! this is the only class constructor subclasses can use
   MockTimer( Timer& pParent )
      : mpParent( &pParent )
   {
   }

   //! class destructor
   virtual ~MockTimer()
   {
   }

   MOCK_METHOD0( create, tDiaResult() );
   MOCK_METHOD0( destroy, tDiaResult() );
   MOCK_METHOD2( getTime, tDiaResult( uint32_t * pMilliSecs, uint32_t * pInterval ) );
   MOCK_METHOD2( setTime, tDiaResult( uint32_t milliSecs, uint32_t interval ) );
   MOCK_METHOD0( reset, tDiaResult() );

protected:
   //!
   Timer* mpParent;
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_DIA_MOCK_TIMER_H_INCLUDED
