//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file      main.cpp
/// @brief     Main entry point for Flat Buffer tests
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    David Bogdan
//====================================================================================

#include <fcntl.h>
#include <limits.h>
#include <memory>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define private public
#include "cfgldr/ar-21-11/exm_flatcfg_generated.h"
#include "cfgldr/FlatCfgUtils.hpp"
#undef private
#include "mocks/Mock_ExmFlatCfg.hpp"
#include "mocks/Mock_FlatbufferParser.hpp"

#include "TestMacros.hpp"
#include "gtest/gtest.h"

namespace exm
{
namespace testing
{
/// @brief Fixture for ConfigDriver testing
/// @page ConfigDriver_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigDriver_UT
///      :id: TS_UT_ConfigDriver
///      :status: accepted
///      :tests: SC_EXM_CFGLDR
///      :tags:
///         test_equi_class,
///         no_test_boundary,
///         test_fault_inj
///
///      **Test Environment**
///         The script `ut_setup.py` is used to build the unit tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls the script `ut_run.py` to handle the test execution.
///         The build artifacts are the test executables and various dynamic and static libraries.
///         The target image for the Unit tests downloads the required libraries from conan packages.
///
///      **Test Preparation**
///         The Unit Tests are run via the `ut_run.py` script. Once the tests are built, they are copied over to the QEMU machine.
///         Each test is run sequentially due to various system calls which may affect the results if run parallelly. The test script opens a SSH connection to the QEMU machine and runs the test executable.
///         The script collects both the manner in which the test finishes and its output for creating the test reports which will be available as artifacts and also for generating the documentation.
///
///      **Test Scope**
///
///         This unit test case is to verify the functionalities of cfgldr::IConfigLoaderDriver class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for cfgldr::IConfigLoaderDriver class.
///
///      **Test Method Rationales**
///
///         The methods do not use the numeric input values, but rather pass them to other functions, or they are not directly included
///         in any mathematical operations or array accesing, so therefore boundary testing is not applicable.
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: ConfigDriver_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ConfigDriver_UT
class ConfigDriver_UT : public ::testing::Test
{
public:
    ConfigDriver_UT();

    virtual ~ConfigDriver_UT();

    virtual void SetUp();

    virtual void TearDown();

protected:
    ::exm::testing::Mock_FlatBufferParser* m_mockFlatBufferParser_p;
    ::exm::cfgldr::IConfigLoaderDriver* instance;
};

ConfigDriver_UT::ConfigDriver_UT()
{
    m_mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ON_CALL(*m_mockFlatBufferParser_p, reloadConfiguration()).WillByDefault(::testing::Return(StdReturnType::OK));
    instance = new ::exm::cfgldr::FlatCfgUtils(m_mockFlatBufferParser_p);
}

ConfigDriver_UT::~ConfigDriver_UT()
{
    delete instance;
    m_mockFlatBufferParser_p = nullptr; // Should be deallocated inside FlatCfgUtils due to unique_ptr
}

void ConfigDriver_UT::SetUp()
{
    setenv("ECUCFG_ENV_VAR_ROOTFOLDER", "", 1);
}
void ConfigDriver_UT::TearDown()
{
    unsetenv("ECUCFG_ENV_VAR_ROOTFOLDER");
}

/* This is an example UT included to demonstrate the use of the mocked EXMFlatbuffer*/
TEST_F(ConfigDriver_UT, exampleGetStartupConfigShortnamesOfProcessTest)
{
    // Mock return of Process struct
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    EXMFlatBuffer::Process process;

    EXPECT_CALL(*m_mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

    //  Mock return of ProcessStartupConfig struct from Process struct
    EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
    EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
    const ara::core::String dummyNameProcessConfig = {'d', 'p', 'c', '_', 'n', 'a', 'm', 'e'};
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
    mockProcessStartupConfigVec.push_back(&processStartupConfig);

    EXPECT_CALL(mockProcess, startupConfig())
            .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                    &mockProcessStartupConfigVec)));

    EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

    // Successful call to getStartupConfigShortnamesOfProcess
    exm::cfgldr::IConfigLoaderDriver::ShortNames startupCfgShortNames;
    ::exm::cfgldr::IConfigLoaderDriver::ShortName dummyNameProcess;

    ASSERT_EQ(instance->getStartupConfigShortnamesOfProcess(dummyNameProcess, startupCfgShortNames), StdReturnType::OK);

