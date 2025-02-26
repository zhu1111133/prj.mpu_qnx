//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <dia_ApplicationStateManager.h>
#include <mocks/ara/exec/execution_client.h>
#include <dia_ApplicationStateManagementAdapterVRTE.h>
#include <dia_MicroCore.h>
#include <dia_utilities.h>
#include <dia_Profiler.h>
#include <csignal.h>

using ::testing::_;
using ::testing::DoAll;
using ::testing::Invoke;
using ::testing::Return;
using ::testing::SetArrayArgument;

__sighandler_t signal( int __sig, __sighandler_t __handler )
{
   return static_cast<__sighandler_t>( SignalMock::GetDelegatee().signal( __sig, __handler ) );
}

// mocks
void dia::ukernel::Profiler::createMeteringPoint( UID /*id*/, std::string /*name*/ )
{
}

bool dia::ukernel::Profiler::isActivated()
{
   return false;
}

bool dia::ukernel::Profiler::s_isActivated { false };

//! unittest class for ApplicationStateManagementAdapterVRTE
class UTApplicationStateManagementAdapterVRTE
   : public ::testing::Test
{
public:

   void SetUp() override;
   void TearDown() override;

   std::unique_ptr<dia::ukernel::ApplicationStateManagementAdapterVRTE> m_pTestObject;

   static dia::ukernel::ApplicationStateManager* m_pApplicationStateManager;
   static dia::ukernel::MicroCore*               m_pMicroCoreMock;

   static bool m_getInstanceOfMicroCoreWillReturnNullptr;
   static bool m_getInstanceOfApplicationStateManagerWillReturnNullptr;

   SignalMock* signalMock { nullptr };
};

// init static variables of UTApplicationStateManagementAdapterVRTE
dia::ukernel::ApplicationStateManager* UTApplicationStateManagementAdapterVRTE::m_pApplicationStateManager { nullptr };
dia::ukernel::MicroCore*               UTApplicationStateManagementAdapterVRTE::m_pMicroCoreMock { nullptr };
bool                                   UTApplicationStateManagementAdapterVRTE::m_getInstanceOfMicroCoreWillReturnNullptr { false };
bool                                   UTApplicationStateManagementAdapterVRTE::m_getInstanceOfApplicationStateManagerWillReturnNullptr { false };

//! setup method
void UTApplicationStateManagementAdapterVRTE::SetUp()
{
   m_pTestObject = std::make_unique<dia::ukernel::ApplicationStateManagementAdapterVRTE>();
   ASSERT_NE( nullptr, m_pTestObject );

   m_pApplicationStateManager = new dia::ukernel::ApplicationStateManager();
   ASSERT_NE( nullptr, m_pApplicationStateManager );

   m_pMicroCoreMock = new dia::ukernel::MicroCore();
   ASSERT_NE( nullptr, m_pMicroCoreMock );
   m_pMicroCoreMock->resetMockVariables();

   ara::exec::ExecutionClient::m_ReportExecutionStateWasCalled       = 0;
   ara::exec::ExecutionClient::m_LastExecutionStateIsValid           = false;
   ara::exec::ExecutionClient::m_ReportExecutionStateWillReturnError = false;
   ara::exec::ExecutionClient::m_ReportExecutionStateReturnedError   = false;

   m_getInstanceOfMicroCoreWillReturnNullptr               = false;
   m_getInstanceOfApplicationStateManagerWillReturnNullptr = false;

   signalMock = new SignalMock();
}

//! teardown method
void UTApplicationStateManagementAdapterVRTE::TearDown()
{
   delete m_pMicroCoreMock;
   m_pMicroCoreMock = nullptr;

   delete m_pApplicationStateManager;
   m_pApplicationStateManager = nullptr;

   m_pTestObject = nullptr;
}

// Begin of Mock-Stuff

namespace dia {

namespace ukernel {

//! mock method of ApplicationStateManager
ApplicationStateManager* getInstanceOfApplicationStateManager()
{
   if( UTApplicationStateManagementAdapterVRTE::m_getInstanceOfApplicationStateManagerWillReturnNullptr )
   {
      return nullptr;
   }

   return UTApplicationStateManagementAdapterVRTE::m_pApplicationStateManager;
}

// init static variables of MicroCore-Mock
uint16_t MicroCore::m_NumberOfAcceptEventCalled { 0u };
uint16_t MicroCore::m_NumberOfPostEventCalled { 0u };

//! mock method of MicroCore
MicroCore* getInstanceOfMicroCore()
{
   if( UTApplicationStateManagementAdapterVRTE::m_getInstanceOfMicroCoreWillReturnNullptr )
   {
      return nullptr;
   }

   return UTApplicationStateManagementAdapterVRTE::m_pMicroCoreMock;
}

} // namespace ukernel

} // namespace dia

