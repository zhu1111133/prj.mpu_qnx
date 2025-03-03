/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#include <dia_IDemOperationCycleListener.h>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

using namespace ::testing;

namespace dia {

namespace dem {

class TestDemOperationCycleListener
   : public IDemOperationCycleListenerImpl
{
};

class TestOperationCycleListener
   : public IDemOperationCycleListener,
     public ukernel::Notifier<IDemOperationCycleListener>
{
public:
   TestOperationCycleListener()
   {
   }

   ~TestOperationCycleListener()
   {
   }

   // mock methods
   MOCK_METHOD2( onOperationStateChange, void ( const UID, const uint8_t ) );

   MOCK_METHOD1( onOperationCycleStart, void ( const UID  ) );

   MOCK_METHOD1( onOperationCycleEnd, void ( const UID  ) );
};

class UTIDemOperationCycleListener
   : public ::testing::Test
{
public:

protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<TestDemOperationCycleListener> m_TestObj_sp { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTIDemOperationCycleListener::SetUp()
{
   m_TestObj_sp = std::make_shared<TestDemOperationCycleListener>();
   ASSERT_NE( nullptr, m_TestObj_sp );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTIDemOperationCycleListener::TearDown()
{
   m_TestObj_sp = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call Interface methods to satisfy code coverage.
///
/// Expected result:
///    No return values
///    No Crash
TEST_F( UTIDemOperationCycleListener, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   UID uid { 0U };

   m_TestObj_sp->onOperationStateChange( uid, 0U );
   m_TestObj_sp->onOperationCycleStart( uid );
   m_TestObj_sp->onOperationCycleEnd( uid );

   auto iDemOperationCycleNotifier_up    { std::make_unique<IDemOperationCycleNotifier>() };
   auto testDemOperationCycleNotifier_up { std::make_unique<TestOperationCycleListener>() };

   ASSERT_NE( nullptr, iDemOperationCycleNotifier_up );
   ASSERT_NE( nullptr, testDemOperationCycleNotifier_up );

   iDemOperationCycleNotifier_up->attachListener( testDemOperationCycleNotifier_up.get() );

   EXPECT_CALL( *testDemOperationCycleNotifier_up, onOperationStateChange( _, _ ) ).Times( 1 );
   EXPECT_CALL( *testDemOperationCycleNotifier_up, onOperationCycleStart( _ ) ).Times( 1 );
   EXPECT_CALL( *testDemOperationCycleNotifier_up, onOperationCycleEnd( _ ) ).Times( 1 );
   iDemOperationCycleNotifier_up->onOperationStateChange( uid, 0U );
   iDemOperationCycleNotifier_up->onOperationCycleStart( uid );
   iDemOperationCycleNotifier_up->onOperationCycleEnd( uid );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace dem

} // namespace dia
