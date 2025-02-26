/*!
 * \file
 *
 * \brief      Unittest for main function of rb-dm
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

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
   return false;
}

bool dia::ukernel::Profiler::m_isActivated { false };

namespace ara {

Runtime* Runtime::mpInstance { nullptr };

}

// Mock for ara/core/initialization
#include "mocks/ara/core/initialization.h"
std::weak_ptr<AraCoreInitializationMock> araCoreInitializationMock_ptr;

namespace dia {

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

///<dt>Description</dt><dd>Test of main_ut function without error.</dd>
///<dt>Expected result</dt><dd>return 0 (DIA_SUCCESS).</dd>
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

///<dt>Description</dt><dd>Test of main_ut function with initialize returns error.</dd>
///<dt>Expected result</dt><dd>return 1 (DIA_FAILED).</dd>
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

///<dt>Description</dt><dd>Test of main_ut function with deinitialize returns error.</dd>
///<dt>Expected result</dt><dd>return 1 (DIA_FAILED).</dd>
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

///<dt>Description</dt><dd>Test of main_ut function with mConfigFilePathAvailable is false.</dd>
///<dt>Expected result</dt><dd>display fatal error and return 0.</dd>
TEST( main_ut, mainWithmConfigFilePathAvailableFalse )
{
   // Set up mock object
   auto ara_core_init_mock = std::make_shared<AraCoreInitializationMock>();

   araCoreInitializationMock_ptr                     = ara_core_init_mock;
   dia::ukernel::MicroCore::mConfigFilePathAvailable = false;
   EXPECT_CALL( *ara_core_init_mock, Initialize() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   EXPECT_CALL( *ara_core_init_mock, Deinitialize() ).Times( 1 ).WillOnce( Return( ara::core::Result<void>::FromValue() ) );
   int result = main_ut( 1, nullptr );

   ASSERT_EQ( 0, result );
   dia::ukernel::MicroCore::mConfigFilePathAvailable = true;
}
