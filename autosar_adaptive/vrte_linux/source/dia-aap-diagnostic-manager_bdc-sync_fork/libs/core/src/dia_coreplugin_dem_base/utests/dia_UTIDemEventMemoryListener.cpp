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

#include "dia_IDemEventMemoryListener.h"
#include "dia_DemEventRecord.h"
#include "gtest/gtest.h"
#include "gmock/gmock.h"

using namespace ::testing;

namespace dia {

namespace dem {

class TestObjectDemMonitorListener
   : public IDemMonitorListenerImpl
{
};

class TestEventMemoryListener
   : public IDemEventMemoryListener,
     public ukernel::Notifier<IDemEventMemoryListener>
{
public:
   TestEventMemoryListener()
   {
   }

   ~TestEventMemoryListener()
   {
   }

   // mock methods
   MOCK_METHOD1( onEventMemoryClear, void ( const uint16_t ) );

   MOCK_METHOD2( onEventMemoryClear, void ( const uint16_t, std::vector<std::shared_ptr<const EventRecord>> & ) );

   MOCK_METHOD2( onSetControlDTC, void ( const uint8_t, const uint8_t ) );
};

class UTIDemEventMemoryListener
   : public ::testing::Test
{
public:

protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<TestObjectDemMonitorListener> m_TestObj_sp { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTIDemEventMemoryListener::SetUp()
{
   m_TestObj_sp = std::make_shared<TestObjectDemMonitorListener>();
   ASSERT_NE( nullptr, m_TestObj_sp );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTIDemEventMemoryListener::TearDown()
{
   m_TestObj_sp = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call Interface methods to satisfy code coverage.
///
/// Expected result:
///    No return values
TEST_F( UTIDemEventMemoryListener, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   m_TestObj_sp->onEventMemoryClear( 0U );

   std::vector<std::shared_ptr<const EventRecord>> tmpVec;

   m_TestObj_sp->onEventMemoryClear( 0U, tmpVec );
   m_TestObj_sp->onSetControlDTC( 0U, 0U );

   auto iDemEventMemoryNotifier_up    { std::make_unique<IDemEventMemoryNotifier>() };
   auto testDemEventMemoryNotifier_up { std::make_unique<TestEventMemoryListener>() };

   ASSERT_NE( nullptr, iDemEventMemoryNotifier_up );
   ASSERT_NE( nullptr, testDemEventMemoryNotifier_up );

   iDemEventMemoryNotifier_up->attachListener( testDemEventMemoryNotifier_up.get() );

   EXPECT_CALL( *testDemEventMemoryNotifier_up, onEventMemoryClear( _ ) ).Times( 1 );
   EXPECT_CALL( *testDemEventMemoryNotifier_up, onEventMemoryClear( _, _ ) ).Times( 1 );
   EXPECT_CALL( *testDemEventMemoryNotifier_up, onSetControlDTC( _, _ ) ).Times( 1 );
   iDemEventMemoryNotifier_up->onEventMemoryClear( 0U );
   iDemEventMemoryNotifier_up->onEventMemoryClear( 0U, tmpVec );
   iDemEventMemoryNotifier_up->onSetControlDTC( 0U, 0U );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace dem

} // namespace dia
