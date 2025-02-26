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
 */
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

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
protected:
   void SetUp() override;
   void TearDown() override;

   MyMicroCore* m_TestObj { nullptr };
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
      MockContextManager::useMockSingleton         = false;
      MockContextManager::preventSingletonCreation = false;
   };
};

// ----------------------------------------------------------------------------

void UTMicroCore::SetUp()
{
   MockFactory* l_Factory = (ukernel::MockFactory*) getInstanceOfFactory();

   ASSERT_NE( nullptr, l_Factory );
   // EXPECT_CALL(*l_Factory, makeServiceHandlers()).Times(1).WillRepeatedly( testing::Return( DIA_SUCCESS ));

   m_TestObj = (MyMicroCore*) createInstanceOfMyMicroCore( *l_Factory );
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

TEST_F( UTMicroCore, test_vFsmActivatePlugins )
{
   ukernel::MockFactory* factory { static_cast<ukernel::MockFactory*>( ukernel::getInstanceOfFactory() ) };

   ASSERT_NE( nullptr, factory );

   m_TestObj->initPluginManager();

   EXPECT_CALL( *factory, makeServiceHandlers() ).WillOnce( Return( DIA_SUCCESS ) );
   m_TestObj->vFsmActivatePlugins( nullptr );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, test_vFsmActivatePlugins_WithNullptrContextManager )
{
   MockContextManager::preventSingletonCreation = true;
   ukernel::MockFactory* factory { static_cast<ukernel::MockFactory*>( ukernel::getInstanceOfFactory() ) };

   ASSERT_NE( nullptr, factory );

   m_TestObj->initPluginManager();

   m_TestObj->vFsmActivatePlugins( nullptr );
   MockContextManager::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCore, test_vFsmFunctions_WithNullptrContextManager )
{
   MockContextManager::preventSingletonCreation = true;
   m_TestObj->vFsmContextManagerRunActivate( nullptr );
   m_TestObj->vFsmDeactivateContextManager( nullptr );
   m_TestObj->vFsmDeinstallContextManager( nullptr );
   MockContextManager::preventSingletonCreation = false;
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
   ukernel::MockFactory* factory { static_cast<ukernel::MockFactory*>( ukernel::getInstanceOfFactory() ) };

   ASSERT_NE( nullptr, factory );
   EXPECT_CALL( *factory, makeAdapters() ).WillOnce( Return( DIA_FAILED ) );
   EXPECT_CALL( *factory, makePlugins() ).WillOnce( Return( DIA_FAILED ) );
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
   char* argv[] = { const_cast<char*>( "-logmode" ), const_cast<char*>( "on" ), nullptr };
   int   argc   = sizeof( argv ) / sizeof( char* ) - 1;

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
   EXPECT_TRUE( Logger::isActive() );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_evaluateCommandLineArguments_logmode_off )
{
   Logger::setLoggerMode( true );
   EXPECT_TRUE( Logger::isActive() );

   char* argv[] = { const_cast<char*>( "-logmode" ), const_cast<char*>( "off" ), nullptr };
   int   argc   = sizeof( argv ) / sizeof( char* ) - 1;

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
   EXPECT_FALSE( Logger::isActive() );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_evaluateCommandLineArguments_logmode_invalid )
{
   Logger::setLoggerMode( true );
   EXPECT_TRUE( Logger::isActive() );

   char* argv[] = { const_cast<char*>( "-logmode" ), const_cast<char*>( "foo" ), nullptr };
   int   argc   = sizeof( argv ) / sizeof( char* ) - 1;

   EXPECT_FALSE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
   EXPECT_TRUE( Logger::isActive() );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_caseSensitivity_evaluateCommandLineArguments_logmode )
{
   Logger::setLoggerMode( false );
   EXPECT_FALSE( Logger::isActive() );

   char* argv[] = { const_cast<char*>( "-logmode" ), const_cast<char*>( "oN" ), nullptr };
   int   argc   = sizeof( argv ) / sizeof( char* ) - 1;

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
   EXPECT_TRUE( Logger::isActive() );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_CaseSensitivity_evaluateCommandLineArguments_logmode_2 )
{
   Logger::setLoggerMode( false );
   EXPECT_FALSE( Logger::isActive() );

   char* argv[] = { const_cast<char*>( "-lOGmoDe" ), const_cast<char*>( "on" ), nullptr };
   int   argc   = sizeof( argv ) / sizeof( char* ) - 1;

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
   EXPECT_TRUE( Logger::isActive() );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_evaluateCommandLineArguments_loglevel_fatal )
{
   Logger::setLoggerMode( false );
   EXPECT_FALSE( Logger::isActive() );

   char* argv[] = { const_cast<char*>( "-loglevel" ), const_cast<char*>( "fatal" ), nullptr };
   int   argc   = sizeof( argv ) / sizeof( char* ) - 1;

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
   EXPECT_FALSE( Logger::isActive() );
   EXPECT_EQ( LogLevel::Fatal, Logger::getLogLevel() );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_evaluateCommandLineArguments_loglevel_error )
{
   Logger::setLoggerMode( false );
   EXPECT_FALSE( Logger::isActive() );

   char* argv[] = { const_cast<char*>( "-loglevel" ), const_cast<char*>( "error" ), nullptr };
   int   argc   = sizeof( argv ) / sizeof( char* ) - 1;

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
   EXPECT_FALSE( Logger::isActive() );
   EXPECT_EQ( LogLevel::Error, Logger::getLogLevel() );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_evaluateCommandLineArguments_loglevel_warning )
{
   Logger::setLoggerMode( false );
   EXPECT_FALSE( Logger::isActive() );

   char* argv[] = { const_cast<char*>( "-loglevel" ), const_cast<char*>( "warning" ), nullptr };
   int   argc   = sizeof( argv ) / sizeof( char* ) - 1;

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
   EXPECT_FALSE( Logger::isActive() );
   EXPECT_EQ( LogLevel::Warning, Logger::getLogLevel() );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_evaluateCommandLineArguments_loglevel_minimal )
{
   Logger::setLoggerMode( false );
   EXPECT_FALSE( Logger::isActive() );

   char* argv[] = { const_cast<char*>( "-loglevel" ), const_cast<char*>( "minimal" ), nullptr };
   int   argc   = sizeof( argv ) / sizeof( char* ) - 1;

   EXPECT_TRUE( MicroCore::evaluateCommandLineArguments( argc, argv ) );
   EXPECT_FALSE( Logger::isActive() );
   EXPECT_EQ( LogLevel::Minimal, Logger::getLogLevel() );
}

// ----------------------------------------------------------------------------

TEST_F( UTMicroCoreStatic, test_evaluateCommandLineArguments_loglevel_info )
{
   Logger::setLoggerMode( false );
   EXPECT_FALSE( Logger::isActive() );

   char* argv[] = { const_cast<char*>( "-loglevel" ), const_cast<char*>( "info" ), nullptr };
   int   argc   = sizeof( argv ) / sizeof( char* ) - 1;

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

} // namespace ukernel

} // namespace dia
