/*!
 * \file
 *
 * \brief      UT for Notifier Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>
#include <dia_Factory.h>
#include <dia_Notifier.h>
#include <dia_InterfaceManager.h>

// 3rd library headers
#include "gtest/gtest.h"

// C++ standard library headers
#include <limits>
#include <stdio.h>
#include <cstring>
#include <vector>


//-----------------------------------------------------------------------------
namespace dia {

namespace ukernel {

constexpr int DIA_NOTIFICATION_ON_TEST_METHOD_NO_ARG     = 0x01;
constexpr int DIA_NOTIFICATION_ON_TEST_METHOD_ONE_ARG    = 0x02;
constexpr int DIA_NOTIFICATION_ON_TEST_METHOD_TWO_ARGS   = 0x03;
constexpr int DIA_NOTIFICATION_ON_TEST_METHOD_THREE_ARGS = 0x04;

class ITestListener
   : public virtual Listener
{
public:
   virtual void vOnTestMethodNoArg()                                                  = 0;
   virtual void vOnTestMethodOneArg( uint16_t arg1 )                                  = 0;
   virtual void vOnTestMethodTwoArgs( uint16_t arg1, uint16_t arg2 )                  = 0;
   virtual void vOnTestMethodThreeArgs( uint16_t arg1, uint16_t arg2, uint16_t arg3 ) = 0;

protected:
   //! virtual base class destructor
   virtual ~ITestListener()
   {
   }

   DIA_DECL_INTERFACE_UID( 1 );
};

//-----------------------------------------------------------------------------

class TestListener
   : public ITestListener
{
public:
   TestListener()
   {
   }

   //! virtual base class destructor
   virtual ~TestListener()
   {
   }

   void vOnTestMethodNoArg() override
   {
      m_CallbackSequence[m_Top++] = DIA_NOTIFICATION_ON_TEST_METHOD_NO_ARG;
   }

   void vOnTestMethodOneArg( uint16_t /*arg1*/ ) override
   {
      m_CallbackSequence[m_Top++] = DIA_NOTIFICATION_ON_TEST_METHOD_ONE_ARG;
   }

   void vOnTestMethodTwoArgs( uint16_t /*arg1*/, uint16_t /*arg2*/ ) override
   {
      m_CallbackSequence[m_Top++] = DIA_NOTIFICATION_ON_TEST_METHOD_TWO_ARGS;
   }

   void vOnTestMethodThreeArgs( uint16_t /*arg1*/, uint16_t /*arg2*/, uint16_t /*arg3*/ ) override
   {
      m_CallbackSequence[m_Top++] = DIA_NOTIFICATION_ON_TEST_METHOD_THREE_ARGS;
   }

   void reset()
   {
      m_Top = 0;
   }

   int              m_Top { 0 };
   std::vector<int> m_CallbackSequence { std::vector<int>( 100 ) };

   DIA_DECL_INTERFACE_UID( 1 );
};

//-----------------------------------------------------------------------------

class TestNotifier
   : public Notifier<ITestListener>,
     public ITestListener
{
   friend class UTNotifier;

public:
   DIA_M_ADD_NOTIFIER_NO_ARG( vOnTestMethodNoArg )
   DIA_M_ADD_NOTIFIER_ONE_ARG( vOnTestMethodOneArg, uint16_t )
   DIA_M_ADD_NOTIFIER_TWO_ARG( vOnTestMethodTwoArgs, uint16_t, uint16_t )
   DIA_M_ADD_NOTIFIER_THREE_ARG( vOnTestMethodThreeArgs, uint16_t, uint16_t, uint16_t )

   DIA_DECL_INTERFACE_UID( 1 );

   void addNullptrListener()
   {
      mListenerRep.push_back( nullptr );
   }
};

//-----------------------------------------------------------------------------

class UTNotifier
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   TestNotifier* m_pNotifier1 { nullptr };
   TestNotifier* m_pNotifier2 { nullptr };
};

//-----------------------------------------------------------------------------

void UTNotifier::SetUp()
{
   m_pNotifier1 = new TestNotifier;
   m_pNotifier2 = new TestNotifier;
   ASSERT_NE( nullptr, m_pNotifier1 );
   ASSERT_NE( nullptr, m_pNotifier2 );
}

