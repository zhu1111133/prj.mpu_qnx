/*!
 * \file
 *
 * \brief      UT for Manager Class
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
#include <dia_MockInitialize_ukernel.h>
#include <dia_MockApplicationStateManager.h>
#include <dia_MockFactory.h>
#include "dia_MockPluginManager.h"
#include "dia_MockThreadMonitor.h"
#define protected   public
#include "dia_MicroCore.h"
#undef protected
#include <dia_ApplicationStateManagementAdapterDefault.h>
#include <dia_FileDir.h>
#include <dia_File.h>
#include "dia_MockContextManager.h"
#include "dia_AdapterManager.h"
#include <dia_MockConfigurationManager.h>
#include <dia_utilities.h>


// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

// C++ standard library headers
#include <chrono>
#include <thread>

namespace dia {

namespace ukernel {

/**
 * own (Mock-) class to allow e.g. initializing mpPluginManager without calling the 'official' setup() method of MicroCore
 * because of too many dependencies.
 */
class MyMicroCore
   : public MicroCore
{
public:
   MyMicroCore( Factory& f_factory )
      : MicroCore( f_factory )
   {
   }

   virtual ~MyMicroCore()
   {
   }

   void initPluginManager()
   {
      mpPluginManager = getInstanceOfPluginManager();
   }

   void initAdapterManager()
   {
      mpAdapterManager = getInstanceOfAdapterManager();
   }

   void initAppStateManager()
   {
      m_pAppStateManager = getInstanceOfApplicationStateManager();
   }

   void vFsmActivatePlugins( void* pArg ) override
   {
      MicroCore::vFsmActivatePlugins( pArg );
      MicroCore::vFsmContextManagerRunActivate( pArg );
   }

   void vFsmEnterRequestedState( void* pArg ) override
   {
      MicroCore::vFsmEnterRequestedState( pArg );
   }

   void vFsmHandleError( void* pArg ) override
   {
      MicroCore::vFsmHandleError( pArg );
   }

   void vFsmHandleEvent( void* pArg ) override
   {
      MicroCore::vFsmHandleEvent( pArg );
   }

   void vFsmInitialized( void* pArg ) override
   {
      MicroCore::vFsmInitialized( pArg );
   }

   void vFsmInstallPlugins( void* pArg ) override
   {
      MicroCore::vFsmInstallPlugins( pArg );
      MicroCore::vFsmContextManagerRunInstall( pArg );
   }

   void vFsmLeaveActiveState( void* pArg ) override
   {
      MicroCore::vFsmLeaveActiveState( pArg );
   }

   void vFsmLoadPlugins( void* pArg ) override
   {
      MicroCore::vFsmLoadPlugins( pArg );
   }

   void vFsmPrepareRestart( void* pArg ) override
   {
      MicroCore::vFsmPrepareRestart( pArg );
   }

   void vFsmResolvePluginDependencies( void* pArg ) override
   {
      MicroCore::vFsmResolvePluginDependencies( pArg );
   }

   void vFsmRequestedStateEntered( void* pArg ) override
   {
      MicroCore::vFsmRequestedStateEntered( pArg );
   }

   void vFsmShutdown( void* pArg ) override
   {
      MicroCore::vFsmShutdown( pArg );
   }

   void vFsmDeactivateContextManager( void* pArg ) override
   {
      MicroCore::vFsmDeactivateContextManager( pArg );
   }

   void vFsmDeinstallContextManager( void* pArg ) override
   {
      MicroCore::vFsmDeinstallContextManager( pArg );
   }

   void vFsmDeactivatePlugins( void* pArg ) override
   {
      MicroCore::vFsmDeactivatePlugins( pArg );
   }

   void vFsmDeinstallPlugins( void* pArg ) override
   {
      MicroCore::vFsmDeinstallPlugins( pArg );
   }

   void vFsmStopApplicationStateManager( void* pArg ) override
   {
      MicroCore::vFsmStopApplicationStateManager( pArg );
   }

   void vFsmStartInitializing( void* pArg ) override
   {
      MicroCore::vFsmStartInitializing( pArg );
   }

   void vFsmTerminate( void* pArg ) override
   {
      MicroCore::vFsmTerminate( pArg );
   }

   void vFsmValidatePlugins( void* pArg ) override
   {
      MicroCore::vFsmValidatePlugins( pArg );
   }

   void vFsmValidateRequestedState( void* pArg ) override
   {
      MicroCore::vFsmValidateRequestedState( pArg );
   }

   dia_uCoreFSM::Fsm* getFsm()
   {
      return m_pFSM;
   }

   void setFsm( dia_uCoreFSM::Fsm* f_fsm_p )
   {
      m_pFSM = f_fsm_p;
   }

   tDiaResult setup() override
   {
      return MicroCore::setup();
   }

private:
};

MicroCore* createInstanceOfMyMicroCore( Factory& f_Factory )
{
   DIA_TR_SCOPE();

   if( nullptr == MicroCore::mpInstance )
   {
      MicroCore::mpInstance = new MyMicroCore( f_Factory );
   }

   return MicroCore::mpInstance;
}

