//! @copyright 2021-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <memory>
#include <dia_Factory.h>
#include <dia_ApplicationStateManagementAdapter.h>
#include <dia_MicroCore.h>
#include <dia_Profiler.h>

using ::testing::Return;

// mock ara::runtime
#include <ara/runtime.h>
#include <ara/diag_error_domain.h>

// mocks
void dia::ukernel::Profiler::initializeFitnessFunctions()
{
}

void dia::ukernel::Profiler::createMeteringPoint( UID /*id*/, std::string /*name*/ )
{
}

bool dia::ukernel::Profiler::isActivated()
{
   return s_isActivated;
}

void dia::ukernel::Profiler::activate()
{
   s_isActivated = true;
}

void dia::ukernel::Profiler::deactivate()
{
   s_isActivated = false;
}

bool dia::ukernel::Profiler::s_isActivated { false };

namespace ara {

Runtime* Runtime::mpInstance { nullptr };

}

// Mock for ara/core/initialization
#include "mocks/ara/core/initialization.h"
std::weak_ptr<AraCoreInitializationMock> araCoreInitializationMock_ptr;

namespace dia {

bool IS_SET_CORE_AFFINITY_SINGLE_CORE_SUCCESS { true };

namespace ukernel {

std::shared_ptr<Factory>                           Factory::mpInstance { nullptr };
std::unique_ptr<ApplicationStateManagementAdapter> MicroCore::m_pAppStateAdapter { nullptr };

tDiaResult Logger::evaluateCommandLineArguments()
{
   return DIA_SUCCESS;
}

} // namespace ukernel

} // namespace dia

extern int main_ut( int argc, char** argv );

/// Test of main_ut function without error.
/// Expected result: return 0 (DIA_SUCCESS).
TEST( main_ut, mainWithoutError )
{
   // Set up mock object
   auto ara_core_init_mock = std::make_shared<AraCoreInitializationMock>();

   araCoreInitializationMock_ptr = ara_core_init_mock;

   EXPECT_CALL( *ara_core_init_mock, Initialize() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( *ara_core_init_mock, Deinitialize() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   int result = main_ut( 1, nullptr );

   ASSERT_EQ( 0, result );
}

/// Test of main_ut function with metering activated without error.
/// Expected result: return 0 (DIA_SUCCESS).
TEST( main_ut, mainWithMeteringActivated )
{
   dia::ukernel::Profiler::activate();
   // Set up mock object
   auto ara_core_init_mock = std::make_shared<AraCoreInitializationMock>();

   araCoreInitializationMock_ptr = ara_core_init_mock;

   EXPECT_CALL( *ara_core_init_mock, Initialize() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( *ara_core_init_mock, Deinitialize() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   int result = main_ut( 1, nullptr );

   ASSERT_EQ( 0, result );
   dia::ukernel::Profiler::deactivate();
}

/// Test of main_ut function with initialize returns error.
/// Expected result: return 1 (DIA_FAILED).
TEST( main_ut, mainWithInitializeReturnError )
{
   // Set up mock object
   auto ara_core_init_mock = std::make_shared<AraCoreInitializationMock>();

   araCoreInitializationMock_ptr = ara_core_init_mock;
   EXPECT_CALL( *ara_core_init_mock, Initialize() )
   .Times( 1 )
   .WillOnce( Return( ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError ) ) );
   int result = main_ut( 1, nullptr );

   ASSERT_EQ( 1, result );
}

/// Test of main_ut function with deinitialize returns error.
/// Expected result: return 1 (DIA_FAILED).
TEST( main_ut, mainWithDeinitializeReturnError )
{
   // Set up mock object
   auto ara_core_init_mock = std::make_shared<AraCoreInitializationMock>();

   araCoreInitializationMock_ptr = ara_core_init_mock;
   EXPECT_CALL( *ara_core_init_mock, Initialize() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( *ara_core_init_mock, Deinitialize() )
   .Times( 1 )
   .WillOnce( Return( ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError ) ) );
   int result = main_ut( 1, nullptr );

   ASSERT_EQ( 1, result );
}

/// Test of main_ut function with failed evaluateCommandLineArguments.
/// Expected result: display fatal error and return 0.
TEST( main_ut, main_with_failed_evaluateCommandLineArguments )
{
   // Set up mock object
   auto ara_core_init_mock { std::make_shared<AraCoreInitializationMock>() };

   araCoreInitializationMock_ptr = ara_core_init_mock;
   EXPECT_CALL( *ara_core_init_mock, Initialize() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( *ara_core_init_mock, Deinitialize() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );

   dia::ukernel::MicroCore::resultOfEvaluateCommandLineArguments = false;
   int result { main_ut( 1, nullptr ) };

   dia::ukernel::MicroCore::resultOfEvaluateCommandLineArguments = true;

   ASSERT_EQ( 0, result );
}

/// Test of main_ut function when failing to create instance of micro core.
/// Expected result: return 0 (DIA_SUCCESS).
TEST( main_ut, mainFailToCreateMicroCore )
{
   // Set up mock object
   auto ara_core_init_mock = std::make_shared<AraCoreInitializationMock>();

   araCoreInitializationMock_ptr                             = ara_core_init_mock;
   dia::ukernel::MicroCore::isReturnNullPtrForCreateInstance = true;
   EXPECT_CALL( *ara_core_init_mock, Initialize() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( *ara_core_init_mock, Deinitialize() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   int result = main_ut( 1, nullptr );

   ASSERT_EQ( 0, result );
   dia::ukernel::MicroCore::isReturnNullPtrForCreateInstance = false;
}

/// Test of main_ut function when failing to set core affinity single core.
/// Expected result: return 1 (DIA_FAILED).
TEST( main_ut, mainWithSetCoreAffinitySingleCoreError )
{
   dia::IS_SET_CORE_AFFINITY_SINGLE_CORE_SUCCESS = false;
   int result = main_ut( 1, nullptr );

   ASSERT_EQ( 1, result );
   dia::IS_SET_CORE_AFFINITY_SINGLE_CORE_SUCCESS = true;
}