//-----------------------------------------------------------------------------

void UTNotifier::TearDown()
{
   releaseInstanceOfInterfaceManager();

   // notifier objects are getting destroyed when system adapter facade is destroyed
   if( nullptr != m_pNotifier1 )
   {
      delete m_pNotifier1;
      m_pNotifier1 = nullptr;
   }

   if( nullptr != m_pNotifier2 )
   {
      delete m_pNotifier2;
      m_pNotifier2 = nullptr;
   }
}

//-----------------------------------------------------------------------------

TEST_F( UTNotifier, Constructor )
{
   EXPECT_EQ( (size_t) 0U, m_pNotifier1->getListeners().size() );
}

//-----------------------------------------------------------------------------

TEST_F( UTNotifier, AttachListener )
{
   TestListener listener;

   EXPECT_TRUE( 1 );
   EXPECT_EQ( (size_t) 0U, m_pNotifier1->getListeners().size() );
   tDiaResult retCode { m_pNotifier1->attachListener( &listener ) };

   EXPECT_EQ( DIA_SUCCESS, retCode );
   EXPECT_EQ( (size_t) 1U, m_pNotifier1->getListeners().size() );
}

//-----------------------------------------------------------------------------

TEST_F( UTNotifier, AttachListenerTwice )
{
   TestListener listener;

   EXPECT_EQ( (size_t) 0U, m_pNotifier1->getListeners().size() );
   tDiaResult retCode { m_pNotifier1->attachListener( &listener ) };

   EXPECT_EQ( DIA_SUCCESS, retCode );
   EXPECT_EQ( (size_t) 1U, m_pNotifier1->getListeners().size() );
   retCode = m_pNotifier1->attachListener( &listener );
   EXPECT_EQ( DIA_E_ALREADY_EXISTS, retCode );
   EXPECT_EQ( (size_t) 1U, m_pNotifier1->getListeners().size() );
}

//-----------------------------------------------------------------------------