namespace ara {

namespace exec {

// init static variables of ExecutionClient-Mock
uint16_t       ExecutionClient::m_ReportExecutionStateWasCalled { 0 };
ExecutionState ExecutionClient::m_LastExecutionState;
bool           ExecutionClient::m_LastExecutionStateIsValid { false };
bool           ExecutionClient::m_ReportExecutionStateWillReturnError { false };
bool           ExecutionClient::m_ReportExecutionStateReturnedError { false };

} // namespace exec

} // namespace ara


// Begin of test section

// Test handleSignal() good case
// Expected result: requestApplicationStateChange with correct parameter was called.
TEST_F( UTApplicationStateManagementAdapterVRTE, handleSignal_SIGTERM )
{
   EXPECT_CALL( *UTApplicationStateManagementAdapterVRTE::m_pApplicationStateManager, requestApplicationStateChange( "Shutdown" ) );
   m_pTestObject->handleSignal( SIGTERM );
}

// Test handleSignal() good case
// Expected result: requestApplicationStateChange with correct parameter was called.
TEST_F( UTApplicationStateManagementAdapterVRTE, handleSignal_fail_UnhandledSignal )
{
   m_pTestObject->handleSignal( SIGSTOP ); //!< sending SIGSTOP which will not be handled in handleSignal()
   // no test possible, check manually if no GoogleMock-Unexpected Call will be given out.
}

// Test handleSignal() fail_ApplicationStateManagerIsNullptr
// Expected result: no requestApplicationStateChange was called.
TEST_F( UTApplicationStateManagementAdapterVRTE, handleSignal_fail_ApplicationStateManagerIsNullptr )
{
   UTApplicationStateManagementAdapterVRTE::m_getInstanceOfApplicationStateManagerWillReturnNullptr = true;

   m_pTestObject->handleSignal( SIGTERM ); //!< sending SIGSTOP which will not be handled in handleSignal()

   // no test possible, check manually if no GoogleMock-Unexpected Call will be given out.
}

// Test onRunningStateEntered()
// Expected result: ReportExecutionStateWasCalled was called with parameter kRunning.
TEST_F( UTApplicationStateManagementAdapterVRTE, onRunningStateEntered )
{
   m_pTestObject->onRunningStateEntered();
   EXPECT_EQ( 1u, ara::exec::ExecutionClient::m_ReportExecutionStateWasCalled );
   ASSERT_TRUE( ara::exec::ExecutionClient::m_LastExecutionStateIsValid );
   EXPECT_EQ( ara::exec::ExecutionState::kRunning, ara::exec::ExecutionClient::m_LastExecutionState );
}

// Test onRunningStateEntered() fail
// Expected result: ReportExecutionStateWasCalled was called with parameter kRunning.
TEST_F( UTApplicationStateManagementAdapterVRTE, onRunningStateEntered_fail )
{
   ara::exec::ExecutionClient::m_ReportExecutionStateWillReturnError = true;

   m_pTestObject->onRunningStateEntered();
   EXPECT_EQ( 1u, ara::exec::ExecutionClient::m_ReportExecutionStateWasCalled );
   ASSERT_TRUE( ara::exec::ExecutionClient::m_LastExecutionStateIsValid );
   EXPECT_EQ( ara::exec::ExecutionState::kRunning, ara::exec::ExecutionClient::m_LastExecutionState );
   EXPECT_TRUE( ara::exec::ExecutionClient::m_ReportExecutionStateReturnedError );
}

// Test onShutdownStateEntered()
// Expected result: dia::ukernel::MicroCore::postEvent was called.
TEST_F( UTApplicationStateManagementAdapterVRTE, onShutdownStateEntered )
{
   m_pTestObject->onShutdownStateEntered();

   EXPECT_EQ( 1u, dia::ukernel::MicroCore::m_NumberOfPostEventCalled );
}