MicroCore* getInstanceOfMyMicroCore()
{
   DIA_TR_SCOPE();

   return MyMicroCore::getInstance();
}

void releaseInstanceOfMyMicroCore()
{
   DIA_TR_SCOPE();
   MyMicroCore::deleteInstance();
   MicroCore::deleteInstance();
}

class UTMicroCore
   : public ::testing::Test
{
public:
   std::shared_ptr<ApplicationState> getFakedRequestedApplicationState()
   {
      return std::make_shared<ApplicationState>( "RequestedState" );
   }

   std::shared_ptr<ApplicationState> getFakedCurrentApplicationState()
   {
      return std::make_shared<ApplicationState>( "CurrentState" );
   }

protected:
   void SetUp() override;
   void TearDown() override;

   MyMicroCore* m_TestObj { nullptr };
   MockFactory* m_factory_p { nullptr };
   bool         useMockSingletonForFactory { false };
   bool         preventSingletonCreationForFactory { false };
};

class UTMicroCoreStatic
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
      MicroCore::mConfigFilePathAvailable = false;
      MicroCore::mConfigFilePath          = "";

      MockContextManager::useMockSingleton         = false;
      MockContextManager::preventSingletonCreation = false;
   }

   void TearDown() override
   {
      {
         char* argv[] { const_cast<char*>( "-logmode" ), const_cast<char*>( "on" ), nullptr };
         int   argc { sizeof( argv ) / sizeof( char* ) - 1 };

         EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
         EXPECT_TRUE( Logger::isActive() );
      }
      {
         char* argv[] { const_cast<char*>( "-loglevel" ), const_cast<char*>( "debug" ), nullptr };
         int   argc { sizeof( argv ) / sizeof( char* ) - 1 };

         EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
         EXPECT_TRUE( Logger::isActive() );
      }

      MockContextManager::useMockSingleton         = false;
      MockContextManager::preventSingletonCreation = false;
   };
};

// ----------------------------------------------------------------------------

void UTMicroCore::SetUp()
{
   resetSingletons();
   releaseInstanceOfFactory();
   useMockSingletonForFactory         = MockFactory::s_settings.m_useMockSingleton;
   preventSingletonCreationForFactory = MockFactory::s_settings.m_preventSingletonCreation;

   MockFactory::s_settings.m_useMockSingleton = true;
   m_factory_p                                = (ukernel::MockFactory*) getInstanceOfFactory();

   ASSERT_NE( nullptr, m_factory_p );

   m_TestObj = (MyMicroCore*) createInstanceOfMyMicroCore( *m_factory_p );
   ASSERT_NE( nullptr, m_TestObj );

   // uCore needs some time to startup, otherwise a fast shutdown will cause errors
   std::this_thread::sleep_for( std::chrono::milliseconds( 200 ) );
}

// ----------------------------------------------------------------------------