TEST_F( UTNotifier, AttachListenerWithNullPointer )
{
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_pNotifier1->attachListener( nullptr ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTNotifier, DetachListener )
{
   TestListener listener;
   tDiaResult   retCode { m_pNotifier1->attachListener( &listener ) };

   EXPECT_EQ( DIA_SUCCESS, retCode );
   EXPECT_EQ( (size_t) 1U, m_pNotifier1->getListeners().size() );
   retCode = m_pNotifier1->detachListener( &listener );
   EXPECT_EQ( DIA_SUCCESS, retCode );
   EXPECT_EQ( (size_t) 0U, m_pNotifier1->getListeners().size() );
}

//-----------------------------------------------------------------------------

TEST_F( UTNotifier, DetachListenerNotExisting )
{
   TestListener listener;
   tDiaResult   retCode { m_pNotifier1->detachListener( &listener ) };

   EXPECT_EQ( DIA_E_NOT_FOUND, retCode );
}

//-----------------------------------------------------------------------------

TEST_F( UTNotifier, DetachListenerWithNullPointer )
{
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_pNotifier1->detachListener( nullptr ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTNotifier, NotifyListenerMethodArgsNone )
{
   TestListener listener;

   m_pNotifier1->attachListener( &listener );
   m_pNotifier1->vOnTestMethodNoArg();
}

//-----------------------------------------------------------------------------

TEST_F( UTNotifier, NotifyTwoListenersMethodArgsNone )
{
   TestListener listener1, listener2, listener3;

   m_pNotifier1->attachListener( &listener1 );
   m_pNotifier1->attachListener( &listener2 );
   m_pNotifier1->attachListener( &listener3 );
   m_pNotifier1->detachListener( &listener2 );

   m_pNotifier1->vOnTestMethodNoArg();

   EXPECT_EQ( 1, listener1.m_Top );
   EXPECT_EQ( DIA_NOTIFICATION_ON_TEST_METHOD_NO_ARG, listener1.m_CallbackSequence[0U] );
   EXPECT_EQ( 0, listener2.m_Top );
   EXPECT_EQ( 1, listener3.m_Top );
   EXPECT_EQ( DIA_NOTIFICATION_ON_TEST_METHOD_NO_ARG, listener3.m_CallbackSequence[0U] );
}

//-----------------------------------------------------------------------------

TEST_F( UTNotifier, NotifyTwoListenersMethodArgsOne )
{
   TestListener listener1, listener2, listener3;

   m_pNotifier1->attachListener( &listener1 );
   m_pNotifier1->attachListener( &listener2 );
   m_pNotifier1->attachListener( &listener3 );
   m_pNotifier1->detachListener( &listener2 );

   m_pNotifier1->vOnTestMethodOneArg( 25U );

   EXPECT_EQ( 1, listener1.m_Top );
   EXPECT_EQ( DIA_NOTIFICATION_ON_TEST_METHOD_ONE_ARG, listener1.m_CallbackSequence[0U] );
   EXPECT_EQ( 0, listener2.m_Top );
   EXPECT_EQ( 1, listener3.m_Top );
   EXPECT_EQ( DIA_NOTIFICATION_ON_TEST_METHOD_ONE_ARG, listener3.m_CallbackSequence[0U] );
}

//-----------------------------------------------------------------------------

TEST_F( UTNotifier, NotifyTwoListenersMethodArgsTwo )
{
   TestListener listener1, listener2, listener3;

   m_pNotifier1->attachListener( &listener1 );
   m_pNotifier1->attachListener( &listener2 );
   m_pNotifier1->attachListener( &listener3 );
   m_pNotifier1->detachListener( &listener2 );

   m_pNotifier1->vOnTestMethodTwoArgs( 25U, 5U );

   EXPECT_EQ( 1, listener1.m_Top );
   EXPECT_EQ( DIA_NOTIFICATION_ON_TEST_METHOD_TWO_ARGS, listener1.m_CallbackSequence[0U] );
   EXPECT_EQ( 0, listener2.m_Top );
   EXPECT_EQ( 1, listener3.m_Top );
   EXPECT_EQ( DIA_NOTIFICATION_ON_TEST_METHOD_TWO_ARGS, listener3.m_CallbackSequence[0U] );
}

//-----------------------------------------------------------------------------

TEST_F( UTNotifier, NotifyTwoListenersMethodArgsThree )
{
   TestListener listener1, listener2, listener3;

   m_pNotifier1->attachListener( &listener1 );
   m_pNotifier1->attachListener( &listener2 );
   m_pNotifier1->attachListener( &listener3 );
   m_pNotifier1->detachListener( &listener2 );

   m_pNotifier1->vOnTestMethodThreeArgs( 25U, 5U, 1966U );

   EXPECT_EQ( 1, listener1.m_Top );
   EXPECT_EQ( DIA_NOTIFICATION_ON_TEST_METHOD_THREE_ARGS, listener1.m_CallbackSequence[0U] );
   EXPECT_EQ( 0, listener2.m_Top );
   EXPECT_EQ( 1, listener3.m_Top );
   EXPECT_EQ( DIA_NOTIFICATION_ON_TEST_METHOD_THREE_ARGS, listener3.m_CallbackSequence[0U] );
}

//-----------------------------------------------------------------------------

TEST_F( UTNotifier, ClearListenerRepository )
{
   const int DIA_MAX_NUMBER_OF_NOTIFIERS = 5;

   TestListener listenerRep[DIA_MAX_NUMBER_OF_NOTIFIERS];

   for( int i = 0; i < DIA_MAX_NUMBER_OF_NOTIFIERS; i++ )
   {
      tDiaResult retCode { m_pNotifier1->attachListener( &listenerRep[i] ) };
      EXPECT_EQ( DIA_SUCCESS, retCode );
   }
   EXPECT_EQ( (size_t) DIA_MAX_NUMBER_OF_NOTIFIERS, m_pNotifier1->getListeners().size() );

   m_pNotifier1->clear();

   EXPECT_EQ( (size_t) 0U, m_pNotifier1->getListeners().size() );
}

//-----------------------------------------------------------------------------

TEST_F( UTNotifier, mergeListenersWithNullptrInParameterList )
{
   const uint8_t numberOfListenersInListenerRepos { 2U };

   TestListener listenerRep1[numberOfListenersInListenerRepos];
   TestListener listenerRep2[numberOfListenersInListenerRepos];

   for( uint8_t i { 0U }; i < numberOfListenersInListenerRepos; ++i )
   {
      EXPECT_EQ( DIA_SUCCESS, m_pNotifier1->attachListener( &listenerRep1[i] ) );
      EXPECT_EQ( DIA_SUCCESS, m_pNotifier2->attachListener( &listenerRep2[i] ) );
   }
   EXPECT_EQ( (size_t) numberOfListenersInListenerRepos, m_pNotifier1->getListeners().size() );
   EXPECT_EQ( (size_t) numberOfListenersInListenerRepos, m_pNotifier2->getListeners().size() );

   // add already present listener to notifier1. The size of the listener list should not change
   EXPECT_EQ( DIA_E_ALREADY_EXISTS, m_pNotifier1->attachListener( &listenerRep1[0U] ) );
   EXPECT_EQ( (size_t) numberOfListenersInListenerRepos, m_pNotifier1->getListeners().size() );

   // add listener to notifier2 which is already present in notifier 1. This one should not be merged later.
   EXPECT_EQ( DIA_SUCCESS, m_pNotifier2->attachListener( &listenerRep1[0U] ) );
   EXPECT_EQ( (size_t) numberOfListenersInListenerRepos + 1U, m_pNotifier2->getListeners().size() );

   // add nullptr to notifier2. This should be suppressed within attachListener
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_pNotifier2->attachListener( nullptr ) );
   EXPECT_EQ( (size_t) numberOfListenersInListenerRepos + 1U, m_pNotifier2->getListeners().size() );

   // add nullptr via fake function to notifier2. This is used to check if it is handled correctly in the merge function.
   m_pNotifier2->addNullptrListener();
   m_pNotifier1->mergeListeners( *m_pNotifier2 );

   EXPECT_EQ( (size_t) 2 * numberOfListenersInListenerRepos, m_pNotifier1->getListeners().size() );
   // \TODO: Is it intended that the other list still exists or should it be cleared?
   EXPECT_EQ( (size_t) numberOfListenersInListenerRepos + 2U, m_pNotifier2->getListeners().size() );

   m_pNotifier1->clear();
   m_pNotifier2->clear();

   EXPECT_EQ( (size_t) 0U, m_pNotifier1->getListeners().size() );
   EXPECT_EQ( (size_t) 0U, m_pNotifier2->getListeners().size() );
}

//-----------------------------------------------------------------------------

TEST_F( UTNotifier, AttachListenerBeforeNotifierIsAssigned )
{
   TestListener myTestListener;

   (void) ukernel::setInterfaceListener<TestListener>( &myTestListener );

   EXPECT_EQ( (size_t) 0U, m_pNotifier1->getListeners().size() );
   tDiaResult retCode { getInstanceOfInterfaceManager()->setInterfaceNotifier<ITestListener, TestNotifier>( m_pNotifier1 ) };

   EXPECT_EQ( DIA_SUCCESS, retCode );
   EXPECT_EQ( (size_t) 1U, m_pNotifier1->getListeners().size() );

   ITestListener* pInterface { nullptr };

   retCode = queryListener<ITestListener>( &pInterface );
   EXPECT_EQ( DIA_SUCCESS, retCode );
   EXPECT_NE( (TestListener*) nullptr, pInterface );

   EXPECT_EQ( 0, myTestListener.m_Top );
   pInterface->vOnTestMethodNoArg();
   EXPECT_EQ( 1, myTestListener.m_Top );
   EXPECT_EQ( DIA_NOTIFICATION_ON_TEST_METHOD_NO_ARG, myTestListener.m_CallbackSequence[0U] );

   (void) ukernel::unsetInterfaceListener<TestListener>( &myTestListener );
   EXPECT_EQ( (size_t) 0U, m_pNotifier1->getListeners().size() );

   retCode = getInstanceOfInterfaceManager()->unsetInterfaceNotifier<ITestListener, TestNotifier>( m_pNotifier1 );
   EXPECT_EQ( DIA_SUCCESS, retCode );
}

//-----------------------------------------------------------------------------

TEST_F( UTNotifier, TwoNotifierInstancesWithDifferentListeners )
{
   // create 2 listeners
   TestListener myTestListener1;
   TestListener myTestListener2;

   InterfaceManager* pInterfaceManager { getInstanceOfInterfaceManager() };

   ASSERT_NE( nullptr, pInterfaceManager );

   // Initialize Notifiers
   // The default swclUID is 0U. Therefore a call without optional parameter results in swclUID = 0U
   tDiaResult retCode { pInterfaceManager->setInterfaceNotifier<ITestListener, TestNotifier>( m_pNotifier1 ) };

   ASSERT_EQ( DIA_SUCCESS, retCode );

   //< The 2nd swclUID for this UT is 1
   constexpr UID instID { 1U };

   // call with explicit swclUID
   retCode = pInterfaceManager->setInterfaceNotifier<ITestListener, TestNotifier>( m_pNotifier2, instID );
   ASSERT_EQ( DIA_SUCCESS, retCode );

   // Initialize Listeners
   (void) ukernel::setInterfaceListener<ITestListener>( &myTestListener1 );
   (void) ukernel::setInterfaceListener<ITestListener>( &myTestListener2, instID );

   // Check that both notifiers contains one listener
   ASSERT_EQ( (size_t) 1U, m_pNotifier1->getListeners().size() );
   ASSERT_EQ( (size_t) 1U, m_pNotifier2->getListeners().size() );

   // create two interfaces
   ITestListener* pInterface1 { nullptr };
   ITestListener* pInterface2 { nullptr };

   // query listener with default swclUID (0)
   retCode = queryListener<ITestListener>( &pInterface1 );
   EXPECT_EQ( DIA_SUCCESS, retCode );
   EXPECT_NE( (ITestListener*) nullptr, pInterface1 );

   // query listener with explicit swclUID (1)
   retCode = queryListener<ITestListener>( &pInterface2, instID );
   EXPECT_EQ( DIA_SUCCESS, retCode );
   EXPECT_NE( (ITestListener*) nullptr, pInterface2 );

   // expect empty callback sequence of myTestListener1
   ASSERT_EQ( 0, myTestListener1.m_Top );

   // expect that vOnTestMethodNoArg() of myTestListener1 was called once
   pInterface1->vOnTestMethodNoArg();
   ASSERT_EQ( 1, myTestListener1.m_Top );
   EXPECT_EQ( DIA_NOTIFICATION_ON_TEST_METHOD_NO_ARG, myTestListener1.m_CallbackSequence[0U] );

   // expect empty callback sequence of myTestListener2
   ASSERT_EQ( 0, myTestListener2.m_Top );

   // expect that vOnTestMethodNoArg() of myTestListener2 was called once
   pInterface2->vOnTestMethodNoArg();
   ASSERT_EQ( 1, myTestListener2.m_Top );
   EXPECT_EQ( DIA_NOTIFICATION_ON_TEST_METHOD_NO_ARG, myTestListener2.m_CallbackSequence[0U] );

   // unset both interface listeners and check that the notifiers have no more listeners afterwards
   (void) ukernel::unsetInterfaceListener<ITestListener>( &myTestListener1 );
   EXPECT_EQ( (size_t) 0, m_pNotifier1->getListeners().size() );
   pInterface1 = nullptr;

   (void) ukernel::unsetInterfaceListener<ITestListener>( &myTestListener2, instID );
   EXPECT_EQ( (size_t) 0, m_pNotifier2->getListeners().size() );
   pInterface2 = nullptr;

   // unset interface notifier 1
   retCode = pInterfaceManager->unsetInterfaceNotifier<ITestListener, TestNotifier>( m_pNotifier1 );
   EXPECT_EQ( DIA_SUCCESS, retCode );
   m_pNotifier1 = nullptr;

   // unset interface notifier with wrong swclUID
   retCode = pInterfaceManager->unsetInterfaceNotifier<ITestListener, TestNotifier>( m_pNotifier2, 99U );
   EXPECT_EQ( DIA_FAILED, retCode );

   // unset interface notifier 2
   retCode = pInterfaceManager->unsetInterfaceNotifier<ITestListener, TestNotifier>( m_pNotifier2, instID );
   EXPECT_EQ( DIA_SUCCESS, retCode );
   m_pNotifier2 = nullptr;
}

} // namespace ukernel

} // namespace dia
