//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      FlatCfgUtils_UT.cpp
/// @brief     Declaration/Definition of FlatCfgUtils_UT
/// @author    Marius Rotovei
//=============================================================================
#define private public
#include "cfgldr/FlatCfgUtils.hpp"
#undef private


#include <fcntl.h>
#include <limits.h>
#include <memory>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "ar-21-11/DataNodeStructure4EXM_constexpr.h"
#include "bosch/vrte/ecucfg/EcuCfgClientInclude.h"
#include "bosch/vrte/ecucfg/EcuCfgClientIncludePlus.h"

#include "TestMacros.hpp"
#include "mocks/Mock_FlatCfg.hpp"
#include "mocks/Mock_IConfigLoaderDriver.hpp"

#include "gtest/gtest.h"

using namespace std;
using namespace bosch::vrte::ecucfg;

namespace
{
    exm::cfgldr::IConfigLoaderDriver::EnvVar makeEnVar(const std::string input)
    {
        exm::cfgldr::IConfigLoaderDriver::EnvVar  enVar;
        enVar.TrySetStr(input.c_str());
    }
}

namespace exm
{

namespace testing
{
/// @brief Fixture for FlatCfgUtils testing
/// @page FlatCfgUtils_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FlatCfgUtils_UT
///      :id: TS_UT_FlatCfgUtils
///      :status: accepted
///      :tests: SC_EXM_CFGLDR
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of cfgldr::FlatCfgUtils class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for cfgldr::FlatCfgUtils class.
///
///      **Test cases**
///
///      .. doxygenpage:: FlatCfgUtils_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    FlatCfgUtils_UT
class FlatCfgUtils_UT : public ::testing::Test
{
public:
    FlatCfgUtils_UT();

    virtual ~FlatCfgUtils_UT();

    virtual void SetUp();

    virtual void TearDown();

protected:
    ::exm::cfgldr::FlatCfgUtils cfgUtils; // Object under test