void UTMicroCore::TearDown()
{
   m_TestObj = nullptr;

   releaseInstanceOfMyMicroCore();

   releaseInstanceOfFactory();
   MockFactory::s_settings.m_useMockSingleton         = useMockSingletonForFactory;
   MockFactory::s_settings.m_preventSingletonCreation = preventSingletonCreationForFactory;
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, vFsmHandleError )
{
   m_TestObj->vFsmHandleError( nullptr );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, vFsmHandleEvent )
{
   m_TestObj->vFsmHandleEvent( nullptr );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, vFsmInitialized )
{
   m_TestObj->vFsmInitialized( nullptr );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, vFsmPrepareRestart )
{
   m_TestObj->vFsmPrepareRestart( nullptr );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, vFsmTerminate )
{
   m_TestObj->vFsmTerminate( nullptr );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, createInstance_deleteInstance )
{
   MicroCore::createInstance( *getInstanceOfFactory() );
   MicroCore::deleteInstance();
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, createInstance_deleteInstance_withNullptrContextManager )
{
   MockContextManager::preventSingletonCreation = true;
   MicroCore::createInstance( *getInstanceOfFactory() );
   MicroCore::deleteInstance();
   MockContextManager::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, getName )
{
   EXPECT_EQ( "MainEventHandler", m_TestObj->getName() );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, test_getFactory )
{
   m_TestObj->getFactory();
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, test_vFsmActivatePlugins_makeEvents_returnDiaFailed )
{
   m_TestObj->initPluginManager();

   EXPECT_CALL( *m_factory_p, makeEvents() ).WillOnce( Return( DIA_FAILED ) );
   EXPECT_CALL( *m_factory_p, makeServiceHandlers() ).WillRepeatedly( Return( DIA_SUCCESS ) );
   m_TestObj->vFsmActivatePlugins( nullptr );
   // second call for coverage with already loaded information
   m_TestObj->vFsmActivatePlugins( nullptr );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, test_vFsmActivatePlugins_makeServiceHandlers_returnDiaSuccess )
{
   m_TestObj->initPluginManager();

   EXPECT_CALL( *m_factory_p, makeServiceHandlers() ).WillRepeatedly( Return( DIA_SUCCESS ) );
   m_TestObj->vFsmActivatePlugins( nullptr );
   m_TestObj->vFsmContextManagerRunActivate( nullptr );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, test_vFsmActivatePlugins_makeServiceHandlers_returnDiaFailed )
{
   m_TestObj->initPluginManager();

   EXPECT_CALL( *m_factory_p, makeServiceHandlers() ).WillRepeatedly( Return( DIA_FAILED ) );
   m_TestObj->vFsmActivatePlugins( nullptr );
   m_TestObj->vFsmContextManagerRunActivate( nullptr );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, test_vFsmActivatePlugins_InvalidPluginManager )
{
   m_TestObj->vFsmActivatePlugins( nullptr );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, test_vFsmActivatePlugins_WithNullptrContextManager )
{
   MockContextManager::preventSingletonCreation = true;

   m_TestObj->initPluginManager();

   m_TestObj->vFsmActivatePlugins( nullptr );
   MockContextManager::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, test_vFsmFunctions_WithNullptrContextManager )
{
   MockContextManager::preventSingletonCreation = true;
   m_TestObj->setup();
   // TODO: Prove why setup leaves before setting m_pAppStateManager
   m_TestObj->vFsmContextManagerRunActivate( nullptr );
   m_TestObj->vFsmResolvePluginDependencies( nullptr );
   m_TestObj->vFsmEnterRequestedState( nullptr );
   m_TestObj->vFsmRequestedStateEntered( nullptr );
   m_TestObj->vFsmValidateRequestedState( nullptr );
   m_TestObj->vFsmInstallPlugins( nullptr );
   m_TestObj->vFsmContextManagerRunInstall( nullptr );
   m_TestObj->vFsmLoadPlugins( nullptr );
   m_TestObj->vFsmLeaveActiveState( nullptr );
   m_TestObj->vFsmDeactivateContextManager( nullptr );
   m_TestObj->vFsmDeinstallContextManager( nullptr );
   MockContextManager::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, test_vFsmFunctions_WithInitPlugins_WithNullptrContextManager )
{
   MockContextManager::preventSingletonCreation = true;
   m_TestObj->setup();

   m_TestObj->initPluginManager();

   m_TestObj->vFsmActivatePlugins( nullptr );

   m_TestObj->vFsmContextManagerRunActivate( nullptr );
   m_TestObj->vFsmResolvePluginDependencies( nullptr );
   m_TestObj->vFsmEnterRequestedState( nullptr );
   m_TestObj->vFsmRequestedStateEntered( nullptr );
   m_TestObj->vFsmValidateRequestedState( nullptr );
   m_TestObj->vFsmInstallPlugins( nullptr );
   m_TestObj->vFsmContextManagerRunInstall( nullptr );
   m_TestObj->vFsmLoadPlugins( nullptr );
   m_TestObj->vFsmLeaveActiveState( nullptr );
   m_TestObj->vFsmDeactivateContextManager( nullptr );
   m_TestObj->vFsmDeinstallContextManager( nullptr );
   MockContextManager::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, test_vFsmFunctions_WithInitPlugins_WithAdapterManager )
{
   MockContextManager::preventSingletonCreation = true;
   m_TestObj->setup();

   m_TestObj->initPluginManager();
   m_TestObj->initAdapterManager();

   m_TestObj->vFsmActivatePlugins( nullptr );

   m_TestObj->vFsmContextManagerRunActivate( nullptr );
   m_TestObj->vFsmResolvePluginDependencies( nullptr );
   m_TestObj->vFsmEnterRequestedState( nullptr );
   m_TestObj->vFsmRequestedStateEntered( nullptr );
   m_TestObj->vFsmValidateRequestedState( nullptr );
   m_TestObj->vFsmInstallPlugins( nullptr );
   m_TestObj->vFsmContextManagerRunInstall( nullptr );
   m_TestObj->vFsmLoadPlugins( nullptr );
   m_TestObj->vFsmLeaveActiveState( nullptr );
   m_TestObj->vFsmDeactivateContextManager( nullptr );
   m_TestObj->vFsmDeinstallContextManager( nullptr );
   MockContextManager::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, test_vFsmFunctions_WithInitPlugins_WithAppStateManager )
{
   MockContextManager::preventSingletonCreation = true;
   m_TestObj->setup();

   m_TestObj->initPluginManager();
   m_TestObj->initAppStateManager();

   m_TestObj->vFsmActivatePlugins( nullptr );

   m_TestObj->vFsmContextManagerRunActivate( nullptr );
   m_TestObj->vFsmResolvePluginDependencies( nullptr );
   m_TestObj->vFsmEnterRequestedState( nullptr );
   m_TestObj->vFsmRequestedStateEntered( nullptr );
   m_TestObj->vFsmValidateRequestedState( nullptr );
   m_TestObj->vFsmInstallPlugins( nullptr );
   m_TestObj->vFsmContextManagerRunInstall( nullptr );
   m_TestObj->vFsmLoadPlugins( nullptr );
   m_TestObj->vFsmLeaveActiveState( nullptr );
   m_TestObj->vFsmDeactivateContextManager( nullptr );
   m_TestObj->vFsmDeinstallContextManager( nullptr );
   MockContextManager::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, test_vFsmFunctions_WithInitPlugins_WithoutAppStateManager )
{
   MockContextManager::preventSingletonCreation = true;

   bool preventSingletonCreation { MockApplicationStateManager::preventSingletonCreation };
   bool useMockSingleton { MockApplicationStateManager::useMockSingleton };

   MockApplicationStateManager::useMockSingleton         = true;
   MockApplicationStateManager::preventSingletonCreation = true;

   ASSERT_EQ( nullptr, getInstanceOfApplicationStateManager() );

   m_TestObj->setup();

   m_TestObj->initPluginManager();

   m_TestObj->vFsmActivatePlugins( nullptr );

   m_TestObj->vFsmInitialized( nullptr );
   m_TestObj->vFsmStopApplicationStateManager( nullptr );
   m_TestObj->vFsmContextManagerRunActivate( nullptr );
   m_TestObj->vFsmResolvePluginDependencies( nullptr );
   m_TestObj->vFsmEnterRequestedState( nullptr );
   m_TestObj->vFsmRequestedStateEntered( nullptr );
   m_TestObj->vFsmValidateRequestedState( nullptr );
   m_TestObj->vFsmInstallPlugins( nullptr );
   m_TestObj->vFsmContextManagerRunInstall( nullptr );
   m_TestObj->vFsmLoadPlugins( nullptr );
   m_TestObj->vFsmLeaveActiveState( nullptr );
   m_TestObj->vFsmDeactivateContextManager( nullptr );
   m_TestObj->vFsmDeinstallContextManager( nullptr );
   MockContextManager::preventSingletonCreation = false;

   MockApplicationStateManager::useMockSingleton         = useMockSingleton;
   MockApplicationStateManager::preventSingletonCreation = preventSingletonCreation;
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, test_vFsmFunctions_WithInitPlugins_WithMockedAppStateManagerWhichReturnsSomeNullptrs )
{
   MockContextManager::preventSingletonCreation = true;
   releaseInstanceOfApplicationStateManager();
   bool preventSingletonCreation { MockApplicationStateManager::preventSingletonCreation };
   bool useMockSingleton { MockApplicationStateManager::useMockSingleton };

   MockApplicationStateManager::useMockSingleton         = true;
   MockApplicationStateManager::preventSingletonCreation = false;

   MockApplicationStateManager* mockAppStateManager_p { static_cast<MockApplicationStateManager*>( getInstanceOfApplicationStateManager() ) };

   ASSERT_NE( nullptr, mockAppStateManager_p );

   EXPECT_CALL( *mockAppStateManager_p, getRequestedApplicationState() ).WillRepeatedly( Return( nullptr ) );
   EXPECT_CALL( *mockAppStateManager_p, getCurrentApplicationState() ).WillRepeatedly( Return( nullptr ) );

   m_TestObj->setup();

   m_TestObj->initPluginManager();

   m_TestObj->vFsmActivatePlugins( nullptr );

   m_TestObj->vFsmInitialized( nullptr );
   m_TestObj->vFsmContextManagerRunActivate( nullptr );
   m_TestObj->vFsmResolvePluginDependencies( nullptr );
   m_TestObj->vFsmEnterRequestedState( nullptr );
   m_TestObj->vFsmRequestedStateEntered( nullptr );
   m_TestObj->vFsmValidateRequestedState( nullptr );
   m_TestObj->vFsmInstallPlugins( nullptr );
   m_TestObj->vFsmContextManagerRunInstall( nullptr );
   m_TestObj->vFsmLoadPlugins( nullptr );
   m_TestObj->vFsmLeaveActiveState( nullptr );
   m_TestObj->vFsmDeactivateContextManager( nullptr );
   m_TestObj->vFsmDeinstallContextManager( nullptr );
   m_TestObj->vFsmStopApplicationStateManager( nullptr );
   MockContextManager::preventSingletonCreation = false;

   releaseInstanceOfApplicationStateManager();

   MockApplicationStateManager::useMockSingleton         = useMockSingleton;
   MockApplicationStateManager::preventSingletonCreation = preventSingletonCreation;
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, test_vFsmFunctions_WithFakedRequestedApplicationState )
{
   MockContextManager::preventSingletonCreation = true;
   releaseInstanceOfApplicationStateManager();
   bool preventSingletonCreation { MockApplicationStateManager::preventSingletonCreation };
   bool useMockSingleton { MockApplicationStateManager::useMockSingleton };

   MockApplicationStateManager::useMockSingleton         = true;
   MockApplicationStateManager::preventSingletonCreation = false;

   MockApplicationStateManager* mockAppStateManager_p { static_cast<MockApplicationStateManager*>( getInstanceOfApplicationStateManager() ) };

   ASSERT_NE( nullptr, mockAppStateManager_p );

   EXPECT_CALL( *mockAppStateManager_p, getRequestedApplicationState() ).WillRepeatedly( Invoke( this, &UTMicroCore::getFakedRequestedApplicationState ) );
   EXPECT_CALL( *mockAppStateManager_p, getCurrentApplicationState() ).WillRepeatedly( Invoke( this, &UTMicroCore::getFakedCurrentApplicationState ) );

   m_TestObj->setup();

   m_TestObj->initPluginManager();

   m_TestObj->vFsmActivatePlugins( nullptr );

   m_TestObj->vFsmInitialized( nullptr );
   m_TestObj->vFsmContextManagerRunActivate( nullptr );
   m_TestObj->vFsmResolvePluginDependencies( nullptr );
   m_TestObj->vFsmEnterRequestedState( nullptr );
   m_TestObj->vFsmRequestedStateEntered( nullptr );
   m_TestObj->vFsmValidateRequestedState( nullptr );
   m_TestObj->vFsmInstallPlugins( nullptr );
   m_TestObj->vFsmContextManagerRunInstall( nullptr );
   m_TestObj->vFsmLoadPlugins( nullptr );
   m_TestObj->vFsmLeaveActiveState( nullptr );
   m_TestObj->vFsmDeactivateContextManager( nullptr );
   m_TestObj->vFsmDeinstallContextManager( nullptr );
   m_TestObj->vFsmStopApplicationStateManager( nullptr );
   MockContextManager::preventSingletonCreation = false;

   releaseInstanceOfApplicationStateManager();

   MockApplicationStateManager::useMockSingleton         = useMockSingleton;
   MockApplicationStateManager::preventSingletonCreation = preventSingletonCreation;
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, test_vFsmFunctions_WithInitPlugins_WithMockedContextManagerWhichIsNullptr )
{
   bool preventSingletonCreation { MockContextManager::preventSingletonCreation };
   bool useMockSingleton { MockContextManager::useMockSingleton };

   MockContextManager::useMockSingleton         = true;
   MockContextManager::preventSingletonCreation = true;

   MockContextManager* mockContextManager_p { static_cast<MockContextManager*>( getInstanceOfContextManager() ) };

   ASSERT_EQ( nullptr, mockContextManager_p );

   m_TestObj->setup();

   m_TestObj->initPluginManager();

   m_TestObj->vFsmActivatePlugins( nullptr );

   m_TestObj->vFsmInitialized( nullptr );
   m_TestObj->vFsmStopApplicationStateManager( nullptr );
   m_TestObj->vFsmContextManagerRunActivate( nullptr );
   m_TestObj->vFsmResolvePluginDependencies( nullptr );
   m_TestObj->vFsmEnterRequestedState( nullptr );
   m_TestObj->vFsmRequestedStateEntered( nullptr );
   m_TestObj->vFsmValidateRequestedState( nullptr );
   m_TestObj->vFsmInstallPlugins( nullptr );
   m_TestObj->vFsmContextManagerRunInstall( nullptr );
   m_TestObj->vFsmLoadPlugins( nullptr );
   m_TestObj->vFsmLeaveActiveState( nullptr );
   m_TestObj->vFsmDeactivateContextManager( nullptr );
   m_TestObj->vFsmDeinstallContextManager( nullptr );

   MockContextManager::useMockSingleton         = useMockSingleton;
   MockContextManager::preventSingletonCreation = preventSingletonCreation;
}

