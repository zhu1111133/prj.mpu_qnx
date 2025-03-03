/*!
 * \file
 *
 * \brief      UT for ApplicationStateManagementAdapterDefault Class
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

#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

#include <dia_ApplicationStateManagementAdapterDefault.h>

#include <dia_MockApplicationStateManager.h>
#include <dia_MockMicroCore.h>
#include <dia_MockFactory.h>

using namespace ::testing;

namespace dia {

namespace ukernel {

class UTApplicationStateManagementAdapterDefault
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<ukernel::ApplicationStateManagementAdapterDefault> m_TestObj { nullptr };
   ukernel::MicroCore*                                                m_pMicroCore { nullptr };

   bool m_OriginalSettingOf_MicroCore_useMockSingleton { false };
   bool m_OriginalSettingOf_MicroCore_preventSingletonCreation { false };

   bool m_OriginalSettingOf_AppStateManager_useMockSingleton { false };
   bool m_OriginalSettingOf_AppStateManager_preventSingletonCreation { false };
};

// ------------------------------------------------------------------

void UTApplicationStateManagementAdapterDefault::SetUp()
{
   // save original settings
   m_OriginalSettingOf_AppStateManager_useMockSingleton         = MockApplicationStateManager::useMockSingleton;
   m_OriginalSettingOf_AppStateManager_preventSingletonCreation = MockApplicationStateManager::preventSingletonCreation;
   m_OriginalSettingOf_MicroCore_useMockSingleton               = MockMicroCore::useMockSingleton;
   m_OriginalSettingOf_MicroCore_preventSingletonCreation       = MockMicroCore::preventSingletonCreation;

   // set own configuration
   MockApplicationStateManager::useMockSingleton         = true; // use Mock of ApplicationStateManager per default
   MockApplicationStateManager::preventSingletonCreation = false;
   MockMicroCore::useMockSingleton                       = true; // use Mock of MicroCore per default
   MockMicroCore::preventSingletonCreation               = false;

   m_TestObj = std::make_shared<ukernel::ApplicationStateManagementAdapterDefault>();
   ASSERT_NE( nullptr, m_TestObj );

   Factory* l_pFactory = getInstanceOfFactory();

   ASSERT_NE( nullptr, l_pFactory );

   m_pMicroCore = createInstanceOfMicroCore( *l_pFactory );
   ASSERT_NE( nullptr, m_pMicroCore );
}

// ------------------------------------------------------------------

void UTApplicationStateManagementAdapterDefault::TearDown()
{
   // cleanup ApplicationStateManager and restore original function pointers
   releaseInstanceOfApplicationStateManager();
   // restore original settings
   MockApplicationStateManager::useMockSingleton         = m_OriginalSettingOf_AppStateManager_useMockSingleton;
   MockApplicationStateManager::preventSingletonCreation = m_OriginalSettingOf_AppStateManager_preventSingletonCreation;

   // cleanup MockMicroCore and restore original function pointers
   releaseInstanceOfMicroCore();
   releaseInstanceOfFactory();

   // restore original settings
   MockMicroCore::useMockSingleton         = m_OriginalSettingOf_MicroCore_useMockSingleton;
   MockMicroCore::preventSingletonCreation = m_OriginalSettingOf_MicroCore_preventSingletonCreation;
}

/// Description:
///    Test onRunningStateEntered() good case
///
/// Expected result:
///    no crash
TEST_F( UTApplicationStateManagementAdapterDefault, onRunningStateEntered_OK )
{
   m_TestObj->onRunningStateEntered();
}

/// Description:
///    Test makeApplicationStates() good case
///
/// Expected result:
///    2 elements created
TEST_F( UTApplicationStateManagementAdapterDefault, makeApplicationStates_OK )
{
   std::unique_ptr<std::map<UID, std::shared_ptr<ukernel::ApplicationState>>> l_pMap = m_TestObj->makeApplicationStates();

   ASSERT_NE( nullptr, l_pMap );
   ASSERT_EQ( 2u, l_pMap->size() );
}

/// Description:
///    Test start() bad case, pKernel is nullptr
///
/// Expected result:
///    no crash, DIA_FAILED
TEST_F( UTApplicationStateManagementAdapterDefault, start_NOK_pKernelIsNullptr )
{
   MockMicroCore::preventSingletonCreation = true; // returns nullptr on getInstanceOfMicroCore

   EXPECT_EQ( DIA_FAILED, m_TestObj->start() );
}

/// Description:
///    Test start() bad case, pApplicationStateManager is nullptr
///
/// Expected result:
///    no crash, DIA_FAILED
TEST_F( UTApplicationStateManagementAdapterDefault, start_NOK_NoInstanceOfApplicationStateManager )
{
   EXPECT_CALL( (MockMicroCore&) *m_pMicroCore, postEvent( An<std::shared_ptr<Event>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   MockApplicationStateManager::preventSingletonCreation = true; // simulate that ApplicationStateManager is not available

   EXPECT_EQ( DIA_FAILED, m_TestObj->start() );
}

/// Description:
///    Test start() good case
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTApplicationStateManagementAdapterDefault, start_OK )
{
   EXPECT_CALL( (MockMicroCore&) *m_pMicroCore, postEvent( An<std::shared_ptr<Event>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   MockApplicationStateManager* pApplicationStateManagerMock = (MockApplicationStateManager*) getInstanceOfApplicationStateManager();

   ASSERT_NE( nullptr, pApplicationStateManagerMock );
   EXPECT_CALL( *pApplicationStateManagerMock, requestApplicationStateChange( "Running" ) ).WillRepeatedly( Return( DIA_SUCCESS ) );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->start() );
}

/// Description:
///    Test stop() good case
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTApplicationStateManagementAdapterDefault, stop_NOK )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->stop() );
}

/// Description:
///    Test handleSignal(SIGTERM) good case
///
/// Expected result:
///    Expect call of requestApplicationStateChange("Shutdown")
TEST_F( UTApplicationStateManagementAdapterDefault, handleSignal_SIGTERM )
{
   MockApplicationStateManager* pApplicationStateManagerMock = (MockApplicationStateManager*) getInstanceOfApplicationStateManager();

   ASSERT_NE( nullptr, pApplicationStateManagerMock );
   EXPECT_CALL( *pApplicationStateManagerMock, requestApplicationStateChange( "Shutdown" ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   m_TestObj->handleSignal( SIGTERM );
   releaseInstanceOfApplicationStateManager();
}

/// Description:
///    Test handleSignal(SIGSTOP) good case
///
/// Expected result:
///    no crash
TEST_F( UTApplicationStateManagementAdapterDefault, handleSignal_OtherThan_SIGTERM )
{
   m_TestObj->handleSignal( SIGSTOP );
}

/// Description:
///    Test handleSignal(SIGHUP) good case
///
/// Expected result:
///    no crash
TEST_F( UTApplicationStateManagementAdapterDefault, handleSignal_SIGHUP )
{
   m_TestObj->handleSignal( SIGHUP );
}

/// Description:
///    Test handleSignal(SIGTERM) bad case, pApplicationStateManager is nullptr
///
/// Expected result:
///    no crash
TEST_F( UTApplicationStateManagementAdapterDefault, handleSignal_ApplicationStateManagerReturnsNullPointer )
{
   MockApplicationStateManager::preventSingletonCreation = true; // simulate that ApplicationStateManager is not available

   // expect error trace: "pStateManager is nullptr"
   m_TestObj->handleSignal( SIGTERM );
}

/// Description:
///    Test onShutdownStateEntered() bad case, pKernel is nullptr
///
/// Expected result:
///    no crash
TEST_F( UTApplicationStateManagementAdapterDefault, onShutdownStateEntered_pKernelIsNullptr )
{
   MockMicroCore::preventSingletonCreation = true; // returns nullptr on getInstanceOfMicroCore

   // expect (manually) warning "pKernel is a nullptr."
   m_TestObj->onShutdownStateEntered();
}

/// Description:
///    Test onShutdownStateEntered() good case
///
/// Expected result:
///    expect call of postEvent
TEST_F( UTApplicationStateManagementAdapterDefault, onShutdownStateEntered )
{
   EXPECT_CALL( (MockMicroCore&) *m_pMicroCore, postEvent( An<std::shared_ptr<Event>&>() ) ).WillRepeatedly( Return( DIA_SUCCESS ) );
   m_TestObj->onShutdownStateEntered();
}

} // namespace ukernel

} // namespace dia
