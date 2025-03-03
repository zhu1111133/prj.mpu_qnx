/*!
 * \file
 *
 * \brief      UT for AdapterManager Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2020-2021 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

#include <dia_ApplicationStateManager.h>
#include <dia_ApplicationStateManagementAdapterDefault.h>

#include <dia_MockMicroCore.h>
#include <dia_MockFactory.h>

namespace dia {

namespace ukernel {

class TestApplicationStateManager
   : public ApplicationStateManager
{
public:
   TestApplicationStateManager()
   {
      m_appStateRepo_up = std::make_unique<std::map<UID, std::shared_ptr<ukernel::ApplicationState>>>();
      auto stateRunning_sp = std::make_shared<ukernel::ApplicationState>( "Running" );

      DIA_TR_INF( "##### CREATING STATE \"Running\" (UID: 0x%08x) #####", stateRunning_sp->getUID() );

      ( *m_appStateRepo_up )[stateRunning_sp->getUID()] = stateRunning_sp;
      stateRunning_sp->setStateReachedAction( nullptr );
      m_UidStateRunning = stateRunning_sp->getUID();

      auto stateShutdown_sp = std::make_shared<ukernel::ApplicationState>( "Shutdown" );

      DIA_TR_INF( "##### CREATING STATE \"Shutdown\" (UID: 0x%08x) #####", stateShutdown_sp->getUID() );

      ( *m_appStateRepo_up )[stateShutdown_sp->getUID()] = stateShutdown_sp;
      stateShutdown_sp->setStateReachedAction( nullptr );
      m_UidStateShutdown = stateShutdown_sp->getUID();
   }

   virtual ~TestApplicationStateManager() noexcept
   {
   }

   void resetCurrentState()
   {
      m_currentState_sp = nullptr;
   }

   void resetAppManagementAdapter()
   {
      s_appManagementAdapter_up = nullptr;
   }

   UID m_UidStateRunning { 0u };
   UID m_UidStateShutdown { 0u };
};

// ------------------------------------------------------------------

class UTApplicationStateManager
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   void initializeAdapter();

   ApplicationStateManager*                     m_testObject_p { nullptr };
   std::shared_ptr<TestApplicationStateManager> m_testApplicationStateManager_sp;
   ukernel::MicroCore*                          m_microCore_p { nullptr };

   bool m_originalSettingOf_MicroCore_useMockSingleton { false };
   bool m_originalSettingOf_MicroCore_preventSingletonCreation { false };
};

// ------------------------------------------------------------------

void UTApplicationStateManager::initializeAdapter()
{
   auto testAdapter_up { std::make_unique<ukernel::ApplicationStateManagementAdapterDefault>() };

   ASSERT_NE( nullptr, testAdapter_up );
   m_testObject_p->setAdapter( std::move( testAdapter_up ) );
}

void UTApplicationStateManager::SetUp()
{
   // save original settings
   m_originalSettingOf_MicroCore_useMockSingleton         = MockMicroCore::useMockSingleton;
   m_originalSettingOf_MicroCore_preventSingletonCreation = MockMicroCore::preventSingletonCreation;

   // set own configuration
   MockMicroCore::useMockSingleton         = true;
   MockMicroCore::preventSingletonCreation = false;

   Factory* factory_p = getInstanceOfFactory();

   ASSERT_NE( nullptr, factory_p );

   m_microCore_p = createInstanceOfMicroCore( *factory_p );
   ASSERT_NE( nullptr, m_microCore_p );

   m_testObject_p = getInstanceOfApplicationStateManager();
   ASSERT_NE( nullptr, m_testObject_p );

   m_testApplicationStateManager_sp = std::make_shared<TestApplicationStateManager>();
}

// ------------------------------------------------------------------

void UTApplicationStateManager::TearDown()
{
   releaseInstanceOfApplicationStateManager();

   // cleanup MockMicroCore and restore original function pointers
   releaseInstanceOfMicroCore();
   releaseInstanceOfFactory();

   // restore original settings
   MockMicroCore::useMockSingleton         = m_originalSettingOf_MicroCore_useMockSingleton;
   MockMicroCore::preventSingletonCreation = m_originalSettingOf_MicroCore_preventSingletonCreation;

   m_testApplicationStateManager_sp = nullptr;
}

/// Description:
///    Test getCurrentApplicationState() good case
///
/// Expected result:
///    nullptr
TEST_F( UTApplicationStateManager, getCurrentApplicationState_OK )
{
   EXPECT_EQ( nullptr, m_testObject_p->getCurrentApplicationState() );
}

/// Description:
///    Test getRequestedApplicationState() good case
///
/// Expected result:
///    nullptr
TEST_F( UTApplicationStateManager, getRequestedApplicationState_OK )
{
   EXPECT_EQ( nullptr, m_testObject_p->getRequestedApplicationState() );
}

/// Description:
///    Test setAdapter() good case
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTApplicationStateManager, setAdapter_OK )
{
   std::unique_ptr<ApplicationStateManagementAdapter> testAdapter_up = std::make_unique<ukernel::ApplicationStateManagementAdapterDefault>();

   ASSERT_NE( nullptr, testAdapter_up );
   EXPECT_EQ( DIA_SUCCESS, m_testObject_p->setAdapter( std::move( testAdapter_up ) ) );
}

/// Description:
///    Test setAdapter() bad case, pAppManagementAdapter is nullptr
///
/// Expected result:
///    no crash
TEST_F( UTApplicationStateManager, setAdapter_NOK_s_appManagementAdapter_upIsNullptr )
{
   m_testObject_p->setAdapter( nullptr );
}

/// Description:
///    Test start() bad case, pAppManagementAdapter is nullptr
///
/// Expected result:
///    no crash
TEST_F( UTApplicationStateManager, start_NOK_s_appManagementAdapter_upIsNullptr )
{
   m_testApplicationStateManager_sp->resetAppManagementAdapter();
   m_testApplicationStateManager_sp->start();
}

/// Description:
///    Test start() good case
///
/// Expected result:
///    no crash
TEST_F( UTApplicationStateManager, start_OK )
{
   initializeAdapter();
   m_testObject_p->start();
}

/// Description:
///    Test stop() good case
///
/// Expected result:
///    no crash
TEST_F( UTApplicationStateManager, stop_OK )
{
   initializeAdapter();
   m_testObject_p->stop();
}

/// Description:
///    Test stop() bad case, pAppManagementAdapter is nullptr
///
/// Expected result:
///    no crash
TEST_F( UTApplicationStateManager, stop_NOK_s_appManagementAdapter_upIsNullptr )
{
   m_testApplicationStateManager_sp->resetAppManagementAdapter();
   m_testApplicationStateManager_sp->stop();
}

/// Description:
///    Test onApplicationStateEnteringFailed() bad case, m_requestedState_spIsNullptr is nullptr
///
/// Expected result:
///    no crash
TEST_F( UTApplicationStateManager, onApplicationStateEnteringFailed_NOK_m_requestedState_spIsNullptr )
{
   UID                               l_stateUID { getHashCodeFromString( "InvalidUID" ) };
   std::shared_ptr<ApplicationState> l_pAppState { nullptr };

   EXPECT_EQ( DIA_FAILED, m_testApplicationStateManager_sp->queryApplicationState( l_stateUID, l_pAppState ) );

   UID        l_DummyUID { 0u };
   tDiaResult l_DummyDiaResult { DIA_FAILED };

   m_testApplicationStateManager_sp->onApplicationStateEnteringFailed( l_DummyUID, l_DummyDiaResult );
}

/// Description:
///    Test onApplicationStateEnteringFailed() good case
///
/// Expected result:
///    no crash
TEST_F( UTApplicationStateManager, onApplicationStateEnteringFailed_OK )
{
   EXPECT_CALL( (MockMicroCore&) *m_microCore_p, postEvent( An<std::shared_ptr<Event>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_testApplicationStateManager_sp->requestApplicationStateChange( "Running" ) );

   UID l_stateUID { getHashCodeFromString( "Running" ) };

   tDiaResult l_Result { DIA_SUCCESS };

   m_testApplicationStateManager_sp->onApplicationStateEnteringFailed( l_stateUID, l_Result );
}

/// Description:
///    Test onApplicationStateEnteringFailed() bad case, pKernel is nullptr
///
/// Expected result:
///    no crash
TEST_F( UTApplicationStateManager, onApplicationStateEnteringFailed_NOK_pKernelIsNullptr )
{
   MockMicroCore::preventSingletonCreation = true; // returns nullptr when requesting MicroCore

   UID        l_stateUID { getHashCodeFromString( "Running" ) };
   tDiaResult l_Result { DIA_SUCCESS };

   m_testApplicationStateManager_sp->onApplicationStateEnteringFailed( l_stateUID, l_Result );
}

/// Description:
///    Test queryApplicationState() good case
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTApplicationStateManager, queryApplicationState_OK )
{
   UID                               l_stateUID { m_testApplicationStateManager_sp->m_UidStateRunning };
   std::shared_ptr<ApplicationState> l_pAppState { nullptr };

   EXPECT_EQ( DIA_SUCCESS, m_testApplicationStateManager_sp->queryApplicationState( l_stateUID, l_pAppState ) );
}

/// Description:
///    Test queryApplicationState() bad case, invalid UID
///
/// Expected result:
///    DIA_FAILED
TEST_F( UTApplicationStateManager, queryApplicationState_NOK )
{
   UID                               l_stateUID { getHashCodeFromString( "InvalidUID" ) };
   std::shared_ptr<ApplicationState> l_pAppState { nullptr };

   EXPECT_EQ( DIA_FAILED, m_testApplicationStateManager_sp->queryApplicationState( l_stateUID, l_pAppState ) );
}

/// Description:
///    Test onApplicationStateExited() bad case, m_currentState_sp is nullptr
///
/// Expected result:
///    call of postEvent
TEST_F( UTApplicationStateManager, onApplicationStateExited_NOK_m_currentState_spIsNullptr )
{
   UID l_DummyUID { 0u };

   EXPECT_CALL( (MockMicroCore&) *m_microCore_p, postEvent( An<std::shared_ptr<Event>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   m_testApplicationStateManager_sp->onApplicationStateExited( l_DummyUID );
}

/// Description:
///    Test onApplicationStateExited() good case
///
/// Expected result:
///    call of postEvent
TEST_F( UTApplicationStateManager, onApplicationStateExited_OK )
{
   EXPECT_CALL( (MockMicroCore&) *m_microCore_p, postEvent( An<std::shared_ptr<Event>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_testApplicationStateManager_sp->requestApplicationStateChange( "Running" ) );

   UID l_DummyUID { 0u };

   m_testApplicationStateManager_sp->onApplicationStateEntered( l_DummyUID );

   m_testApplicationStateManager_sp->onApplicationStateExited( l_DummyUID );
}

/// Description:
///    Test requestApplicationStateChange() good bad case
///
/// Expected result:
///    call of posteEvent, DIA_SUCCESS
TEST_F( UTApplicationStateManager, requestApplicationStateChange_OK )
{
   EXPECT_CALL( (MockMicroCore&) *m_microCore_p, postEvent( An<std::shared_ptr<Event>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_testApplicationStateManager_sp->requestApplicationStateChange( "Running" ) );
}

/// Description:
///    Test onApplicationStateExitingFailed() good case
///
/// Expected result:
///    call of postEvent
TEST_F( UTApplicationStateManager, onApplicationStateExitingFailed_OK )
{
   EXPECT_CALL( (MockMicroCore&) *m_microCore_p, postEvent( An<std::shared_ptr<Event>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_testApplicationStateManager_sp->requestApplicationStateChange( "Running" ) );

   UID l_DummyUID { 0u };

   m_testApplicationStateManager_sp->onApplicationStateEntered( l_DummyUID );

   tDiaResult l_DummyDiaResult { DIA_SUCCESS };

   EXPECT_CALL( (MockMicroCore&) *m_microCore_p, postEvent( An<std::shared_ptr<Event>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   m_testApplicationStateManager_sp->onApplicationStateExitingFailed( l_DummyUID, l_DummyDiaResult );
}

/// Description:
///    Test onApplicationStateExitingFailed() bad case, pCurrentState is nullptr
///
/// Expected result:
///    no crash
TEST_F( UTApplicationStateManager, onApplicationStateExitingFailed_NOK_pCurrentStateIsNullptr )
{
   UID        l_DummyUID { 0u };
   tDiaResult l_DummyDiaResult { DIA_SUCCESS };

   m_testApplicationStateManager_sp->resetCurrentState();
   m_testApplicationStateManager_sp->onApplicationStateExitingFailed( l_DummyUID, l_DummyDiaResult );
}

/// Description:
///    Test requestApplicationStateChange() bad case, pKernel is nullptr
///
/// Expected result:
///    DIA_FAILED
TEST_F( UTApplicationStateManager, requestApplicationStateChange_NOK_pKernelIsNullptr )
{
   MockMicroCore::preventSingletonCreation = true; // returns nullptr on getInstanceOfMicroCore

   EXPECT_EQ( DIA_FAILED, m_testApplicationStateManager_sp->requestApplicationStateChange( "Running" ) );
}

/// Description:
///    Test requestApplicationStateChange() bad case, m_requestedState_sp is nullptr
///
/// Expected result:
///    DIA_FAILED
TEST_F( UTApplicationStateManager, requestApplicationStateChange_NOK_m_requestedState_spIsNullptr )
{
   EXPECT_EQ( DIA_FAILED, m_testApplicationStateManager_sp->requestApplicationStateChange( "InvalidState" ) );
}

/// Description:
///    Test onApplicationStateChanged() good case
///
/// Expected result:
///    no crash
TEST_F( UTApplicationStateManager, onApplicationStateChanged )
{
   UID        l_DummyUID { 0u };
   tDiaResult l_DummyDiaResult { DIA_SUCCESS };

   // nothing to test because method is empty
   m_testObject_p->onApplicationStateChanged( l_DummyUID, l_DummyDiaResult );
}

/// Description:
///    Test onApplicationStateChangeFailure() good case
///
/// Expected result:
///    no crash
TEST_F( UTApplicationStateManager, onApplicationStateChangeFailure )
{
   UID        l_DummyUID { 0u };
   tDiaResult l_DummyDiaResult { DIA_SUCCESS };

   // nothing to test because method is empty
   m_testObject_p->onApplicationStateChangeFailure( l_DummyUID, l_DummyDiaResult );
}

} // namespace ukernel

} // namespace dia
