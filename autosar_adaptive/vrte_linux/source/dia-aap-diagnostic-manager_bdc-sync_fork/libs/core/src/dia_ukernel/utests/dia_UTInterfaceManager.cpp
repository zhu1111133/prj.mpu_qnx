/*!
 * \file
 *
 * \brief      UT for InterfaceManager Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

#include <dia_InterfaceManager.h>
#include <dia_MockInterfaceManager.h>

namespace dia {

namespace ukernel {

// ------------------------------------------------------------------

class ITestInterface_IM
{
public:
   ITestInterface_IM() = default;

   virtual ~ITestInterface_IM() = default;

   static dia::IID getUID( void )
   {
      if( m_createInterfaceMismatch )
      {
         return m_ctr++;
      }

      return IID_TEST_INTERFACE;
   }

   static void createInterfaceMismatch()
   {
      m_createInterfaceMismatch = true;
   }

   static void resetInterfaceMismatch()
   {
      m_createInterfaceMismatch = false;
   }

private:
   static bool          m_createInterfaceMismatch;
   static uint32_t      m_ctr; //< used for interface mismatch, every call on getUID will return a different value if m_createInterfaceMismatch is true
   static constexpr IID IID_TEST_INTERFACE { 0x1234567U };
};

// ------------------------------------------------------------------

bool     ITestInterface_IM::m_createInterfaceMismatch { false };
uint32_t ITestInterface_IM::m_ctr { 0U };

class ITestListener_IM
   : public virtual ukernel::Listener
{
public:

   ITestListener_IM() = default;

   ~ITestListener_IM() override = default;

   static dia::IID getUID( void )
   {
      if( m_createInterfaceMismatch )
      {
         return m_ctr++;
      }

      return IID_TEST_LISTENER;
   }

   static void createInterfaceMismatch()
   {
      m_createInterfaceMismatch = true;
   }

   static void resetInterfaceMismatch()
   {
      m_createInterfaceMismatch = false;
   }

private:
   static bool          m_createInterfaceMismatch;
   static uint32_t      m_ctr; //< used for interface mismatch, every call on getUID will return a different value if m_createInterfaceMismatch is true
   static constexpr IID IID_TEST_LISTENER { 0x1234567U };
};

bool     ITestListener_IM::m_createInterfaceMismatch { false };
uint32_t ITestListener_IM::m_ctr { 0U };


//-----------------------------------------------------------------------------

class TestNotifier_IM
   : public Notifier<ITestListener_IM>,
     public ITestListener_IM
{
};

// ------------------------------------------------------------------

class UTInterfaceManager
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   InterfaceManager* m_TestObj { nullptr };
};

// ------------------------------------------------------------------

void UTInterfaceManager::SetUp()
{
   m_TestObj = getInstanceOfInterfaceManager();
}

// ------------------------------------------------------------------

void UTInterfaceManager::TearDown()
{
   m_TestObj = nullptr;
   releaseInstanceOfInterfaceManager();
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, getInstance_tearDown )
{
   releaseInstanceOfInterfaceManager();
   MockInterfaceManager::useMockSingleton = false;
   InterfaceManager* interfaceManager { getInstanceOfInterfaceManager() };

   ASSERT_NE( nullptr, interfaceManager );
   releaseInstanceOfInterfaceManager();
   MockInterfaceManager::useMockSingleton = true;
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, setInterface_DIA_FAILED )
{
   MockInterfaceManager::preventSingletonCreation = true;
   EXPECT_EQ( DIA_FAILED, setInterface<ITestInterface_IM>( nullptr ) );
   MockInterfaceManager::preventSingletonCreation = false;
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, interfaceManager_setInterface_INVALID_POINTER )
{
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_TestObj->setInterface<ITestInterface_IM>( nullptr ) );
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, interfaceManager_setInterface_INTERFACE_MISMATCH )
{
   ITestInterface_IM testInterface;

   ITestInterface_IM::createInterfaceMismatch();
   EXPECT_EQ( DIA_E_INTERFACE_ID_MISMATCH, m_TestObj->setInterface<ITestInterface_IM>( &testInterface ) );
   ITestInterface_IM::resetInterfaceMismatch();
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, unsetInterface_DIA_FAILED )
{
   MockInterfaceManager::preventSingletonCreation = true;
   EXPECT_EQ( DIA_FAILED, unsetInterface<ITestInterface_IM>( nullptr ) );
   MockInterfaceManager::preventSingletonCreation = false;
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, interfaceManager_unsetInterface_INVALID_POINTER )
{
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_TestObj->unsetInterface<ITestInterface_IM>( nullptr ) );
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, interfaceManager_unsetInterface_INTERFACE_ID_MISMATCH )
{
   ITestInterface_IM testInterface;

   ITestInterface_IM::createInterfaceMismatch();
   EXPECT_EQ( DIA_E_INTERFACE_ID_MISMATCH, m_TestObj->unsetInterface<ITestInterface_IM>( &testInterface ) );
   ITestInterface_IM::resetInterfaceMismatch();
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, setInterfaceListener_DIA_FAILED )
{
   MockInterfaceManager::preventSingletonCreation = true;
   EXPECT_EQ( DIA_FAILED, setInterfaceListener<ITestInterface_IM>( nullptr ) );
   MockInterfaceManager::preventSingletonCreation = false;
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, unsetInterfaceListener_DIA_FAILED )
{
   MockInterfaceManager::preventSingletonCreation = true;
   EXPECT_EQ( DIA_FAILED, unsetInterfaceListener<ITestInterface_IM>( nullptr ) );
   MockInterfaceManager::preventSingletonCreation = false;
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, queryInterface_INVALID_POINTER )
{
   EXPECT_EQ( DIA_E_INVALID_POINTER, queryInterface<ITestInterface_IM>( nullptr ) );
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, interfaceManager_queryListener_INVALID_POINTER )
{
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_TestObj->queryListener<ITestListener_IM>( nullptr ) );
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, interfaceManager_setInterfaceListener_INVALID_POINTER )
{
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_TestObj->setInterfaceListener<ITestListener_IM>( nullptr ) );
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, interfaceManager_setInterfaceListener_INTERFACE_ID_MISMATCH )
{
   ITestListener_IM testListener;

   ITestListener_IM::createInterfaceMismatch();
   EXPECT_EQ( DIA_E_INTERFACE_ID_MISMATCH, m_TestObj->setInterfaceListener<ITestListener_IM>( &testListener ) );
   ITestListener_IM::resetInterfaceMismatch();
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, interfaceManager_setInterfaceListener_NotifierIsNullptr )
{
   ITestListener_IM testListener;

   m_TestObj->setInterfaceListener<ITestListener_IM>( &testListener );
   MockInterfaceManager* mockInterfaceManager { (MockInterfaceManager*) m_TestObj };

   std::pair<IID, UID> tmpPair { testListener.getUID(), 0U };

   EXPECT_EQ( DIA_SUCCESS, mockInterfaceManager->setNotifierRepEntryToNullptr( tmpPair ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->unsetInterfaceListener<ITestListener_IM>( &testListener ) );
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, interfaceManager_unsetInterfaceListener_INVALID_POINTER )
{
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_TestObj->unsetInterfaceListener<ITestListener_IM>( nullptr ) );
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, interfaceManager_unsetInterfaceListener_INTERFACE_ID_MISMATCH )
{
   ITestListener_IM testListener;

   ITestListener_IM::createInterfaceMismatch();
   EXPECT_EQ( DIA_E_INTERFACE_ID_MISMATCH, m_TestObj->unsetInterfaceListener<ITestListener_IM>( &testListener ) );
   ITestListener_IM::resetInterfaceMismatch();
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, interfaceManager_setInterfaceNotifier_1_INVALID_POINTER )
{
   auto const ret = m_TestObj->setInterfaceNotifier<ITestListener_IM, TestNotifier_IM>( nullptr );

   EXPECT_EQ( DIA_E_INVALID_POINTER, ret );
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, interfaceManager_setInterfaceNotifier_1_INTERFACE_ID_MISMATCH )
{
   TestNotifier_IM testNotifier;

   TestNotifier_IM::createInterfaceMismatch();
   auto const ret = m_TestObj->setInterfaceNotifier<ITestListener_IM, TestNotifier_IM>( &testNotifier );

   EXPECT_EQ( DIA_E_INTERFACE_ID_MISMATCH, ret );
   TestNotifier_IM::resetInterfaceMismatch();
}


// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, interfaceManager_setInterfaceNotifier_1_calledtwice )
{
   // the notifiers will be created with new. In case of successful call of setInterfaceNotifier
   // the responsibility for the memory is taken over by InterfaceManager.
   // Therefore no call of 'delete' is necessary here.

   TestNotifier_IM* testNotifier = new TestNotifier_IM;
   auto             ret          = m_TestObj->setInterfaceNotifier<ITestListener_IM, TestNotifier_IM>( testNotifier );

   EXPECT_EQ( DIA_SUCCESS, ret );
   TestNotifier_IM* testNotifier2 = new TestNotifier_IM;

   ret = m_TestObj->setInterfaceNotifier<ITestListener_IM, TestNotifier_IM>( testNotifier2 );
   EXPECT_EQ( DIA_SUCCESS, ret );
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, interfaceManager_setInterfaceNotifier_2_INVALID_POINTER )
{
   auto const ret = m_TestObj->setInterfaceNotifier<ITestListener_IM, TestNotifier_IM>( nullptr, nullptr );

   EXPECT_EQ( DIA_E_INVALID_POINTER, ret );
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, interfaceManager_setInterfaceNotifier_2_INTERFACE_ID_MISMATCH )
{
   TestNotifier_IM testNotifier;

   TestNotifier_IM::createInterfaceMismatch();
   auto const ret = m_TestObj->setInterfaceNotifier<ITestListener_IM, TestNotifier_IM>( nullptr, &testNotifier );

   EXPECT_EQ( DIA_E_INTERFACE_ID_MISMATCH, ret );
   TestNotifier_IM::resetInterfaceMismatch();
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, interfaceManager_unsetInterfaceNotifier_1_INVALID_POINTER )
{
   auto const ret = m_TestObj->unsetInterfaceNotifier<ITestListener_IM, TestNotifier_IM>( nullptr );

   EXPECT_EQ( DIA_E_INVALID_POINTER, ret );
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, interfaceManager_unsetInterfaceNotifier_1_INTERFACE_ID_MISMATCH )
{
   TestNotifier_IM testNotifier;

   TestNotifier_IM::createInterfaceMismatch();
   auto const ret = m_TestObj->unsetInterfaceNotifier<ITestListener_IM, TestNotifier_IM>( &testNotifier );

   EXPECT_EQ( DIA_E_INTERFACE_ID_MISMATCH, ret );
   TestNotifier_IM::resetInterfaceMismatch();
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, interfaceManager_assignInterfaceAndNotifier_INVALID_POINTER )
{
   auto const ret = assignInterfaceAndNotifier<ITestInterface_IM, ITestListener_IM, TestNotifier_IM>( nullptr );

   EXPECT_EQ( DIA_E_INVALID_POINTER, ret );
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, interfaceManager_assignInterfaceAndNotifier_setInterfaceError )
{
   ITestInterface_IM testInterface;

   ITestInterface_IM::createInterfaceMismatch();
   auto const ret = assignInterfaceAndNotifier<ITestInterface_IM, ITestListener_IM, TestNotifier_IM>( &testInterface );

   EXPECT_EQ( DIA_E_INTERFACE_ID_MISMATCH, ret );
   ITestInterface_IM::resetInterfaceMismatch();
}

// ------------------------------------------------------------------

TEST_F( UTInterfaceManager, assignNotifier_setInterfaceNotifierError )
{
   ITestListener_IM::createInterfaceMismatch();
   auto ret = assignNotifier<ITestListener_IM, TestNotifier_IM>();

   EXPECT_EQ( DIA_E_INTERFACE_ID_MISMATCH, ret );

   ITestListener_IM::resetInterfaceMismatch();
   releaseInstanceOfInterfaceManager();
}

} // namespace ukernel

} // namespace dia