    EXMFlatBuffer::s_mockProcess_p = nullptr;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = nullptr;
}
#if 0
TEST_F(ConfigDriver_UT, isOperational)
{
    ASSERT_EQ(instance->isOperational(), true);
}

TEST_F(ConfigDriver_UT, getModeDeclarationsOfModeGroup)
{
    ::exm::cfgldr::IConfigLoaderDriver::FGSsArPathList container;
    ::exm::cfgldr::IConfigLoaderDriver::AutosarArPath name;

    // Testing the function returns ERROR when mode group shortname is invalid
    ASSERT_OK(name.TrySetNonEmptyStr("Item"));
    ASSERT_ERR(instance->getModeDeclarationsOfModeGroup(name, container));

    // Testing the function returns OK when the name is valid
    ASSERT_OK(name.TrySetNonEmptyStr("MachineFG"));
    ASSERT_OK(instance->getModeDeclarationsOfModeGroup(name, container));
    ASSERT_EQ(container.size(), 4);
}

TEST_F(ConfigDriver_UT, getModeGroupARPaths)
{
   ::exm::cfgldr::IConfigLoaderDriver::FGSsArPathList container;

   ASSERT_OK(instance->getModeGroupARPaths(container));
}

TEST_F(ConfigDriver_UT, getProcessConfig)
{
    ::exm::cfgldr::ProcessConfig container;
    ::exm::cfgldr::IConfigLoaderDriver::ShortName name;

    // Testing the function returns ERROR when shortname is invalid
    ASSERT_OK(name.TrySetNonEmptyStr("Item"));
    ASSERT_ERR(instance->getProcessConfig(name, container));

    // Testing the function works for process
    ASSERT_OK(name.TrySetNonEmptyStr("Process_1_A"));
    ASSERT_OK(instance->getProcessConfig(name, container));

    // Testing the function fails for misconfigured process
    ASSERT_OK(name.TrySetNonEmptyStr("Process_1_X"));
    ASSERT_ERR(instance->getProcessConfig(name, container));
}

TEST_F(ConfigDriver_UT, getProcessShortnames)
{
   ::exm::cfgldr::IConfigLoaderDriver::ShortNames container;

   ASSERT_OK(instance->getProcessShortnames(container));
}

TEST_F(ConfigDriver_UT, getStartupConfigEnvVars)
{
    ::exm::cfgldr::IConfigLoaderDriver::EnvVars container;

    // Testing the function fails with invalid process name
    ASSERT_ERR(instance->getStartupConfigEnvVars("", "Process_1_A_StartupConfigSet_Process_1_A_StartupConfig", container));

    // Testing the function fails with invalid startup config name
    ASSERT_ERR(instance->getStartupConfigEnvVars("Process_1_A", "", container));

    // Testing the function works with valid arguments
    ASSERT_OK(instance->getStartupConfigEnvVars("Process_1_A", "Process_1_A_StartupConfigSet_Process_1_A_StartupConfig", container));
}

TEST_F(ConfigDriver_UT, getStartupConfigExecutionDependencies)
{
    ::exm::cfgldr::IConfigLoaderDriver::Dependencies container;

    // Testing the function fails with invalid process name
    ASSERT_ERR(instance->getStartupConfigExecutionDependencies("", "Process_1_A_StartupConfigSet_Process_1_A_StartupConfig", container));

    // Testing the function fails with invalid startup config name
    ASSERT_ERR(instance->getStartupConfigExecutionDependencies("Process_1_A", "", container));

    // Testing the function works with valid arguments
    ASSERT_OK(instance->getStartupConfigExecutionDependencies("Process_1_A", "Process_1_A_StartupConfigSet_Process_1_A_StartupConfig", container));
}