// ----------------------------------------------------------------------------

// for coverage only
TEST_F( UTMicroCore, test_setExternalEventHandler )
{
   MicroCore::setExternalEventHandler( nullptr );
}

// ----------------------------------------------------------------------------

// TODO: This test for whatever reason dramatically reduces the coverage of the MicroCore class.
// It does not enter the expected branches. Seems that the EXPECT_CALL are not working as expected.
TEST_F( UTMicroCore, test_vFsmFunctions_WithInitPlugins_WithMockedContextManagerWhereGetErrorStatusReturnsDiaSuccess )
{
   releaseInstanceOfContextManager();
   bool preventSingletonCreation { MockContextManager::preventSingletonCreation };
   bool useMockSingleton { MockContextManager::useMockSingleton };

   MockContextManager::useMockSingleton         = true;
   MockContextManager::preventSingletonCreation = false;
   MockContextManager* mockContextManager_p { static_cast<MockContextManager*>( getInstanceOfContextManager() ) };

   ASSERT_NE( nullptr, mockContextManager_p );

   EXPECT_CALL( *mockContextManager_p, getErrorStatus() ).WillRepeatedly( Return( DIA_FAILED ) );

   m_TestObj->vFsmContextManagerRunInstall( nullptr );
   m_TestObj->vFsmContextManagerRunActivate( nullptr );
   m_TestObj->vFsmDeactivateContextManager( nullptr );
   m_TestObj->vFsmDeinstallContextManager( nullptr );

   releaseInstanceOfContextManager();
   MockContextManager::useMockSingleton         = useMockSingleton;
   MockContextManager::preventSingletonCreation = preventSingletonCreation;
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, vFsmShutdownFunctions_WithValidContextManager )
{
   m_TestObj->vFsmStopApplicationStateManager( nullptr );
   m_TestObj->vFsmDeactivateContextManager( nullptr );
   m_TestObj->vFsmDeactivatePlugins( nullptr );
   m_TestObj->vFsmDeinstallContextManager( nullptr );
   m_TestObj->vFsmDeinstallPlugins( nullptr );
   m_TestObj->vFsmShutdown( nullptr );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, test_vFsmShutdownFunctions_WithValidPluginAndAdapterManager )
{
   m_TestObj->initPluginManager();
   m_TestObj->initAdapterManager();
   m_TestObj->vFsmStopApplicationStateManager( nullptr );
   m_TestObj->vFsmDeactivateContextManager( nullptr );
   m_TestObj->vFsmDeactivatePlugins( nullptr );
   m_TestObj->vFsmDeinstallContextManager( nullptr );
   m_TestObj->vFsmDeinstallPlugins( nullptr );
   m_TestObj->vFsmShutdown( nullptr );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, test_setAppStateAdapter_nullptr )
{
   ASSERT_EQ( DIA_FAILED, m_TestObj->setAppStateAdapter( nullptr ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, test_vFsmValidatePlugins )
{
   m_TestObj->vFsmValidatePlugins( nullptr );
}

TEST_F( UTMicroCore, vThreadEntrypointObject )
{
   m_TestObj->vThreadEntrypointObject();
}

TEST_F( UTMicroCore, vFsmStartInitializing )
{
   EXPECT_CALL( *m_factory_p, makeAdapters() ).WillOnce( Return( DIA_FAILED ) );
   EXPECT_CALL( *m_factory_p, makePlugins() ).WillOnce( Return( DIA_FAILED ) );
   m_TestObj->vFsmStartInitializing( nullptr );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, test_evShutdown )
{
   // create functor dia::ukernel::MicroCore::acceptEvent
   auto pFunctor = std::make_shared<dia::ukernel::FunctorTwoArgsNoReturnValue<dia::ukernel::MicroCore, dia_uCoreFSM::FsmEvent, void*>>(
      m_TestObj, &dia::ukernel::MicroCore::acceptEvent, dia_uCoreFSM::evShutdown, nullptr );

   // create Event EV_UCORE_FSM_EVENT for uCore
   auto pEvent = std::make_shared<dia::ukernel::Event>( std::string( "EV_UCORE_FSM_EVENT" ), pFunctor );

   // post Event
   if( nullptr != pEvent )
   {
      (void) m_TestObj->postEvent( pEvent );
   }
   else
   {
      DIA_TR_WRN( "Event ptr is a nullptr." );
   }
   // uCore needs some time to shutdown completely, otherwise a fast shutdown will cause errors
   std::this_thread::sleep_for( std::chrono::milliseconds( 200 ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Handle an event but event is a nullptr.
///
/// Expected result:
///    DIA_E_INVALID_POINTER since we try to add an nullptr.
TEST_F( UTMicroCore, test_handleEvent_nullptr )
{
   std::shared_ptr<Event> pEvent { nullptr };

   EXPECT_EQ( DIA_E_INVALID_POINTER, m_TestObj->handleEvent( pEvent ) );
}

// ----------------------------------------------------------------------------

/// Description:
///    Handle an event.
///
/// Expected result:
///    DIA_SUCCESS since we could add event to queue.
TEST_F( UTMicroCore, test_handleEvent )
{
   std::shared_ptr<Event> pEvent { std::make_shared<Event>( "TestEvent" ) };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->handleEvent( pEvent ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, test_setup_FactorySetupFails )
{
   ukernel::utils::sleep_ms( 100U ); // ensure that startup is done completely
   m_TestObj->tearDown();
   EXPECT_CALL( *m_factory_p, setup() ).WillOnce( Return( DIA_FAILED ) );

   m_TestObj->initPluginManager();

   EXPECT_EQ( DIA_FAILED, m_TestObj->setup() );
   ukernel::utils::sleep_ms( 100U ); // ensure that startup is done completely
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, test_setup_makeConfigurationsFails )
{
   m_TestObj->initPluginManager();

   EXPECT_CALL( *m_factory_p, setup() ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *m_factory_p, makeConfigurations() ).WillOnce( Return( DIA_FAILED ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->setup() );
   ukernel::utils::sleep_ms( 100U );
}

// ----------------------------------------------------------------------------

// Note that the sleep_ms in the following tests are needed, because otherwise the teardown deletes information in one thread
// which the setup still creates in the other thread and that leads to sigsegv
TEST_F( UTMicroCore, test_teardown_twice_secondCallFails )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->setup() );

   //! \todo: This test crashes with sigsegv in the tearDown function, if we do not sleep, because without sleep the thread is not started completely and accessing members which have already been deleted by the teardown in a different thread
   ukernel::utils::sleep_ms( 100U ); // wait 100 ms to ensure that the thread is started completely
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->tearDown() );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->tearDown() );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->setup() );
   ukernel::utils::sleep_ms( 100U ); // wait 100 ms to ensure that the thread is started completely
}

// ----------------------------------------------------------------------------

// This test is for coverage of vFsmStartInitializing where configurationManager is nullptr
TEST_F( UTMicroCore, test_vFsmStartInitializing_whereConfigurationManagerIsNullptr )
{
   ukernel::releaseInstanceOfConfigurationManager();
   bool const origPreventSingletonCreation { ukernel::MockConfigurationManager::preventSingletonCreation };
   bool const origUseMockSingleton { ukernel::MockConfigurationManager::useMockSingleton };

   ukernel::MockConfigurationManager::preventSingletonCreation = true;
   ukernel::MockConfigurationManager::useMockSingleton         = true;

   EXPECT_CALL( *m_factory_p, makeAdapters() ).WillOnce( Return( DIA_FAILED ) );
   EXPECT_CALL( *m_factory_p, makePlugins() ).WillOnce( Return( DIA_FAILED ) );
   m_TestObj->vFsmStartInitializing( nullptr );

   ukernel::releaseInstanceOfConfigurationManager();

   ukernel::MockConfigurationManager::preventSingletonCreation = origPreventSingletonCreation;
   ukernel::MockConfigurationManager::useMockSingleton         = origUseMockSingleton;
}

// ------------------------------------------------------------------------------------------------

// increase coverage for acceptEvent where m_pFSM is nullptr
TEST_F( UTMicroCore, test_accepEvent_fsm_is_nullptr )
{
   dia_uCoreFSM::Fsm* fsm_p { m_TestObj->getFsm() };

   m_TestObj->setFsm( nullptr );
   m_TestObj->acceptEvent( dia_uCoreFSM::evShutdown, nullptr );
   m_TestObj->setFsm( fsm_p );
}

// ----------------------------------------------------------------------------

/// Description:
///    Set an Application state adapter.
///
/// Expected result:
///    DIA_SUCCESS because no adapter is already registered. DIA_FAILED in second call because we have an adapter availble already.
TEST_F( UTMicroCoreStatic, test_setAppStateAdapter_default )
{
   EXPECT_EQ( DIA_SUCCESS, MicroCore::setAppStateAdapter( std::move( std::make_unique<ApplicationStateManagementAdapterDefault>() ) ) );
   // adding twice shall not work
   EXPECT_EQ( DIA_FAILED, MicroCore::setAppStateAdapter( std::move( std::make_unique<ApplicationStateManagementAdapterDefault>() ) ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_setArguments_logmode_on )
{
   char* argv[] { const_cast<char*>( "-logmode" ), const_cast<char*>( "on" ), nullptr };
   int   argc { sizeof( argv ) / sizeof( char* ) - 1 };

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
   EXPECT_TRUE( Logger::isActive() );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_evaluateCommandLineArguments_logmode_off )
{
   Logger::setLoggerMode( true );
   EXPECT_TRUE( Logger::isActive() );

   char* argv[] { const_cast<char*>( "-logmode" ), const_cast<char*>( "off" ), nullptr };
   int   argc { sizeof( argv ) / sizeof( char* ) - 1 };

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
   EXPECT_FALSE( Logger::isActive() );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_evaluateCommandLineArguments_logmode_invalid )
{
   Logger::setLoggerMode( true );
   EXPECT_TRUE( Logger::isActive() );

   char* argv[] { const_cast<char*>( "-logmode" ), const_cast<char*>( "foo" ), nullptr };
   int   argc { sizeof( argv ) / sizeof( char* ) - 1 };

   EXPECT_FALSE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
   EXPECT_TRUE( Logger::isActive() );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_caseSensitivity_evaluateCommandLineArguments_logmode )
{
   Logger::setLoggerMode( false );
   EXPECT_FALSE( Logger::isActive() );

   char* argv[] { const_cast<char*>( "-logmode" ), const_cast<char*>( "oN" ), nullptr };
   int   argc { sizeof( argv ) / sizeof( char* ) - 1 };

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
   EXPECT_TRUE( Logger::isActive() );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_CaseSensitivity_evaluateCommandLineArguments_logmode_2 )
{
   Logger::setLoggerMode( false );
   EXPECT_FALSE( Logger::isActive() );

   char* argv[] { const_cast<char*>( "-lOGmoDe" ), const_cast<char*>( "on" ), nullptr };
   int   argc { sizeof( argv ) / sizeof( char* ) - 1 };

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
   EXPECT_TRUE( Logger::isActive() );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_evaluateCommandLineArguments_loglevel_fatal )
{
   Logger::setLoggerMode( false );
   EXPECT_FALSE( Logger::isActive() );

   char* argv[] { const_cast<char*>( "-loglevel" ), const_cast<char*>( "fatal" ), nullptr };
   int   argc { sizeof( argv ) / sizeof( char* ) - 1 };

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
   EXPECT_FALSE( Logger::isActive() );
   EXPECT_EQ( LogLevel::Fatal, Logger::getLogLevel() );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_evaluateCommandLineArguments_loglevel_error )
{
   Logger::setLoggerMode( false );
   EXPECT_FALSE( Logger::isActive() );

   char* argv[] { const_cast<char*>( "-loglevel" ), const_cast<char*>( "error" ), nullptr };
   int   argc { sizeof( argv ) / sizeof( char* ) - 1 };

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
   EXPECT_FALSE( Logger::isActive() );
   EXPECT_EQ( LogLevel::Error, Logger::getLogLevel() );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_evaluateCommandLineArguments_loglevel_warning )
{
   Logger::setLoggerMode( false );
   EXPECT_FALSE( Logger::isActive() );

   char* argv[] { const_cast<char*>( "-loglevel" ), const_cast<char*>( "warning" ), nullptr };
   int   argc { sizeof( argv ) / sizeof( char* ) - 1 };

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
   EXPECT_FALSE( Logger::isActive() );
   EXPECT_EQ( LogLevel::Warning, Logger::getLogLevel() );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_evaluateCommandLineArguments_loglevel_minimal )
{
   Logger::setLoggerMode( false );
   EXPECT_FALSE( Logger::isActive() );

   char* argv[] { const_cast<char*>( "-loglevel" ), const_cast<char*>( "minimal" ), nullptr };
   int   argc { sizeof( argv ) / sizeof( char* ) - 1 };

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
   EXPECT_FALSE( Logger::isActive() );
   EXPECT_EQ( LogLevel::Minimal, Logger::getLogLevel() );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_evaluateCommandLineArguments_loglevel_info )
{
   Logger::setLoggerMode( false );
   EXPECT_FALSE( Logger::isActive() );

   char* argv[] { const_cast<char*>( "-loglevel" ), const_cast<char*>( "info" ), nullptr };
   int   argc { sizeof( argv ) / sizeof( char* ) - 1 };

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
   EXPECT_FALSE( Logger::isActive() );
   EXPECT_EQ( LogLevel::Info, Logger::getLogLevel() );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_evaluateCommandLineArguments_gfros )
{
   char* argv[] { const_cast<char*>( "-gfros" ), nullptr };
   int   argc { sizeof( argv ) / sizeof( char* ) - 1 };

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_evaluateCommandLineArguments_profmode_on )
{
   char* argv[] { const_cast<char*>( "-profmode" ), const_cast<char*>( "on" ), nullptr };
   int   argc { sizeof( argv ) / sizeof( char* ) - 1 };

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_evaluateCommandLineArguments_profmode_off )
{
   char* argv[] { const_cast<char*>( "-profmode" ), const_cast<char*>( "off" ), nullptr };
   int   argc { sizeof( argv ) / sizeof( char* ) - 1 };

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_evaluateCommandLineArguments_profmode_invalid )
{
   char* argv[] { const_cast<char*>( "-profmode" ), const_cast<char*>( "foo" ), nullptr };
   int   argc { sizeof( argv ) / sizeof( char* ) - 1 };

   EXPECT_FALSE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_evaluateCommandLineArguments_profmode_empty )
{
   char* argv[] { const_cast<char*>( "-profmode" ), nullptr };
   int   argc { sizeof( argv ) / sizeof( char* ) - 1 };

   EXPECT_FALSE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_evaluateCommandLineArguments_nullptr )
{
   char* argv[] { const_cast<char*>( "-profmode" ), nullptr, nullptr };
   int   argc { sizeof( argv ) / sizeof( char* ) - 1 };

   EXPECT_FALSE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_evaluateCommandLineArguments_minus_c_parameter_no_argument )
{
   char* argv[] { const_cast<char*>( "-c" ), nullptr };
   int   argc { sizeof( argv ) / sizeof( char* ) - 1 };

   EXPECT_FALSE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_evaluateCommandLineArguments_minus_c_parameter_argument )
{
   char* argv[] { const_cast<char*>( "-c" ), const_cast<char*>( "path" ), nullptr };
   int   argc { sizeof( argv ) / sizeof( char* ) - 1 };

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_createInstance_withFactoryParameter_noExistingInstance )
{
   MicroCore::deleteInstance();
   MicroCore::createInstance( *getInstanceOfFactory() );
}

// ----------------------------------------------------------------------------

// This test is for coverage of MicroCore::setExternalEventHandler()
TEST_F( UTMicroCoreStatic, test_setExternalEventHandler )
{
   MicroCore::setExternalEventHandler( nullptr );
}

} // namespace ukernel

} // namespace dia