    utils::String<ldr::ARG_ENV_SIZE+1U> longString; // Helper string
};

FlatCfgUtils_UT::FlatCfgUtils_UT()
    : cfgUtils() {}

FlatCfgUtils_UT::~FlatCfgUtils_UT() {}

void FlatCfgUtils_UT::SetUp()
{
    for (uint i=0; i<ldr::ARG_ENV_SIZE+1U; i++)
    {
        ASSERT_OK(longString.TryAppendChar('A'));
    }
}

void FlatCfgUtils_UT::TearDown()
{
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful initialisation of FlatCfgUtils**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, SimpleInitTest)
{
  ASSERT_EQ(cfgUtils.isOperational(), true);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to getModeGroupShortnames**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getModeGroupShortnames)
{
    cfgldr::FlatCfgUtils::ShortNames funcGroupNames;
    ASSERT_EQ(cfgUtils.getModeGroupShortnames(funcGroupNames), StdReturnType::OK);
    //ASSERT_EQ(funcGroupNames.size(), 6U);
    ASSERT_EQ(funcGroupNames.size(), 3U);
    for (uint i = 0; i < funcGroupNames.size(); i++)
    {
        const cfgldr::FlatCfgUtils::ShortName* funcGroup;
        ASSERT_EQ(true, funcGroupNames.At(i, funcGroup));
        switch (i)
        {
            case 0:
                ASSERT_STREQ("SomeFG", funcGroup->AsStr());
                break;
            case 1:
                ASSERT_STREQ("MachineFG", funcGroup->AsStr());
                break;
            case 2:
                 ASSERT_STREQ("SomeFG", funcGroup->AsStr());
                 break; //TODO Why we have 2 also ?
            default:
                  ASSERT_TRUE(false);
        }
    }
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test that public interfaces are checking whether ecucfg handler is properly initialized**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, rootNodeNotInitialized)
{

    // We create an ecucfg handler w/ wrong root folder
    cfgldr::FlatCfgUtils brokenCfgUtils;

    cfgldr::FlatCfgUtils::ShortName dummyName, dummyStartupCfgName;
    cfgldr::FlatCfgUtils::ShortNames dummyNames;
    cfgldr::ProcessConfig dummyProcConfig;
     exm::cfgldr::IConfigLoaderDriver::EnvVars dummyEnvVars;
    cfgldr::FlatCfgUtils::Options dummyOptions;
    cfgldr::FlatCfgUtils::FGDependencies dummyFgDeps;
    cfgldr::FlatCfgUtils::Dependencies dummyDeps;
    cfgldr::FlatCfgUtils::Limits limits;

    //the following behaviors are changed with effect from 20-11
    ASSERT_EQ(brokenCfgUtils.getModeGroupShortnames(dummyNames), StdReturnType::OK);
    ASSERT_FALSE(dummyNames.empty());

    ASSERT_EQ(dummyName.TrySetNonEmptyStr("SomeFG"), StdReturnType::OK);
    //behavior change with ecucfg/tooling 20-11 where we dont pass any specific root node path for instantiating ecucfgutils
    ASSERT_EQ(brokenCfgUtils.getModeDeclarationsOfModeGroup(dummyName, dummyNames), StdReturnType::OK);
    ASSERT_FALSE(dummyNames.empty());
    dummyName.Clear();

    ASSERT_EQ(brokenCfgUtils.getProcessShortnames(dummyNames), StdReturnType::OK);
    ASSERT_FALSE(dummyNames.empty());

    ASSERT_EQ(dummyName.TrySetNonEmptyStr("Process_1_A"), StdReturnType::OK);
    ASSERT_EQ(brokenCfgUtils.getStartupConfigShortnamesOfProcess(dummyName, dummyNames), StdReturnType::OK);
    ASSERT_FALSE(dummyNames.empty());
    dummyName.Clear();

    ASSERT_EQ(dummyName.TrySetNonEmptyStr("Process_1_A"), StdReturnType::OK);
    ASSERT_EQ(brokenCfgUtils.getProcessConfig(dummyName, dummyProcConfig), StdReturnType::OK);
    dummyName.Clear();

    ASSERT_EQ(brokenCfgUtils.getStartupConfigEnvVars("Process_1_A", "Process_1_A_StartupConfig", dummyEnvVars), StdReturnType::OK);
    ASSERT_FALSE(dummyEnvVars.empty());

    ASSERT_EQ(brokenCfgUtils.getStartupConfigOptions("Process_1_A", "Process_1_A_StartupConfig", dummyOptions), StdReturnType::OK);
    ASSERT_FALSE(dummyOptions.empty());

    ASSERT_EQ(brokenCfgUtils.getStartupConfigModeDependencies("Process_1_A", "Process_1_A_StartupConfig", dummyFgDeps), StdReturnType::OK);
    ASSERT_FALSE(dummyFgDeps.empty());

    ASSERT_EQ(brokenCfgUtils.getStartupConfigExecutionDependencies("Process_1_A", "Process_1_A_StartupConfig", dummyDeps), StdReturnType::OK);
    ASSERT_FALSE(dummyDeps.empty());
    //dummyName is empty as of now, so the below will return INVALID_ARUMENTS
    ASSERT_EQ(brokenCfgUtils.getStartupConfigLimits(dummyName, dummyName, limits), StdReturnType::INVALID_ARGUMENTS);
    ASSERT_EQ(limits.heap, -1);
    ASSERT_EQ(limits.memory, -1);
    ASSERT_EQ(limits.stack, -1);
    ASSERT_EQ(limits.cpu, -1);

    uint32_t error;
    ASSERT_EQ(dummyName.TrySetNonEmptyStr("Process_1_A"), StdReturnType::OK);
    ASSERT_EQ(dummyStartupCfgName.TrySetNonEmptyStr("Process_1_A_StartupConfig"), StdReturnType::OK);
    ASSERT_EQ(brokenCfgUtils.getStartupConfigExecutionError(dummyName, dummyStartupCfgName, error), StdReturnType::OK);
    ASSERT_EQ(error, 1);
    dummyName.Clear();
    dummyStartupCfgName.Clear();
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getModeGroupNodeFromShortname for non-existent FunctionGroup (bad case)**
///
/// @endverbatim
/// @}
// TEST_F(FlatCfgUtils_UT, getModeGroupNodeFromShortnameUnknownFg)
// {
//     cfgldr::FlatCfgUtils::ShortName fgName;

//     ASSERT_EQ(fgName.TrySetNonEmptyStr("UnknownFG"), StdReturnType::OK);
//     ASSERT_EQ(cfgUtils.getModeGroupNodeFromShortname(fgName), nullptr);
// }

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getModeGroupNodeFromShortname with invalid argument (empty FG name)**
///
/// @endverbatim
/// @}
// TEST_F(FlatCfgUtils_UT, getModeGroupNodeFromShortnameInvalidParam)
// {
//     cfgldr::FlatCfgUtils::ShortName fgName;

//     ASSERT_EQ(cfgUtils.getModeGroupNodeFromShortname(fgName), nullptr);
// }

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getModeGroupNodeFromShortname with invalid argument (nullptr)**
///
/// @endverbatim
/// @}
// TEST_F(FlatCfgUtils_UT, getModeGroupNodeFromShortnameNullPtr)
// {
//     ::testing::NiceMock<Mock_IDataNode> datanode;

//     ON_CALL(datanode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
//         .WillByDefault(::testing::Return(nullptr));

//     ON_CALL(datanode, containerChildCount(::testing::An<int>()))
//         .WillByDefault(::testing::Return(1));

//     cfgldr::FlatCfgUtils::ShortName name;
//     ASSERT_EQ(name.TrySetNonEmptyStr("name"), StdReturnType::OK);

//     cfgUtils.rootNode = &datanode;
//     ASSERT_EQ(cfgUtils.getModeGroupNodeFromShortname(name), nullptr);
// }

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test failed call to getNumberOfRestartAttempts**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getNumberOfRestartAttemptsInvalidName)
{
    cfgldr::FlatCfgUtils::ShortName procName;
    ASSERT_EQ(procName.TrySetNonEmptyStr("AAAAAAAAAAAAAA"), StdReturnType::OK);

    uint32_t numberOfRestartAttempts = 0;
    ASSERT_ERR(cfgUtils.getNumberOfRestartAttempts(procName, numberOfRestartAttempts));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to getNumberOfRestartAttempts**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getNumberOfRestartAttemptsSuccess)
{
    cfgldr::FlatCfgUtils::ShortName procName;
    ASSERT_EQ(procName.TrySetNonEmptyStr("Process_1_A"), StdReturnType::OK);

    uint32_t numberOfRestartAttempts = 0;

    ASSERT_OK(cfgUtils.getNumberOfRestartAttempts(procName, numberOfRestartAttempts));
    ASSERT_EQ(numberOfRestartAttempts, 12); // hardcoded in the ecucfg file
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful call to getProcessNodeFromShortname**
///
/// @endverbatim
/// @}
// TEST_F(FlatCfgUtils_UT, getProcessNodeFromShortname)
// {
//     cfgldr::FlatCfgUtils::ShortName procName;

//     ASSERT_EQ(procName.TrySetNonEmptyStr("Process_1_A"), StdReturnType::OK);
//     const bosch::vrte::ecucfg::IDataNode* node = nullptr;
//     ASSERT_OK(cfgUtils.getProcessNodeFromShortname(procName, node));
//     ASSERT_NE(node, nullptr);
// }

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getProcessNodeFromShortname for non-existent FunctionGroup**
///
/// @endverbatim
/// @}
// TEST_F(FlatCfgUtils_UT, getProcessNodeFromShortnameUnknownProc)
// {
//     cfgldr::FlatCfgUtils::ShortName procName;

//     ASSERT_EQ(procName.TrySetNonEmptyStr("UnknownProc"), StdReturnType::OK);
//     const bosch::vrte::ecucfg::IDataNode* node = nullptr;
//     ASSERT_ERR(cfgUtils.getProcessNodeFromShortname(procName, node));
//     ASSERT_EQ(node, nullptr);
// }

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getProcessNodeFromShortname w/ invalid argument (nullptr)**
///
/// @endverbatim
/// @}
// TEST_F(FlatCfgUtils_UT, getProcessNodeFromShortnameInvalidParam)
// {
//     cfgldr::FlatCfgUtils::ShortName procName;

//     const bosch::vrte::ecucfg::IDataNode* node = nullptr;
//     ASSERT_ERR(cfgUtils.getProcessNodeFromShortname(procName, node));
//     ASSERT_EQ(node, nullptr);
// }

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to getGlobalEnvVars**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getEnvironmentFromMachine)
{
     exm::cfgldr::IConfigLoaderDriver::EnvVars mock_environ;

    ASSERT_OK(cfgUtils.getGlobalEnvVars(mock_environ));
    ASSERT_EQ(mock_environ.size(), 1);
    ASSERT_EQ(mock_environ.front().Eq("testVar=1"), 0);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getGlobalEnvVars with no machine node**
///
/// @endverbatim
/// @}
// TEST_F(FlatCfgUtils_UT, getEnvironmentFromMachineNoMachine)
// {
//     ::testing::NiceMock<Mock_IDataNode> dataNode;
//     ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
//      exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;

//     mockFlatCfgUtils.rootNode = &dataNode;

//     // TODO 1
//     // EXPECT_CALL(mockFlatCfgUtils, getGlobalEnvVars(::testing::_))
//     //     .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getGlobalEnvVars_real));

//     EXPECT_CALL(dataNode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
//         .WillOnce(::testing::Return(nullptr));

//     ASSERT_OK(mockFlatCfgUtils.getGlobalEnvVars(envVars));
//     ASSERT_EQ(envVars.size(), 0);
// }

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to buildStartupConfigEnvVars**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, buildStartupConfigWorks)
{

    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back(makeEnVar("Var1=1")));

    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back(makeEnVar("Var2=1")));
    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back(makeEnVar("Var3=1")));
    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back(makeEnVar("Var4=1")));

     exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;

    ASSERT_OK(envVars.try_push_back( makeEnVar("Var1=2")));
    ASSERT_OK(envVars.try_push_back( makeEnVar("Var2=2")));
    ASSERT_OK(envVars.try_push_back( makeEnVar("Var5=2")));
    ASSERT_OK(envVars.try_push_back( makeEnVar("Var6=2")));
    ASSERT_OK(envVars.try_push_back( makeEnVar("Var7=2")));

    ASSERT_OK(cfgUtils.buildStartupConfigEnvVars(envVars));
    ASSERT_EQ(envVars.size(), 7);
    ASSERT_EQ(envVars.front().AsStr(), "Var1=2");
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test buildStartupConfigEnvVars with invalid variable in machine config**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, buildStartupConfigErrorInGlobalEnvironment)
{
    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back( makeEnVar("Var1")));
    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back( makeEnVar("Var2=")));
    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back( makeEnVar("Var3=1")));
    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back( makeEnVar("Var14=1")));

     exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;

    ASSERT_OK(envVars.try_push_back( makeEnVar("Var1=2")));
    ASSERT_OK(envVars.try_push_back( makeEnVar("Var2=2")));
    ASSERT_OK(envVars.try_push_back( makeEnVar("Var5=2")));
    ASSERT_OK(envVars.try_push_back( makeEnVar("Var6=2")));
    ASSERT_OK(envVars.try_push_back( makeEnVar("Var7=2")));

    ASSERT_ERR(cfgUtils.buildStartupConfigEnvVars(envVars));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test buildStartupConfigEnvVars with invalid variable in process config**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, buildStartupConfigErrorInProcessConfig)
{
    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back( makeEnVar("Var1=1")));
    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back( makeEnVar("Var2=1")));
    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back( makeEnVar("Var3=1")));
    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back( makeEnVar("Var4=1")));

     exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;

    ASSERT_OK(envVars.try_push_back( makeEnVar("Var1=2")));
    ASSERT_OK(envVars.try_push_back( makeEnVar("Var2")));
    ASSERT_OK(envVars.try_push_back( makeEnVar("Var5")));
    ASSERT_OK(envVars.try_push_back( makeEnVar("Var6=2")));
    ASSERT_OK(envVars.try_push_back( makeEnVar("Var7=2")));

    ASSERT_ERR(cfgUtils.buildStartupConfigEnvVars(envVars));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getProcessShortnames with empty node**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessNodeFromShortnamesEmpty)
{
    // ::testing::NiceMock<Mock_IDataNode> datanode;
    // ::testing::NiceMock<Mock_IDataNode> ModeGroupNode;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> ModeGroupAttr;

    // ON_CALL(ModeGroupAttr, getValue())
    //     .WillByDefault(::testing::Return(""));

    // ON_CALL(ModeGroupNode, getAttribute(::testing::_))
    //     .WillByDefault(::testing::Return(&ModeGroupAttr));

    // ON_CALL(datanode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
    //     .WillByDefault(::testing::Return(&ModeGroupNode));

    // ON_CALL(datanode, containerChildCount(::testing::An<int>()))
    //     .WillByDefault(::testing::Return(1));

    // cfgldr::FlatCfgUtils::ShortNames names;

    // cfgUtils.rootNode = &datanode;
    // ASSERT_NE(cfgUtils.getProcessShortnames(names), StdReturnType::OK);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to getProcessShortnames**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessShortnames)
{
    cfgldr::FlatCfgUtils::ShortNames procNames;
    ASSERT_EQ(cfgUtils.getProcessShortnames(procNames), StdReturnType::OK);
    for (uint i = 0; i < procNames.size(); i++)
    {
        const cfgldr::FlatCfgUtils::ShortName* procName;
        ASSERT_EQ(true, procNames.At(i, procName));
        switch (i)
        {
            case 0:
                ASSERT_STREQ("Process_1_A", procName->AsStr());
                break;
            case 1:
                ASSERT_STREQ("Process_1_B", procName->AsStr());
                break;
            case 2:
                ASSERT_STREQ("Process_1_C", procName->AsStr());
                break;
            case 3:
                ASSERT_STREQ("Process_2", procName->AsStr());
                break;
            default:
                ASSERT_TRUE(false);
        }
    }
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to getStartupConfigNodeFromShortnames**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigNodeFromShortnames)
{
    // cfgldr::FlatCfgUtils::ShortName procName;
    // cfgldr::FlatCfgUtils::ShortName configName;

    // ASSERT_EQ(procName.TrySetNonEmptyStr("Process_1_A"), StdReturnType::OK);
    // ASSERT_EQ(configName.TrySetNonEmptyStr("Process_1_A_StartupConfig"), StdReturnType::OK);
    // const bosch::vrte::ecucfg::IDataNode* startupConfig = nullptr;
    // ASSERT_OK(cfgUtils.getStartupConfigNodeFromShortnames(procName, configName, startupConfig));
    // ASSERT_NE(startupConfig, nullptr);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigNodeFromShortnames for non-existent Object**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigNodeFromShortnamesUnknownObj)
{
    {
        // cfgldr::FlatCfgUtils::ShortName procName;
        // cfgldr::FlatCfgUtils::ShortName configName;

        // ASSERT_EQ(procName.TrySetNonEmptyStr("UnknownProc"), StdReturnType::OK);
        // ASSERT_EQ(configName.TrySetNonEmptyStr("Process_1_A_StartupConfig"), StdReturnType::OK);
        // const bosch::vrte::ecucfg::IDataNode* startupConfig = nullptr;
        // ASSERT_ERR(cfgUtils.getStartupConfigNodeFromShortnames(procName, configName, startupConfig));
        // ASSERT_EQ(startupConfig, nullptr);
    }

    {
        // cfgldr::FlatCfgUtils::ShortName procName;
        // cfgldr::FlatCfgUtils::ShortName configName;

        // ASSERT_EQ(procName.TrySetNonEmptyStr("Process_1_A"), StdReturnType::OK);
        // ASSERT_EQ(configName.TrySetNonEmptyStr("UnknownConfig"), StdReturnType::OK);
        // const bosch::vrte::ecucfg::IDataNode* startupConfig = nullptr;
        // ASSERT_ERR(cfgUtils.getStartupConfigNodeFromShortnames(procName, configName, startupConfig));
        // ASSERT_EQ(startupConfig, nullptr);
    }
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigNodeFromShortnames with invalid argument**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigNodeFromShortnamesInvalidParam)
{
    // cfgldr::FlatCfgUtils::ShortName procName;
    // cfgldr::FlatCfgUtils::ShortName configName;

    // ASSERT_EQ(procName.TrySetNonEmptyStr("Process_1_A"), StdReturnType::OK);
    // const bosch::vrte::ecucfg::IDataNode* startupConfig = nullptr;
    // ASSERT_ERR(cfgUtils.getStartupConfigNodeFromShortnames(procName, configName, startupConfig));
    // ASSERT_EQ(startupConfig, nullptr);

    // procName.Clear();
    // configName.Clear();

    // ASSERT_EQ(configName.TrySetNonEmptyStr("Process_1_A_StartupConfig"), StdReturnType::OK);
    // startupConfig = nullptr;
    // ASSERT_ERR(cfgUtils.getStartupConfigNodeFromShortnames(procName, configName, startupConfig));
    // ASSERT_EQ(startupConfig, nullptr);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigNodeFromShortnames where child node returns an unexpected nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigNodeFromShortnamesChildNodeNullptr)
{
    // ::testing::NiceMock<Mock_IDataNode> dataNode;
    // ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    // cfgldr::FlatCfgUtils::ShortName processShortName;
    // cfgldr::FlatCfgUtils::ShortName startupConfigShortName;

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getStartupConfigNodeFromShortnames_real));

    // EXPECT_CALL(mockFlatCfgUtils, getProcessNodeFromShortname(::testing::_, ::testing::_))
    //     //.WillOnce(::testing::Return(&dataNode));
    //     .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(&dataNode), ::testing::Return(StdReturnType::OK)));

    // EXPECT_CALL(dataNode, containerChildCount(::testing::_))
    //     .WillOnce(::testing::Return(1));

    // EXPECT_CALL(dataNode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
    //     .WillOnce(::testing::Return(nullptr));

    // ASSERT_OK(processShortName.TrySetNonEmptyStr("Process"));
    // ASSERT_OK(startupConfigShortName.TrySetNonEmptyStr("StartupConfig"));
    // const bosch::vrte::ecucfg::IDataNode* startupConfig = nullptr;
    // ASSERT_ERR(mockFlatCfgUtils.getStartupConfigNodeFromShortnames(processShortName, startupConfigShortName, startupConfig));
    // ASSERT_EQ(startupConfig, nullptr);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigNodeFromStrings where child node returns an unexpected nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigNodeFromStrings_StringsTooLong)
{
    // const bosch::vrte::ecucfg::IDataNode* startupConfig = nullptr;

    // ASSERT_ERR(cfgUtils.getStartupConfigNodeFromStrings(longString.AsStr(), "123", startupConfig));
    // ASSERT_ERR(cfgUtils.getStartupConfigNodeFromStrings("123", longString.AsStr(), startupConfig));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to getModeDeclarationsOfModeGroup**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getModeDeclarationsOfModeGroup)
{
    {
        cfgldr::FlatCfgUtils::ShortName fgName;
        cfgldr::FlatCfgUtils::ShortNames fgStateNames;

        ASSERT_EQ(fgName.TrySetNonEmptyStr("MachineFG"), StdReturnType::OK);

        ASSERT_EQ(cfgUtils.getModeDeclarationsOfModeGroup(fgName, fgStateNames), StdReturnType::OK);
        for (uint i = 0; i < fgStateNames.size(); i++)
        {
            const cfgldr::FlatCfgUtils::ShortName* stateName;
            ASSERT_EQ(true, fgStateNames.At(i, stateName));
            switch (i)
            {
                case 0:
                    ASSERT_STREQ("Off", stateName->AsStr());
                    break;
                case 1:
                    ASSERT_STREQ("Restart", stateName->AsStr());
                    break;
                case 2:
                    ASSERT_STREQ("Shutdown", stateName->AsStr());
                    break;
                case 3:
                    ASSERT_STREQ("Startup", stateName->AsStr());
                    break;
                default:
                    ASSERT_TRUE(false);
            }
        }
    }

    {
        cfgldr::FlatCfgUtils::ShortName fgName;
        cfgldr::FlatCfgUtils::ShortNames fgStateNames;

        ASSERT_EQ(fgName.TrySetNonEmptyStr("SomeFG"), StdReturnType::OK);

        ASSERT_EQ(cfgUtils.getModeDeclarationsOfModeGroup(fgName, fgStateNames), StdReturnType::OK);
        for (uint i = 0; i < fgStateNames.size(); i++)
        {
            const cfgldr::FlatCfgUtils::ShortName* stateName;
            ASSERT_EQ(true, fgStateNames.At(i, stateName));
            switch (i)
            {
                case 0:
                    ASSERT_STREQ("Off", stateName->AsStr());
                    break;
                case 1:
                    ASSERT_STREQ("SomeFG_State1", stateName->AsStr());
                    break;
                case 2:
                    ASSERT_STREQ("SomeFG_State2", stateName->AsStr());
                    break;
                default:
                    ASSERT_TRUE(false);
            }
        }
    }

    {
        const char* fgNameLiterals[] = {"EmptyFG0",
                                        "EmptyFG1",
                                        "EmptyFG2",
                                        "EmptyFG3"};

        for (auto& fgNameLiteral: fgNameLiterals)
        {
            cfgldr::FlatCfgUtils::ShortName fgName;
            cfgldr::FlatCfgUtils::ShortNames fgStateNames;

            ASSERT_EQ(fgName.TrySetNonEmptyStr(fgNameLiteral), StdReturnType::OK);

            //this is to be fixed from STUDIO/EXM to enlist the FGs which are not associated with processes
            ASSERT_NE(cfgUtils.getModeDeclarationsOfModeGroup(fgName, fgStateNames), StdReturnType::OK);

            ASSERT_NE(fgStateNames.size(), 2U);
            for (uint i = 0; i < fgStateNames.size(); i++)
            {
                const cfgldr::FlatCfgUtils::ShortName* stateName;
                ASSERT_EQ(true, fgStateNames.At(i, stateName));
                switch (i)
                {
                    case 0:
                        ASSERT_STREQ("Off", stateName->AsStr());
                        break;
                    case 1:
                        ASSERT_STREQ("On", stateName->AsStr());
                        break;
                    default:
                        ASSERT_TRUE(false);
                }
            }
        }
    }
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getModeDeclarationsOfModeGroup for non-existent FunctionGroup**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getModeDeclarationsOfModeGroupUnknowFg)
{
    cfgldr::FlatCfgUtils::ShortName fgName;
    cfgldr::FlatCfgUtils::ShortNames fgStateNames;

    ASSERT_EQ(fgName.TrySetNonEmptyStr("UnknownFg"), StdReturnType::OK);

    ASSERT_NE(cfgUtils.getModeDeclarationsOfModeGroup(fgName, fgStateNames), StdReturnType::OK);

    ASSERT_EQ(fgStateNames.size(), 0);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getModeDeclarationsOfModeGroup with context key greater than max len**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getModeDeclarationsOfModeGroupStringTooLong)
{
    // ::testing::NiceMock<Mock_IDataNode> dataNode;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> dataNodeAttribute;
    // cfgldr::FlatCfgUtils::ShortName fgName;
    // cfgldr::FlatCfgUtils::ShortNames fgStateNames;

    // EXPECT_CALL(dataNode, containerChildCount(::testing::An<int>()))
    //     .Times(2)
    //     .WillRepeatedly(::testing::Return(1));

    // EXPECT_CALL(dataNode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
    //     .Times(2)
    //     .WillRepeatedly(::testing::Return(&dataNode));

    // EXPECT_CALL(dataNode, getAttribute(::testing::_))
    //     .WillOnce(::testing::Return(&dataNodeAttribute));

    // EXPECT_CALL(dataNodeAttribute, getValue())
    //     .Times(2)
    //     .WillRepeatedly(::testing::Return(fgName.AsStr()));

    // EXPECT_CALL(dataNode, getContextKey())
    //     .WillOnce(::testing::Return(longString.AsStr()));

    // cfgUtils.rootNode = &dataNode;
    // ASSERT_EQ(fgName.TrySetNonEmptyStr("DummyFg"), StdReturnType::OK);

    // ASSERT_NE(cfgUtils.getModeDeclarationsOfModeGroup(fgName, fgStateNames), StdReturnType::OK);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getModeDeclarationsOfModeGroup with insufficient resources to store mode decls**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getModeDeclarationsOfModeGroupModeDeclsFull)
{
    // ::testing::NiceMock<Mock_IDataNode> dataNode;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> dataNodeAttribute;
    // cfgldr::FlatCfgUtils::ShortName fgName;
    // cfgldr::FlatCfgUtils::ShortNames fgStateNames;

    // EXPECT_CALL(dataNode, containerChildCount(::testing::An<int>()))
    //     .Times(2)
    //     .WillRepeatedly(::testing::Return(1));

    // EXPECT_CALL(dataNode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
    //     .Times(2)
    //     .WillRepeatedly(::testing::Return(&dataNode));

    // EXPECT_CALL(dataNode, getAttribute(::testing::_))
    //     .WillOnce(::testing::Return(&dataNodeAttribute));

    // EXPECT_CALL(dataNodeAttribute, getValue())
    //     .Times(2)
    //     .WillRepeatedly(::testing::Return(fgName.AsStr()));

    // EXPECT_CALL(dataNode, getContextKey())
    //     .WillOnce(::testing::Return("DummyState"));

    // cfgUtils.rootNode = &dataNode;
    // ASSERT_EQ(fgName.TrySetNonEmptyStr("DummyFg"), StdReturnType::OK);

    // for(uint i=0; i<fgStateNames.capacity(); i++)
    // {
    //     ASSERT_OK(fgStateNames.try_push_back({}));
    // }

    // ASSERT_NE(cfgUtils.getModeDeclarationsOfModeGroup(fgName, fgStateNames), StdReturnType::OK);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful call to getStartupConfigShortnamesOfProcess**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigShortnamesOfProcess)
{
    {
        cfgldr::FlatCfgUtils::ShortName procName;
        cfgldr::FlatCfgUtils::ShortNames configNames;

        ASSERT_EQ(procName.TrySetNonEmptyStr("Process_1_A"), StdReturnType::OK);

        ASSERT_EQ(cfgUtils.getStartupConfigShortnamesOfProcess(procName, configNames), StdReturnType::OK);
        for (uint i = 0; i < configNames.size(); i++)
        {
            const cfgldr::FlatCfgUtils::ShortName* configName;
            ASSERT_EQ(true, configNames.At(i, configName));
            switch (i)
            {
                case 0:
                    ASSERT_STREQ("Process_1_A_StartupConfig", configName->AsStr());
                    break;
                default:
                    ASSERT_TRUE(false);
            }
        }
    }

    {
        cfgldr::FlatCfgUtils::ShortName procName;
        cfgldr::FlatCfgUtils::ShortNames configNames;

        ASSERT_EQ(procName.TrySetNonEmptyStr("Process_2"), StdReturnType::OK);

        ASSERT_EQ(cfgUtils.getStartupConfigShortnamesOfProcess(procName, configNames), StdReturnType::OK);
        for (uint i = 0; i < configNames.size(); i++)
        {
            const cfgldr::FlatCfgUtils::ShortName* configName;
            ASSERT_EQ(true, configNames.At(i, configName));
            switch (i)
            {
                case 0:
                    ASSERT_STREQ("Process_2_StartupConfig", configName->AsStr());
                    break;
                default:
                    ASSERT_TRUE(false);
            }
        }
    }
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call getStartupConfigShortnamesOfProcess with non-existent process**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigShortnamesOfProcessUnknowProc)
{
    cfgldr::FlatCfgUtils::ShortName procName;
    cfgldr::FlatCfgUtils::ShortNames configNames;

    ASSERT_EQ(procName.TrySetNonEmptyStr("UnknownProc"), StdReturnType::OK);

    ASSERT_NE(cfgUtils.getStartupConfigShortnamesOfProcess(procName, configNames), StdReturnType::OK);

    ASSERT_EQ(configNames.size(), 0);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful call to getProcessConfig**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfig)
{
    {
        cfgldr::FlatCfgUtils::ShortName procName;
        cfgldr::ProcessConfig procConfig;

        ASSERT_EQ(procName.TrySetNonEmptyStr("Process_1_A"), StdReturnType::OK);

        cfgldr::FlatCfgUtils::ShortName startupCfgName;
        ASSERT_EQ(startupCfgName.TrySetNonEmptyStr("Process_1_A_StartupConfig"), StdReturnType::OK);

        ASSERT_EQ(cfgUtils.getProcessConfig(procName, procConfig), StdReturnType::OK);
        ASSERT_EQ(cfgUtils.getStartupConfigTerminationBehavior(procName, startupCfgName, procConfig), StdReturnType::OK);

        ASSERT_STREQ("Executable_1", procConfig.exeName.AsStr());
        ASSERT_STREQ("/path/to/Executable_1", procConfig.exeArPath.AsStr());
        ASSERT_EQ(0u, procConfig.coreMask);
        ASSERT_EQ(1u, procConfig.uid);
        ASSERT_EQ(1u, procConfig.gid);
        ASSERT_EQ(1u, procConfig.sgids.size());
        gid_t* gid;
        ASSERT_TRUE(procConfig.sgids.At(0, gid));
        ASSERT_EQ(1, *gid);
        ASSERT_FALSE(procConfig.isOneShot);
        ASSERT_TRUE(procConfig.reportsProcessState);
        ASSERT_STREQ("", procConfig.processFCAffiliation.AsStr());
    }

    {
        cfgldr::FlatCfgUtils::ShortName procName;
        cfgldr::ProcessConfig procConfig;

        ASSERT_EQ(procName.TrySetNonEmptyStr("Process_1_B"), StdReturnType::OK);

        cfgldr::FlatCfgUtils::ShortName startupCfgName;
        ASSERT_EQ(startupCfgName.TrySetNonEmptyStr("Process_1_B_StartupConfig"), StdReturnType::OK);

        ASSERT_EQ(cfgUtils.getProcessConfig(procName, procConfig), StdReturnType::OK);
        ASSERT_EQ(cfgUtils.getStartupConfigTerminationBehavior(procName, startupCfgName, procConfig), StdReturnType::OK);
        ASSERT_STREQ("Executable_1", procConfig.exeName.AsStr());
        ASSERT_STREQ("/path/to/Executable_1", procConfig.exeArPath.AsStr());
        ASSERT_EQ(0u, procConfig.coreMask);
        ASSERT_EQ(0u, procConfig.uid);
        ASSERT_EQ(0u, procConfig.gid);
        ASSERT_EQ(4u, procConfig.sgids.size());
        gid_t* gid;
        ASSERT_TRUE(procConfig.sgids.At(0, gid));
        ASSERT_EQ(44, *gid);
        ASSERT_TRUE(procConfig.sgids.At(1, gid));
        ASSERT_EQ(33, *gid);
        ASSERT_TRUE(procConfig.sgids.At(2, gid));
        ASSERT_EQ(22, *gid);
        ASSERT_TRUE(procConfig.sgids.At(3, gid));
        ASSERT_EQ(11, *gid);
        ASSERT_TRUE(procConfig.isOneShot);
        ASSERT_TRUE(procConfig.reportsProcessState);
        ASSERT_STREQ("", procConfig.processFCAffiliation.AsStr());
    }

    {
        cfgldr::FlatCfgUtils::ShortName procName;
        cfgldr::ProcessConfig procConfig;

        ASSERT_EQ(procName.TrySetNonEmptyStr("Process_1_C"), StdReturnType::OK);

        cfgldr::FlatCfgUtils::ShortName startupCfgName;
        ASSERT_EQ(startupCfgName.TrySetNonEmptyStr("Process_1_C_StartupConfig"), StdReturnType::OK);

        ASSERT_EQ(cfgUtils.getProcessConfig(procName, procConfig), StdReturnType::OK);
        ASSERT_EQ(cfgUtils.getStartupConfigTerminationBehavior(procName, startupCfgName, procConfig), StdReturnType::OK);
        ASSERT_STREQ("Executable_1", procConfig.exeName.AsStr());
        ASSERT_STREQ("/path/to/Executable_1", procConfig.exeArPath.AsStr());
        ASSERT_EQ(0u, procConfig.coreMask);
        ASSERT_EQ(3u, procConfig.uid);
        ASSERT_EQ(3u, procConfig.gid);
        ASSERT_EQ(0u, procConfig.sgids.size());
        ASSERT_FALSE(procConfig.isOneShot);
        ASSERT_TRUE(procConfig.reportsProcessState);
        ASSERT_STREQ("", procConfig.processFCAffiliation.AsStr());
    }

    {
        cfgldr::FlatCfgUtils::ShortName procName;
        cfgldr::ProcessConfig procConfig;

        ASSERT_EQ(procName.TrySetNonEmptyStr("Process_2"), StdReturnType::OK);

        cfgldr::FlatCfgUtils::ShortName startupCfgName;
        ASSERT_EQ(startupCfgName.TrySetNonEmptyStr("Process_2_StartupConfig"), StdReturnType::OK);

        ASSERT_EQ(cfgUtils.getProcessConfig(procName, procConfig), StdReturnType::OK);
        ASSERT_EQ(cfgUtils.getStartupConfigTerminationBehavior(procName, startupCfgName, procConfig), StdReturnType::OK);
        ASSERT_STREQ("Executable_2", procConfig.exeName.AsStr());
        ASSERT_STREQ("/path/to/Executable_2", procConfig.exeArPath.AsStr());
        ASSERT_EQ(1u, procConfig.coreMask);
        ASSERT_EQ(1234u, procConfig.uid);
        ASSERT_EQ(5678u, procConfig.gid);
        ASSERT_EQ(2u, procConfig.sgids.size());
        gid_t* gid;
        ASSERT_TRUE(procConfig.sgids.At(0, gid));
        ASSERT_EQ(155, *gid);
        ASSERT_TRUE(procConfig.sgids.At(1, gid));
        ASSERT_EQ(0, *gid);
        ASSERT_TRUE(procConfig.isOneShot);
        ASSERT_FALSE(procConfig.reportsProcessState);
        ASSERT_STREQ("PLATFORM_HEALTH_MANAGEMENT", procConfig.processFCAffiliation.AsStr());
    }
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failed call to getProcessNodeFromShortname in getProcessConfig**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfig_Fail_getProcessNodeFromShortname)
{
    ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    cfgldr::FlatCfgUtils::ShortName procName;
    cfgldr::ProcessConfig procConfig;

    EXPECT_CALL(mockFlatCfgUtils, getProcessConfig(::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getProcessConfig_real));

    EXPECT_CALL(mockFlatCfgUtils, getProcessNodeFromShortname(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(mockFlatCfgUtils.getProcessConfig(procName, procConfig));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failed call to getProcessConfigExecInfo in getProcessConfig**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfig_Fail_ExecInfo)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> dataNodeAttribute;
    ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    cfgldr::FlatCfgUtils::ShortName name;
    cfgldr::FlatCfgUtils::ShortNames names;
    cfgldr::ProcessConfig processConfig;

    EXPECT_CALL(mockFlatCfgUtils, getProcessConfig(::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getProcessConfig_real));

    EXPECT_CALL(mockFlatCfgUtils, getProcessConfigExecInfo(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(mockFlatCfgUtils.getProcessConfig(name, processConfig));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failed call to getProcessConfigExecClientInfo in getProcessConfig**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfig_Fail_ExecClientInfo)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> dataNodeAttribute;
    ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    cfgldr::FlatCfgUtils::ShortName name;
    cfgldr::FlatCfgUtils::ShortNames names;
    cfgldr::ProcessConfig processConfig;

    EXPECT_CALL(mockFlatCfgUtils, getProcessConfig(::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getProcessConfig_real));

    EXPECT_CALL(mockFlatCfgUtils, getProcessConfigExecClientInfo(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(mockFlatCfgUtils.getProcessConfig(name, processConfig));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failed call to getProcessConfigSecurity in getProcessConfig**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfig_Fail_Security)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> dataNodeAttribute;
    ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    cfgldr::FlatCfgUtils::ShortName name;
    cfgldr::FlatCfgUtils::ShortNames names;
    cfgldr::ProcessConfig processConfig;

    EXPECT_CALL(mockFlatCfgUtils, getProcessConfig(::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getProcessConfig_real));

    EXPECT_CALL(mockFlatCfgUtils, getProcessConfigSecurity(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(mockFlatCfgUtils.getProcessConfig(name, processConfig));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful call to getStartupConfigEnvVars**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigEnvVars)
{
     exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;

    ASSERT_EQ(cfgUtils.getStartupConfigEnvVars("Process_1_A", "Process_1_A_StartupConfig", envVars), StdReturnType::OK);

    ASSERT_NE(envVars.size(), 0);

    for (uint i = 0; i < envVars.size(); i++)
    {
        const cfgldr::FlatCfgUtils::EnvVar* envVar;
        ASSERT_EQ(true, envVars.At(i, envVar));
        switch (i)
        {
            case 0:
                ASSERT_STREQ("A=1", envVar->AsStr());
                break;
            case 1:
                ASSERT_STREQ("B=2", envVar->AsStr());
                break;
            default:
                ASSERT_TRUE(false);
        }
    }
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigEnvVars with non-existent object**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigEnvVarsUnknownObj)
{
     exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;

    ASSERT_NE(cfgUtils.getStartupConfigEnvVars("UnknownProc", "Process_1_A_StartupConfig", envVars), StdReturnType::OK);
    ASSERT_EQ(envVars.size(), 0);

    ASSERT_NE(cfgUtils.getStartupConfigEnvVars("Process_1_A", "UnknownConfig", envVars), StdReturnType::OK);
    ASSERT_EQ(envVars.size(), 0);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigEnvVars where env var is a nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigEnvVarsEnvVarNullPtr)
{
    // ::testing::NiceMock<Mock_IDataNode> dataNode;
    // ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    //  exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;

    // mockFlatCfgUtils.rootNode = &dataNode;

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigEnvVars(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getStartupConfigEnvVars_real));

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&dataNode), ::testing::Return(StdReturnType::OK)));

    // EXPECT_CALL(dataNode, containerChildCount(::testing::_))
    //     .WillOnce(::testing::Return(1));

    // EXPECT_CALL(dataNode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
    //     .WillOnce(::testing::Return(nullptr));

    // ASSERT_ERR(mockFlatCfgUtils.getStartupConfigEnvVars("Process", "StartupConfig", envVars));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigExecutionError with a non-existent object**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigExecutionErrorUnknownObj)
{

    uint32_t error = 1;
    cfgldr::FlatCfgUtils::ShortName name1, name2;
    name1.TrySetNonEmptyStr("UnknownProc");
    name2.TrySetNonEmptyStr("Process_1_A_StartupConfig");
    ASSERT_NE(cfgUtils.getStartupConfigExecutionError(name1, name2 , error), StdReturnType::OK);
    ASSERT_EQ(error, 1);
    name1.Clear();
    name2.Clear();

    name1.TrySetNonEmptyStr("Process_1_A");
    name2.TrySetNonEmptyStr("UnknownConfig");
    ASSERT_NE(cfgUtils.getStartupConfigExecutionError(name1, name2, error), StdReturnType::OK);
    ASSERT_EQ(error, 1);
    name1.Clear();
    name2.Clear();
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigExecutionError where rootnode is a nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigExecutionErrorNullPtr)
{
    // ::testing::NiceMock<Mock_IDataNode> dataNode;
    // ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    // uint32_t error;

    // mockFlatCfgUtils.rootNode = &dataNode;

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigExecutionError(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getStartupConfigExecutionError_real));

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&dataNode), ::testing::Return(StdReturnType::OK)));

    // cfgldr::FlatCfgUtils::ShortName name1, name2;
    // name1.TrySetNonEmptyStr("Process");
    // name2.TrySetNonEmptyStr("StartupConfig");
    // ASSERT_OK(mockFlatCfgUtils.getStartupConfigExecutionError(name1, name2, error));
    // ASSERT_EQ(error, 1);
    // name1.Clear();
    // name2.Clear();
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful call to getStartupConfigOptions**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigOptions)
{
    cfgldr::FlatCfgUtils::Options options;

    ASSERT_EQ(cfgUtils.getStartupConfigOptions("Process_1_A", "Process_1_A_StartupConfig", options), StdReturnType::OK);

    ASSERT_NE(options.size(), 0);

    for (uint i = 0; i < options.size(); i++)
    {
        const cfgldr::FlatCfgUtils::Option* option;
        ASSERT_EQ(true, options.At(i, option));
        switch (i)
        {
            case 0:
                ASSERT_STREQ("-x", option->AsStr());
                break;
            case 1:
                ASSERT_STREQ("-y", option->AsStr());
                break;
            case 2:
                ASSERT_STREQ("some" , option->AsStr());
                break;
            case 3:
                ASSERT_STREQ("\\value", option->AsStr());
                break;
            case 4:
                ASSERT_STREQ("a\\b", option->AsStr());
                break;
            case 5:
                ASSERT_STREQ("\"c\"", option->AsStr());
                break;
            default:
                ASSERT_TRUE(false);
        }
    }
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigOptions with a non-existent object**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigOptionsUnknownObj)
{
    cfgldr::FlatCfgUtils::Options options;

    ASSERT_NE(cfgUtils.getStartupConfigOptions("UnknownProc", "Process_1_A_StartupConfig", options), StdReturnType::OK);
    ASSERT_EQ(options.size(), 0);

    ASSERT_NE(cfgUtils.getStartupConfigOptions("Process_1_A", "UnknownConfig", options), StdReturnType::OK);
    ASSERT_EQ(options.size(), 0);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful call to getStartupConfigModeDependencies**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigModeDependencies)
{
    cfgldr::FlatCfgUtils::FGDependencies fgDeps;

    ASSERT_EQ(cfgUtils.getStartupConfigModeDependencies("Process_1_A", "Process_1_A_StartupConfig", fgDeps), StdReturnType::OK);

    ASSERT_NE(fgDeps.size(), 0);

    for (uint i = 0; i < fgDeps.size(); i++)
    {
        const cfgldr::FlatCfgUtils::FGDependency* fgDep;
        ASSERT_EQ(true, fgDeps.At(i, fgDep));
        switch (i)
        {
            case 0:
                ASSERT_STREQ("SomeFG", fgDep->functionGroup.AsStr());
                ASSERT_STREQ("SomeFG_State1", fgDep->functionGroupState.AsStr());
                break;
            default:
                ASSERT_TRUE(false);
        }
    }
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigModeDependencies with non-existent object**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigModeDependenciesUnknownObj)
{
    cfgldr::FlatCfgUtils::FGDependencies fgDeps;

    ASSERT_NE(cfgUtils.getStartupConfigModeDependencies("UnknownProc", "Process_1_A_StartupConfig", fgDeps), StdReturnType::OK);
    ASSERT_EQ(fgDeps.size(), 0);

    ASSERT_NE(cfgUtils.getStartupConfigModeDependencies("Process_1_A", "UnknownConfig", fgDeps), StdReturnType::OK);
    ASSERT_EQ(fgDeps.size(), 0);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful call to getStartupConfigExecutionDependencies**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigExecutionDependencies)
{
    cfgldr::FlatCfgUtils::Dependencies execDeps;

    ASSERT_EQ(cfgUtils.getStartupConfigExecutionDependencies("Process_1_A", "Process_1_A_StartupConfig", execDeps), StdReturnType::OK);

    ASSERT_NE(execDeps.size(), 0);

    for (uint i = 0; i < execDeps.size(); i++)
    {
        const cfgldr::FlatCfgUtils::Dependency* execDep;
        ASSERT_EQ(true, execDeps.At(i, execDep));
        switch (i)
        {
            case 0:
                ASSERT_STREQ("Process_1_B", execDep->Process.AsStr());
                ASSERT_EQ(ldr::Dependency::Type::TERMINATED, execDep->type);
                break;
            default:
                ASSERT_TRUE(false);
        }
    }
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigExecutionDependencies with unknown object**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigExecutionDependenciesUnknownObj)
{
    cfgldr::FlatCfgUtils::Dependencies execDeps;

    ASSERT_NE(cfgUtils.getStartupConfigExecutionDependencies("UnknownProc", "Process_1_A_StartupConfig", execDeps), StdReturnType::OK);
    ASSERT_EQ(execDeps.size(), 0);

    ASSERT_NE(cfgUtils.getStartupConfigExecutionDependencies("Process_1_A", "UnknownConfig", execDeps), StdReturnType::OK);
    ASSERT_EQ(execDeps.size(), 0);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getModeGroupShortnames where child node is nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getModeGroupShortnames_ModeGroupNullptr)
{
    // ::testing::NiceMock<Mock_IDataNode> datanode;

    // ON_CALL(datanode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
    //     .WillByDefault(::testing::Return(nullptr));

    // ON_CALL(datanode, containerChildCount(::testing::An<int>()))
    //     .WillByDefault(::testing::Return(1));

    // cfgldr::FlatCfgUtils::ShortNames names;
    // cfgUtils.rootNode = &datanode;
    // ASSERT_NE(cfgUtils.getModeGroupShortnames(names), StdReturnType::OK);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getModeGroupShortnames where TryPushShortName fails**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getModeGroupShortnames_FailTryPushShortNameAttr)
{
    // ::testing::NiceMock<Mock_IDataNode> rootNode;
    // ::testing::NiceMock<Mock_IDataNode> childNode;
    // cfgldr::FlatCfgUtils::ShortNames names;

    // cfgUtils.rootNode = &rootNode;

    // EXPECT_CALL(rootNode, containerChildCount(::testing::_))
    //     .WillOnce(::testing::Return(1));

    // EXPECT_CALL(rootNode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
    //     .WillOnce(::testing::Return(&childNode));

    // ASSERT_ERR(cfgUtils.getModeGroupShortnames(names));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getModeDeclarationsOfModeGroup where child node is nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getModeDeclarationsOfModeGroup_numModeDeclarationsNullptr)
{
    // ::testing::NiceMock<Mock_IDataNode> datanode, modeGroup;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> modeGroupAttr;

    // cfgldr::IConfigLoaderDriver::ShortName modeGroupShortname;
    // ASSERT_EQ(modeGroupShortname.TrySetNonEmptyStr("SomeFGState"), StdReturnType::OK);

    // ON_CALL(datanode, containerChildCount(::testing::An<int>()))
    //     .WillByDefault(::testing::Return(1));

    // ON_CALL(datanode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
    //     .WillByDefault(::testing::Return(&modeGroup));

    // ON_CALL(modeGroup, getAttribute(::testing::An<int>()))
    //     .WillByDefault(::testing::Return(&modeGroupAttr));

    // ON_CALL(modeGroupAttr, getValue())
    //     .WillByDefault(::testing::Return("SomeFGState"));

    // ON_CALL(modeGroup, containerChildCount(::testing::An<int>()))
    //     .WillByDefault(::testing::Return(1));

    // ON_CALL(modeGroup, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
    //     .WillByDefault(::testing::Return(nullptr));

    // cfgldr::FlatCfgUtils::ShortNames names;
    // cfgUtils.rootNode = &datanode;
    // ASSERT_NE(cfgUtils.getModeDeclarationsOfModeGroup(modeGroupShortname, names), StdReturnType::OK);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessShortnames where child process node is nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessShortnames_processNullptr)
{
    // ::testing::NiceMock<Mock_IDataNode> datanode;

    // ON_CALL(datanode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
    //     .WillByDefault(::testing::Return(nullptr));

    // ON_CALL(datanode, containerChildCount(::testing::An<int>()))
    //     .WillByDefault(::testing::Return(1));

    // cfgldr::FlatCfgUtils::ShortNames names;
    // cfgUtils.rootNode = &datanode;
    // ASSERT_NE(cfgUtils.getProcessShortnames(names), StdReturnType::OK);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigShortnamesOfProcess where startup config node is nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigShortnamesOfProcess_startupConfigNullptr)
{
    // ::testing::NiceMock<Mock_IDataNode> datanode, process;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> processAttr;

    // cfgldr::IConfigLoaderDriver::ShortName ProcessShortname;
    // ASSERT_EQ(ProcessShortname.TrySetNonEmptyStr("SomeProcess"), StdReturnType::OK);

    // ON_CALL(datanode, containerChildCount(::testing::An<int>()))
    //     .WillByDefault(::testing::Return(1));

    // ON_CALL(datanode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
    //     .WillByDefault(::testing::Return(&process));

    // ON_CALL(process, getAttribute(::testing::An<int>()))
    //     .WillByDefault(::testing::Return(&processAttr));

    // ON_CALL(processAttr, getValue())
    //     .WillByDefault(::testing::Return("SomeProcess"));

    // ON_CALL(process, containerChildCount(::testing::An<int>()))
    //     .WillByDefault(::testing::Return(1));

    // ON_CALL(process, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
    //     .WillByDefault(::testing::Return(nullptr));

    // cfgldr::FlatCfgUtils::ShortNames names;
    // cfgUtils.rootNode = &datanode;
    // ASSERT_NE(cfgUtils.getStartupConfigShortnamesOfProcess(ProcessShortname, names), StdReturnType::OK);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigShortnamesOfProcess where startup config short names is full**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigShortnamesOfProcess_startupConfigShortnamesFull)
{
//     ::testing::NiceMock<Mock_IDataNode> dataNode;
//     ::testing::NiceMock<Mock_IDataNodeAttribute> dataNodeAttribute;
//     cfgldr::FlatCfgUtils::ShortName processName;
//     cfgldr::FlatCfgUtils::ShortNames startupConfigShortnames;

//     EXPECT_CALL(dataNode, containerChildCount(::testing::An<int>()))
//         .Times(2)
//         .WillRepeatedly(::testing::Return(1));

//     EXPECT_CALL(dataNode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
//         .Times(2)
//         .WillRepeatedly(::testing::Return(&dataNode));

//     EXPECT_CALL(dataNode, getAttribute(::testing::_))
//         .WillRepeatedly(::testing::Return(&dataNodeAttribute));

//     EXPECT_CALL(dataNodeAttribute, getValue())
//         .WillRepeatedly(::testing::Return(processName.AsStr()));

// /*
//     EXPECT_CALL(dataNode, getContextKey())
//         .WillOnce(::testing::Return("DummyConfig"));
// */
//     cfgUtils.rootNode = &dataNode;
//     ASSERT_EQ(processName.TrySetNonEmptyStr("DummyProcess"), StdReturnType::OK);

//     for(uint i=0; i<startupConfigShortnames.capacity(); i++)
//     {
//         ASSERT_OK(startupConfigShortnames.try_push_back({}));
//     }

//     ASSERT_NE(cfgUtils.getStartupConfigShortnamesOfProcess(processName, startupConfigShortnames), StdReturnType::OK);
}


////////////////////////////////////////////////////////////////////////////////////////////////
//// TEST OF getProcessConfigExecClientInfo()
////////////////////////////////////////////////////////////////////////////////////////////////

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigExecClientInfo where attributes are nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigExecClientInfo_AllAttrNull)
{
    // EXMFlatBuffer::Process processNode;

    // ON_CALL(processNode, getAttribute(::testing::_))
    //     .WillByDefault(::testing::Return(nullptr));

    // cfgldr::ProcessConfig processConfig;
    // ASSERT_EQ(cfgUtils.getProcessConfigExecClientInfo(processNode, processConfig), StdReturnType::OK);
    // ASSERT_FALSE(processConfig.isOneShot);
    // ASSERT_TRUE(processConfig.reportsProcessState);
    // ASSERT_STREQ(processConfig.processFCAffiliation.AsStr(), "");
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigExecClientInfo where attribute values are nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigExecClientInfo_AllAttrValueNull)
{
    // ::testing::NiceMock<Mock_IDataNode> processNode;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> attr;

    // ON_CALL(processNode, getAttribute(::testing::_))
    //     .WillByDefault(::testing::Return(&attr));

    // ON_CALL(attr, getValue())
    //     .WillByDefault(::testing::Return(nullptr));

    // cfgldr::ProcessConfig processConfig;
    // ASSERT_EQ(cfgUtils.getProcessConfigExecClientInfo(processNode, processConfig), StdReturnType::OK);
    // ASSERT_FALSE(processConfig.isOneShot);
    // ASSERT_TRUE(processConfig.reportsProcessState);
    // ASSERT_STREQ(processConfig.processFCAffiliation.AsStr(), "");
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigExecClientInfo where attribute values are empty**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigExecClientInfo_AllAttrValueEmpty)
{
    // ::testing::NiceMock<Mock_IDataNode> processNode;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> attr;

    // ON_CALL(processNode, getAttribute(::testing::_))
    //     .WillByDefault(::testing::Return(&attr));

    // ON_CALL(attr, getValue())
    //     .WillByDefault(::testing::Return(""));

    // cfgldr::ProcessConfig processConfig;
    // ASSERT_NE(cfgUtils.getProcessConfigExecClientInfo(processNode, processConfig), StdReturnType::OK);
    // ASSERT_FALSE(processConfig.isOneShot);
    // ASSERT_TRUE(processConfig.reportsProcessState);
    // ASSERT_STREQ(processConfig.processFCAffiliation.AsStr(), "");
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigExecClientInfo where all attribute values are true**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigExecClientInfo_AllAttrValueTrue)
{
    // ::testing::NiceMock<Mock_IDataNode> processNode;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> attr;

    // ON_CALL(processNode, getAttribute(::testing::_))
    //     .WillByDefault(::testing::Return(&attr));

    // ON_CALL(attr, getValue())
    //     .WillByDefault(::testing::Return("true"));

    // cfgldr::ProcessConfig processConfig;
    // ASSERT_EQ(cfgUtils.getProcessConfigExecClientInfo(processNode, processConfig), StdReturnType::OK);
    // //this will not be one shot relevant parameter as that is fetched from termination behavior enum since ecucfg 20-11
    // ASSERT_FALSE(processConfig.isOneShot);
    // ASSERT_TRUE(processConfig.reportsProcessState);
    // ASSERT_STREQ(processConfig.processFCAffiliation.AsStr(), "true");
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigExecClientInfo where all attribute values are false**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigExecClientInfo_AllAttrValueFalse)
{
//     ::testing::NiceMock<Mock_IDataNode> processNode;
//     ::testing::NiceMock<Mock_IDataNodeAttribute> attr;

//     ON_CALL(processNode, getAttribute(::testing::_))
//         .WillByDefault(::testing::Return(&attr));

//     ON_CALL(processNode, getAssociationTargetKey(::testing::Eq(EXM_constexpr::R_Process_executable_reportingBehavior)))
//         .WillByDefault(::testing::Return("doesNotReportExecutionState"));

//     ON_CALL(attr, getValue())
//         .WillByDefault(::testing::Return("false"));

//     cfgldr::ProcessConfig processConfig;
//     ASSERT_EQ(cfgUtils.getProcessConfigExecClientInfo(processNode, processConfig), StdReturnType::OK);
//     ASSERT_FALSE(processConfig.isOneShot);
//     ASSERT_FALSE(processConfig.reportsProcessState);
//     ASSERT_STREQ(processConfig.processFCAffiliation.AsStr(), "false");
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigExecClientInfo where reporting behaviour is true**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigExecClientInfo_ReportingBehavior_True)
{
    // ::testing::NiceMock<Mock_IDataNode> processNode;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> attr;

    // ON_CALL(processNode, getAssociationTargetKey(::testing::Eq(EXM_constexpr::R_Process_executable_reportingBehavior)))
    //     .WillByDefault(::testing::Return("reportsExecutionState"));

    // cfgldr::ProcessConfig processConfig;
    // ASSERT_OK(cfgUtils.getProcessConfigExecClientInfo(processNode, processConfig));
    // ASSERT_TRUE(processConfig.reportsProcessState);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigExecClientInfo where reporting behaviour string is too long**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigExecClientInfo_ReportingBehavior_StringTooLong)
{
    // ::testing::NiceMock<Mock_IDataNode> processNode;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> attr;

    // ON_CALL(processNode, getAssociationTargetKey(::testing::Eq(EXM_constexpr::R_Process_executable_reportingBehavior)))
    //     .WillByDefault(::testing::Return(longString.AsStr()));

    // cfgldr::ProcessConfig processConfig;
    // ASSERT_ERR(cfgUtils.getProcessConfigExecClientInfo(processNode, processConfig));
    // ASSERT_TRUE(processConfig.reportsProcessState);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigExecClientInfo where reporting behaviour string is invalid**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigExecClientInfo_ReportingBehavior_Invalid)
{
    // ::testing::NiceMock<Mock_IDataNode> processNode;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> attr;

    // ON_CALL(processNode, getAssociationTargetKey(::testing::Eq(EXM_constexpr::R_Process_executable_reportingBehavior)))
    //     .WillByDefault(::testing::Return("YesNoMaybe"));

    // cfgldr::ProcessConfig processConfig;
    // ASSERT_ERR(cfgUtils.getProcessConfigExecClientInfo(processNode, processConfig));
    // ASSERT_TRUE(processConfig.reportsProcessState);
}

////////////////////////////////////////////////////////////////////////////////////////////////
//// TEST OF getProcessConfigSecurity()
////////////////////////////////////////////////////////////////////////////////////////////////

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigSecurity where attributes are nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigSecurity_AllAttrNull)
{
    // ::testing::NiceMock<Mock_IDataNode> processNode;

    // ON_CALL(processNode, getAttribute(::testing::_))
    //     .WillByDefault(::testing::Return(nullptr));

    // cfgldr::ProcessConfig processConfig;
    // ASSERT_EQ(cfgUtils.getProcessConfigSecurity(processNode, processConfig), StdReturnType::OK);
    // ASSERT_EQ(processConfig.uid, 0);
    // ASSERT_EQ(processConfig.gid, 0);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigSecurity with negative UID and positive GID**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigSecurity_AllAttrValueUidNegativeGidPositive)
{
//     ::testing::NiceMock<Mock_IDataNode> processNode;
//     ::testing::NiceMock<Mock_IDataNodeAttribute> attrNegative;
//     ::testing::NiceMock<Mock_IDataNodeAttribute> attrPositive;

//     ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_uid)))
//         .WillByDefault(::testing::Return(&attrNegative));
//     ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_gid)))
//         .WillByDefault(::testing::Return(&attrPositive));
//     ON_CALL(attrNegative, getIntValue())
//         .WillByDefault(::testing::Return(-1));
//     ON_CALL(attrPositive, getIntValue())
//         .WillByDefault(::testing::Return(1));

//     cfgldr::ProcessConfig processConfig;
//     ASSERT_NE(cfgUtils.getProcessConfigSecurity(processNode, processConfig), StdReturnType::OK);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigSecurity with positive UID and negative GID**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigSecurity_AllAttrValueGidNegativeUidPositive)
{
    // ::testing::NiceMock<Mock_IDataNode> processNode;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> attrNegative;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> attrPositive;

    // ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_uid)))
    //     .WillByDefault(::testing::Return(&attrPositive));
    // ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_gid)))
    //     .WillByDefault(::testing::Return(&attrNegative));
    // ON_CALL(attrNegative, getIntValue())
    //     .WillByDefault(::testing::Return(-1));
    // ON_CALL(attrPositive, getIntValue())
    //     .WillByDefault(::testing::Return(1));

    // cfgldr::ProcessConfig processConfig;
    // ASSERT_NE(cfgUtils.getProcessConfigSecurity(processNode, processConfig), StdReturnType::OK);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigSecurity with valid attribute values**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigSecurity_AllAttrValuesValid)
{
    // ::testing::NiceMock<Mock_IDataNode> processNode;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> attr;

    // ON_CALL(processNode, getAttribute(::testing::_))
    //     .WillByDefault(::testing::Return(&attr));

    // ON_CALL(attr, getIntValue())
    //     .WillByDefault(::testing::Return(1));
    // ON_CALL(attr, getValue())
    //     .WillByDefault(::testing::Return("SecPolA_t"));

    // cfgldr::ProcessConfig processConfig;
    // ASSERT_EQ(cfgUtils.getProcessConfigSecurity(processNode, processConfig), StdReturnType::OK);
    // ASSERT_EQ(processConfig.uid, 1);
    // ASSERT_EQ(processConfig.gid, 1);
    // ASSERT_STREQ(processConfig.secPolTypeName.AsStr(), "SecPolA_t");
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigSecurity with invalid security policy details**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigSecurity_SecurityPolicyDetailsInvalid)
{
    // ::testing::NiceMock<Mock_IDataNode> processNode;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> attr;

    // ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_securityPolicyDetails)))
    //     .WillByDefault(::testing::Return(&attr));
    // ON_CALL(attr, getValue())
    //     .WillByDefault(::testing::Return(""));

    // cfgldr::ProcessConfig processConfig;
    // ASSERT_ERR(cfgUtils.getProcessConfigSecurity(processNode, processConfig));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigSecurity with failed call to getProcessConfigSecurityGroups**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigSecurity_Fail_SecurityGroups)
{
    // ::testing::NiceMock<Mock_IDataNode> node;
    // ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    // cfgldr::FlatCfgUtils::ShortName procName;
    // cfgldr::ProcessConfig procConfig;

    // EXPECT_CALL(mockFlatCfgUtils, getProcessConfigSecurity(::testing::_, ::testing::_))
    //     .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getProcessConfigSecurity_real));

    // EXPECT_CALL(mockFlatCfgUtils, getProcessConfigSecurityGroups(::testing::_, ::testing::_))
    //     .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    // ASSERT_ERR(mockFlatCfgUtils.getProcessConfigSecurity(node, procConfig));
}

////////////////////////////////////////////////////////////////////////////////////////////////
//// TEST OF getStartupConfigTimeouts()
////////////////////////////////////////////////////////////////////////////////////////////////

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigTimeouts where startup config node is a nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigTimeouts_StartupConfigNull)
{
    ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    cfgldr::FlatCfgUtils::ShortName processShortName;
    cfgldr::FlatCfgUtils::ShortName startupConfigShortName;

    EXPECT_CALL(mockFlatCfgUtils, getStartupConfigTimeouts(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getStartupConfigTimeouts_real));

    EXPECT_CALL(mockFlatCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(nullptr), ::testing::Return(StdReturnType::GENERAL_ERROR)));

    cfgldr::Timeout timeouts;
    ASSERT_ERR(mockFlatCfgUtils.getStartupConfigTimeouts(processShortName, startupConfigShortName, timeouts));
    ASSERT_EQ(timeouts.enterTimeoutMs, -1);
    ASSERT_EQ(timeouts.exitTimeoutMs, -1);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigTimeouts where attributes is a nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigTimeouts_AllAttrNull)
{
    ::testing::NiceMock<Mock_IDataNode> startupConfigNode;
    ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    cfgldr::FlatCfgUtils::ShortName processShortName;
    cfgldr::FlatCfgUtils::ShortName startupConfigShortName;

    EXPECT_CALL(mockFlatCfgUtils, getStartupConfigTimeouts(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getStartupConfigTimeouts_real));

    EXPECT_CALL(mockFlatCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&startupConfigNode), ::testing::Return(StdReturnType::OK)));

    ON_CALL(startupConfigNode, getAttribute(::testing::_))
        .WillByDefault(::testing::Return(nullptr));

    cfgldr::Timeout timeouts;
    ASSERT_OK(mockFlatCfgUtils.getStartupConfigTimeouts(processShortName, startupConfigShortName, timeouts));
    ASSERT_EQ(timeouts.enterTimeoutMs, -1);
    ASSERT_EQ(timeouts.exitTimeoutMs, -1);
}


//EnterAttrValueNegative and ExitAttrValueNegative testc ases are removed now as they arent valid anymore.
//WHy? Studio tooling doesnt allow to provide negative values for enter/exit timeouts
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigTimeouts where attributes is a nullptr (2)**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigExeError_AttrNull)
{
    ::testing::NiceMock<Mock_IDataNode> startupConfigNode;
    ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    cfgldr::FlatCfgUtils::ShortName processShortName;
    cfgldr::FlatCfgUtils::ShortName startupConfigShortName;

    EXPECT_CALL(mockFlatCfgUtils, getStartupConfigExecutionError(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getStartupConfigExecutionError_real));

    EXPECT_CALL(mockFlatCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&startupConfigNode), ::testing::Return(StdReturnType::OK)));

    ON_CALL(startupConfigNode, getAttribute(::testing::_))
        .WillByDefault(::testing::Return(nullptr));

    uint32_t executionError;
    ASSERT_OK(mockFlatCfgUtils.getStartupConfigExecutionError(processShortName, startupConfigShortName, executionError));
    ASSERT_EQ(executionError, 1); //default value
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigTimeouts where attributes are valid**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigTimeouts_AllAttrValid)
{
    ::testing::NiceMock<Mock_IDataNode> startupConfigNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> enterAttr;
    ::testing::NiceMock<Mock_IDataNodeAttribute> exitAttr;
    ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    cfgldr::FlatCfgUtils::ShortName processShortName;
    cfgldr::FlatCfgUtils::ShortName startupConfigShortName;

    EXPECT_CALL(mockFlatCfgUtils, getStartupConfigTimeouts(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getStartupConfigTimeouts_real));

    EXPECT_CALL(mockFlatCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&startupConfigNode), ::testing::Return(StdReturnType::OK)));

    ON_CALL(startupConfigNode, getAttribute(::testing::Eq(EXM_constexpr::A_ProcessStartupConfig_enterTimeoutValue)))
        .WillByDefault(::testing::Return(&enterAttr));
    ON_CALL(startupConfigNode, getAttribute(::testing::Eq(EXM_constexpr::A_ProcessStartupConfig_exitTimeoutValue)))
        .WillByDefault(::testing::Return(&exitAttr));

    ON_CALL(enterAttr, getIntValue())
        .WillByDefault(::testing::Return(10));
    ON_CALL(exitAttr, getIntValue())
        .WillByDefault(::testing::Return(9999999));

    cfgldr::Timeout timeouts;
    ASSERT_OK(mockFlatCfgUtils.getStartupConfigTimeouts(processShortName, startupConfigShortName, timeouts));
    ASSERT_EQ(timeouts.enterTimeoutMs, 10);
    ASSERT_EQ(timeouts.exitTimeoutMs, 9999999);
}

////////////////////////////////////////////////////////////////////////////////////////////////
//// TEST OF getProcessConfigExecInfo()
////////////////////////////////////////////////////////////////////////////////////////////////

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigExecInfo where executable name attribute is nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigExecInfo_ExeNameAttrNull)
{
    // ::testing::NiceMock<Mock_IDataNode> processNode;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> ExeNameAttr;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> ExePathAttr;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> CoreMaskAttr;

    // ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_executable_name)))
    //     .WillByDefault(::testing::Return(nullptr));
    // ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_path)))
    //     .WillByDefault(::testing::Return(&ExePathAttr));
    // ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_coremask)))
    //     .WillByDefault(::testing::Return(&CoreMaskAttr));

    // ON_CALL(ExeNameAttr, getValue())
    //     .WillByDefault(::testing::Return(""));
    // ON_CALL(ExePathAttr, getValue())
    //     .WillByDefault(::testing::Return("path"));
    // ON_CALL(CoreMaskAttr, getIntValue())
    //     .WillByDefault(::testing::Return(1));

    // cfgldr::ProcessConfig processConfig;
    // ASSERT_NE(cfgUtils.getProcessConfigExecInfo(processNode, processConfig), StdReturnType::OK);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigExecInfo where executable path attribute is nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigExecInfo_PathAttrNull)
{
    // ::testing::NiceMock<Mock_IDataNode> processNode;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> ExeNameAttr;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> ExePathAttr;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> CoreMaskAttr;

    // ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_executable_name)))
    //     .WillByDefault(::testing::Return(&ExeNameAttr));
    // ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_path)))
    //     .WillByDefault(::testing::Return(nullptr));
    // ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_coremask)))
    //     .WillByDefault(::testing::Return(&CoreMaskAttr));

    // ON_CALL(ExeNameAttr, getValue())
    //     .WillByDefault(::testing::Return("name"));
    // ON_CALL(ExePathAttr, getValue())
    //     .WillByDefault(::testing::Return(""));
    // ON_CALL(CoreMaskAttr, getIntValue())
    //     .WillByDefault(::testing::Return(1));

    // cfgldr::ProcessConfig processConfig;
    // ASSERT_NE(cfgUtils.getProcessConfigExecInfo(processNode, processConfig), StdReturnType::OK);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigExecInfo where executable name attribute is nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigExecInfo_ExeNameEmpty)
{
    // ::testing::NiceMock<Mock_IDataNode> processNode;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> ExeNameAttr;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> ExePathAttr;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> CoreMaskAttr;

    // ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_executable_name)))
    //     .WillByDefault(::testing::Return(&ExeNameAttr));
    // ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_path)))
    //     .WillByDefault(::testing::Return(&ExePathAttr));
    // ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_coremask)))
    //     .WillByDefault(::testing::Return(&CoreMaskAttr));

    // ON_CALL(ExeNameAttr, getValue())
    //     .WillByDefault(::testing::Return(""));
    // ON_CALL(ExePathAttr, getValue())
    //     .WillByDefault(::testing::Return("path"));
    // ON_CALL(CoreMaskAttr, getIntValue())
    //     .WillByDefault(::testing::Return(1));

    // cfgldr::ProcessConfig processConfig;
    // ASSERT_NE(cfgUtils.getProcessConfigExecInfo(processNode, processConfig), StdReturnType::OK);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigExecInfo where executable path is empty**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigExecInfo_PathEmpty)
{
    // ::testing::NiceMock<Mock_IDataNode> processNode;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> ExeNameAttr;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> ExePathAttr;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> CoreMaskAttr;

    // ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_executable_name)))
    //     .WillByDefault(::testing::Return(&ExeNameAttr));
    // ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_path)))
    //     .WillByDefault(::testing::Return(&ExePathAttr));
    // ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_coremask)))
    //     .WillByDefault(::testing::Return(&CoreMaskAttr));

    // ON_CALL(ExeNameAttr, getValue())
    //     .WillByDefault(::testing::Return("name"));
    // ON_CALL(ExePathAttr, getValue())
    //     .WillByDefault(::testing::Return(""));
    // ON_CALL(CoreMaskAttr, getIntValue())
    //     .WillByDefault(::testing::Return(1));

    // cfgldr::ProcessConfig processConfig;
    // ASSERT_NE(cfgUtils.getProcessConfigExecInfo(processNode, processConfig), StdReturnType::OK);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigExecInfo where core mask is negative**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigExecInfo_coreMaskNegative)
{
    // ::testing::NiceMock<Mock_IDataNode> processNode;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> ExeNameAttr;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> ExePathAttr;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> CoreMaskAttr;

    // ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_executable_name)))
    //     .WillByDefault(::testing::Return(&ExeNameAttr));
    // ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_path)))
    //     .WillByDefault(::testing::Return(&ExePathAttr));
    // ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_coremask)))
    //     .WillByDefault(::testing::Return(&CoreMaskAttr));

    // ON_CALL(ExeNameAttr, getValue())
    //     .WillByDefault(::testing::Return("name"));
    // ON_CALL(ExePathAttr, getValue())
    //     .WillByDefault(::testing::Return("path"));
    // ON_CALL(CoreMaskAttr, getIntValue())
    //     .WillByDefault(::testing::Return(-1));

    // cfgldr::ProcessConfig processConfig;
    // ASSERT_NE(cfgUtils.getProcessConfigExecInfo(processNode, processConfig), StdReturnType::OK);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigExecInfo where exe error is negative**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigExecInfo_exeErrorNegative)
{
    // ::testing::NiceMock<Mock_IDataNode> processNode;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> ExeNameAttr;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> ExePathAttr;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> CoreMaskAttr;

    // ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_executable_name)))
    //     .WillByDefault(::testing::Return(&ExeNameAttr));
    // ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_path)))
    //     .WillByDefault(::testing::Return(&ExePathAttr));
    // ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_coremask)))
    //     .WillByDefault(::testing::Return(&CoreMaskAttr));

    // ON_CALL(ExeNameAttr, getValue())
    //     .WillByDefault(::testing::Return("name"));
    // ON_CALL(ExePathAttr, getValue())
    //     .WillByDefault(::testing::Return("path"));
    // ON_CALL(CoreMaskAttr, getIntValue())
    //     .WillByDefault(::testing::Return(-1));
    // // ON_CALL(ExeErrorAttr, getIntValue())
    // //     .WillByDefault(::testing::Return(-1));

    // cfgldr::ProcessConfig processConfig;
    // ASSERT_NE(cfgUtils.getProcessConfigExecInfo(processNode, processConfig), StdReturnType::OK);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigExecInfo where executable version is null**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigExecInfo_executableVersionNULL)
{
    // Mock_IDataNode processNode;
    // Mock_IDataNodeAttribute ExeNameAttr;
    // Mock_IDataNodeAttribute ExePathAttr;
    // Mock_IDataNodeAttribute CoreMaskAttr;
    // Mock_IDataNodeAttribute executableVersionAttr;

    // EXPECT_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_executable_name)))
    //     .WillOnce(::testing::Return(&ExeNameAttr));
    // EXPECT_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_path)))
    //     .WillOnce(::testing::Return(&ExePathAttr));
    // EXPECT_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_coremask)))
    //     .WillOnce(::testing::Return(&CoreMaskAttr));
    // EXPECT_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_executable_version)))
    //     .WillOnce(::testing::Return(&executableVersionAttr));

    // EXPECT_CALL(ExeNameAttr, getValue())
    //     .WillOnce(::testing::Return("name"));
    // EXPECT_CALL(ExePathAttr, getValue())
    //     .WillOnce(::testing::Return("path"));
    // EXPECT_CALL(CoreMaskAttr, getIntValue())
    //     .WillOnce(::testing::Return(1));
    // EXPECT_CALL(executableVersionAttr, getValue())
    //     .WillOnce(::testing::Return(nullptr));

    // cfgldr::ProcessConfig processConfig;
    // ASSERT_NE(cfgUtils.getProcessConfigExecInfo(processNode, processConfig), StdReturnType::OK);
}
////////////////////////////////////////////////////////////////////////////////////////////////
//// TEST OF parseAndSplitArguments()
////////////////////////////////////////////////////////////////////////////////////////////////

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to parseAndSplitArguments with invalid arguments**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, parseAndSplitArguments_InvalidArguments)
{
    cfgldr::IConfigLoaderDriver::Options options;

    ASSERT_NE(cfgUtils.parseAndSplitArguments(nullptr, options), StdReturnType::OK);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to parseAndSplitArguments with only white spaces**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, parseAndSplitArguments_OnlyWhiteSpaces)
{
    cfgldr::IConfigLoaderDriver::Options options;

    ASSERT_EQ(cfgUtils.parseAndSplitArguments("    ", options), StdReturnType::OK);
    ASSERT_TRUE(options.empty());
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to parseAndSplitArguments with arguments and white spaces**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, parseAndSplitArguments_ArgumentsWithWhiteSpaces)
{
    cfgldr::IConfigLoaderDriver::Options options;

    ASSERT_EQ(cfgUtils.parseAndSplitArguments("  a    b     c  ", options), StdReturnType::OK);
    ASSERT_EQ(options.size(), 3);
    ASSERT_STREQ(options[0].AsStr(), "a");
    ASSERT_STREQ(options[1].AsStr(), "b");
    ASSERT_STREQ(options[2].AsStr(), "c");
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to parseAndSplitArguments with arguments with quotes**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, parseAndSplitArguments_ArgumentsWithQuotes)
{
    cfgldr::IConfigLoaderDriver::Options options;

    ASSERT_EQ(cfgUtils.parseAndSplitArguments("  a   \" b \"    c  ", options), StdReturnType::OK);
    ASSERT_EQ(options.size(), 3);
    ASSERT_STREQ(options[0].AsStr(), "a");
    ASSERT_STREQ(options[1].AsStr(), " b ");
    ASSERT_STREQ(options[2].AsStr(), "c");
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to parseAndSplitArguments with one argument too long**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, parseAndSplitArguments_OneArgToolLong)
{
    cfgldr::IConfigLoaderDriver::Options options;

    const char* args = "WayTooLongArgument0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000";

    ASSERT_NE(cfgUtils.parseAndSplitArguments(args, options), StdReturnType::OK);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to parseAndSplitArguments with too many arguments**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, parseAndSplitArguments_TooMuchArgs)
{
    cfgldr::IConfigLoaderDriver::Options options;

    const char* args = "a a a a a a a a a a a a a a a a a a a a a a a a a a a a a a a a a a a a";

    ASSERT_NE(cfgUtils.parseAndSplitArguments(args, options), StdReturnType::OK);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to parseAndSplitArguments with missing closing quote**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, parseAndSplitArguments_UnfinishedQuote)
{
    cfgldr::IConfigLoaderDriver::Options options;

    const char* args = "a b \"x y z ";

    ASSERT_EQ(cfgUtils.parseAndSplitArguments(args, options), StdReturnType::OK);
    ASSERT_EQ(options.size(), 3);
    ASSERT_STREQ(options[0].AsStr(), "a");
    ASSERT_STREQ(options[1].AsStr(), "b");
    ASSERT_STREQ(options[2].AsStr(), "x y z ");
}

////////////////////////////////////////////////////////////////////////////////////////////////
//// TEST OF TryPushShortNameAttr()
////////////////////////////////////////////////////////////////////////////////////////////////

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to TryPushShortNameAttr with invalid parameters**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TryPushShortNameAttr_InvalidParam)
{
    cfgldr::IConfigLoaderDriver::ShortNames names;

    ASSERT_NE(cfgUtils.TryPushShortNameAttr(nullptr, names), StdReturnType::OK);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to TryPushShortNameAttr where capacity is exceeded**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TryPushShortNameAttr_TooMuch)
{
    // cfgldr::IConfigLoaderDriver::ShortNames names;
    // cfgldr::IConfigLoaderDriver::ShortName name;

    // for (uint i = 0; i < names.capacity(); i++)
    // {
    //     ASSERT_EQ(names.try_push_back(name), StdReturnType::OK);
    // }

    // Mock_IDataNodeAttribute nodeAttr;

    // ON_CALL(nodeAttr, getValue()).WillByDefault(::testing::Return("someName"));

    // ASSERT_NE(cfgUtils.TryPushShortNameAttr(&nodeAttr, names), StdReturnType::OK);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigSecurityGroups with multiple containers**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigSecurityGroupsMultipleContainer)
{
    // ::testing::NiceMock<Mock_IDataNode> processNode;
    // cfgldr::ProcessConfig pConfig;

    // ON_CALL(processNode, containerChildCount(::testing::Eq(EXM_constexpr::C_Process_vrte_sgids)))
    //     .WillByDefault(::testing::Return(2));

    // ASSERT_ERR(cfgUtils.getProcessConfigSecurityGroups(processNode, pConfig));
    // ASSERT_EQ(pConfig.sgids.size(), 0U);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigSecurityGroups where attribute is a nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigSecurityGroupsNullPtrAttribute)
{
    // ::testing::NiceMock<Mock_IDataNode> processNode;
    // ::testing::NiceMock<Mock_IDataNode> gidsNode;

    // ON_CALL(processNode, containerChildCount(::testing::Eq(EXM_constexpr::C_Process_vrte_sgids)))
    //     .WillByDefault(::testing::Return(1));
    // ON_CALL(processNode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
    //     .WillByDefault(::testing::Return(&gidsNode));
    // ON_CALL(gidsNode, getAttribute(::testing::Eq(EXM_constexpr::A_ProcessSgid_vrte_sgid)))
    //     .WillByDefault(::testing::Return(nullptr));

    // cfgldr::ProcessConfig pConfig;

    // ASSERT_OK(cfgUtils.getProcessConfigSecurityGroups(processNode, pConfig));
    // ASSERT_EQ(pConfig.sgids.size(), 0U);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getProcessConfigSecurityGroups where StringToInts fails**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getProcessConfigSecurityGroupsStringToIntsFails)
{
    // ::testing::NiceMock<Mock_IDataNode> processNode;
    // ::testing::NiceMock<Mock_IDataNode> gidsNode;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> attr;

    // ON_CALL(processNode, containerChildCount(::testing::Eq(EXM_constexpr::C_Process_vrte_sgids)))
    //     .WillByDefault(::testing::Return(1));
    // ON_CALL(processNode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
    //     .WillByDefault(::testing::Return(&gidsNode));
    // ON_CALL(gidsNode, getAttribute(::testing::Eq(EXM_constexpr::A_ProcessSgid_vrte_sgid)))
    //     .WillByDefault(::testing::Return(&attr));
    // ON_CALL(attr, getValue())
    //     .WillByDefault(::testing::Return("invalidString"));

    // cfgldr::ProcessConfig pConfig;

    // ASSERT_ERR(cfgUtils.getProcessConfigSecurityGroups(processNode, pConfig));
    // ASSERT_EQ(pConfig.sgids.size(), 0U);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigScheduling with empty config name**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigSchedulingEmptyStartupConfigName)
{
    cfgldr::IConfigLoaderDriver::ShortName pName;
    cfgldr::IConfigLoaderDriver::ShortName sName;
    cfgldr::Scheduling scheduling;

    ASSERT_EQ(pName.TrySetNonEmptyStr("Process_1_A"), StdReturnType::OK);

    ASSERT_ERR(cfgUtils.getStartupConfigScheduling(pName, sName, scheduling));
    ASSERT_EQ(scheduling.policy, -1);
    ASSERT_EQ(scheduling.prio, -1);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigScheduling where startup config is a nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigSchedulingStartupConfigNullPtr)
{
    // ::testing::NiceMock<Mock_IDataNode> dataNode;
    // ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    // cfgldr::FlatCfgUtils::ShortName processShortName;
    // cfgldr::FlatCfgUtils::ShortName startupConfigShortName;
    // cfgldr::Scheduling scheduling;

    // mockFlatCfgUtils.rootNode = &dataNode;

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigScheduling(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getStartupConfigScheduling_real));

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(nullptr), ::testing::Return(StdReturnType::GENERAL_ERROR)));

    // ASSERT_ERR(mockFlatCfgUtils.getStartupConfigScheduling(processShortName, startupConfigShortName, scheduling));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigScheduling with invalid priorities**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigSchedulingInvalidPrio)
{
    // ::testing::NiceMock<Mock_IDataNode> dataNode;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> dataNodeAttribute;
    // ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    // cfgldr::FlatCfgUtils::ShortName processShortName;
    // cfgldr::FlatCfgUtils::ShortName startupConfigShortName;
    // cfgldr::Scheduling scheduling;

    // mockFlatCfgUtils.rootNode = &dataNode;

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigScheduling(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getStartupConfigScheduling_real));

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&dataNode), ::testing::Return(StdReturnType::OK)));

    // EXPECT_CALL(dataNode, getAttribute(::testing::_))
    //     .WillOnce(::testing::Return(&dataNodeAttribute));

    // EXPECT_CALL(dataNodeAttribute, getIntValue())
    //     .WillOnce(::testing::Return(-1));

    // ASSERT_ERR(mockFlatCfgUtils.getStartupConfigScheduling(processShortName, startupConfigShortName, scheduling));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigScheduling where policy string is too long**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigSchedulingPolicyStringTooLong)
{
    // ::testing::NiceMock<Mock_IDataNode> dataNode;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> dataNodeAttribute;
    // ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    // cfgldr::FlatCfgUtils::ShortName processShortName;
    // cfgldr::FlatCfgUtils::ShortName startupConfigShortName;
    // cfgldr::Scheduling scheduling;

    // mockFlatCfgUtils.rootNode = &dataNode;

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigScheduling(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getStartupConfigScheduling_real));

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&dataNode), ::testing::Return(StdReturnType::OK)));

    // EXPECT_CALL(dataNode, getAttribute(::testing::_))
    //     .WillOnce(::testing::Return(&dataNodeAttribute));

    // EXPECT_CALL(dataNodeAttribute, getIntValue())
    //     .WillOnce(::testing::Return(0));

    // EXPECT_CALL(dataNode, getAssociationTargetKey(::testing::_))
    //     .WillOnce(::testing::Return(longString.AsStr()));

    // ASSERT_ERR(mockFlatCfgUtils.getStartupConfigScheduling(processShortName, startupConfigShortName, scheduling));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigScheduling where policy string is invalid**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigSchedulingPolicyStringInvalid)
{
    // ::testing::NiceMock<Mock_IDataNode> dataNode;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> dataNodeAttribute;
    // ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    // cfgldr::FlatCfgUtils::ShortName processShortName;
    // cfgldr::FlatCfgUtils::ShortName startupConfigShortName;
    // cfgldr::Scheduling scheduling;

    // mockFlatCfgUtils.rootNode = &dataNode;

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigScheduling(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getStartupConfigScheduling_real));

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&dataNode), ::testing::Return(StdReturnType::OK)));

    // EXPECT_CALL(dataNode, getAttribute(::testing::_))
    //     .WillOnce(::testing::Return(&dataNodeAttribute));

    // EXPECT_CALL(dataNodeAttribute, getIntValue())
    //     .WillOnce(::testing::Return(0));

    // EXPECT_CALL(dataNode, getAssociationTargetKey(::testing::_))
    //     .WillOnce(::testing::Return("Invalid"));

    // ASSERT_ERR(mockFlatCfgUtils.getStartupConfigScheduling(processShortName, startupConfigShortName, scheduling));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to TryPushExecDepAttr where node is a nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TryPushExecDepAttrNodeNullptr)
{
    // Mock_IDataNodeAttribute attr;
    // ::testing::NiceMock<Mock_IDataNode> node;
    // cfgldr::IConfigLoaderDriver::Dependencies deps;

    // EXPECT_CALL(node, getAttribute(::testing::_))
    //     .WillOnce(::testing::Return(nullptr))
    //     .WillRepeatedly(::testing::Return(&attr));

    // EXPECT_CALL(node, getContextKey())
    //     .WillOnce(::testing::Return(nullptr));

    // ASSERT_ERR(cfgUtils.TryPushExecDepAttr(&node, deps));
    // ASSERT_ERR(cfgUtils.TryPushExecDepAttr(&node, deps));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to TryPushExecDepAttr where node has incorrect attribute string**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TryPushExecDepAttrNodeWrongAttrString)
{
    // Mock_IDataNodeAttribute attr;
    // ::testing::NiceMock<Mock_IDataNode> node;
    // cfgldr::IConfigLoaderDriver::Dependencies deps;

    // EXPECT_CALL(node, getAttribute(::testing::_))
    //     .WillRepeatedly(::testing::Return(&attr));

    // EXPECT_CALL(node, getContextKey())
    //     .WillRepeatedly(::testing::Return("123"));

    // EXPECT_CALL(node, getAttributeValue(::testing::_))
    //     .WillRepeatedly(::testing::Return("123"));

    // ASSERT_ERR(cfgUtils.TryPushExecDepAttr(&node, deps));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to TryPushExecDepAttr where dependency list is full**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TryPushExecDepAttrDependenciesFull)
{
    // Mock_IDataNodeAttribute attr;
    // ::testing::NiceMock<Mock_IDataNode> node;
    // cfgldr::IConfigLoaderDriver::Dependencies deps;

    // EXPECT_CALL(node, getAttribute(::testing::_))
    //     .WillRepeatedly(::testing::Return(&attr));

    // EXPECT_CALL(node, getContextKey())
    //     .WillRepeatedly(::testing::Return("123"));

    // EXPECT_CALL(node, getAttributeValue(::testing::_))
    //     .WillRepeatedly(::testing::Return("Running"));

    // for (uint i=0; i<deps.capacity(); i++)
    // {
    //     ASSERT_OK(deps.try_push_back({}));
    // }

    // ASSERT_ERR(cfgUtils.TryPushExecDepAttr(&node, deps));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to TryPushExecDepAttr where process name is too long**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TryPushExecDepAttrProcessNameTooLong)
{
    // Mock_IDataNodeAttribute attr;
    // ::testing::NiceMock<Mock_IDataNode> node;
    // cfgldr::IConfigLoaderDriver::Dependencies deps;

    // EXPECT_CALL(node, getAttribute(::testing::_))
    //     .WillRepeatedly(::testing::Return(&attr));

    // EXPECT_CALL(node, getContextKey())
    //     .WillRepeatedly(::testing::Return(longString.AsStr()));

    // ASSERT_ERR(cfgUtils.TryPushExecDepAttr(&node, deps));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to TryPushFgDepNode where node is a nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TryPushFgDepNodeNullPtr)
{
    // Mock_IDataNodeAttribute attr;
    // ::testing::NiceMock<Mock_IDataNode> nodeGroup;
    // ::testing::NiceMock<Mock_IDataNode> nodeModeDecl;
    // cfgldr::IConfigLoaderDriver::FGDependencies deps;

    // ASSERT_ERR(cfgUtils.TryPushFgDepNode(nullptr, &nodeModeDecl, deps));
    // ASSERT_ERR(cfgUtils.TryPushFgDepNode(&nodeGroup, nullptr, deps));

    // EXPECT_CALL(nodeGroup, getAttribute(::testing::_))
    //     .WillOnce(::testing::Return(nullptr));

    // // TO DO: Check if this is the expected behavior
    // ASSERT_OK(cfgUtils.TryPushFgDepNode(&nodeGroup, &nodeModeDecl, deps));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to TryPushFgDepNode where node string is too long**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TryPushFgDepNodeStringTooLong)
{
    // Mock_IDataNodeAttribute attr;
    // ::testing::NiceMock<Mock_IDataNode> nodeGroup;
    // ::testing::NiceMock<Mock_IDataNode> nodeModeDecl;
    // cfgldr::IConfigLoaderDriver::FGDependencies deps;

    // EXPECT_CALL(nodeGroup, getAttribute(::testing::_))
    //     .WillRepeatedly(::testing::Return(&attr));

    // EXPECT_CALL(attr, getValue())
    //     .WillOnce(::testing::Return(longString.AsStr()))
    //     .WillRepeatedly(::testing::Return("123"));

    // EXPECT_CALL(nodeModeDecl, getContextKey())
    //     .WillOnce(::testing::Return(longString.AsStr()));

    // ASSERT_ERR(cfgUtils.TryPushFgDepNode(&nodeGroup, &nodeModeDecl, deps));
    // ASSERT_ERR(cfgUtils.TryPushFgDepNode(&nodeGroup, &nodeModeDecl, deps));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to TryPushFgDepNode where node dependencies list is full**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TryPushFgDepNodeDependenciesFull)
{
    // Mock_IDataNodeAttribute attr;
    // ::testing::NiceMock<Mock_IDataNode> nodeGroup;
    // ::testing::NiceMock<Mock_IDataNode> nodeModeDecl;
    // cfgldr::IConfigLoaderDriver::FGDependencies deps;

    // for (uint i=0; i<deps.capacity(); i++)
    // {
    //     ASSERT_OK(deps.try_push_back({}));
    // }

    // EXPECT_CALL(nodeGroup, getAttribute(::testing::_))
    //     .WillOnce(::testing::Return(&attr));

    // EXPECT_CALL(attr, getValue())
    //     .WillRepeatedly(::testing::Return("123"));

    // EXPECT_CALL(nodeModeDecl, getContextKey())
    //     .WillRepeatedly(::testing::Return("123"));

    // ASSERT_ERR(cfgUtils.TryPushFgDepNode(&nodeGroup, &nodeModeDecl, deps));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to TryPushEnvVarAttr with nullptrs**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TryPushEnvVarAttrNullPtr)
{
     exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;

    ASSERT_ERR(cfgUtils.TryPushEnvVarAttr(nullptr, nullptr, envVars));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to TryPushEnvVarAttr where env var string is too long**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TryPushEnvVarAttrStringTooLong)
{
//     ::testing::NiceMock<Mock_IDataNodeAttribute> key;
//     ::testing::NiceMock<Mock_IDataNodeAttribute> val;
//      exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;

//     EXPECT_CALL(key, getValue())
//         .WillRepeatedly(::testing::Return(longString.AsStr()));

//     EXPECT_CALL(val, getValue())
//         .WillRepeatedly(::testing::Return("123"));

//     ASSERT_ERR(cfgUtils.TryPushEnvVarAttr(&key, &val, envVars));

//     ASSERT_OK(longString.TryTruncate(ldr::ARG_ENV_SIZE));
//     ASSERT_ERR(cfgUtils.TryPushEnvVarAttr(&key, &val, envVars));

//     ASSERT_OK(longString.TryTruncate(ldr::ARG_ENV_SIZE-1U));
//     ASSERT_ERR(cfgUtils.TryPushEnvVarAttr(&key, &val, envVars));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to TryPushEnvVarAttr where env vars list is full**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TryPushEnvVarAttrEnvVarsFull)
{
    // ::testing::NiceMock<Mock_IDataNodeAttribute> key;
    // ::testing::NiceMock<Mock_IDataNodeAttribute> val;
    //  exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;

    // EXPECT_CALL(key, getValue())
    //     .WillRepeatedly(::testing::Return("123"));

    // EXPECT_CALL(val, getValue())
    //     .WillRepeatedly(::testing::Return("123"));

    // for (uint i=0U; i<envVars.capacity(); i++)
    // {
    //     ASSERT_OK(envVars.try_push_back({}));
    // }

    // ASSERT_ERR(cfgUtils.TryPushEnvVarAttr(&key, &val, envVars));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigLimits where startup config is nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigLimitsStartupConfigNullPtr)
{
    // ::testing::NiceMock<Mock_IDataNode> dataNode;
    // ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    // cfgldr::FlatCfgUtils::ShortName processShortName;
    // cfgldr::FlatCfgUtils::ShortName startupConfigShortName;
    // cfgldr::IConfigLoaderDriver::Limits limits;

    // mockFlatCfgUtils.rootNode = &dataNode;

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getStartupConfigLimits_real));

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(nullptr), ::testing::Return(StdReturnType::GENERAL_ERROR)));

    // ASSERT_ERR(mockFlatCfgUtils.getStartupConfigLimits(processShortName, startupConfigShortName, limits));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigLimits where startup config has multiple heap limits**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigLimitsStartupConfigMultipleHeapLimits)
{
    // ::testing::NiceMock<Mock_IDataNode> dataNode;
    // ::testing::NiceMock<Mock_IDataNode> startupConfig;
    // ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    // cfgldr::FlatCfgUtils::ShortName processShortName;
    // cfgldr::FlatCfgUtils::ShortName startupConfigShortName;
    // cfgldr::IConfigLoaderDriver::Limits limits;

    // mockFlatCfgUtils.rootNode = &dataNode;

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getStartupConfigLimits_real));

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&startupConfig), ::testing::Return(StdReturnType::OK)));

    // EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_heapUsage)))
    //     .WillOnce(::testing::Return(2));

    // ASSERT_ERR(mockFlatCfgUtils.getStartupConfigLimits(processShortName, startupConfigShortName, limits));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigLimits where startup config has invalid heap limit**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigLimitsStartupConfigHeapLimitInvalid)
{
    // ::testing::NiceMock<Mock_IDataNode> dataNode;
    // ::testing::NiceMock<Mock_IDataNode> startupConfig;
    // ::testing::NiceMock<Mock_IDataNode> limitNode;
    // ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    // cfgldr::FlatCfgUtils::ShortName processShortName;
    // cfgldr::FlatCfgUtils::ShortName startupConfigShortName;
    // cfgldr::IConfigLoaderDriver::Limits limits;

    // mockFlatCfgUtils.rootNode = &dataNode;

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getStartupConfigLimits_real));

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&startupConfig), ::testing::Return(StdReturnType::OK)));

    // EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_heapUsage)))
    //     .WillOnce(::testing::Return(1));

    // EXPECT_CALL(startupConfig, getContainerChildNode(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_heapUsage), ::testing::Matcher<int>(0)))
    //     .WillOnce(::testing::Return(&limitNode));

    // EXPECT_CALL(limitNode, getAttributeIntValue(::testing::Eq(EXM_constexpr::A_ProcessStartupConfigHeapUsage_memoryConsumption)))
    //     .WillOnce(::testing::Return(-1));

    // EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_systemMemoryUsage)))
    //     .WillOnce(::testing::Return(0));

    // ASSERT_OK(mockFlatCfgUtils.getStartupConfigLimits(processShortName, startupConfigShortName, limits));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigLimits where startup config heap limit is nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigLimitsStartupConfigHeapLimitNullPtr)
{
    // ::testing::NiceMock<Mock_IDataNode> dataNode;
    // ::testing::NiceMock<Mock_IDataNode> startupConfig;
    // ::testing::NiceMock<Mock_IDataNode> limitNode;
    // ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    // cfgldr::FlatCfgUtils::ShortName processShortName;
    // cfgldr::FlatCfgUtils::ShortName startupConfigShortName;
    // cfgldr::IConfigLoaderDriver::Limits limits;

    // mockFlatCfgUtils.rootNode = &dataNode;

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getStartupConfigLimits_real));

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&startupConfig), ::testing::Return(StdReturnType::OK)));

    // EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_heapUsage)))
    //     .WillOnce(::testing::Return(1));

    // EXPECT_CALL(startupConfig, getContainerChildNode(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_heapUsage), ::testing::Matcher<int>(0)))
    //     .WillOnce(::testing::Return(nullptr));

    // EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_systemMemoryUsage)))
    //     .WillOnce(::testing::Return(0));

    // ASSERT_OK(mockFlatCfgUtils.getStartupConfigLimits(processShortName, startupConfigShortName, limits));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigLimits where startup config has multiple system memory limits**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigLimitsStartupConfigMultipleSysMemLimits)
{
    // ::testing::NiceMock<Mock_IDataNode> dataNode;
    // ::testing::NiceMock<Mock_IDataNode> startupConfig;
    // ::testing::NiceMock<Mock_IDataNode> limitNode;
    // ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    // cfgldr::FlatCfgUtils::ShortName processShortName;
    // cfgldr::FlatCfgUtils::ShortName startupConfigShortName;
    // cfgldr::IConfigLoaderDriver::Limits limits;

    // mockFlatCfgUtils.rootNode = &dataNode;

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getStartupConfigLimits_real));

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&startupConfig), ::testing::Return(StdReturnType::OK)));

    // EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_heapUsage)))
    //     .WillOnce(::testing::Return(0));

    // EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_systemMemoryUsage)))
    //     .WillOnce(::testing::Return(2));

    // ASSERT_ERR(mockFlatCfgUtils.getStartupConfigLimits(processShortName, startupConfigShortName, limits));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigLimits where startup config system memory is nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigLimitsStartupConfigSysMemLimitNullPtr)
{
    // ::testing::NiceMock<Mock_IDataNode> dataNode;
    // ::testing::NiceMock<Mock_IDataNode> startupConfig;
    // ::testing::NiceMock<Mock_IDataNode> limitNode;
    // ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    // cfgldr::FlatCfgUtils::ShortName processShortName;
    // cfgldr::FlatCfgUtils::ShortName startupConfigShortName;
    // cfgldr::IConfigLoaderDriver::Limits limits;

    // mockFlatCfgUtils.rootNode = &dataNode;

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getStartupConfigLimits_real));

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&startupConfig), ::testing::Return(StdReturnType::OK)));

    // EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_heapUsage)))
    //     .WillOnce(::testing::Return(0));

    // EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_systemMemoryUsage)))
    //     .WillOnce(::testing::Return(1));

    // EXPECT_CALL(startupConfig, getContainerChildNode(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_systemMemoryUsage), ::testing::Matcher<int>(0)))
    //     .WillOnce(::testing::Return(nullptr));

    // ASSERT_OK(mockFlatCfgUtils.getStartupConfigLimits(processShortName, startupConfigShortName, limits));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigLimits where startup config system memory is invalid**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigLimitsStartupConfigSysMemLimitInvalid)
{
    // ::testing::NiceMock<Mock_IDataNode> dataNode;
    // ::testing::NiceMock<Mock_IDataNode> startupConfig;
    // ::testing::NiceMock<Mock_IDataNode> limitNode;
    // ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    // cfgldr::FlatCfgUtils::ShortName processShortName;
    // cfgldr::FlatCfgUtils::ShortName startupConfigShortName;
    // cfgldr::IConfigLoaderDriver::Limits limits;

    // mockFlatCfgUtils.rootNode = &dataNode;

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getStartupConfigLimits_real));

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&startupConfig), ::testing::Return(StdReturnType::OK)));

    // EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_heapUsage)))
    //     .WillOnce(::testing::Return(0));

    // EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_systemMemoryUsage)))
    //     .WillOnce(::testing::Return(1));

    // EXPECT_CALL(startupConfig, getContainerChildNode(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_systemMemoryUsage), ::testing::Matcher<int>(0)))
    //     .WillOnce(::testing::Return(&limitNode));

    // EXPECT_CALL(limitNode, getAttributeIntValue(::testing::Eq(EXM_constexpr::A_ProcessStartupConfigSysMemUsage_memoryConsumption)))
    //     .WillOnce(::testing::Return(-1));

    // ASSERT_OK(mockFlatCfgUtils.getStartupConfigLimits(processShortName, startupConfigShortName, limits));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigLimits where startup config stack limit is invalid**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigLimitsStartupConfigStackLimitInvalid)
{
    // ::testing::NiceMock<Mock_IDataNode> dataNode;
    // ::testing::NiceMock<Mock_IDataNode> startupConfig;
    // ::testing::NiceMock<Mock_IDataNode> limitNode;
    // ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    // ::testing::NiceMock<Mock_FlatCfgUtils> dataNodeAttribute;
    // cfgldr::FlatCfgUtils::ShortName processShortName;
    // cfgldr::FlatCfgUtils::ShortName startupConfigShortName;
    // cfgldr::IConfigLoaderDriver::Limits limits;

    // mockFlatCfgUtils.rootNode = &dataNode;

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getStartupConfigLimits_real));

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&startupConfig), ::testing::Return(StdReturnType::OK)));

    // EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_heapUsage)))
    //     .WillOnce(::testing::Return(0));

    // EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_systemMemoryUsage)))
    //     .WillOnce(::testing::Return(0));

    // // EXPECT_CALL(startupConfig, getAssociationTargetNode(::testing::Matcher<int>(0)))
    // //     .WillOnce(::testing::Return(&dataNodeAttribute));

    // // EXPECT_CALL(dataNodeAttribute, getAttributeIntValue(::testing::Eq(EXM_constexpr::A_ResourceGroup_memUsage)))
    // //     .WillOnce(::testing::Return(-1));

    // ASSERT_OK(mockFlatCfgUtils.getStartupConfigLimits(processShortName, startupConfigShortName, limits));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigLimits where startup config stack limit is nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigLimitsStartupConfigStackLimitNullPtr)
{
    // ::testing::NiceMock<Mock_IDataNode> dataNode;
    // ::testing::NiceMock<Mock_IDataNode> startupConfig;
    // ::testing::NiceMock<Mock_IDataNode> limitNode;
    // ::testing::NiceMock<Mock_FlatCfgUtils> mockFlatCfgUtils;
    // ::testing::NiceMock<Mock_FlatCfgUtils> dataNodeAttribute;
    // cfgldr::FlatCfgUtils::ShortName processShortName;
    // cfgldr::FlatCfgUtils::ShortName startupConfigShortName;
    // cfgldr::IConfigLoaderDriver::Limits limits;

    // mockFlatCfgUtils.rootNode = &dataNode;

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::Invoke(&mockFlatCfgUtils, &Mock_FlatCfgUtils::getStartupConfigLimits_real));

    // EXPECT_CALL(mockFlatCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
    //     .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&startupConfig), ::testing::Return(StdReturnType::OK)));

    // EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_heapUsage)))
    //     .WillOnce(::testing::Return(0));

    // EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_systemMemoryUsage)))
    //     .WillOnce(::testing::Return(0));

    // // EXPECT_CALL(startupConfig, getAssociationTargetNode(::testing::Matcher<int>(0)))
    // //     .WillOnce(::testing::Return(nullptr));

    // ASSERT_OK(mockFlatCfgUtils.getStartupConfigLimits(processShortName, startupConfigShortName, limits));
}

} // namespace testing
} // namespace exm
