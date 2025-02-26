//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      main.cpp
/// @brief     Main entry point for Flat Buffer tests
/// @copyright DENSO Corporation 2022
/// @author    David Bogdan
//=============================================================================

#define private public
#undef private

#include <fcntl.h>
#include <limits.h>
#include <memory>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#if (EXM_CONFIG_TYPE_ECUCFG)
    #include "cfgldr/EcuCfgUtils.hpp"
#else 
    #include "cfgldr/ar-21-11/exm_flatcfg_generated.h"
    #include "cfgldr/FlatCfgUtils.hpp"
#endif

#include "TestMacros.hpp"
#include "gtest/gtest.h"

namespace exm
{

namespace testing
{

class T_CFGDRIVER_UT : public ::testing::Test{
    public:
        T_CFGDRIVER_UT();

        virtual ~T_CFGDRIVER_UT();

        virtual void SetUp();

        virtual void TearDown();
    protected:
        ::exm::cfgldr::IConfigLoaderDriver* instance;   // Component under test
};

T_CFGDRIVER_UT::T_CFGDRIVER_UT()
{
#if (EXM_CONFIG_TYPE_ECUCFG)
    instance = new ::exm::cfgldr::EcuCfgUtils();
#else
    instance = new ::exm::cfgldr::FlatCfgUtils();
#endif
}

T_CFGDRIVER_UT::~T_CFGDRIVER_UT()
{
    delete instance;
}

void T_CFGDRIVER_UT::SetUp() 
{
    char cwd_buffer[1024];
    getcwd(cwd_buffer, sizeof(cwd_buffer));
    std::string cwd(cwd_buffer);
    setenv("ECUCFG_ENV_VAR_ROOTFOLDER", cwd.c_str(), 1);
}
void T_CFGDRIVER_UT::TearDown() 
{
    unsetenv("ECUCFG_ENV_VAR_ROOTFOLDER");
}

TEST_F(T_CFGDRIVER_UT, isOperational)
{
    ASSERT_EQ(instance->isOperational(), true);
}

TEST_F(T_CFGDRIVER_UT, getModeDeclarationsOfModeGroup)
{
    ::exm::cfgldr::IConfigLoaderDriver::ShortNames container;
    ::exm::cfgldr::IConfigLoaderDriver::ShortName name;

    // Testing the function returns ERROR when mode group shortname is invalid
    ASSERT_OK(name.TrySetNonEmptyStr("Item"));
    ASSERT_ERR(instance->getModeDeclarationsOfModeGroup(name, container));

    // Testing the function returns OK when the name is valid
    ASSERT_OK(name.TrySetNonEmptyStr("MachineFG"));
    ASSERT_OK(instance->getModeDeclarationsOfModeGroup(name, container));
    ASSERT_EQ(container.size(), 4);
}

TEST_F(T_CFGDRIVER_UT, getModeGroupShortnames)
{
   ::exm::cfgldr::IConfigLoaderDriver::ShortNames container;

   ASSERT_OK(instance->getModeGroupShortnames(container)); 
}

TEST_F(T_CFGDRIVER_UT, getProcessConfig)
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

TEST_F(T_CFGDRIVER_UT, getProcessShortnames)
{
   ::exm::cfgldr::IConfigLoaderDriver::ShortNames container;

   ASSERT_OK(instance->getProcessShortnames(container)); 
}

TEST_F(T_CFGDRIVER_UT, getStartupConfigEnvVars)
{
    ::exm::cfgldr::IConfigLoaderDriver::EnvVars container;

    // Testing the function fails with invalid process name
    ASSERT_ERR(instance->getStartupConfigEnvVars("", "Process_1_A_StartupConfigSet_Process_1_A_StartupConfig", container));

    // Testing the function fails with invalid startup config name
    ASSERT_ERR(instance->getStartupConfigEnvVars("Process_1_A", "", container));

    // Testing the function works with valid arguments
    ASSERT_OK(instance->getStartupConfigEnvVars("Process_1_A", "Process_1_A_StartupConfigSet_Process_1_A_StartupConfig", container));
}

TEST_F(T_CFGDRIVER_UT, getStartupConfigExecutionDependencies)
{
    ::exm::cfgldr::IConfigLoaderDriver::Dependencies container;

    // Testing the function fails with invalid process name
    ASSERT_ERR(instance->getStartupConfigExecutionDependencies("", "Process_1_A_StartupConfigSet_Process_1_A_StartupConfig", container));

    // Testing the function fails with invalid startup config name
    ASSERT_ERR(instance->getStartupConfigExecutionDependencies("Process_1_A", "", container));

    // Testing the function works with valid arguments
    ASSERT_OK(instance->getStartupConfigExecutionDependencies("Process_1_A", "Process_1_A_StartupConfigSet_Process_1_A_StartupConfig", container));
}

TEST_F(T_CFGDRIVER_UT, getStartupConfigLimits)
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

TEST_F(T_CFGDRIVER_UT, getStartupConfigModeDependencies)
{
    ::exm::cfgldr::IConfigLoaderDriver::FGDependencies container;

    // Testing the function fails with invalid process name
    ASSERT_ERR(instance->getStartupConfigModeDependencies("", "Process_1_A_StartupConfigSet_Process_1_A_StartupConfig", container));

    // Testing the function fails with invalid startup config name
    ASSERT_ERR(instance->getStartupConfigModeDependencies("Process_1_A", "", container));

    // Testing the function works with valid arguments
    ASSERT_OK(instance->getStartupConfigModeDependencies("Process_1_A", "Process_1_A_StartupConfigSet_Process_1_A_StartupConfig", container));
}

TEST_F(T_CFGDRIVER_UT, getStartupConfigOptions)
{
    ::exm::cfgldr::IConfigLoaderDriver::Options container;

    // Testing the function fails with invalid process name
    ASSERT_ERR(instance->getStartupConfigOptions("", "Process_1_A_StartupConfigSet_Process_1_A_StartupConfig", container));

    // Testing the function fails with invalid startup config name
    ASSERT_ERR(instance->getStartupConfigOptions("Process_1_A", "", container));

    // Testing the function works with valid arguments
    ASSERT_OK(instance->getStartupConfigOptions("Process_1_A", "Process_1_A_StartupConfigSet_Process_1_A_StartupConfig", container));
}

TEST_F(T_CFGDRIVER_UT, getStartupConfigScheduling)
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

TEST_F(T_CFGDRIVER_UT, getStartupConfigTerminationBehavior)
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

TEST_F(T_CFGDRIVER_UT, getStartupConfigShortnamesOfProcess)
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

TEST_F(T_CFGDRIVER_UT, getStartupConfigTimeouts)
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

TEST_F(T_CFGDRIVER_UT, getNumberOfRestartAttempts)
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

TEST_F(T_CFGDRIVER_UT, getStartupConfigExecutionError)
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

TEST_F(T_CFGDRIVER_UT, parseAndSplitArguments)
{
    ::exm::cfgldr::IConfigLoaderDriver::Options container;

    // Test error with empty string
    ASSERT_OK(instance->parseAndSplitArguments("", container));
    ASSERT_OK(instance->parseAndSplitArguments("   ", container));

    // Test good case
    ASSERT_OK(instance->parseAndSplitArguments("-y -x abce", container));
}

}
}