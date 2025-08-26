/**
 * \file
 *
 * \brief      unit test for uCore FSM
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ukernel_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <dia_core.h>

#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
#include <dia_uCoreFSM.cpp>
#else
#include <dia_uCoreFSM.h>
#endif

// 3rd library headers
#include <gtest/gtest.h>
#include <gmock/gmock.h>

// C++ standard headers


using namespace ::testing;

namespace dia {

namespace ukernel {

//! FSM actions
constexpr uint16_t DIA_FSM_ACTION_HANDLE_EVENT                   = 1U;
constexpr uint16_t DIA_FSM_ACTION_START_INITIALIZING             = 2U;
constexpr uint16_t DIA_FSM_ACTION_INITIALIZED                    = 3U;
constexpr uint16_t DIA_FSM_ACTION_HANDLE_ERROR                   = 4U;
constexpr uint16_t DIA_FSM_ACTION_SHUTDOWN                       = 5U;
constexpr uint16_t DIA_FSM_ACTION_TERMINATE                      = 6U;
constexpr uint16_t DIA_FSM_ACTION_LOAD_PLUGINS                   = 7U;
constexpr uint16_t DIA_FSM_ACTION_VALIDATE_PLUGINS               = 8U;
constexpr uint16_t DIA_FSM_ACTION_RESOLVE_PLUGIN_DEPENDENCIES    = 9U;
constexpr uint16_t DIA_FSM_ACTION_INSTALL_PLUGINS                = 10U;
constexpr uint16_t DIA_FSM_ACTION_ACTIVATE_PLUGINS               = 11U;
constexpr uint16_t DIA_FSM_ACTION_VALIDATE_REQUESTED_STATE       = 12U;
constexpr uint16_t DIA_FSM_ACTION_LEAVE_ACTIVE_STATE             = 13U;
constexpr uint16_t DIA_FSM_ACTION_ENTER_REQUESTED_STATE          = 14U;
constexpr uint16_t DIA_FSM_ACTION_REQUESTED_STATE_ENTERED        = 15U;
constexpr uint16_t DIA_FSM_ACTION_PREPARE_RESTART                = 16U;
constexpr uint16_t DIA_FSM_ACTION_CONTEXT_MANAGER_RUN_INSTALL    = 17U;
constexpr uint16_t DIA_FSM_ACTION_CONTEXT_MANAGER_RUN_ACTIVATE   = 18U;
constexpr uint16_t DIA_FSM_ACTION_STOP_APPLICATION_STATE_MANAGER = 19U;
constexpr uint16_t DIA_FSM_ACTION_DEACTIVATE_PLUGINS             = 20U;
constexpr uint16_t DIA_FSM_ACTION_DEACTIVATE_CONTEXT_MANAGER     = 21U;
constexpr uint16_t DIA_FSM_ACTION_DEINSTALL_PLUGINS              = 22U;
constexpr uint16_t DIA_FSM_ACTION_DEINSTALL_CONTEXT_MANAGER      = 23U;


#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
/// Subclass of the abstract dia_uCoreFSM::FsmState class.
class FsmUCoreStateDerived
   : public dia_uCoreFSM::FsmState
{
};


class FsmUCoreBehaviourMock
   : public dia_uCoreFSM::FsmBehaviour
{
public:
   MOCK_METHOD( void, vFsmActivatePlugins, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmContextManagerRunActivate, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmContextManagerRunInstall, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmDeactivateContextManager, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmDeactivatePlugins, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmDeinstallContextManager, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmDeinstallPlugins, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmEnterRequestedState, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmHandleError, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmHandleEvent, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmInitialized, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmInstallPlugins, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmLeaveActiveState, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmLoadPlugins, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmPrepareRestart, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmRequestedStateEntered, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmResolvePluginDependencies, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmShutdown, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmStartInitializing, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmStopApplicationStateManager, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmTerminate, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmValidatePlugins, ( void* ), ( override ) );
   MOCK_METHOD( void, vFsmValidateRequestedState, ( void* ), ( override ) );
};
#endif

class dia_UTUCoreFSM
   : public ::testing::Test,
     public dia_uCoreFSM::FsmBehaviour
{
public:
   static void processEventCallback( const std::string& evName, const std::string& stateName )
   {
      DIA_TR_INF( "%s(%s)", evName, stateName );
   }

protected:
   void SetUp() override;
   void TearDown() override;

   // FSM actions
   virtual void vFsmHandleEvent( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_EVENT;
   }

   virtual void vFsmStartInitializing( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_START_INITIALIZING;
   }

   virtual void vFsmInitialized( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_INITIALIZED;
   }

   virtual void vFsmHandleError( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_ERROR;
   }

   virtual void vFsmShutdown( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SHUTDOWN;
   }

   virtual void vFsmStopApplicationStateManager( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_STOP_APPLICATION_STATE_MANAGER;
   }

   virtual void vFsmDeactivateContextManager( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_DEACTIVATE_CONTEXT_MANAGER;
   }

   virtual void vFsmDeactivatePlugins( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_DEACTIVATE_PLUGINS;
   }

   virtual void vFsmDeinstallContextManager( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_DEINSTALL_CONTEXT_MANAGER;
   }

   virtual void vFsmDeinstallPlugins( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_DEINSTALL_PLUGINS;
   }

   virtual void vFsmTerminate( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_TERMINATE;
   }

   virtual void vFsmLoadPlugins( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_LOAD_PLUGINS;
   }

   virtual void vFsmValidatePlugins( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_VALIDATE_PLUGINS;
   }

   virtual void vFsmResolvePluginDependencies( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_RESOLVE_PLUGIN_DEPENDENCIES;
   }

   virtual void vFsmInstallPlugins( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_INSTALL_PLUGINS;
   }

   virtual void vFsmContextManagerRunInstall( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_CONTEXT_MANAGER_RUN_INSTALL;
   }

   virtual void vFsmContextManagerRunActivate( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_CONTEXT_MANAGER_RUN_ACTIVATE;
   }

   virtual void vFsmActivatePlugins( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_ACTIVATE_PLUGINS;
   }

   virtual void vFsmValidateRequestedState( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_VALIDATE_REQUESTED_STATE;
   }

   virtual void vFsmLeaveActiveState( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_LEAVE_ACTIVE_STATE;
   }

   virtual void vFsmEnterRequestedState( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_ENTER_REQUESTED_STATE;
   }

   virtual void vFsmRequestedStateEntered( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_REQUESTED_STATE_ENTERED;
   }

   virtual void vFsmPrepareRestart( void* )
   {
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_PREPARE_RESTART;
   }

   void setState_LoadPlugins( void );
   void setState_Initializing( void );
   void setState_Initialized( void );
   void setState_ValidateState( void );
   void setState_ValidatePlugins( void );
   void setState_ResolvePluginDependencies( void );
   void setState_InstallPlugins( void );
   void setState_ActivatePlugins( void );
   void setState_LeaveActiveState( void );
   void setState_RunningState( void );
   void setState_ShuttingDown( void );
   void setState_EnterRequestedStateState( void );
   void setState_ErrorHandlingState( void );
   void setState_FinalState( void );

   void setOnProcessEventCallback( dia_uCoreFSM::Fsm::CbFsmEventInfo cbFunc )
   {
      ASSERT_EQ( nullptr, mpFSM );
      mpFSM->setOnProcessEventCallback( cbFunc );
   }

   void setOnDeferEventCallback( dia_uCoreFSM::Fsm::CbFsmEventInfo cbFunc )
   {
      ASSERT_EQ( nullptr, mpFSM );
      mpFSM->setOnDeferEventCallback( cbFunc );
   }

   void setOnTriggerEventCallback( dia_uCoreFSM::Fsm::CbFsmEventInfo cbFunc )
   {
      ASSERT_EQ( nullptr, mpFSM );
      mpFSM->setOnTriggerEventCallback( cbFunc );
   }

   void setCallback();

protected:
   dia_uCoreFSM::Fsm* mpFSM;

   uint16_t mTop;
   uint16_t mCallbackSequence[100];
};

void dia_UTUCoreFSM::SetUp( void )
{
   mTop = 0U;

   // create the state machine object
   if( !( dia_uCoreFSM::Fsm::createFSM( &mpFSM, this ) ) )
   {
      DIA_TR_WRN( "### STATE MACHINE INITIALIZATION FAILED ###" );

      return;
   }
   ASSERT_NE( nullptr, mpFSM );
}

void dia_UTUCoreFSM::setCallback()
{
   // install trace callbacks
   mpFSM->setOnProcessEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "UTUCoreFSM: process event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   mpFSM->setOnDeferEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "UTUCoreFSM: defer event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   mpFSM->setOnTriggerEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "UTUCoreFSM: trigger event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
}

void dia_UTUCoreFSM::TearDown( void )
{
   // destroy the state machine object
   delete mpFSM;
   mpFSM = nullptr;
}

void dia_UTUCoreFSM::setState_LoadPlugins( void )
{
   mpFSM->acceptEvent( dia_uCoreFSM::evStartInitialization, nullptr );
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   EXPECT_STREQ( "LoadPlugins", mpFSM->getStateName() );
}

void dia_UTUCoreFSM::setState_Initializing( void )
{
   mpFSM->acceptEvent( dia_uCoreFSM::evStartInitialization, nullptr );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

void dia_UTUCoreFSM::setState_Initialized( void )
{
   setCallback();
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evInitialized, nullptr );
   EXPECT_STREQ( "Initialized", mpFSM->getStateName() );
}

void dia_UTUCoreFSM::setState_ValidateState( void )
{
   setState_Initialized();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   EXPECT_STREQ( "ValidateState", mpFSM->getStateName() );
}

void dia_UTUCoreFSM::setState_ValidatePlugins( void )
{
   setState_LoadPlugins();
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsLoaded, nullptr );
   EXPECT_STREQ( "ValidatePlugins", mpFSM->getStateName() );
}

void dia_UTUCoreFSM::setState_ResolvePluginDependencies( void )
{
   setState_ValidatePlugins();
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsValidated, nullptr );
   EXPECT_STREQ( "ResolvePluginDependencies", mpFSM->getStateName() );
}

void dia_UTUCoreFSM::setState_InstallPlugins( void )
{
   setState_ResolvePluginDependencies();
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsDependenciesOk, nullptr );
   EXPECT_STREQ( "InstallPlugins", mpFSM->getStateName() );
}

void dia_UTUCoreFSM::setState_ActivatePlugins( void )
{
   setState_InstallPlugins();
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsInstalled, nullptr );
   EXPECT_STREQ( "ContextManagerRunInstall", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_uCoreFSM::evContextManagerRunInstallFinished, nullptr );
   EXPECT_STREQ( "ActivatePlugins", mpFSM->getStateName() );
}

void dia_UTUCoreFSM::setState_LeaveActiveState( void )
{
   setState_ValidateState();
   mpFSM->acceptEvent( dia_uCoreFSM::evStateValidated, nullptr );
   EXPECT_STREQ( "LeaveActiveState", mpFSM->getStateName() );
}

void dia_UTUCoreFSM::setState_RunningState( void )
{
   setState_Initialized();
   mpFSM->acceptEvent( dia_uCoreFSM::evRunning, nullptr );
   EXPECT_STREQ( "Running", mpFSM->getStateName() );
}

void dia_UTUCoreFSM::setState_ShuttingDown( void )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evShutdown, nullptr );
   EXPECT_STREQ( "ShuttingDown", mpFSM->getStateName() );
}

void dia_UTUCoreFSM::setState_EnterRequestedStateState( void )
{
   setState_LeaveActiveState();
   mpFSM->acceptEvent( dia_uCoreFSM::evStateLeft, nullptr );
   EXPECT_STREQ( "EnterRequestedState", mpFSM->getStateName() );
}

void dia_UTUCoreFSM::setState_ErrorHandlingState( void )
{
   setState_Initialized();
   mpFSM->acceptEvent( dia_uCoreFSM::evError, nullptr );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

void dia_UTUCoreFSM::setState_FinalState( void )
{
   setState_ShuttingDown();
   mpFSM->acceptEvent( dia_uCoreFSM::evTerminate, nullptr );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

/// Description:
///    test evPluginsLoaded received in state 'LoadPlugins'
///
/// Expected result:
///    Expect state 'ValidatePlugins'.
TEST_F( dia_UTUCoreFSM, test_evPluginsLoaded_InState_LoadPlugins )
{
   setState_LoadPlugins();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsLoaded, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATE_PLUGINS, mCallbackSequence[0] );
   EXPECT_STREQ( "ValidatePlugins", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins in DeferredEvent and evPluginsLoaded received in state 'LoadPlugins'
///
/// Expected result:
///    Expect state 'ValidatePlugins'.
TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evLoadPlugins_Received_evPluginsLoaded_InState_LoadPlugins )
{
   setState_LoadPlugins();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsLoaded, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATE_PLUGINS, mCallbackSequence[0] );
   EXPECT_STREQ( "ValidatePlugins", mpFSM->getStateName() );
}

/// Description:
///    test evThreadContextSwitch received in state 'LoadPlugins'
///
/// Expected result:
///    Expect state 'LoadPlugins'.
TEST_F( dia_UTUCoreFSM, test_evThreadContextSwitch_InState_LoadPlugins )
{
   setState_LoadPlugins();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evThreadContextSwitch, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_EVENT, mCallbackSequence[0] );
   EXPECT_STREQ( "LoadPlugins", mpFSM->getStateName() );
}

/// Description:
///    test evPluginLoadingError received in state 'LoadPlugins'
///
/// Expected result:
///    Expect state 'ErrorHandling'.
TEST_F( dia_UTUCoreFSM, test_evPluginLoadingError_InState_LoadPlugins )
{
   setState_LoadPlugins();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginLoadingError, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[0] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins in DeferredEvent and evPluginLoadingError received in state 'LoadPlugins'
///
/// Expected result:
///    Expect state 'LoadPlugins'.
TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evLoadPlugins_Received_evPluginLoadingError_InState_LoadPlugins )
{
   setState_LoadPlugins();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginLoadingError, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_PLUGINS, mCallbackSequence[0] );
   EXPECT_STREQ( "LoadPlugins", mpFSM->getStateName() );
}

/// Description:
///    test evInitialized received in state 'Initializing'
///
/// Expected result:
///    Expect state 'Initialized'.
TEST_F( dia_UTUCoreFSM, test_evInitialized_InState_Initializing )
{
   setState_Initializing();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evInitialized, nullptr );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZED, mCallbackSequence[0] );
   ASSERT_EQ( 1U, mTop );
   EXPECT_STREQ( "Initialized", mpFSM->getStateName() );
}

/// Description:
///    test evRequestStateChange in DeferredEvent and evInitialized received in state 'Initializing'
///
/// Expected result:
///    Expect state 'ValidateState'.
TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evInitialized_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evInitialized, nullptr );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATE_REQUESTED_STATE, mCallbackSequence[1] );
   ASSERT_EQ( 2U, mTop );
   EXPECT_STREQ( "ValidateState", mpFSM->getStateName() );
}

/// Description:
///    test evRequestStateChange in DeferredEvent and evError received in state 'Initializing'
///
/// Expected result:
///    Expect state 'ErrorHandling'.
TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evError_evInitialized_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evError, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[0] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_uCoreFSM::evInitialized, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[0] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evFatalError_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evFatalError, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evInitialize_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evInitialized, nullptr );
   ASSERT_EQ( 2U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATE_REQUESTED_STATE, mCallbackSequence[1] );
   EXPECT_STREQ( "ValidateState", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evPluginDependencyError_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginDependencyError, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evPluginInstallationError_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginInstallationError, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evPluginLoadingError_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginLoadingError, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evPluginsActivated_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsActivated, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evPluginsDependenciesOk_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsDependenciesOk, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evPluginsInstalled_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsInstalled, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evPluginsLoaded_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsLoaded, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evPluginsValidated_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsValidated, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evPluginValidationError_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginValidationError, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evRequestedStateEntered_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestedStateEntered, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evReset_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evReset, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_START_INITIALIZING, mCallbackSequence[0] );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evRestart_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evRestart, nullptr );
   ASSERT_EQ( 6U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_APPLICATION_STATE_MANAGER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_CONTEXT_MANAGER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_PLUGINS, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_CONTEXT_MANAGER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_PLUGINS, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_SHUTDOWN, mCallbackSequence[5] );
   EXPECT_STREQ( "Restarting", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evRunning_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evRunning, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evShutdown_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evShutdown, nullptr );
   ASSERT_EQ( 6U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_APPLICATION_STATE_MANAGER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_CONTEXT_MANAGER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_PLUGINS, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_CONTEXT_MANAGER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_PLUGINS, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_SHUTDOWN, mCallbackSequence[5] );
   EXPECT_STREQ( "ShuttingDown", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evStartInitialization_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evStartInitialization, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evStateEnteringError_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evStateEnteringError, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evStateLeavingError_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evStateLeavingError, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evStateLeft_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evStateLeft, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evStateValidated_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evStateValidated, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evStateValidationError_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evStateValidationError, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_START_INITIALIZING, mCallbackSequence[0] );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evTerminate_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evTerminate, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evUnknown_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evUnknown, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evReset_InState_ErrorHandling )
{
   setState_ErrorHandlingState();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evReset, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_START_INITIALIZING, mCallbackSequence[0] );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evRestart_InState_ErrorHandling )
{
   setState_ErrorHandlingState();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evRestart, nullptr );
   ASSERT_EQ( 6U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_APPLICATION_STATE_MANAGER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_CONTEXT_MANAGER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_PLUGINS, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_CONTEXT_MANAGER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_PLUGINS, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_SHUTDOWN, mCallbackSequence[5] );
   EXPECT_STREQ( "Restarting", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChang_InState_Running )
{
   setState_RunningState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATE_REQUESTED_STATE, mCallbackSequence[0] );
   EXPECT_STREQ( "ValidateState", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evReset_InState_Initialized )
{
   setState_Initialized();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evReset, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_START_INITIALIZING, mCallbackSequence[0] );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRestart_InState_Initialized )
{
   setState_Initialized();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evRestart, nullptr );
   ASSERT_EQ( 6U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_APPLICATION_STATE_MANAGER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_CONTEXT_MANAGER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_PLUGINS, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_CONTEXT_MANAGER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_PLUGINS, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_SHUTDOWN, mCallbackSequence[5] );
   EXPECT_STREQ( "Restarting", mpFSM->getStateName() );
}


TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evReset_InState_Running )
{
   setState_RunningState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evReset, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_START_INITIALIZING, mCallbackSequence[0] );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRestart_InState_Running )
{
   setState_RunningState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evRestart, nullptr );
   ASSERT_EQ( 6U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_APPLICATION_STATE_MANAGER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_CONTEXT_MANAGER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_PLUGINS, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_CONTEXT_MANAGER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_PLUGINS, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_SHUTDOWN, mCallbackSequence[5] );
   EXPECT_STREQ( "Restarting", mpFSM->getStateName() );
}

/// Description:
///    test evRequestStateChange in DeferredEvent and evError received in state 'Initializing'
///
/// Expected result:
///    Expect state 'LoadPlugins'.
TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evLoadPlugins_InState_Initializing )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_PLUGINS, mCallbackSequence[0] );
   EXPECT_STREQ( "LoadPlugins", mpFSM->getStateName() );
}

/// Description:
///    test evShutdown received in state 'Initializing'
///
/// Expected result:
///    Expect state 'ShuttingDown'.
TEST_F( dia_UTUCoreFSM, test_evShutdown_InState_InitializingState )
{
   setState_Initializing();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evShutdown, nullptr );
   ASSERT_EQ( 6U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_APPLICATION_STATE_MANAGER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_CONTEXT_MANAGER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_PLUGINS, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_CONTEXT_MANAGER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_PLUGINS, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_SHUTDOWN, mCallbackSequence[5] );
   EXPECT_STREQ( "ShuttingDown", mpFSM->getStateName() );
}

/// Description:
///    test evRequestStateChange in DeferredEvent and evShutdown received in state 'Initializing'
///
/// Expected result:
///    Expect state 'ShuttingDown'.
TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evRequestStateChange_Received_evShutdown_InState_InitializingState )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evShutdown, nullptr );
   ASSERT_EQ( 6U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_APPLICATION_STATE_MANAGER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_CONTEXT_MANAGER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_PLUGINS, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_CONTEXT_MANAGER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_PLUGINS, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_SHUTDOWN, mCallbackSequence[5] );
   EXPECT_STREQ( "ShuttingDown", mpFSM->getStateName() );
}

/// Description:
///    test evRequestStateChange received in state 'Initializing'
///
/// Expected result:
///    Expect state 'Initializing'.
TEST_F( dia_UTUCoreFSM, test_evRequestStateChange_InState_InitializingState )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

/// Description:
///    test evThreadContextSwitch received in state 'Initializing'
///
/// Expected result:
///    Expect state 'Initializing'.
TEST_F( dia_UTUCoreFSM, test_evThreadContextSwitch_InState_InitializingState )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evThreadContextSwitch, nullptr );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

/// Description:
///    test evRunning received in state 'Initialized'
///
/// Expected result:
///    Expect state 'Running'.
TEST_F( dia_UTUCoreFSM, test_evRunning_InState_Initialized )
{
   setState_Initialized();
   mpFSM->acceptEvent( dia_uCoreFSM::evRunning, nullptr );
   EXPECT_STREQ( "Running", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_uCoreFSM::evRunning, nullptr );
   EXPECT_STREQ( "Running", mpFSM->getStateName() );
}

/// Description:
///    test evError received in state 'Initialized'
///
/// Expected result:
///    Expect state 'ErrorHandling'.
TEST_F( dia_UTUCoreFSM, test_evError_InState_InitializedState )
{
   setState_Initialized();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evError, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[0] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins received in state 'Initialized'
///
/// Expected result:
///    Expect state 'LoadPlugins'.
TEST_F( dia_UTUCoreFSM, test_evLoadPlugins_InState_InitializedState )
{
   setState_Initialized();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_PLUGINS, mCallbackSequence[0] );
   ASSERT_EQ( 1U, mTop );
   EXPECT_STREQ( "LoadPlugins", mpFSM->getStateName() );
}

/// Description:
///    test evRequestStateChange received in state 'Initialized'
///
/// Expected result:
///    Expect state 'ValidateState'.
TEST_F( dia_UTUCoreFSM, test_evRequestStateChange_InState_InitializedState )
{
   setState_Initialized();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATE_REQUESTED_STATE, mCallbackSequence[0] );
   ASSERT_EQ( 1U, mTop );
   EXPECT_STREQ( "ValidateState", mpFSM->getStateName() );
}

/// Description:
///    test evShutdown received in state 'Initialized'
///
/// Expected result:
///    Expect state 'ShuttingDown'.
TEST_F( dia_UTUCoreFSM, test_evShutdown_InState_InitializedState )
{
   setState_Initialized();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evShutdown, nullptr );
   ASSERT_EQ( 6U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_APPLICATION_STATE_MANAGER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_CONTEXT_MANAGER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_PLUGINS, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_CONTEXT_MANAGER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_PLUGINS, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_SHUTDOWN, mCallbackSequence[5] );
   EXPECT_STREQ( "ShuttingDown", mpFSM->getStateName() );
}

/// Description:
///    test evThreadContextSwitch received in state 'Initialized'
///
/// Expected result:
///    Expect state 'Initialized'.
TEST_F( dia_UTUCoreFSM, test_evThreadContextSwitch_InState_InitializedState )
{
   setState_Initialized();
   mpFSM->acceptEvent( dia_uCoreFSM::evThreadContextSwitch, nullptr );
   EXPECT_STREQ( "Initialized", mpFSM->getStateName() );
}

/// Description:
///    test evThreadContextSwitch received in state 'ValidateState'
///
/// Expected result:
///    Expect state 'ValidateState'.
TEST_F( dia_UTUCoreFSM, test_evThreadContextSwitch_InState_ValidateState )
{
   setState_ValidateState();
   mpFSM->acceptEvent( dia_uCoreFSM::evThreadContextSwitch, nullptr );
   EXPECT_STREQ( "ValidateState", mpFSM->getStateName() );
}

/// Description:
///    test evStateValidationError received in state 'ValidateState'
///
/// Expected result:
///    Expect state 'ErrorHandling'.
TEST_F( dia_UTUCoreFSM, test_evStateValidationError_InState_ValidateState )
{
   setState_ValidateState();
   mpFSM->acceptEvent( dia_uCoreFSM::evStateValidationError, nullptr );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins in DeferredEvent and evStateValidationError received in state 'ValidateState'
///
/// Expected result:
///    Expect state 'LoadPlugins'.
TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evLoadPlugins_Received_evStateValidationError_InState_ValidateState )
{
   setState_ValidateState();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evStateValidationError, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_PLUGINS, mCallbackSequence[0] );
   EXPECT_STREQ( "LoadPlugins", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins in DeferredEvent and evStateValidated received in state 'ValidateState'
///
/// Expected result:
///    Expect state 'LeaveActiveState'.
TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evLoadPlugins_Received_evStateValidated_InState_ValidateState )
{
   setState_ValidateState();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evStateValidated, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_LEAVE_ACTIVE_STATE, mCallbackSequence[0] );
   EXPECT_STREQ( "LeaveActiveState", mpFSM->getStateName() );
}

/// Description:
///    test evRequestStateChange received in state 'ValidateState'
///
/// Expected result:
///    Expect state 'ValidateState'.
TEST_F( dia_UTUCoreFSM, test_evRequestStateChange_InState_ValidateState )
{
   setState_ValidateState();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   EXPECT_STREQ( "ValidateState", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins received in state 'ValidateState'
///
/// Expected result:
///    Expect state 'ValidateState'.
TEST_F( dia_UTUCoreFSM, test_evLoadPlugins_InState_ValidateState )
{
   setState_ValidateState();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   EXPECT_STREQ( "ValidateState", mpFSM->getStateName() );
}

/// Description:
///    test evPluginValidationError received in state 'ValidatePlugins'
///
/// Expected result:
///    Expect state 'ErrorHandling'.
TEST_F( dia_UTUCoreFSM, test_evPluginValidationError_InState_ValidatePlugins )
{
   setState_ValidatePlugins();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginValidationError, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[0] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins in DeferredEvent and evPluginValidationError received in state 'ValidatePlugins'
///
/// Expected result:
///    Expect state 'LoadPlugins'.
TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evLoadPlugins_received_evPluginValidationError_InState_ValidatePlugins )
{
   setState_LoadPlugins();
   //with deferred event as evLoadPlugins
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsLoaded, nullptr );
   EXPECT_STREQ( "ValidatePlugins", mpFSM->getStateName() );

   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginValidationError, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_PLUGINS, mCallbackSequence[0] );
   EXPECT_STREQ( "LoadPlugins", mpFSM->getStateName() );
}

/// Description:
///    test evThreadContextSwitch received in state 'ValidatePlugins'
///
/// Expected result:
///    Expect state 'ValidateState'.
TEST_F( dia_UTUCoreFSM, test_evThreadContextSwitch_InState_ValidatePlugins )
{
   setState_ValidatePlugins();
   mpFSM->acceptEvent( dia_uCoreFSM::evThreadContextSwitch, nullptr );
   EXPECT_STREQ( "ValidatePlugins", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins received in state 'ValidatePlugins'
///
/// Expected result:
///    Expect state 'ValidateState'.
TEST_F( dia_UTUCoreFSM, test_evLoadPlugins_InState_ValidatePlugins )
{
   setState_ValidatePlugins();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   EXPECT_STREQ( "ValidatePlugins", mpFSM->getStateName() );
}

/// Description:
///    test evPluginsValidated received in state 'ValidatePlugins'
///
/// Expected result:
///    Expect state 'ValidateState'.
TEST_F( dia_UTUCoreFSM, test_evPluginsValidated_InState_ValidatePlugins )
{
   setState_ValidatePlugins();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsValidated, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESOLVE_PLUGIN_DEPENDENCIES, mCallbackSequence[0] );
   EXPECT_STREQ( "ResolvePluginDependencies", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins in DeferredEvent and received in state 'ValidatePlugins'
///
/// Expected result:
///    Expect state 'ValidateState'.
TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evLoadPlugins_received_evPluginsValidated_InState_ValidatePlugins )
{
   setState_ValidatePlugins();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsValidated, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESOLVE_PLUGIN_DEPENDENCIES, mCallbackSequence[0] );
   EXPECT_STREQ( "ResolvePluginDependencies", mpFSM->getStateName() );
}

/// Description:
///    test evPluginDependencyError received in state 'ResolvePluginDependencies'
///
/// Expected result:
///    Expect state 'ErrorHandling'.
TEST_F( dia_UTUCoreFSM, test_evPluginDependencyError_InState_ResolvePluginDependencies )
{
   setState_ResolvePluginDependencies();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginDependencyError, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[0] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins in DeferredEvent and evPluginDependencyError received in state 'ResolvePluginDependencies'
///
/// Expected result:
///    Expect state 'LoadPlugins'.
TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evLoadPlugins_Received_evPluginDependencyError_InState_ResolvePluginDependencies )
{
   setState_ResolvePluginDependencies();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginDependencyError, nullptr );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_PLUGINS, mCallbackSequence[0] );
   ASSERT_EQ( 1U, mTop );
   EXPECT_STREQ( "LoadPlugins", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins in DeferredEvent and evPluginsDependenciesOk received in state 'ResolvePluginDependencies'
///
/// Expected result:
///    Expect state 'InstallPlugins'.
TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evLoadPlugins_Received_evPluginsDependenciesOk_InState_ResolvePluginDependencies )
{
   setState_ResolvePluginDependencies();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsDependenciesOk, nullptr );
   EXPECT_EQ( DIA_FSM_ACTION_INSTALL_PLUGINS, mCallbackSequence[0] );
   ASSERT_EQ( 1U, mTop );
   EXPECT_STREQ( "InstallPlugins", mpFSM->getStateName() );
}

/// Description:
///    test evThreadContextSwitch  received in state 'ResolvePluginDependencies'
///
/// Expected result:
///    Expect state 'ResolvePluginDependencies'.
TEST_F( dia_UTUCoreFSM, test_evThreadContextSwitch_InState_ResolvePluginDependencies )
{
   setState_ResolvePluginDependencies();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evThreadContextSwitch, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_EVENT, mCallbackSequence[0] );
   EXPECT_STREQ( "ResolvePluginDependencies", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins received in state 'ResolvePluginDependencies'
///
/// Expected result:
///    Expect state 'ResolvePluginDependencies'.
TEST_F( dia_UTUCoreFSM, test_evLoadPlugins_InState_ResolvePluginDependencies )
{
   setState_ResolvePluginDependencies();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "ResolvePluginDependencies", mpFSM->getStateName() );
}

/// Description:
///    test evThreadContextSwitch  received in state 'InstallPlugins'
///
/// Expected result:
///    Expect state 'InstallPlugins'.
TEST_F( dia_UTUCoreFSM, test_evThreadContextSwitch_InState_InstallPlugins )
{
   setState_InstallPlugins();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evThreadContextSwitch, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_EVENT, mCallbackSequence[0] );
   EXPECT_STREQ( "InstallPlugins", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins  received in state 'InstallPlugins'
///
/// Expected result:
///    Expect state 'InstallPlugins'.
TEST_F( dia_UTUCoreFSM, test_evLoadPlugins_InState_InstallPlugins )
{
   setState_InstallPlugins();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "InstallPlugins", mpFSM->getStateName() );
}

/// Description:
///    test evPluginInstallationError received in state 'InstallPlugins'
///
/// Expected result:
///    Expect state 'InstallPlugins'.
TEST_F( dia_UTUCoreFSM, test_evPluginInstallationError_InState_InstallPlugins )
{
   setState_InstallPlugins();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginInstallationError, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[0] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins in DeferredEvent and evPluginInstallationError received in state 'InstallPlugins'
///
/// Expected result:
///    Expect state 'LoadPlugins'.
TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evLoadPlugins_Received_evPluginInstallationError_InState_InstallPlugins )
{
   setState_InstallPlugins();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginInstallationError, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_PLUGINS, mCallbackSequence[0] );
   EXPECT_STREQ( "LoadPlugins", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins in DeferredEvent and evPluginsInstalled received in state 'InstallPlugins'
///
/// Expected result:
///    Expect state 'ActivatePlugins'.
TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evLoadPlugins_Received_evPluginsInstalled_InState_InstallPlugins )
{
   setState_InstallPlugins();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsInstalled, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CONTEXT_MANAGER_RUN_INSTALL, mCallbackSequence[0] );
   EXPECT_STREQ( "ContextManagerRunInstall", mpFSM->getStateName() );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evContextManagerRunInstallFinished, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_ACTIVATE_PLUGINS, mCallbackSequence[0] );
   EXPECT_STREQ( "ActivatePlugins", mpFSM->getStateName() );
}

/// Description:
///    test evPluginInstallationError received in state 'ActivatePlugins'
///
/// Expected result:
///    Expect state 'InstallPlugins'.
TEST_F( dia_UTUCoreFSM, test_evPluginInstallationError_InState_ActivatePlugins )
{
   setState_ActivatePlugins();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginInstallationError, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[0] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins in DeferredEvent and evPluginInstallationError received in state 'ActivatePlugins'
///
/// Expected result:
///    Expect state 'LoadPlugins'.
TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evLoadPlugins_received_evPluginInstallationError_InState_ActivatePlugins )
{
   setState_ActivatePlugins();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginInstallationError, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_PLUGINS, mCallbackSequence[0] );
   EXPECT_STREQ( "LoadPlugins", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins received in state 'ActivatePlugins'
///
/// Expected result:
///    Expect state 'InstallPlugins'.
TEST_F( dia_UTUCoreFSM, test_evLoadPlugins_InState_ActivatePlugins )
{
   setState_ActivatePlugins();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "ActivatePlugins", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins in DeferredEvent and evPluginsActivated received in state 'ActivatePlugins'
///
/// Expected result:
///    Expect state 'InstallPlugins'.
TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evLoadPlugins_received_evPluginsActivated_InState_ActivatePlugins )
{
   setState_ActivatePlugins();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsActivated, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CONTEXT_MANAGER_RUN_ACTIVATE, mCallbackSequence[0] );
   EXPECT_STREQ( "ContextManagerRunActivate", mpFSM->getStateName() );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evContextManagerRunActivateFinished, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_PLUGINS, mCallbackSequence[0] );
   EXPECT_STREQ( "LoadPlugins", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTUCoreFSM, test_PluginInstallationError_InState_ContextManagerRunActive )
{
   setState_ActivatePlugins();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsActivated, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CONTEXT_MANAGER_RUN_ACTIVATE, mCallbackSequence[0U] );
   EXPECT_STREQ( "ContextManagerRunActivate", mpFSM->getStateName() );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginInstallationError, nullptr );
   EXPECT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_PLUGINS, mCallbackSequence[0U] );
   EXPECT_STREQ( "LoadPlugins", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTUCoreFSM, test_PluginInstallationError_InState_ContextManagerRunActive_DeferredEvents )
{
   setState_ActivatePlugins();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsActivated, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CONTEXT_MANAGER_RUN_ACTIVATE, mCallbackSequence[0U] );
   EXPECT_STREQ( "ContextManagerRunActivate", mpFSM->getStateName() );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginInstallationError, nullptr );
   EXPECT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_PLUGINS, mCallbackSequence[0U] );
   EXPECT_STREQ( "LoadPlugins", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTUCoreFSM, test_evThreadContextSwitch_InState_ContextManagerRunActive )
{
   setState_ActivatePlugins();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsActivated, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CONTEXT_MANAGER_RUN_ACTIVATE, mCallbackSequence[0U] );
   EXPECT_STREQ( "ContextManagerRunActivate", mpFSM->getStateName() );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evThreadContextSwitch, nullptr );
   EXPECT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_EVENT, mCallbackSequence[0U] );
   EXPECT_STREQ( "ContextManagerRunActivate", mpFSM->getStateName() );
}

/// Description:
///    test evThreadContextSwitch received in state 'ActivatePlugins'
///
/// Expected result:
///    Expect state 'InstallPlugins'.
TEST_F( dia_UTUCoreFSM, test_evThreadContextSwitch_InState_ActivatePlugins )
{
   setState_ActivatePlugins();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evThreadContextSwitch, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_EVENT, mCallbackSequence[0] );
   EXPECT_STREQ( "ActivatePlugins", mpFSM->getStateName() );
}

/// Description:
///    test evStateLeft received in state 'LeaveActiveState'
///
/// Expected result:
///    Expect state 'EnterRequestedState'.
TEST_F( dia_UTUCoreFSM, test_evStateLeft_InState_LeaveActiveState )
{
   setState_LeaveActiveState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evStateLeft, nullptr );
   EXPECT_EQ( DIA_FSM_ACTION_ENTER_REQUESTED_STATE, mCallbackSequence[0] );
   ASSERT_EQ( 1U, mTop );
   EXPECT_STREQ( "EnterRequestedState", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins in DeferredEvent and evStateLeft received in state 'LeaveActiveState'
///
/// Expected result:
///    Expect state 'EnterRequestedState'.
TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evLoadPlugins_Received_evStateLeft_InState_LeaveActiveState )
{
   setState_LeaveActiveState();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evStateLeft, nullptr );
   EXPECT_EQ( DIA_FSM_ACTION_ENTER_REQUESTED_STATE, mCallbackSequence[0] );
   ASSERT_EQ( 1U, mTop );
   EXPECT_STREQ( "EnterRequestedState", mpFSM->getStateName() );
}

/// Description:
///    test evStateLeavingError received in state 'LeaveActiveState'
///
/// Expected result:
///    Expect state 'ErrorHandling'.
TEST_F( dia_UTUCoreFSM, test_evStateLeavingError_InState_LeaveActiveState )
{
   setState_LeaveActiveState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evStateLeavingError, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[0] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins in DeferredEvent and evStateLeavingError received in state 'LeaveActiveState'
///
/// Expected result:
///    Expect state 'LoadPlugins'.
TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evLoadPlugins_Received_evStateLeavingError_InState_LeaveActiveState )
{
   setState_LeaveActiveState();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evStateLeavingError, nullptr );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_PLUGINS, mCallbackSequence[0] );
   ASSERT_EQ( 1U, mTop );
   EXPECT_STREQ( "LoadPlugins", mpFSM->getStateName() );
}

/// Description:
///    test evThreadContextSwitch received in state 'LeaveActiveState'
///
/// Expected result:
///    Expect state 'LeaveActiveState'.
TEST_F( dia_UTUCoreFSM, test_evThreadContextSwitch_InState_LeaveActiveState )
{
   setState_LeaveActiveState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evThreadContextSwitch, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_EVENT, mCallbackSequence[0] );
   EXPECT_STREQ( "LeaveActiveState", mpFSM->getStateName() );
}

/// Description:
///    test evRequestStateChange received in state 'LeaveActiveState'
///
/// Expected result:
///    Expect state 'LeaveActiveState'.
TEST_F( dia_UTUCoreFSM, test_evRequestStateChange_InState_LeaveActiveState )
{
   setState_LeaveActiveState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "LeaveActiveState", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins received in state 'LeaveActiveState'
///
/// Expected result:
///    Expect state 'LeaveActiveState'.
TEST_F( dia_UTUCoreFSM, test_evLoadPlugins_InState_LeaveActiveState )
{
   setState_LeaveActiveState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "LeaveActiveState", mpFSM->getStateName() );
}

/// Description:
///    test evError received in state 'RunningState'
///
/// Expected result:
///    Expect state 'ErrorHandling'.
TEST_F( dia_UTUCoreFSM, test_evError_InState_RunningState )
{
   setState_RunningState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evError, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[0] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins received in state 'RunningState'
///
/// Expected result:
///    Expect state 'LoadPlugins'.
TEST_F( dia_UTUCoreFSM, test_evLoadPlugins_InState_RunningState )
{
   setState_RunningState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_PLUGINS, mCallbackSequence[0] );
   ASSERT_EQ( 1U, mTop );
   EXPECT_STREQ( "LoadPlugins", mpFSM->getStateName() );
}

/// Description:
///    test evShutdown received in state 'RunningState'
///
/// Expected result:
///    Expect state 'ShuttingDown'.
TEST_F( dia_UTUCoreFSM, test_evShutdown_InState_RunningState )
{
   setState_RunningState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evShutdown, nullptr );
   ASSERT_EQ( 6U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_APPLICATION_STATE_MANAGER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_CONTEXT_MANAGER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_PLUGINS, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_CONTEXT_MANAGER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_PLUGINS, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_SHUTDOWN, mCallbackSequence[5] );
   EXPECT_STREQ( "ShuttingDown", mpFSM->getStateName() );
}

/// Description:
///    test evThreadContextSwitch received in state 'RunningState'
///
/// Expected result:
///    Expect state 'Running'.
TEST_F( dia_UTUCoreFSM, test_evThreadContextSwitch_InState_RunningState )
{
   setState_RunningState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evThreadContextSwitch, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_EVENT, mCallbackSequence[0] );
   EXPECT_STREQ( "Running", mpFSM->getStateName() );
}

/// Description:
///    test evTerminate received in state 'ShuttingDown'
///
/// Expected result:
///    Expect state 'Final'.
TEST_F( dia_UTUCoreFSM, test_evTerminate_InState_ShuttingDown )
{
   setState_ShuttingDown();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evTerminate, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_TERMINATE, mCallbackSequence[0] );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

/// Description:
///    test evThreadContextSwitch received in state 'ShuttingDown'
///
/// Expected result:
///    Expect state 'ShuttingDown'.
TEST_F( dia_UTUCoreFSM, test_evThreadContextSwitch_InState_ShuttingDown )
{
   setState_ShuttingDown();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evThreadContextSwitch, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_EVENT, mCallbackSequence[0] );
   EXPECT_STREQ( "ShuttingDown", mpFSM->getStateName() );
}

/// Description:
///    test evThreadContextSwitch received in state 'Uninitialized'
///
/// Expected result:
///    Expect state 'Uninitialized'.
TEST_F( dia_UTUCoreFSM, test_evThreadContextSwitch_InState_Uninitialized )
{
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evThreadContextSwitch, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_EVENT, mCallbackSequence[0] );
   EXPECT_STREQ( "Uninitialized", mpFSM->getStateName() );
}

/// Description:
///    test evStateEnteringError received in state 'EnterRequestedState'
///
/// Expected result:
///    Expect state 'ErrorHandling'.
TEST_F( dia_UTUCoreFSM, test_evStateEnteringError_InState_EnterRequestedState )
{
   setState_EnterRequestedStateState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evStateEnteringError, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[0] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins in DeferredEvent and evStateEnteringError received in state 'EnterRequestedState'
///
/// Expected result:
///    Expect state 'LoadPlugins'.
TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evLoadPlugins_Received_evStateEnteringError_InState_EnterRequestedState )
{
   setState_EnterRequestedStateState();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evStateEnteringError, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_PLUGINS, mCallbackSequence[0] );
   EXPECT_STREQ( "LoadPlugins", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins in DeferredEvent and evRequestedStateEntered received in state 'EnterRequestedState'
///
/// Expected result:
///    Expect state 'LoadPlugins'.
TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evLoadPlugins_Received_evRequestedStateEntered_InState_EnterRequestedState )
{
   setState_EnterRequestedStateState();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestedStateEntered, nullptr );
   ASSERT_EQ( 2U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_REQUESTED_STATE_ENTERED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_LOAD_PLUGINS, mCallbackSequence[1] );
   EXPECT_STREQ( "LoadPlugins", mpFSM->getStateName() );
}

/// Description:
///    test evThreadContextSwitch received in state 'EnterRequestedState'
///
/// Expected result:
///    Expect state 'EnterRequestedState'.
TEST_F( dia_UTUCoreFSM, test_evThreadContextSwitch_InState_EnterRequestedState )
{
   setState_EnterRequestedStateState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evThreadContextSwitch, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_EVENT, mCallbackSequence[0] );
   EXPECT_STREQ( "EnterRequestedState", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins received in state 'EnterRequestedState'
///
/// Expected result:
///    Expect state 'EnterRequestedState'.
TEST_F( dia_UTUCoreFSM, test_evLoadPlugins_InState_EnterRequestedState )
{
   setState_EnterRequestedStateState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "EnterRequestedState", mpFSM->getStateName() );
}

/// Description:
///    test evRequestStateChange received in state 'EnterRequestedState'
///
/// Expected result:
///    Expect state 'EnterRequestedState'.
TEST_F( dia_UTUCoreFSM, test_evRequestStateChange_InState_EnterRequestedState )
{
   setState_EnterRequestedStateState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "EnterRequestedState", mpFSM->getStateName() );
}

/// Description:
///    test evError received in state 'ErrorHandling'
///
/// Expected result:
///    Expect state 'ErrorHandling'.
TEST_F( dia_UTUCoreFSM, test_evError_InState_ErrorHandling )
{
   setState_ErrorHandlingState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evError, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ERROR, mCallbackSequence[0] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

/// Description:
///    test evFatalError received in state 'ErrorHandling'
///
/// Expected result:
///    Expect state 'ShuttingDown'.
TEST_F( dia_UTUCoreFSM, test_evFatalError_InState_ErrorHandling )
{
   setState_ErrorHandlingState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evFatalError, nullptr );
   ASSERT_EQ( 6U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_APPLICATION_STATE_MANAGER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_CONTEXT_MANAGER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_PLUGINS, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_CONTEXT_MANAGER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_PLUGINS, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_SHUTDOWN, mCallbackSequence[5] );
   EXPECT_STREQ( "ShuttingDown", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins in DeferredEvent and evFatalError received in state 'ErrorHandling'
///
/// Expected result:
///    Expect state 'ShuttingDown'.
TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evLoadPlugins_Received_evFatalError_InState_ErrorHandling )
{
   setState_ErrorHandlingState();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evFatalError, nullptr );
   ASSERT_EQ( 6U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_APPLICATION_STATE_MANAGER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_CONTEXT_MANAGER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_PLUGINS, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_CONTEXT_MANAGER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_PLUGINS, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_SHUTDOWN, mCallbackSequence[5] );
   EXPECT_STREQ( "ShuttingDown", mpFSM->getStateName() );
}

/// Description:
///    test evShutdown received in state 'ErrorHandling'
///
/// Expected result:
///    Expect state 'ShuttingDown'.
TEST_F( dia_UTUCoreFSM, test_evShutdown_InState_ErrorHandling )
{
   setState_ErrorHandlingState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evShutdown, nullptr );
   ASSERT_EQ( 6U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_APPLICATION_STATE_MANAGER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_CONTEXT_MANAGER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_PLUGINS, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_CONTEXT_MANAGER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_PLUGINS, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_SHUTDOWN, mCallbackSequence[5] );
   EXPECT_STREQ( "ShuttingDown", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins in DeferredEvent and evShutdown received in state 'ErrorHandling'
///
/// Expected result:
///    Expect state 'ShuttingDown'.
TEST_F( dia_UTUCoreFSM, test_DeferredEvent_evLoadPlugins_Received_evShutdown_InState_ErrorHandling )
{
   setState_ErrorHandlingState();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evShutdown, nullptr );
   ASSERT_EQ( 6U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_APPLICATION_STATE_MANAGER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_CONTEXT_MANAGER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE_PLUGINS, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_CONTEXT_MANAGER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_DEINSTALL_PLUGINS, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_SHUTDOWN, mCallbackSequence[5] );
   EXPECT_STREQ( "ShuttingDown", mpFSM->getStateName() );
}

/// Description:
///    test evThreadContextSwitch received in state 'ErrorHandling'
///
/// Expected result:
///    Expect state 'ShuttingDown'.
TEST_F( dia_UTUCoreFSM, test_evThreadContextSwitch_InState_ErrorHandling )
{
   setState_ErrorHandlingState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evThreadContextSwitch, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_EVENT, mCallbackSequence[0] );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

/// Description:
///    test evRequestStateChange received in state 'ErrorHandling'
///
/// Expected result:
///    Expect state 'ShuttingDown'.
TEST_F( dia_UTUCoreFSM, test_evRequestStateChange_InState_ErrorHandling )
{
   setState_ErrorHandlingState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

/// Description:
///    test evLoadPlugins received in state 'ErrorHandling'
///
/// Expected result:
///    Expect state 'ShuttingDown'.
TEST_F( dia_UTUCoreFSM, test_evLoadPlugins_InState_ErrorHandling )
{
   setState_ErrorHandlingState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   ASSERT_EQ( 0U, mTop );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

/// Description:
///    test evThreadContextSwitch received in state 'Final'
///
/// Expected result:
///    Expect state 'Final'.
TEST_F( dia_UTUCoreFSM, test_evThreadContextSwitch_InState_Final )
{
   setState_FinalState();
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evThreadContextSwitch, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_EVENT, mCallbackSequence[0] );
   EXPECT_STREQ( "Final", mpFSM->getStateName() );
}

/// Description:
///    test evPluginInstallationError in state ContextManagerRunInstall
///
/// Expected result:
///    Expect state 'ErrorHandling'.
TEST_F( dia_UTUCoreFSM, test_evPluginInstallationError_in_state_ContextManagerRunInstall )
{
   setState_InstallPlugins();
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsInstalled, nullptr );
   EXPECT_STREQ( "ContextManagerRunInstall", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginInstallationError, nullptr );
   EXPECT_STREQ( "ErrorHandling", mpFSM->getStateName() );
}

/// Description:
///    test evPluginInstallationError in state ContextManagerRunInstall where a deferred event is present
///
/// Expected result:
///    Expect state 'ErrorHandling'.
TEST_F( dia_UTUCoreFSM, test_evPluginInstallationError_in_state_ContextManagerRunInstall_DeferredEvent )
{
   setState_InstallPlugins();
   mpFSM->acceptEvent( dia_uCoreFSM::evLoadPlugins, nullptr );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsInstalled, nullptr );
   EXPECT_STREQ( "ContextManagerRunInstall", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginInstallationError, nullptr );
   EXPECT_STREQ( "LoadPlugins", mpFSM->getStateName() );
}

/// Description:
///    test evThreadContextSwitch in state ContextManagerRunInstall
///
/// Expected result:
///    Expect state 'ContextManagerRunInstall'
TEST_F( dia_UTUCoreFSM, test_evThreadContextSwitch_in_state_ContextManagerRunInstall )
{
   setState_InstallPlugins();
   mpFSM->acceptEvent( dia_uCoreFSM::evPluginsInstalled, nullptr );
   EXPECT_STREQ( "ContextManagerRunInstall", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_uCoreFSM::evThreadContextSwitch, nullptr );
   EXPECT_STREQ( "ContextManagerRunInstall", mpFSM->getStateName() );
}

/// Description:
///    test evTerminate in state Restarting
///
/// Expected result:
///    Expect state 'Initializing'
TEST_F( dia_UTUCoreFSM, test_evTerminate_in_RestartingState )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mpFSM->acceptEvent( dia_uCoreFSM::evRestart, nullptr );
   EXPECT_STREQ( "Restarting", mpFSM->getStateName() );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evTerminate, nullptr );
   ASSERT_EQ( 2U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_PREPARE_RESTART, mCallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_START_INITIALIZING, mCallbackSequence[1U] );
   EXPECT_STREQ( "Initializing", mpFSM->getStateName() );
}

/// Description:
///    test evThreadContextSwitch in state Restarting
///
/// Expected result:
///    Expect state 'Restarting'
TEST_F( dia_UTUCoreFSM, test_evThreadContextSwitch_in_RestartingState )
{
   setState_Initializing();
   mpFSM->acceptEvent( dia_uCoreFSM::evRequestStateChange, nullptr );
   mpFSM->acceptEvent( dia_uCoreFSM::evRestart, nullptr );
   EXPECT_STREQ( "Restarting", mpFSM->getStateName() );
   mTop = 0U;
   mpFSM->acceptEvent( dia_uCoreFSM::evThreadContextSwitch, nullptr );
   ASSERT_EQ( 1U, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_EVENT, mCallbackSequence[0] );
   EXPECT_STREQ( "Restarting", mpFSM->getStateName() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTUCoreFSM, createFSM_nullptrParameters )
{
   EXPECT_FALSE( dia_uCoreFSM::Fsm::createFSM( nullptr, nullptr ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTUCoreFSM, resetFsm )
{
   mpFSM->reset();
}

// ------------------------------------------------------------------------------------------------

#ifdef CTC_TOOL_HAS_BEEN_REPAIRED_TO_NOT_COUNT_OVERALL_LINES_TWICE_IF_CPP_IS_INCLUDED
// Test several functions of fsmBody
TEST_F( dia_UTUCoreFSM, fsmBody_severalFunctions )
{
   FsmUCoreBehaviourMock behaviour;

   dia_uCoreFSM::FsmBody body( &behaviour );

   EXPECT_EQ( nullptr, body.getStateName() );
   body.reset(); // for coverage call

   dia_uCoreFSM::FsmEvent event;
   void**                 arg { nullptr };

   EXPECT_FALSE( body.getEvent( event, arg ) );
   EXPECT_FALSE( body.getDeferredEvent( event, arg ) );

   EXPECT_TRUE( body.addEvent( event, arg ) );
   EXPECT_TRUE( body.addDeferredEvent( event, arg ) );

   dia_uCoreFSM::ActivatePluginsState fsmState;

   body.setState( &fsmState );

   // No event available yet
   body.processEvents();

   // Add an unknown event to process
   ASSERT_TRUE( body.addEvent( dia_uCoreFSM::FsmEvent::evUnknown, nullptr ) );
   body.processEvents();

   ASSERT_TRUE( body.addEvent( dia_uCoreFSM::FsmEvent::evUnknown, nullptr ) );
   // for coverage in processEvents set nullptr state
   body.setState( nullptr );
   body.processEvents();
}

// ------------------------------------------------------------------------------------------------

// Test some events on dia_uCoreFSM::FsmState
TEST_F( dia_UTUCoreFSM, callEvents_fsmState )
{
   FsmUCoreBehaviourMock behaviour;

   dia_uCoreFSM::FsmBody body( &behaviour );

   FsmUCoreStateDerived fsmState;

   ASSERT_STREQ( fsmState.getStateName(), "" );
   ASSERT_EQ( fsmState.getParent(), nullptr );
   ASSERT_NO_THROW( fsmState.exit( body, behaviour, nullptr ) );
   ASSERT_NO_THROW( fsmState.reset() );
}
#endif

} // namespace ukernel

} // namespace dia
