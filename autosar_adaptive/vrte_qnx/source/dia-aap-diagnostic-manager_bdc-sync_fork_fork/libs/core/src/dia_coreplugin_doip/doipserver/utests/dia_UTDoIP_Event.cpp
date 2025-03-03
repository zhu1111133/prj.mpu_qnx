/*!
 * \file
 *
 * \brief      unit test for DoIP_Event
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// project headers
#define private   public
#include "DoIP_Event.h"
#undef private

#include "mocks/mock_DoIP_Protocol.h"
#include "mocks/mock_DoIP_EVT_USR.h"

// C++ standard library headers


using ::testing::_;
using ::testing::Return;

namespace dia {

namespace doip {

class DoIP_Event_UT
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
   }

   void TearDown() override
   {
   }
};

/// Description:
///    Increase coverage for DoIP_EventQueue
///    test to call m_eventRoot.execute()
///
/// Expected result:
///    coverage is increased.
///    m_eventRoot.execute() is called
TEST_F( DoIP_Event_UT, Increase_codecoverage_DoIP_EventQueue )
{
   TestUSR                      testusr;
   TestEVT                      testevt;
   DoIP_Event<TestUSR, TestEVT> obj( testusr );

   EXPECT_CALL( testusr, onEvent( _ ) ).Times( 1 );
   obj.execute();
   obj.setEvent( testevt );

   DoIP_EventQueue eventQueue;

   eventQueue.m_eventRoot.execute();
}

/// Description:
///    Increase coverage for DoIP_Event
///
/// Expected result:
///    coverage is increased.
TEST_F( DoIP_Event_UT, Increase_codecoverage_1 )
{
   TestUSR                      testusr;
   TestEVT                      testevt;
   DoIP_Event<TestUSR, TestEVT> testEvent( testusr );

   DoIP_EventQueue eventQueue;

   EXPECT_CALL( testusr, onEvent( _ ) ).Times( 1 );

   ASSERT_EQ( nullptr, eventQueue.m_eventRoot.m_nextEvent_p );
   ASSERT_EQ( nullptr, testEvent.m_prevEvent_p );
   ASSERT_EQ( nullptr, testEvent.m_nextEvent_p );
   ASSERT_FALSE( testEvent.m_active );

   //post event testEvent
   // it will set m_eventRoot->m_nextEvent_p = &testEvent
   // testEvent->m_prevEvent_p = &m_eventRoot
   eventQueue.post( testEvent );
   ASSERT_NE( nullptr, eventQueue.m_eventRoot.m_nextEvent_p );
   ASSERT_NE( nullptr, testEvent.m_prevEvent_p );
   ASSERT_EQ( nullptr, testEvent.m_nextEvent_p );
   ASSERT_TRUE( testEvent.m_active );

   // call to test post when if( event.m_active ) is true
   eventQueue.post( testEvent );

   // it shall call
   // testEvent->deactivate
   // testEvent->execute()  -> testusr->onEvent()
   eventQueue.execute();
   ASSERT_FALSE( testEvent.m_active );
   ASSERT_EQ( nullptr, testEvent.m_prevEvent_p );
   ASSERT_EQ( nullptr, testEvent.m_nextEvent_p );
}


/// Description:
///    Increase coverage for DoIP_Event
///
/// Expected result:
///    coverage is increased.
TEST_F( DoIP_Event_UT, Increase_codecoverage_2 )
{
   TestUSR                      testusr;
   TestEVT                      testevt;
   DoIP_Event<TestUSR, TestEVT> testEvent1( testusr );
   DoIP_Event<TestUSR, TestEVT> testEvent2( testusr );

   DoIP_EventQueue eventQueue;

   ASSERT_EQ( nullptr, testEvent1.m_prevEvent_p );
   ASSERT_EQ( nullptr, testEvent1.m_nextEvent_p );
   ASSERT_EQ( nullptr, testEvent2.m_prevEvent_p );
   ASSERT_EQ( nullptr, testEvent2.m_nextEvent_p );
   ASSERT_FALSE( testEvent1.m_active );
   ASSERT_FALSE( testEvent2.m_active );

   eventQueue.post( testEvent1 );

   ASSERT_NE( nullptr, testEvent1.m_prevEvent_p );
   ASSERT_EQ( nullptr, testEvent1.m_nextEvent_p );
   ASSERT_EQ( nullptr, testEvent2.m_prevEvent_p );
   ASSERT_EQ( nullptr, testEvent2.m_nextEvent_p );
   ASSERT_TRUE( testEvent1.m_active );
   ASSERT_FALSE( testEvent2.m_active );


   eventQueue.post( testEvent2 );

   ASSERT_NE( nullptr, testEvent1.m_prevEvent_p );
   ASSERT_NE( nullptr, testEvent1.m_nextEvent_p );
   ASSERT_NE( nullptr, testEvent2.m_prevEvent_p );
   ASSERT_EQ( nullptr, testEvent2.m_nextEvent_p );
   ASSERT_TRUE( testEvent1.m_active );
   ASSERT_TRUE( testEvent2.m_active );

   eventQueue.clear();

   ASSERT_EQ( nullptr, testEvent1.m_prevEvent_p );
   ASSERT_EQ( nullptr, testEvent1.m_nextEvent_p );
   ASSERT_EQ( nullptr, testEvent2.m_prevEvent_p );
   ASSERT_EQ( nullptr, testEvent2.m_nextEvent_p );
   ASSERT_FALSE( testEvent1.m_active );
   ASSERT_FALSE( testEvent2.m_active );
}

} // namespace doip

} // namespace dia