TEST_F(ConfigDriver_UT, getStartupConfigLimits)
{
    ::exm::cfgldr::IConfigLoaderDriver::Limits container;
    ::exm::cfgldr::IConfigLoaderDriver::ShortName process, config;

    // Testing the function fails with invalid process name
    ASSERT_OK(process.TrySetNonEmptyStr("_"));
    ASSERT_OK(config.TrySetNonEmptyStr("Process_1_A_StartupConfigSet_Process_1_A_StartupConfig"));
    ASSERT_ERR(instance->getStartupConfigLimits(process, config, container));

    // Testing the function fails with invalid startup config name
    ASSERT_OK(process.TrySetNonEmptyStr("Process_1_A"));
    ASSERT_OK(config.TrySetNonEmptyStr("_"));
    ASSERT_ERR(instance->getStartupConfigLimits(process, config, container));

    // Testing the function works with valid arguments
    ASSERT_OK(process.TrySetNonEmptyStr("Process_1_A"));
    ASSERT_OK(config.TrySetNonEmptyStr("Process_1_A_StartupConfigSet_Process_1_A_StartupConfig"));
    ASSERT_OK(instance->getStartupConfigLimits(process, config, container));
}

TEST_F(ConfigDriver_UT, getStartupConfigModeDependencies)
{
    ::exm::cfgldr::IConfigLoaderDriver::FGDependencies container;

    // Testing the function fails with invalid process name
    ASSERT_ERR(instance->getStartupConfigModeDependencies("", "Process_1_A_StartupConfigSet_Process_1_A_StartupConfig", container));

    // Testing the function fails with invalid startup config name
    ASSERT_ERR(instance->getStartupConfigModeDependencies("Process_1_A", "", container));

    // Testing the function works with valid arguments
    ASSERT_OK(instance->getStartupConfigModeDependencies("Process_1_A", "Process_1_A_StartupConfigSet_Process_1_A_StartupConfig", container));
}

TEST_F(ConfigDriver_UT, getStartupConfigOptions)
{
    ::exm::cfgldr::IConfigLoaderDriver::Options container;

    // Testing the function fails with invalid process name
    ASSERT_ERR(instance->getStartupConfigOptions("", "Process_1_A_StartupConfigSet_Process_1_A_StartupConfig", container));

    // Testing the function fails with invalid startup config name
    ASSERT_ERR(instance->getStartupConfigOptions("Process_1_A", "", container));

    // Testing the function works with valid arguments
    ASSERT_OK(instance->getStartupConfigOptions("Process_1_A", "Process_1_A_StartupConfigSet_Process_1_A_StartupConfig", container));
}

TEST_F(ConfigDriver_UT, getStartupConfigScheduling)
{
    ::exm::cfgldr::Scheduling container;
    ::exm::cfgldr::IConfigLoaderDriver::ShortName process, config;

    // Testing the function fails with invalid process name
    ASSERT_OK(process.TrySetNonEmptyStr("_"));
    ASSERT_OK(config.TrySetNonEmptyStr("Process_1_A_StartupConfigSet_Process_1_A_StartupConfig"));
    ASSERT_ERR(instance->getStartupConfigScheduling(process, config, container));

    // Testing the function fails with invalid startup config name
    ASSERT_OK(process.TrySetNonEmptyStr("Process_1_A"));
    ASSERT_OK(config.TrySetNonEmptyStr("_"));
    ASSERT_ERR(instance->getStartupConfigScheduling(process, config, container));

    // Testing the function works with valid arguments
    ASSERT_OK(process.TrySetNonEmptyStr("Process_1_A"));
    ASSERT_OK(config.TrySetNonEmptyStr("Process_1_A_StartupConfigSet_Process_1_A_StartupConfig"));
    ASSERT_OK(instance->getStartupConfigScheduling(process, config, container));
}

TEST_F(ConfigDriver_UT, getStartupConfigTerminationBehavior)
{
    ::exm::cfgldr::ProcessConfig container;
    ::exm::cfgldr::IConfigLoaderDriver::ShortName process, config;

    // Testing the function fails with invalid process name
    ASSERT_OK(process.TrySetNonEmptyStr("_"));
    ASSERT_OK(config.TrySetNonEmptyStr("Process_1_A_StartupConfigSet_Process_1_A_StartupConfig"));
    ASSERT_ERR(instance->getStartupConfigTerminationBehavior(process, config, container));

    // Testing the function fails with invalid startup config name
    ASSERT_OK(process.TrySetNonEmptyStr("Process_1_A"));
    ASSERT_OK(config.TrySetNonEmptyStr("_"));
    ASSERT_ERR(instance->getStartupConfigTerminationBehavior(process, config, container));

    // Testing the function works with valid arguments
    ASSERT_OK(process.TrySetNonEmptyStr("Process_1_A"));
    ASSERT_OK(config.TrySetNonEmptyStr("Process_1_A_StartupConfigSet_Process_1_A_StartupConfig"));
    ASSERT_OK(instance->getStartupConfigTerminationBehavior(process, config, container));
}

