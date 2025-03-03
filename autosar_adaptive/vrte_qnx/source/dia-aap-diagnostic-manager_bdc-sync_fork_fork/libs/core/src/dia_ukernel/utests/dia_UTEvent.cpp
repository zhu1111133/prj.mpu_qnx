/*!
 * \file
 *
 * \brief      UT for Event Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>
#include <dia_Functor.h>
#include <dia_EventHandler.h>
#include "dia_Event.h"

// 3rd library headers
#include "gtest/gtest.h"

// C++ standard library headers
#include <memory>

namespace dia {

namespace ukernel {

// introduce tclEventIntMsgRxTest to override execute which is pure virtual in tclEventIntMsgRx
class EventIntMsgRxTest
   : public ukernel::EventIntMsgRxGeneric
{
public:
   EventIntMsgRxTest( std::shared_ptr<ukernel::Functor> f_pFunctor, tCookieType f_pCookie = tCookieType (nullptr) )
      : ukernel::EventIntMsgRxGeneric( f_pFunctor, f_pCookie )
   {
   }

   EventIntMsgRxTest() = delete;

   virtual ~EventIntMsgRxTest()
   {
   }

   tDiaResult execute() override
   {
      return DIA_SUCCESS;
   }
};

class UTEvent
   : public ::testing::Test
{
public:

   //! Dummy function for Functor
   void handleFunctor()
   {
      DIA_TR_SCOPE();
   }

protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<Event> m_testEvent_sp { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTEvent::SetUp()
{
   m_testEvent_sp = std::make_shared<Event>( "TestEvent" );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTEvent::TearDown()
{
   m_testEvent_sp = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call process on Event but Functor and EventHandler are nullptr.
///
/// Expected result:
///    Functions return no value.
TEST_F( UTEvent, process_nullptr )
{
   m_testEvent_sp->process();
}

/// Description:
///    Call process on Event with a valid Functor.
///
/// Expected result:
///    Functions return no value.
TEST_F( UTEvent, process_functor )
{
   std::shared_ptr<Functor> functor_sp { std::make_shared<FunctorNoArgsNoReturnValue<UTEvent>>( this, &UTEvent::handleFunctor ) };
   std::shared_ptr<Event>   event_sp { std::make_shared<Event>( "TestEvent2", functor_sp ) };

   ASSERT_NE( nullptr, event_sp );

   event_sp->process();
}

/// Description:
///    Call process on Event with a valid EventHandler.
///
/// Expected result:
///    Functions return no value.
TEST_F( UTEvent, process_handler )
{
   std::string const name { "DummyHandler" };
   EventHandler*     handler_p { new EventHandler( name ) };

   ASSERT_NE( nullptr, handler_p );
   std::shared_ptr<Event> event_sp { std::make_shared<Event>( "TestEvent2", handler_p ) };

   ASSERT_NE( nullptr, event_sp );

   event_sp->process();

   delete handler_p;
   handler_p = nullptr;
}

/// Description:
///    Call getHandler() method of instance of Event
///
/// Expected result:
///    Method returns a raw pointer to the handler which was given by setting up the event.
TEST_F( UTEvent, getHandler )
{
   std::string const name { "DummyHandler" };
   EventHandler*     handler_p { new EventHandler( name ) };

   ASSERT_NE( nullptr, handler_p );
   std::shared_ptr<Event> event_sp { std::make_shared<Event>( "TestEvent2", handler_p ) };

   ASSERT_NE( nullptr, event_sp );

   EXPECT_EQ( handler_p, event_sp->getHandler() );

   delete handler_p;
   handler_p = nullptr;
}

/// Description:
///    Call getEventID() method of instance of Event
///
/// Expected result:
///    Method returns enEvIdUnknown.
TEST_F( UTEvent, getEventID )
{
   std::string const name { "DummyHandler" };
   EventHandler*     handler_p { new EventHandler( name ) };

   ASSERT_NE( nullptr, handler_p );
   std::shared_ptr<Event> event_sp { std::make_shared<Event>( "TestEvent2", handler_p ) };

   ASSERT_NE( nullptr, event_sp );

   EXPECT_EQ( event::tenEventId::enEvIdUnknown, event_sp->getEventID() );

   delete handler_p;
   handler_p = nullptr;
}


// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call constructors and destructors for different events. Also call execute() function for some of the events. Check that functions return correct values.
///
/// Expected result:
///    Construction and destruction works without problems. Functions return correct values.
TEST_F( UTEvent, test_declareEvents )
{
   EventCancel cancelEvent { 0x767U };

   EventIdle                  idleEvent {};
   EventConfTxOk              confTxOkEvent {};
   EventTimeoutProcessing     timeoutProcEvent {};
   EventTimeoutConfirmation   timeoutConfirmEvent {};
   EventTimeoutPostProcessing timeoutPostProcEvent {};
   EventTimeoutValidation     timeoutValidationEvent {};

   std::shared_ptr<ukernel::Functor> nullFunctor_sp { nullptr };
   EventIntMsgRxGeneric              intMsgRxGenericEvent( nullFunctor_sp );

   EXPECT_EQ( DIA_E_INVALID_POINTER, intMsgRxGenericEvent.execute() );

   EventIntMsgRxTest intMsgRxEvent( nullptr, tCookieType( nullptr ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call getEventID and some other functions and DiagSession::Event. Check that functions return correct values.
///
/// Expected result:
///    Functions return correct values.
TEST_F( UTEvent, test_requestEvents )
{
   uint16_t const testerAddress { 0x767U };

   Event       diagEvent;
   EventCancel cancelEvOld {};
   EventCancel cancelEvent { testerAddress };

   EXPECT_EQ( ukernel::event::tenEventId::enEvIdUnknown, diagEvent.getEventID() );
   EXPECT_LE( 0U, diagEvent.getUID() );
   EXPECT_EQ( 0U, diagEvent.getCookie() );
   EXPECT_EQ( testerAddress, cancelEvent.getMsgIdentifier() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTEvent, testEventId )
{
   EXPECT_STREQ( "enEvIdRespTx", event::getEventName( event::tenEventId::enEvIdRespTx ) );
   EXPECT_STREQ( "<unknown>", event::getEventName( event::tenEventId::enNumberOfEvents ) );
}

} // namespace ukernel

} // namespace dia