// Test onShutdownStateEntered() fail_MicroCoreIsNullptr
// Expected result: getInstanceOfMicroCore() return nullptr
TEST_F( UTApplicationStateManagementAdapterVRTE, onShutdownStateEntered_fail_MicroCoreIsNullptr )
{
   m_getInstanceOfMicroCoreWillReturnNullptr = true;

   m_pTestObject->onShutdownStateEntered();
   EXPECT_EQ( 0u, dia::ukernel::MicroCore::m_NumberOfPostEventCalled );
}


// Test makeApplicationStates()
// Expected result: AppStateRepo contains 2 elements (Running / Shutdown)
TEST_F( UTApplicationStateManagementAdapterVRTE, makeApplicationStates )
{
   std::unique_ptr<std::map<dia::UID, std::shared_ptr<dia::ukernel::ApplicationState>>> l_AppStateRepo = m_pTestObject->makeApplicationStates();

   ASSERT_NE( nullptr, l_AppStateRepo );
   ASSERT_EQ( 2u, l_AppStateRepo->size() );

   EXPECT_NE( l_AppStateRepo->end(), l_AppStateRepo->find( UID_FROM_STRING( "Running" ) ) );
   EXPECT_NE( l_AppStateRepo->end(), l_AppStateRepo->find( UID_FROM_STRING( "Shutdown" ) ) );
}

// Test start()
// Expected result: requestApplicationStateChange was called with parameter 'Running' / postEvent was called
TEST_F( UTApplicationStateManagementAdapterVRTE, start )
{
   EXPECT_CALL( *UTApplicationStateManagementAdapterVRTE::m_pApplicationStateManager, requestApplicationStateChange( "Running" ) );
   EXPECT_CALL( *signalMock, signal( 15, _ ) ).Times( 1 ).WillOnce( Return( ( (__sighandler_t) 0 ) ) );
   EXPECT_EQ( dia::DIA_SUCCESS, m_pTestObject->start() );
   EXPECT_EQ( 1u, dia::ukernel::MicroCore::m_NumberOfPostEventCalled );
   delete signalMock;
   signalMock = nullptr;
}

// Test start() fail_MicroCoreIsNullptr
// Expected result: MicroCore is nullptr
TEST_F( UTApplicationStateManagementAdapterVRTE, start_fail_MicroCoreIsNullptr )
{
   m_getInstanceOfMicroCoreWillReturnNullptr = true;
   EXPECT_CALL( *signalMock, signal( 15, _ ) ).Times( 1 ).WillOnce( Return( ( (__sighandler_t) 0 ) ) );
   EXPECT_EQ( dia::DIA_FAILED, m_pTestObject->start() );
   EXPECT_EQ( 0u, dia::ukernel::MicroCore::m_NumberOfPostEventCalled );
   delete signalMock;
   signalMock = nullptr;
}

// Test start() fail_ApplicationStateManager
// Expected result: ApplicationStateManager is nullptr
TEST_F( UTApplicationStateManagementAdapterVRTE, start_fail_ApplicationStateManagerIsNullptr )
{
   UTApplicationStateManagementAdapterVRTE::m_getInstanceOfApplicationStateManagerWillReturnNullptr = true;
   EXPECT_CALL( *signalMock, signal( 15, _ ) ).Times( 1 ).WillOnce( Return( ( (__sighandler_t) 0 ) ) );
   EXPECT_EQ( dia::DIA_FAILED, m_pTestObject->start() );
   delete signalMock;
   signalMock = nullptr;
}

// Test start() start_fail_signalReturnsError
// Expected result: ApplicationStateManager is nullptr
TEST_F( UTApplicationStateManagementAdapterVRTE, start_fail_signalReturnsError )
{
   UTApplicationStateManagementAdapterVRTE::m_getInstanceOfApplicationStateManagerWillReturnNullptr = true;
   EXPECT_CALL( *signalMock, signal( 15, _ ) ).Times( 1 ).WillOnce( Return( ( (__sighandler_t) -1 ) ) );
   EXPECT_DEATH(
   {
      m_pTestObject->start();
      delete signalMock;
      signalMock = nullptr;
   }, _ );
}

// Test stop()
// Expected result: method returns DIA_SUCCESS
TEST_F( UTApplicationStateManagementAdapterVRTE, stop )
{
   EXPECT_EQ( dia::DIA_SUCCESS, m_pTestObject->stop() );
}