TEST_F(ConfigDriver_UT, getStartupConfigShortnamesOfProcess)
{
    ::exm::cfgldr::IConfigLoaderDriver::ShortName process;
    ::exm::cfgldr::IConfigLoaderDriver::ShortNames container;

    // Testing the function fails for invalid process name
    ASSERT_OK(process.TrySetNonEmptyStr("_"));
    ASSERT_ERR(instance->getStartupConfigShortnamesOfProcess(process, container));

    // Testing the function works for valid process name
    ASSERT_OK(process.TrySetNonEmptyStr("Process_1_A"));
    ASSERT_OK(instance->getStartupConfigShortnamesOfProcess(process, container));
}

TEST_F(ConfigDriver_UT, getStartupConfigTimeouts)
{
    ::exm::cfgldr::Timeout container;
    ::exm::cfgldr::IConfigLoaderDriver::ShortName process, config;

    // Testing the function fails with invalid process name
    ASSERT_OK(process.TrySetNonEmptyStr("_"));
    ASSERT_OK(config.TrySetNonEmptyStr("Process_1_A_StartupConfigSet_Process_1_A_StartupConfig"));
    ASSERT_ERR(instance->getStartupConfigTimeouts(process, config, container));

    // Testing the function fails with invalid startup config name
    ASSERT_OK(process.TrySetNonEmptyStr("Process_1_A"));
    ASSERT_OK(config.TrySetNonEmptyStr("_"));
    ASSERT_ERR(instance->getStartupConfigTimeouts(process, config, container));

    // Testing the function works with valid arguments
    ASSERT_OK(process.TrySetNonEmptyStr("Process_1_A"));
    ASSERT_OK(config.TrySetNonEmptyStr("Process_1_A_StartupConfigSet_Process_1_A_StartupConfig"));
    ASSERT_OK(instance->getStartupConfigTimeouts(process, config, container));
}

TEST_F(ConfigDriver_UT, getNumberOfRestartAttempts)
{
    uint32_t container;
    ::exm::cfgldr::IConfigLoaderDriver::ShortName process;

    // Testing the function fails with invalid process name
    ASSERT_OK(process.TrySetNonEmptyStr("_"));
    ASSERT_ERR(instance->getNumberOfRestartAttempts(process, container));

    // Testing the function fails with invalid startup config name
    ASSERT_OK(process.TrySetNonEmptyStr("Process_1_A"));
    ASSERT_OK(instance->getNumberOfRestartAttempts(process, container));
}

TEST_F(ConfigDriver_UT, getStartupConfigExecutionError)
{
    uint32_t container;
    ::exm::cfgldr::IConfigLoaderDriver::ShortName process, config;

    // Testing the function fails with invalid process name
    ASSERT_OK(process.TrySetNonEmptyStr("_"));
    ASSERT_OK(config.TrySetNonEmptyStr("Process_1_A_StartupConfigSet_Process_1_A_StartupConfig"));
    ASSERT_ERR(instance->getStartupConfigExecutionError(process, config, container));

    // Testing the function fails with invalid startup config name
    ASSERT_OK(process.TrySetNonEmptyStr("Process_1_A"));
    ASSERT_OK(config.TrySetNonEmptyStr("_"));
    ASSERT_ERR(instance->getStartupConfigExecutionError(process, config, container));

    // Testing the function works with valid arguments
    ASSERT_OK(process.TrySetNonEmptyStr("Process_1_A"));
    ASSERT_OK(config.TrySetNonEmptyStr("Process_1_A_StartupConfigSet_Process_1_A_StartupConfig"));
    ASSERT_OK(instance->getStartupConfigExecutionError(process, config, container));
}

TEST_F(ConfigDriver_UT, parseAndSplitArguments)
{
    ::exm::cfgldr::IConfigLoaderDriver::Options container;

    // Test error with empty string
    ASSERT_OK(instance->parseAndSplitArguments("", container));
    ASSERT_OK(instance->parseAndSplitArguments("   ", container));

    // Test good case
    ASSERT_OK(instance->parseAndSplitArguments("-y -x abce", container));
}
#endif

} // namespace testing
} // namespace exm