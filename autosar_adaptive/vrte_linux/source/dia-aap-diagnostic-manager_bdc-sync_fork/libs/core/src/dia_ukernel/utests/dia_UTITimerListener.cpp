/*!
 * \file
 *
 * \brief      UT for ITimerListener,dia_ITimerListenerImpl and  dia_ITimerNotifier Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#include <dia_ITimerListener.h>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

namespace dia {

namespace ukernel {

class UTITimerListener
   : public ::testing::Test
{
public:
   void SetUp() override
   {
   }

   void TearDown() override
   {
   }
};


class Test_dia_ITimerListenerImpl
   : public dia_ITimerListenerImpl
{
};

/// Description:
///    Call Interface methods to satisfy code coverage.
///
/// Expected result:
///    No return values
TEST_F( UTITimerListener, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   Test_dia_ITimerListenerImpl test_dia_ITimerListenerImpl;

   test_dia_ITimerListenerImpl.getIID();
   test_dia_ITimerListenerImpl.vOnTimerElapsed( TimerID{} );

   dia_ITimerNotifier test_dia_ITimerNotifier;

   test_dia_ITimerNotifier.attachListener( &test_dia_ITimerListenerImpl );
   test_dia_ITimerNotifier.vOnTimerElapsed( TimerID{} );
}

} // namespace ukernel

} // namespace dia
