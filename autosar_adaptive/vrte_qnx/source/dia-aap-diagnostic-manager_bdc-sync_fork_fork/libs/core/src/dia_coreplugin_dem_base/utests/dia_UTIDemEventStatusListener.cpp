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

#include <dia_IDemEventStatusListener.h>
#include <dia_DemEventRecord.h>
#include "gtest/gtest.h"
#include "gmock/gmock.h"

using namespace ::testing;

namespace dia {

namespace dem {

class TestObjectDemEventStatusListener
   : public IDemEventStatusListenerImpl
{
};

class TestEventStatusListener
   : public IDemEventStatusListener,
     public ukernel::Notifier<IDemEventStatusListener>
{
public:
   TestEventStatusListener()
   {
   }

   ~TestEventStatusListener()
   {
   }

   // mock methods
   MOCK_METHOD3( onEventStatusChanged, void ( EventRecord const&, uint8_t const, uint8_t const ) );

   MOCK_METHOD2( onSendChangedEventRecords, void ( uint16_t const, std::vector<std::shared_ptr<EventRecord>> const & ) );
};

class UTIDemEventStatusListener
   : public ::testing::Test
{
public:

protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<TestObjectDemEventStatusListener> m_TestObj_sp { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTIDemEventStatusListener::SetUp()
{
   m_TestObj_sp = std::make_shared<TestObjectDemEventStatusListener>();
   ASSERT_NE( nullptr, m_TestObj_sp );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTIDemEventStatusListener::TearDown()
{
   m_TestObj_sp = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call Interface methods to satisfy code coverage.
///
/// Expected result:
///    No return values
TEST_F( UTIDemEventStatusListener, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   EventRecord tmpObj( nullptr, nullptr );

   m_TestObj_sp->onEventStatusChanged( tmpObj, 0U, 0U );

   std::vector<std::shared_ptr<EventRecord>> const tmpVec;

   m_TestObj_sp->onSendChangedEventRecords( 1U, tmpVec );

   auto iDemEventStatusNotifier_up    { std::make_unique<IDemEventStatusNotifier>() };
   auto testDemEventStatusNotifier_up { std::make_unique<TestEventStatusListener>() };

   ASSERT_NE( nullptr, iDemEventStatusNotifier_up );
   ASSERT_NE( nullptr, testDemEventStatusNotifier_up );

   iDemEventStatusNotifier_up->attachListener( testDemEventStatusNotifier_up.get() );

   EXPECT_CALL( *testDemEventStatusNotifier_up, onSendChangedEventRecords( _, _ ) ).Times( 1 );
   EXPECT_CALL( *testDemEventStatusNotifier_up, onEventStatusChanged( _, _, _ ) ).Times( 1 );

   iDemEventStatusNotifier_up->onSendChangedEventRecords( 1U, tmpVec );
   iDemEventStatusNotifier_up->onEventStatusChanged( tmpObj, 0U, 0U );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace dem

} // namespace dia
