/*!
 * \file
 *
 * \brief      UT for IApplicationStateListener,IApplicationStateListenerImpl and  IApplicationStateNotifier Class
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

#include <dia_IApplicationStateListener.h>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

namespace dia {

namespace ukernel {

class UTIApplicationStateListener
   : public ::testing::Test
{
public:
   void SetUp() override
   {
   }

   void TearDown() override
   {
   };
};

class TestApplicationStateListenerImpl
   : public IApplicationStateListenerImpl
{
};

/// Description:
///    Call Interface methods to satisfy code coverage.
///
/// Expected result:
///    No return values
TEST_F( UTIApplicationStateListener, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   TestApplicationStateListenerImpl testApplicationStateListenerImpl;

   testApplicationStateListenerImpl.onApplicationStateEntered( UID{} );
   testApplicationStateListenerImpl.onApplicationStateEnteringFailed( UID{}, tDiaResult{} );
   testApplicationStateListenerImpl.onApplicationStateExited( UID{} );
   testApplicationStateListenerImpl.onApplicationStateExitingFailed( UID{}, tDiaResult{} );
   testApplicationStateListenerImpl.onApplicationStateChanged( UID{}, UID{} );
   testApplicationStateListenerImpl.onApplicationStateChangeFailure( UID{}, tDiaResult{} );

   IApplicationStateNotifier testIApplicationStateNotifier;

   testIApplicationStateNotifier.attachListener( &testApplicationStateListenerImpl );
   testIApplicationStateNotifier.onApplicationStateEntered( UID{} );
   testIApplicationStateNotifier.onApplicationStateEnteringFailed( UID{}, tDiaResult{} );
   testIApplicationStateNotifier.onApplicationStateExited( UID{} );
   testIApplicationStateNotifier.onApplicationStateExitingFailed( UID{}, tDiaResult{} );
   testIApplicationStateNotifier.onApplicationStateChanged( UID{}, UID{} );
   testIApplicationStateNotifier.onApplicationStateChangeFailure( UID{}, tDiaResult{} );
}

} // namespace ukernel

} // namespace dia
