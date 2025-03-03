//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      T_ECUCFGUTILS.cpp
/// @brief     Declaration/Definition of T_ECUCFGUTILS
/// @author    Yohan Pistor
//=============================================================================
#define private public
#include "cfgldr/EcuCfgUtils.hpp"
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
#include "mocks/Mock_EcuCfg.hpp"
#include "mocks/Mock_IConfigLoaderDriver.hpp"

#include "gtest/gtest.h"

using namespace std;
using namespace bosch::vrte::ecucfg;

namespace exm
{

namespace testing
{

class T_ECUCFGUTILS : public ::testing::Test
{
public:
    T_ECUCFGUTILS();

    virtual ~T_ECUCFGUTILS();

    virtual void SetUp();

    virtual void TearDown();

protected:
    ::exm::cfgldr::EcuCfgUtils cfgUtils; // Object under test

    utils::String<ldr::ARG_ENV_SIZE+1U> longString; // Helper string
};

T_ECUCFGUTILS::T_ECUCFGUTILS()
    : cfgUtils() {}

T_ECUCFGUTILS::~T_ECUCFGUTILS() {}

void T_ECUCFGUTILS::SetUp()
{
    for (uint i=0; i<ldr::ARG_ENV_SIZE+1U; i++)
    {
        ASSERT_OK(longString.TryAppendChar('A'));
    }
}

void T_ECUCFGUTILS::TearDown()
{
}

/// \test Test SimpleInitTest
TEST_F(T_ECUCFGUTILS, SimpleInitTest)
{
    ASSERT_NE(cfgUtils.dataModel, nullptr);
    ASSERT_NE(cfgUtils.rootNode, nullptr);
    ASSERT_NE(cfgUtils.modelFactory, nullptr);
}

/// \test Test SimpleInitTest w/ default root folder

TEST_F(T_ECUCFGUTILS, SimpleInitTestNoRootFolder)
{
    // First we have to release the actual ecucfg handler
    ASSERT_TRUE(cfgUtils.dataModel->releaseDataNodeModel());
    ASSERT_TRUE(cfgUtils.modelFactory->releaseDataNodeModelProxyFactory());

    // We create an ecucf handler w/ default root folder
    cfgldr::EcuCfgUtils brokenCfgUtils;
}

/// \test Test SimpleInitTest with modelFactory revoked to nullptr
TEST_F(T_ECUCFGUTILS, SimpleInitTestNoModelFactory)
{
    // Reset modelFactory to nullptr after construction and re-initialize
    cfgUtils.modelFactory = nullptr;
    cfgUtils.init();
}

/// \test Test getModeGroupShortnames (good case)
TEST_F(T_ECUCFGUTILS, getModeGroupShortnames)
{
    cfgldr::EcuCfgUtils::ShortNames funcGroupNames;
    ASSERT_EQ(cfgUtils.getModeGroupShortnames(funcGroupNames), StdReturnType::OK);
    //ASSERT_EQ(funcGroupNames.size(), 6U);
    ASSERT_EQ(funcGroupNames.size(), 2U); //2 because the FGs which are not attached to processes are not getting listed currently
    for (uint i = 0; i < funcGroupNames.size(); i++)
    {
        const cfgldr::EcuCfgUtils::ShortName* funcGroup;
        ASSERT_EQ(true, funcGroupNames.At(i, funcGroup));
        //the following switch block shall be enabled once the fix from studio team is finalized and available
        // switch (i)
        // {
            // case 0:
            //     ASSERT_STREQ("EmptyFG0", funcGroup->AsStr());
            //     break;
            // case 1:
            //     ASSERT_STREQ("EmptyFG1", funcGroup->AsStr());
            //     break;
            // case 2:
            //     ASSERT_STREQ("EmptyFG2", funcGroup->AsStr());
            //     break;
            // case 3:
            //     ASSERT_STREQ("EmptyFG3", funcGroup->AsStr());
            //     break;
            // case 4:
            //     ASSERT_STREQ("MachineState", funcGroup->AsStr());
            //     break;
            // case 5:
            //     ASSERT_STREQ("SomeFG", funcGroup->AsStr());
            //     break;
            // default:
            //     ASSERT_TRUE(false);
        //}
        switch (i)
        {
            case 0:
                ASSERT_STREQ("MachineFG", funcGroup->AsStr());
                break;
            case 1:
                ASSERT_STREQ("SomeFG", funcGroup->AsStr());
                break;
            default:
                 ASSERT_TRUE(false);
        }
    }
}
/// \test Test that public interfaces are checking whether ecucfg handler is properly initialized
TEST_F(T_ECUCFGUTILS, rootNodeNotInitialized)
{
    // First we have to release the actual ecucfg handler
    ASSERT_TRUE(cfgUtils.dataModel->releaseDataNodeModel());
    ASSERT_TRUE(cfgUtils.modelFactory->releaseDataNodeModelProxyFactory());

    // We create an ecucfg handler w/ wrong root folder
    cfgldr::EcuCfgUtils brokenCfgUtils;

    cfgldr::EcuCfgUtils::ShortName dummyName, dummyStartupCfgName;
    cfgldr::EcuCfgUtils::ShortNames dummyNames;
    cfgldr::ProcessConfig dummyProcConfig;
    cfgldr::EcuCfgUtils::EnvVars dummyEnvVars;
    cfgldr::EcuCfgUtils::Options dummyOptions;
    cfgldr::EcuCfgUtils::FGDependencies dummyFgDeps;
    cfgldr::EcuCfgUtils::Dependencies dummyDeps;
    cfgldr::EcuCfgUtils::Limits limits;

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
/// \test Test getModeGroupNodeFromShortname (good case)
TEST_F(T_ECUCFGUTILS, getModeGroupNodeFromShortname)
{
    cfgldr::EcuCfgUtils::ShortName fgName;

    ASSERT_EQ(fgName.TrySetNonEmptyStr("SomeFG"), StdReturnType::OK);
    ASSERT_NE(cfgUtils.getModeGroupNodeFromShortname(fgName), nullptr);
}

/// \test Test getModeGroupNodeFromShortname for non-existent FunctionGroup (bad case)
TEST_F(T_ECUCFGUTILS, getModeGroupNodeFromShortnameUnknownFg)
{
    cfgldr::EcuCfgUtils::ShortName fgName;

    ASSERT_EQ(fgName.TrySetNonEmptyStr("UnknownFG"), StdReturnType::OK);
    ASSERT_EQ(cfgUtils.getModeGroupNodeFromShortname(fgName), nullptr);
}

/// \test Test getModeGroupNodeFromShortname w/ invalid argument (bad case)
TEST_F(T_ECUCFGUTILS, getModeGroupNodeFromShortnameInvalidParam)
{
    cfgldr::EcuCfgUtils::ShortName fgName;

    ASSERT_EQ(cfgUtils.getModeGroupNodeFromShortname(fgName), nullptr);
}

/// \test Test getModeGroupNodeFromShortname w/ invalid argument (bad case)
TEST_F(T_ECUCFGUTILS, getModeGroupNodeFromShortnameNullPtr)
{
    ::testing::NiceMock<Mock_IDataNode> datanode;

    ON_CALL(datanode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
        .WillByDefault(::testing::Return(nullptr));

    ON_CALL(datanode, containerChildCount(::testing::An<int>()))
        .WillByDefault(::testing::Return(1));

    cfgldr::EcuCfgUtils::ShortName name;
    ASSERT_EQ(name.TrySetNonEmptyStr("name"), StdReturnType::OK);

    cfgUtils.rootNode = &datanode;
    ASSERT_EQ(cfgUtils.getModeGroupNodeFromShortname(name), nullptr);
}

/// \test Test getNumberOfRestartAttempts (bad case)
TEST_F(T_ECUCFGUTILS, getNumberOfRestartAttemptsInvalidName)
{
    cfgldr::EcuCfgUtils::ShortName procName;
    ASSERT_EQ(procName.TrySetNonEmptyStr("AAAAAAAAAAAAAA"), StdReturnType::OK);
    
    uint32_t numberOfRestartAttempts = 0;
    ASSERT_ERR(cfgUtils.getNumberOfRestartAttempts(procName, numberOfRestartAttempts));
}

/// \test Test getNumberOfRestartAttempts (good case)
TEST_F(T_ECUCFGUTILS, getNumberOfRestartAttemptsSuccess)
{
    cfgldr::EcuCfgUtils::ShortName procName;
    ASSERT_EQ(procName.TrySetNonEmptyStr("Process_1_A"), StdReturnType::OK);
    
    uint32_t numberOfRestartAttempts = 0;
    
    ASSERT_OK(cfgUtils.getNumberOfRestartAttempts(procName, numberOfRestartAttempts));
    ASSERT_EQ(numberOfRestartAttempts, 12); // hardcoded in the ecucfg file
}

/// \test Test getProcessNodeFromShortname (good case)
TEST_F(T_ECUCFGUTILS, getProcessNodeFromShortname)
{
    cfgldr::EcuCfgUtils::ShortName procName;

    ASSERT_EQ(procName.TrySetNonEmptyStr("Process_1_A"), StdReturnType::OK);
    const bosch::vrte::ecucfg::IDataNode* node = nullptr;
    ASSERT_OK(cfgUtils.getProcessNodeFromShortname(procName, node));
    ASSERT_NE(node, nullptr);
}

/// \test Test getProcessNodeFromShortname for non-existent FunctionGroup (bad case)
TEST_F(T_ECUCFGUTILS, getProcessNodeFromShortnameUnknownProc)
{
    cfgldr::EcuCfgUtils::ShortName procName;

    ASSERT_EQ(procName.TrySetNonEmptyStr("UnknownProc"), StdReturnType::OK);
    const bosch::vrte::ecucfg::IDataNode* node = nullptr;
    ASSERT_ERR(cfgUtils.getProcessNodeFromShortname(procName, node));
    ASSERT_EQ(node, nullptr);
}

/// \test Test getProcessNodeFromShortname w/ invalid argument (bad case)
TEST_F(T_ECUCFGUTILS, getProcessNodeFromShortnameInvalidParam)
{
    cfgldr::EcuCfgUtils::ShortName procName;

    const bosch::vrte::ecucfg::IDataNode* node = nullptr;
    ASSERT_ERR(cfgUtils.getProcessNodeFromShortname(procName, node));
    ASSERT_EQ(node, nullptr);
}

/// \test Test getGlobalEnvVars (good case)
TEST_F(T_ECUCFGUTILS, getEnvironmentFromMachine)
{
    cfgldr::EcuCfgUtils::EnvVars mock_environ;

    ASSERT_OK(cfgUtils.getGlobalEnvVars(mock_environ));
    ASSERT_EQ(mock_environ.size(), 1);
    ASSERT_EQ(mock_environ.Eq("testVar=1"), 0);
}

/// \test Test getGlobalEnvVars with no machine node (bad case)
TEST_F(T_ECUCFGUTILS, getEnvironmentFromMachineNoMachine)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::EnvVars envVars;

    mockEcuCfgUtils.rootNode = &dataNode;

    EXPECT_CALL(mockEcuCfgUtils, getGlobalEnvVars(::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getGlobalEnvVars_real));

    EXPECT_CALL(dataNode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
        .WillOnce(::testing::Return(nullptr));

    ASSERT_OK(mockEcuCfgUtils.getGlobalEnvVars(envVars));
    ASSERT_EQ(envVars.size(), 0);
}

/// \test Test buildStartupConfigEnvVars (good case)
TEST_F(T_ECUCFGUTILS, buildStartupConfigWorks)
{
    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var1=1")));
    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var2=1")));
    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var3=1")));
    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var4=1")));

    cfgldr::EcuCfgUtils::EnvVars envVars;

    ASSERT_OK(envVars.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var1=2")));
    ASSERT_OK(envVars.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var2=2")));
    ASSERT_OK(envVars.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var5=2")));
    ASSERT_OK(envVars.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var6=2")));
    ASSERT_OK(envVars.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var7=2")));

    ASSERT_OK(cfgUtils.buildStartupConfigEnvVars(envVars));
    ASSERT_EQ(envVars.size(), 7);
    ASSERT_EQ(envVars.front(), "Var1=2");
}

/// \test Test buildStartupConfigEnvVars with invalid variable in machine config (bad case)
TEST_F(T_ECUCFGUTILS, buildStartupConfigErrorInGlobalEnvironment)
{
    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var1")));
    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var2=")));
    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var3=1")));
    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var14=1")));

    cfgldr::EcuCfgUtils::EnvVars envVars;

    ASSERT_OK(envVars.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var1=2")));
    ASSERT_OK(envVars.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var2=2")));
    ASSERT_OK(envVars.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var5=2")));
    ASSERT_OK(envVars.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var6=2")));
    ASSERT_OK(envVars.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var7=2")));

    ASSERT_ERR(cfgUtils.buildStartupConfigEnvVars(envVars));
}

/// \test Test buildStartupConfigEnvVars with invalid variable in process config (bad case)
TEST_F(T_ECUCFGUTILS, buildStartupConfigErrorInProcessConfig)
{
    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var1=1")));
    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var2=1")));
    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var3=1")));
    ASSERT_OK(cfgUtils.globalEnvironment.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var4=1")));

    cfgldr::EcuCfgUtils::EnvVars envVars;

    ASSERT_OK(envVars.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var1=2")));
    ASSERT_OK(envVars.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var2")));
    ASSERT_OK(envVars.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var5")));
    ASSERT_OK(envVars.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var6=2")));
    ASSERT_OK(envVars.try_push_back(cfgldr::EcuCfgUtils::EnvVar("Var7=2")));

    ASSERT_ERR(cfgUtils.buildStartupConfigEnvVars(envVars));
}


TEST_F(T_ECUCFGUTILS, getProcessNodeFromShortnameChildNodeNull)
{
    ::testing::NiceMock<Mock_IDataNode> datanode;

    ON_CALL(datanode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
        .WillByDefault(::testing::Return(nullptr));

    ON_CALL(datanode, containerChildCount(::testing::An<int>()))
        .WillByDefault(::testing::Return(1));

    cfgldr::EcuCfgUtils::ShortName procName;
    ASSERT_EQ(procName.TrySetNonEmptyStr("name"), StdReturnType::OK);

    cfgUtils.rootNode = &datanode;
    const bosch::vrte::ecucfg::IDataNode* node = nullptr;
    ASSERT_ERR(cfgUtils.getProcessNodeFromShortname(procName, node));
    ASSERT_EQ(node, nullptr);
}

TEST_F(T_ECUCFGUTILS, getProcessNodeFromShortnamesEmpty)
{
    ::testing::NiceMock<Mock_IDataNode> datanode;
    ::testing::NiceMock<Mock_IDataNode> ModeGroupNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> ModeGroupAttr;

    ON_CALL(ModeGroupAttr, getValue())
        .WillByDefault(::testing::Return(""));

    ON_CALL(ModeGroupNode, getAttribute(::testing::_))
        .WillByDefault(::testing::Return(&ModeGroupAttr));

    ON_CALL(datanode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
        .WillByDefault(::testing::Return(&ModeGroupNode));

    ON_CALL(datanode, containerChildCount(::testing::An<int>()))
        .WillByDefault(::testing::Return(1));

    cfgldr::EcuCfgUtils::ShortNames names;

    cfgUtils.rootNode = &datanode;
    ASSERT_NE(cfgUtils.getProcessShortnames(names), StdReturnType::OK);
}

/// \test Test getProcessShortnames (good case)
TEST_F(T_ECUCFGUTILS, getProcessShortnames)
{
    cfgldr::EcuCfgUtils::ShortNames procNames;
    ASSERT_EQ(cfgUtils.getProcessShortnames(procNames), StdReturnType::OK);
    for (uint i = 0; i < procNames.size(); i++)
    {
        const cfgldr::EcuCfgUtils::ShortName* procName;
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

/// \test Test getStartupConfigNodeFromShortnames (good case)
TEST_F(T_ECUCFGUTILS, getStartupConfigNodeFromShortnames)
{
    cfgldr::EcuCfgUtils::ShortName procName;
    cfgldr::EcuCfgUtils::ShortName configName;

    ASSERT_EQ(procName.TrySetNonEmptyStr("Process_1_A"), StdReturnType::OK);
    ASSERT_EQ(configName.TrySetNonEmptyStr("Process_1_A_StartupConfig"), StdReturnType::OK);
    const bosch::vrte::ecucfg::IDataNode* startupConfig = nullptr;
    ASSERT_OK(cfgUtils.getStartupConfigNodeFromShortnames(procName, configName, startupConfig));
    ASSERT_NE(startupConfig, nullptr);
}

/// \test Test getStartupConfigNodeFromShortnames for non-existent Object (bad case)
TEST_F(T_ECUCFGUTILS, getStartupConfigNodeFromShortnamesUnknownObj)
{
    {
        cfgldr::EcuCfgUtils::ShortName procName;
        cfgldr::EcuCfgUtils::ShortName configName;

        ASSERT_EQ(procName.TrySetNonEmptyStr("UnknownProc"), StdReturnType::OK);
        ASSERT_EQ(configName.TrySetNonEmptyStr("Process_1_A_StartupConfig"), StdReturnType::OK);
        const bosch::vrte::ecucfg::IDataNode* startupConfig = nullptr;
        ASSERT_ERR(cfgUtils.getStartupConfigNodeFromShortnames(procName, configName, startupConfig));
        ASSERT_EQ(startupConfig, nullptr);
    }

    {
        cfgldr::EcuCfgUtils::ShortName procName;
        cfgldr::EcuCfgUtils::ShortName configName;

        ASSERT_EQ(procName.TrySetNonEmptyStr("Process_1_A"), StdReturnType::OK);
        ASSERT_EQ(configName.TrySetNonEmptyStr("UnknownConfig"), StdReturnType::OK);
        const bosch::vrte::ecucfg::IDataNode* startupConfig = nullptr;
        ASSERT_ERR(cfgUtils.getStartupConfigNodeFromShortnames(procName, configName, startupConfig));
        ASSERT_EQ(startupConfig, nullptr);
    }
}

/// \test Test getStartupConfigNodeFromShortnames w/ invalid argument (bad case)
TEST_F(T_ECUCFGUTILS, getStartupConfigNodeFromShortnamesInvalidParam)
{
    cfgldr::EcuCfgUtils::ShortName procName;
    cfgldr::EcuCfgUtils::ShortName configName;

    ASSERT_EQ(procName.TrySetNonEmptyStr("Process_1_A"), StdReturnType::OK);
    const bosch::vrte::ecucfg::IDataNode* startupConfig = nullptr;
    ASSERT_ERR(cfgUtils.getStartupConfigNodeFromShortnames(procName, configName, startupConfig));
    ASSERT_EQ(startupConfig, nullptr);

    procName.Clear();
    configName.Clear();

    ASSERT_EQ(configName.TrySetNonEmptyStr("Process_1_A_StartupConfig"), StdReturnType::OK);
    startupConfig = nullptr;
    ASSERT_ERR(cfgUtils.getStartupConfigNodeFromShortnames(procName, configName, startupConfig));
    ASSERT_EQ(startupConfig, nullptr);
}

/// \test Test getStartupConfigNodeFromShortnames child note returning an unexpected nullptr (bad case)
TEST_F(T_ECUCFGUTILS, getStartupConfigNodeFromShortnamesChildNodeNullptr)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::ShortName processShortName;
    cfgldr::EcuCfgUtils::ShortName startupConfigShortName;

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getStartupConfigNodeFromShortnames_real));

    EXPECT_CALL(mockEcuCfgUtils, getProcessNodeFromShortname(::testing::_, ::testing::_))
        //.WillOnce(::testing::Return(&dataNode));
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(&dataNode), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(dataNode, containerChildCount(::testing::_))
        .WillOnce(::testing::Return(1));

    EXPECT_CALL(dataNode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
        .WillOnce(::testing::Return(nullptr));

    ASSERT_OK(processShortName.TrySetNonEmptyStr("Process"));
    ASSERT_OK(startupConfigShortName.TrySetNonEmptyStr("StartupConfig"));
    const bosch::vrte::ecucfg::IDataNode* startupConfig = nullptr;
    ASSERT_ERR(mockEcuCfgUtils.getStartupConfigNodeFromShortnames(processShortName, startupConfigShortName, startupConfig));
    ASSERT_EQ(startupConfig, nullptr);
}

/// \test Test getStartupConfigNodeFromShortnames child note returning an unexpected nullptr (bad case)
TEST_F(T_ECUCFGUTILS, getStartupConfigNodeFromStrings_StringsTooLong)
{
    const bosch::vrte::ecucfg::IDataNode* startupConfig = nullptr;

    ASSERT_ERR(cfgUtils.getStartupConfigNodeFromStrings(longString.AsStr(), "123", startupConfig));
    ASSERT_ERR(cfgUtils.getStartupConfigNodeFromStrings("123", longString.AsStr(), startupConfig));
}

/// \test Test getModeDeclarationsOfModeGroup (good case)
TEST_F(T_ECUCFGUTILS, getModeDeclarationsOfModeGroup)
{
    {
        cfgldr::EcuCfgUtils::ShortName fgName;
        cfgldr::EcuCfgUtils::ShortNames fgStateNames;

        ASSERT_EQ(fgName.TrySetNonEmptyStr("MachineFG"), StdReturnType::OK);

        ASSERT_EQ(cfgUtils.getModeDeclarationsOfModeGroup(fgName, fgStateNames), StdReturnType::OK);
        for (uint i = 0; i < fgStateNames.size(); i++)
        {
            const cfgldr::EcuCfgUtils::ShortName* stateName;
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
        cfgldr::EcuCfgUtils::ShortName fgName;
        cfgldr::EcuCfgUtils::ShortNames fgStateNames;

        ASSERT_EQ(fgName.TrySetNonEmptyStr("SomeFG"), StdReturnType::OK);

        ASSERT_EQ(cfgUtils.getModeDeclarationsOfModeGroup(fgName, fgStateNames), StdReturnType::OK);
        for (uint i = 0; i < fgStateNames.size(); i++)
        {
            const cfgldr::EcuCfgUtils::ShortName* stateName;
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
            cfgldr::EcuCfgUtils::ShortName fgName;
            cfgldr::EcuCfgUtils::ShortNames fgStateNames;

            ASSERT_EQ(fgName.TrySetNonEmptyStr(fgNameLiteral), StdReturnType::OK);
            
            //this is to be fixed from STUDIO/EXM to enlist the FGs which are not associated with processes
            ASSERT_NE(cfgUtils.getModeDeclarationsOfModeGroup(fgName, fgStateNames), StdReturnType::OK);

            ASSERT_NE(fgStateNames.size(), 2U);
            for (uint i = 0; i < fgStateNames.size(); i++)
            {
                const cfgldr::EcuCfgUtils::ShortName* stateName;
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

/// \test Test getModeDeclarationsOfModeGroup for non-existent FunctionGroup (bad case)
TEST_F(T_ECUCFGUTILS, getModeDeclarationsOfModeGroupUnknowFg)
{
    cfgldr::EcuCfgUtils::ShortName fgName;
    cfgldr::EcuCfgUtils::ShortNames fgStateNames;

    ASSERT_EQ(fgName.TrySetNonEmptyStr("UnknownFg"), StdReturnType::OK);

    ASSERT_NE(cfgUtils.getModeDeclarationsOfModeGroup(fgName, fgStateNames), StdReturnType::OK);

    ASSERT_EQ(fgStateNames.size(), 0);
}


/// \test Test getModeDeclarationsOfModeGroup for non-existent FunctionGroup (bad case)
TEST_F(T_ECUCFGUTILS, getModeDeclarationsOfModeGroupStringTooLong)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> dataNodeAttribute;
    cfgldr::EcuCfgUtils::ShortName fgName;
    cfgldr::EcuCfgUtils::ShortNames fgStateNames;

    EXPECT_CALL(dataNode, containerChildCount(::testing::An<int>()))
        .Times(2)
        .WillRepeatedly(::testing::Return(1));

    EXPECT_CALL(dataNode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
        .Times(2)
        .WillRepeatedly(::testing::Return(&dataNode));

    EXPECT_CALL(dataNode, getAttribute(::testing::_))
        .WillOnce(::testing::Return(&dataNodeAttribute));

    EXPECT_CALL(dataNodeAttribute, getValue())
        .Times(2)
        .WillRepeatedly(::testing::Return(fgName.AsStr()));

    EXPECT_CALL(dataNode, getContextKey())
        .WillOnce(::testing::Return(longString.AsStr()));

    cfgUtils.rootNode = &dataNode;
    ASSERT_EQ(fgName.TrySetNonEmptyStr("DummyFg"), StdReturnType::OK);

    ASSERT_NE(cfgUtils.getModeDeclarationsOfModeGroup(fgName, fgStateNames), StdReturnType::OK);
}

TEST_F(T_ECUCFGUTILS, getModeDeclarationsOfModeGroupModeDeclsFull)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> dataNodeAttribute;
    cfgldr::EcuCfgUtils::ShortName fgName;
    cfgldr::EcuCfgUtils::ShortNames fgStateNames;

    EXPECT_CALL(dataNode, containerChildCount(::testing::An<int>()))
        .Times(2)
        .WillRepeatedly(::testing::Return(1));

    EXPECT_CALL(dataNode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
        .Times(2)
        .WillRepeatedly(::testing::Return(&dataNode));

    EXPECT_CALL(dataNode, getAttribute(::testing::_))
        .WillOnce(::testing::Return(&dataNodeAttribute));

    EXPECT_CALL(dataNodeAttribute, getValue())
        .Times(2)
        .WillRepeatedly(::testing::Return(fgName.AsStr()));

    EXPECT_CALL(dataNode, getContextKey())
        .WillOnce(::testing::Return("DummyState"));

    cfgUtils.rootNode = &dataNode;
    ASSERT_EQ(fgName.TrySetNonEmptyStr("DummyFg"), StdReturnType::OK);

    for(uint i=0; i<fgStateNames.capacity(); i++)
    {
        ASSERT_OK(fgStateNames.try_push_back({}));
    }

    ASSERT_NE(cfgUtils.getModeDeclarationsOfModeGroup(fgName, fgStateNames), StdReturnType::OK);
}


/// \test Test getStartupConfigShortnamesOfProcess (good case)
TEST_F(T_ECUCFGUTILS, getStartupConfigShortnamesOfProcess)
{
    {
        cfgldr::EcuCfgUtils::ShortName procName;
        cfgldr::EcuCfgUtils::ShortNames configNames;

        ASSERT_EQ(procName.TrySetNonEmptyStr("Process_1_A"), StdReturnType::OK);

        ASSERT_EQ(cfgUtils.getStartupConfigShortnamesOfProcess(procName, configNames), StdReturnType::OK);
        for (uint i = 0; i < configNames.size(); i++)
        {
            const cfgldr::EcuCfgUtils::ShortName* configName;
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
        cfgldr::EcuCfgUtils::ShortName procName;
        cfgldr::EcuCfgUtils::ShortNames configNames;

        ASSERT_EQ(procName.TrySetNonEmptyStr("Process_2"), StdReturnType::OK);

        ASSERT_EQ(cfgUtils.getStartupConfigShortnamesOfProcess(procName, configNames), StdReturnType::OK);
        for (uint i = 0; i < configNames.size(); i++)
        {
            const cfgldr::EcuCfgUtils::ShortName* configName;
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

/// \test Test getStartupConfigShortnamesOfProcess for non-existent Process (bad case)
TEST_F(T_ECUCFGUTILS, getStartupConfigShortnamesOfProcessUnknowProc)
{
    cfgldr::EcuCfgUtils::ShortName procName;
    cfgldr::EcuCfgUtils::ShortNames configNames;

    ASSERT_EQ(procName.TrySetNonEmptyStr("UnknownProc"), StdReturnType::OK);

    ASSERT_NE(cfgUtils.getStartupConfigShortnamesOfProcess(procName, configNames), StdReturnType::OK);

    ASSERT_EQ(configNames.size(), 0);
}

/// \test Test getProcessConfig (good case)
TEST_F(T_ECUCFGUTILS, getProcessConfig)
{
    {
        cfgldr::EcuCfgUtils::ShortName procName;
        cfgldr::ProcessConfig procConfig;

        ASSERT_EQ(procName.TrySetNonEmptyStr("Process_1_A"), StdReturnType::OK);

        cfgldr::EcuCfgUtils::ShortName startupCfgName;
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
        cfgldr::EcuCfgUtils::ShortName procName;
        cfgldr::ProcessConfig procConfig;

        ASSERT_EQ(procName.TrySetNonEmptyStr("Process_1_B"), StdReturnType::OK);

        cfgldr::EcuCfgUtils::ShortName startupCfgName;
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
        cfgldr::EcuCfgUtils::ShortName procName;
        cfgldr::ProcessConfig procConfig;

        ASSERT_EQ(procName.TrySetNonEmptyStr("Process_1_C"), StdReturnType::OK);

        cfgldr::EcuCfgUtils::ShortName startupCfgName;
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
        cfgldr::EcuCfgUtils::ShortName procName;
        cfgldr::ProcessConfig procConfig;

        ASSERT_EQ(procName.TrySetNonEmptyStr("Process_2"), StdReturnType::OK);

        cfgldr::EcuCfgUtils::ShortName startupCfgName;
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

TEST_F(T_ECUCFGUTILS, getProcessConfig_Fail_getProcessNodeFromShortname)
{
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::ShortName procName;
    cfgldr::ProcessConfig procConfig;

    EXPECT_CALL(mockEcuCfgUtils, getProcessConfig(::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getProcessConfig_real));

    EXPECT_CALL(mockEcuCfgUtils, getProcessNodeFromShortname(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(mockEcuCfgUtils.getProcessConfig(procName, procConfig));
}

TEST_F(T_ECUCFGUTILS, getProcessConfig_Fail_ExecInfo)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> dataNodeAttribute;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::ShortName name;
    cfgldr::EcuCfgUtils::ShortNames names;
    cfgldr::ProcessConfig processConfig;

    EXPECT_CALL(mockEcuCfgUtils, getProcessConfig(::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getProcessConfig_real));

    EXPECT_CALL(mockEcuCfgUtils, getProcessConfigExecInfo(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(mockEcuCfgUtils.getProcessConfig(name, processConfig));
}

TEST_F(T_ECUCFGUTILS, getProcessConfig_Fail_ExecClientInfo)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> dataNodeAttribute;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::ShortName name;
    cfgldr::EcuCfgUtils::ShortNames names;
    cfgldr::ProcessConfig processConfig;

    EXPECT_CALL(mockEcuCfgUtils, getProcessConfig(::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getProcessConfig_real));

    EXPECT_CALL(mockEcuCfgUtils, getProcessConfigExecClientInfo(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(mockEcuCfgUtils.getProcessConfig(name, processConfig));
}

TEST_F(T_ECUCFGUTILS, getProcessConfig_Fail_Security)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> dataNodeAttribute;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::ShortName name;
    cfgldr::EcuCfgUtils::ShortNames names;
    cfgldr::ProcessConfig processConfig;

    EXPECT_CALL(mockEcuCfgUtils, getProcessConfig(::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getProcessConfig_real));

    EXPECT_CALL(mockEcuCfgUtils, getProcessConfigSecurity(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(mockEcuCfgUtils.getProcessConfig(name, processConfig));
}

/// \test Test getStartupConfigEnvVars (good case)
TEST_F(T_ECUCFGUTILS, getStartupConfigEnvVars)
{
    cfgldr::EcuCfgUtils::EnvVars envVars;

    ASSERT_EQ(cfgUtils.getStartupConfigEnvVars("Process_1_A", "Process_1_A_StartupConfig", envVars), StdReturnType::OK);

    ASSERT_NE(envVars.size(), 0);

    for (uint i = 0; i < envVars.size(); i++)
    {
        const cfgldr::EcuCfgUtils::EnvVar* envVar;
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

/// \test Test getStartupConfigEnvVars for non-existent Object (bad case)
TEST_F(T_ECUCFGUTILS, getStartupConfigEnvVarsUnknownObj)
{
    cfgldr::EcuCfgUtils::EnvVars envVars;

    ASSERT_NE(cfgUtils.getStartupConfigEnvVars("UnknownProc", "Process_1_A_StartupConfig", envVars), StdReturnType::OK);
    ASSERT_EQ(envVars.size(), 0);

    ASSERT_NE(cfgUtils.getStartupConfigEnvVars("Process_1_A", "UnknownConfig", envVars), StdReturnType::OK);
    ASSERT_EQ(envVars.size(), 0);
}

/// \test Test getStartupConfigEnvVars for non-existent Object (bad case)
TEST_F(T_ECUCFGUTILS, getStartupConfigEnvVarsEnvVarNullPtr)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::EnvVars envVars;

    mockEcuCfgUtils.rootNode = &dataNode;

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigEnvVars(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getStartupConfigEnvVars_real));

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&dataNode), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(dataNode, containerChildCount(::testing::_))
        .WillOnce(::testing::Return(1));

    EXPECT_CALL(dataNode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
        .WillOnce(::testing::Return(nullptr));

    ASSERT_ERR(mockEcuCfgUtils.getStartupConfigEnvVars("Process", "StartupConfig", envVars));
}

/// \test Test getStartupConfigExecutionError for non-existent Object (bad case)
TEST_F(T_ECUCFGUTILS, getStartupConfigExecutionErrorUnknownObj)
{
    
    uint32_t error = 1;
    cfgldr::EcuCfgUtils::ShortName name1, name2;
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

/// \test Test getStartupConfigExecutionError for non-existent Object (bad case)
TEST_F(T_ECUCFGUTILS, getStartupConfigExecutionErrorNullPtr)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    uint32_t error;

    mockEcuCfgUtils.rootNode = &dataNode;

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigExecutionError(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getStartupConfigExecutionError_real));

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&dataNode), ::testing::Return(StdReturnType::OK)));
   
    cfgldr::EcuCfgUtils::ShortName name1, name2;
    name1.TrySetNonEmptyStr("Process");
    name2.TrySetNonEmptyStr("StartupConfig");
    ASSERT_OK(mockEcuCfgUtils.getStartupConfigExecutionError(name1, name2, error));
    ASSERT_EQ(error, 1);
    name1.Clear();
    name2.Clear();
}


/// \test Test getStartupConfigOptions (good case)
TEST_F(T_ECUCFGUTILS, getStartupConfigOptions)
{
    cfgldr::EcuCfgUtils::Options options;

    ASSERT_EQ(cfgUtils.getStartupConfigOptions("Process_1_A", "Process_1_A_StartupConfig", options), StdReturnType::OK);

    ASSERT_NE(options.size(), 0);

    for (uint i = 0; i < options.size(); i++)
    {
        const cfgldr::EcuCfgUtils::Option* option;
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

/// \test Test getStartupConfigOptions for non-existent Object (bad case)
TEST_F(T_ECUCFGUTILS, getStartupConfigOptionsUnknownObj)
{
    cfgldr::EcuCfgUtils::Options options;

    ASSERT_NE(cfgUtils.getStartupConfigOptions("UnknownProc", "Process_1_A_StartupConfig", options), StdReturnType::OK);
    ASSERT_EQ(options.size(), 0);

    ASSERT_NE(cfgUtils.getStartupConfigOptions("Process_1_A", "UnknownConfig", options), StdReturnType::OK);
    ASSERT_EQ(options.size(), 0);
}

/// \test Test getStartupConfigModeDependencies (good case)
TEST_F(T_ECUCFGUTILS, getStartupConfigModeDependencies)
{
    cfgldr::EcuCfgUtils::FGDependencies fgDeps;

    ASSERT_EQ(cfgUtils.getStartupConfigModeDependencies("Process_1_A", "Process_1_A_StartupConfig", fgDeps), StdReturnType::OK);

    ASSERT_NE(fgDeps.size(), 0);

    for (uint i = 0; i < fgDeps.size(); i++)
    {
        const cfgldr::EcuCfgUtils::FGDependency* fgDep;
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

/// \test Test getStartupConfigModeDependencies for non-existent Object (bad case)
TEST_F(T_ECUCFGUTILS, getStartupConfigModeDependenciesUnknownObj)
{
    cfgldr::EcuCfgUtils::FGDependencies fgDeps;

    ASSERT_NE(cfgUtils.getStartupConfigModeDependencies("UnknownProc", "Process_1_A_StartupConfig", fgDeps), StdReturnType::OK);
    ASSERT_EQ(fgDeps.size(), 0);

    ASSERT_NE(cfgUtils.getStartupConfigModeDependencies("Process_1_A", "UnknownConfig", fgDeps), StdReturnType::OK);
    ASSERT_EQ(fgDeps.size(), 0);
}

/// \test Test getStartupConfigExecutionDependencies (good case)
TEST_F(T_ECUCFGUTILS, getStartupConfigExecutionDependencies)
{
    cfgldr::EcuCfgUtils::Dependencies execDeps;

    ASSERT_EQ(cfgUtils.getStartupConfigExecutionDependencies("Process_1_A", "Process_1_A_StartupConfig", execDeps), StdReturnType::OK);

    ASSERT_NE(execDeps.size(), 0);

    for (uint i = 0; i < execDeps.size(); i++)
    {
        const cfgldr::EcuCfgUtils::Dependency* execDep;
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

/// \test Test getStartupConfigExecutionDependencies for non-existent Object (bad case)
TEST_F(T_ECUCFGUTILS, getStartupConfigExecutionDependenciesUnknownObj)
{
    cfgldr::EcuCfgUtils::Dependencies execDeps;

    ASSERT_NE(cfgUtils.getStartupConfigExecutionDependencies("UnknownProc", "Process_1_A_StartupConfig", execDeps), StdReturnType::OK);
    ASSERT_EQ(execDeps.size(), 0);

    ASSERT_NE(cfgUtils.getStartupConfigExecutionDependencies("Process_1_A", "UnknownConfig", execDeps), StdReturnType::OK);
    ASSERT_EQ(execDeps.size(), 0);
}

TEST_F(T_ECUCFGUTILS, getModeGroupShortnames_ModeGroupNullptr)
{
    ::testing::NiceMock<Mock_IDataNode> datanode;

    ON_CALL(datanode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
        .WillByDefault(::testing::Return(nullptr));

    ON_CALL(datanode, containerChildCount(::testing::An<int>()))
        .WillByDefault(::testing::Return(1));

    cfgldr::EcuCfgUtils::ShortNames names;
    cfgUtils.rootNode = &datanode;
    ASSERT_NE(cfgUtils.getModeGroupShortnames(names), StdReturnType::OK);
}


TEST_F(T_ECUCFGUTILS, getModeGroupShortnames_FailTryPushShortNameAttr)
{
    ::testing::NiceMock<Mock_IDataNode> rootNode;
    ::testing::NiceMock<Mock_IDataNode> childNode;
    cfgldr::EcuCfgUtils::ShortNames names;

    cfgUtils.rootNode = &rootNode;

    EXPECT_CALL(rootNode, containerChildCount(::testing::_))
        .WillOnce(::testing::Return(1));
    
    EXPECT_CALL(rootNode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
        .WillOnce(::testing::Return(&childNode));

    ASSERT_ERR(cfgUtils.getModeGroupShortnames(names));
}


TEST_F(T_ECUCFGUTILS, getModeDeclarationsOfModeGroup_numModeDeclarationsNullptr)
{
    ::testing::NiceMock<Mock_IDataNode> datanode, modeGroup;
    ::testing::NiceMock<Mock_IDataNodeAttribute> modeGroupAttr;

    cfgldr::IConfigLoaderDriver::ShortName modeGroupShortname;
    ASSERT_EQ(modeGroupShortname.TrySetNonEmptyStr("SomeFGState"), StdReturnType::OK);

    ON_CALL(datanode, containerChildCount(::testing::An<int>()))
        .WillByDefault(::testing::Return(1));

    ON_CALL(datanode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
        .WillByDefault(::testing::Return(&modeGroup));

    ON_CALL(modeGroup, getAttribute(::testing::An<int>()))
        .WillByDefault(::testing::Return(&modeGroupAttr));

    ON_CALL(modeGroupAttr, getValue())
        .WillByDefault(::testing::Return("SomeFGState"));

    ON_CALL(modeGroup, containerChildCount(::testing::An<int>()))
        .WillByDefault(::testing::Return(1));

    ON_CALL(modeGroup, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
        .WillByDefault(::testing::Return(nullptr));

    cfgldr::EcuCfgUtils::ShortNames names;
    cfgUtils.rootNode = &datanode;
    ASSERT_NE(cfgUtils.getModeDeclarationsOfModeGroup(modeGroupShortname, names), StdReturnType::OK);
}

TEST_F(T_ECUCFGUTILS, getProcessShortnames_processNullptr)
{
    ::testing::NiceMock<Mock_IDataNode> datanode;

    ON_CALL(datanode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
        .WillByDefault(::testing::Return(nullptr));

    ON_CALL(datanode, containerChildCount(::testing::An<int>()))
        .WillByDefault(::testing::Return(1));

    cfgldr::EcuCfgUtils::ShortNames names;
    cfgUtils.rootNode = &datanode;
    ASSERT_NE(cfgUtils.getProcessShortnames(names), StdReturnType::OK);
}

TEST_F(T_ECUCFGUTILS, getStartupConfigShortnamesOfProcess_startupConfigNullptr)
{
    ::testing::NiceMock<Mock_IDataNode> datanode, process;
    ::testing::NiceMock<Mock_IDataNodeAttribute> processAttr;

    cfgldr::IConfigLoaderDriver::ShortName ProcessShortname;
    ASSERT_EQ(ProcessShortname.TrySetNonEmptyStr("SomeProcess"), StdReturnType::OK);

    ON_CALL(datanode, containerChildCount(::testing::An<int>()))
        .WillByDefault(::testing::Return(1));

    ON_CALL(datanode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
        .WillByDefault(::testing::Return(&process));

    ON_CALL(process, getAttribute(::testing::An<int>()))
        .WillByDefault(::testing::Return(&processAttr));

    ON_CALL(processAttr, getValue())
        .WillByDefault(::testing::Return("SomeProcess"));

    ON_CALL(process, containerChildCount(::testing::An<int>()))
        .WillByDefault(::testing::Return(1));

    ON_CALL(process, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
        .WillByDefault(::testing::Return(nullptr));

    cfgldr::EcuCfgUtils::ShortNames names;
    cfgUtils.rootNode = &datanode;
    ASSERT_NE(cfgUtils.getStartupConfigShortnamesOfProcess(ProcessShortname, names), StdReturnType::OK);
}

TEST_F(T_ECUCFGUTILS, getStartupConfigShortnamesOfProcess_startupConfigShortnamesFull)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> dataNodeAttribute;
    cfgldr::EcuCfgUtils::ShortName processName;
    cfgldr::EcuCfgUtils::ShortNames startupConfigShortnames;

    EXPECT_CALL(dataNode, containerChildCount(::testing::An<int>()))
        .Times(2)
        .WillRepeatedly(::testing::Return(1));

    EXPECT_CALL(dataNode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
        .Times(2)
        .WillRepeatedly(::testing::Return(&dataNode));

    EXPECT_CALL(dataNode, getAttribute(::testing::_))
        .WillRepeatedly(::testing::Return(&dataNodeAttribute));

    EXPECT_CALL(dataNodeAttribute, getValue())
        .WillRepeatedly(::testing::Return(processName.AsStr()));

/*
    EXPECT_CALL(dataNode, getContextKey())
        .WillOnce(::testing::Return("DummyConfig"));
*/
    cfgUtils.rootNode = &dataNode;
    ASSERT_EQ(processName.TrySetNonEmptyStr("DummyProcess"), StdReturnType::OK);

    for(uint i=0; i<startupConfigShortnames.capacity(); i++)
    {
        ASSERT_OK(startupConfigShortnames.try_push_back({}));
    }

    ASSERT_NE(cfgUtils.getStartupConfigShortnamesOfProcess(processName, startupConfigShortnames), StdReturnType::OK);
}



////////////////////////////////////////////////////////////////////////////////////////////////
//// TEST OF getProcessConfigExecClientInfo()
////////////////////////////////////////////////////////////////////////////////////////////////

TEST_F(T_ECUCFGUTILS, getProcessConfigExecClientInfo_AllAttrNull)
{
    ::testing::NiceMock<Mock_IDataNode> processNode;

    ON_CALL(processNode, getAttribute(::testing::_))
        .WillByDefault(::testing::Return(nullptr));

    cfgldr::ProcessConfig processConfig;
    ASSERT_EQ(cfgUtils.getProcessConfigExecClientInfo(processNode, processConfig), StdReturnType::OK);
    ASSERT_FALSE(processConfig.isOneShot);
    ASSERT_TRUE(processConfig.reportsProcessState);
    ASSERT_STREQ(processConfig.processFCAffiliation.AsStr(), "");
}

TEST_F(T_ECUCFGUTILS, getProcessConfigExecClientInfo_AllAttrValueNull)
{
    ::testing::NiceMock<Mock_IDataNode> processNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> attr;

    ON_CALL(processNode, getAttribute(::testing::_))
        .WillByDefault(::testing::Return(&attr));

    ON_CALL(attr, getValue())
        .WillByDefault(::testing::Return(nullptr));

    cfgldr::ProcessConfig processConfig;
    ASSERT_EQ(cfgUtils.getProcessConfigExecClientInfo(processNode, processConfig), StdReturnType::OK);
    ASSERT_FALSE(processConfig.isOneShot);
    ASSERT_TRUE(processConfig.reportsProcessState);
    ASSERT_STREQ(processConfig.processFCAffiliation.AsStr(), "");
}

TEST_F(T_ECUCFGUTILS, getProcessConfigExecClientInfo_AllAttrValueEmpty)
{
    ::testing::NiceMock<Mock_IDataNode> processNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> attr;

    ON_CALL(processNode, getAttribute(::testing::_))
        .WillByDefault(::testing::Return(&attr));

    ON_CALL(attr, getValue())
        .WillByDefault(::testing::Return(""));

    cfgldr::ProcessConfig processConfig;
    ASSERT_NE(cfgUtils.getProcessConfigExecClientInfo(processNode, processConfig), StdReturnType::OK);
    ASSERT_FALSE(processConfig.isOneShot);
    ASSERT_TRUE(processConfig.reportsProcessState);
    ASSERT_STREQ(processConfig.processFCAffiliation.AsStr(), "");
}

TEST_F(T_ECUCFGUTILS, getProcessConfigExecClientInfo_AllAttrValueTrue)
{
    ::testing::NiceMock<Mock_IDataNode> processNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> attr;

    ON_CALL(processNode, getAttribute(::testing::_))
        .WillByDefault(::testing::Return(&attr));

    ON_CALL(attr, getValue())
        .WillByDefault(::testing::Return("true"));

    cfgldr::ProcessConfig processConfig;
    ASSERT_EQ(cfgUtils.getProcessConfigExecClientInfo(processNode, processConfig), StdReturnType::OK);
    //this will not be one shot relevant parameter as that is fetched from termination behavior enum since ecucfg 20-11
    ASSERT_FALSE(processConfig.isOneShot); 
    ASSERT_TRUE(processConfig.reportsProcessState);
    ASSERT_STREQ(processConfig.processFCAffiliation.AsStr(), "true");
}

TEST_F(T_ECUCFGUTILS, getProcessConfigExecClientInfo_AllAttrValueFalse)
{
    ::testing::NiceMock<Mock_IDataNode> processNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> attr;

    ON_CALL(processNode, getAttribute(::testing::_))
        .WillByDefault(::testing::Return(&attr));

    ON_CALL(processNode, getAssociationTargetKey(::testing::Eq(EXM_constexpr::R_Process_executable_reportingBehavior)))
        .WillByDefault(::testing::Return("doesNotReportExecutionState"));

    ON_CALL(attr, getValue())
        .WillByDefault(::testing::Return("false"));

    cfgldr::ProcessConfig processConfig;
    ASSERT_EQ(cfgUtils.getProcessConfigExecClientInfo(processNode, processConfig), StdReturnType::OK);
    ASSERT_FALSE(processConfig.isOneShot);
    ASSERT_FALSE(processConfig.reportsProcessState);
    ASSERT_STREQ(processConfig.processFCAffiliation.AsStr(), "false");
}

TEST_F(T_ECUCFGUTILS, getProcessConfigExecClientInfo_ReportingBehavior_True)
{
    ::testing::NiceMock<Mock_IDataNode> processNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> attr;

    ON_CALL(processNode, getAssociationTargetKey(::testing::Eq(EXM_constexpr::R_Process_executable_reportingBehavior)))
        .WillByDefault(::testing::Return("reportsExecutionState"));

    cfgldr::ProcessConfig processConfig;
    ASSERT_OK(cfgUtils.getProcessConfigExecClientInfo(processNode, processConfig));
    ASSERT_TRUE(processConfig.reportsProcessState);
}

TEST_F(T_ECUCFGUTILS, getProcessConfigExecClientInfo_ReportingBehavior_StringTooLong)
{
    ::testing::NiceMock<Mock_IDataNode> processNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> attr;

    ON_CALL(processNode, getAssociationTargetKey(::testing::Eq(EXM_constexpr::R_Process_executable_reportingBehavior)))
        .WillByDefault(::testing::Return(longString.AsStr()));

    cfgldr::ProcessConfig processConfig;
    ASSERT_ERR(cfgUtils.getProcessConfigExecClientInfo(processNode, processConfig));
    ASSERT_TRUE(processConfig.reportsProcessState);
}

TEST_F(T_ECUCFGUTILS, getProcessConfigExecClientInfo_ReportingBehavior_Invalid)
{
    ::testing::NiceMock<Mock_IDataNode> processNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> attr;

    ON_CALL(processNode, getAssociationTargetKey(::testing::Eq(EXM_constexpr::R_Process_executable_reportingBehavior)))
        .WillByDefault(::testing::Return("YesNoMaybe"));

    cfgldr::ProcessConfig processConfig;
    ASSERT_ERR(cfgUtils.getProcessConfigExecClientInfo(processNode, processConfig));
    ASSERT_TRUE(processConfig.reportsProcessState);
}

////////////////////////////////////////////////////////////////////////////////////////////////
//// TEST OF getProcessConfigSecurity()
////////////////////////////////////////////////////////////////////////////////////////////////

TEST_F(T_ECUCFGUTILS, getProcessConfigSecurity_AllAttrNull)
{
    ::testing::NiceMock<Mock_IDataNode> processNode;

    ON_CALL(processNode, getAttribute(::testing::_))
        .WillByDefault(::testing::Return(nullptr));

    cfgldr::ProcessConfig processConfig;
    ASSERT_EQ(cfgUtils.getProcessConfigSecurity(processNode, processConfig), StdReturnType::OK);
    ASSERT_EQ(processConfig.uid, 0);
    ASSERT_EQ(processConfig.gid, 0);
}

TEST_F(T_ECUCFGUTILS, getProcessConfigSecurity_AllAttrValueUidNegativeGidPositive)
{
    ::testing::NiceMock<Mock_IDataNode> processNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> attrNegative;
    ::testing::NiceMock<Mock_IDataNodeAttribute> attrPositive;

    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_uid)))
        .WillByDefault(::testing::Return(&attrNegative));
    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_gid)))
        .WillByDefault(::testing::Return(&attrPositive));
    ON_CALL(attrNegative, getIntValue())
        .WillByDefault(::testing::Return(-1));
    ON_CALL(attrPositive, getIntValue())
        .WillByDefault(::testing::Return(1));

    cfgldr::ProcessConfig processConfig;
    ASSERT_NE(cfgUtils.getProcessConfigSecurity(processNode, processConfig), StdReturnType::OK);
}

TEST_F(T_ECUCFGUTILS, getProcessConfigSecurity_AllAttrValueGidNegativeUidPositive)
{
    ::testing::NiceMock<Mock_IDataNode> processNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> attrNegative;
    ::testing::NiceMock<Mock_IDataNodeAttribute> attrPositive;

    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_uid)))
        .WillByDefault(::testing::Return(&attrPositive));
    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_gid)))
        .WillByDefault(::testing::Return(&attrNegative));
    ON_CALL(attrNegative, getIntValue())
        .WillByDefault(::testing::Return(-1));
    ON_CALL(attrPositive, getIntValue())
        .WillByDefault(::testing::Return(1));

    cfgldr::ProcessConfig processConfig;
    ASSERT_NE(cfgUtils.getProcessConfigSecurity(processNode, processConfig), StdReturnType::OK);
}

TEST_F(T_ECUCFGUTILS, getProcessConfigSecurity_AllAttrValuesValid)
{
    ::testing::NiceMock<Mock_IDataNode> processNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> attr;

    ON_CALL(processNode, getAttribute(::testing::_))
        .WillByDefault(::testing::Return(&attr));

    ON_CALL(attr, getIntValue())
        .WillByDefault(::testing::Return(1));
    ON_CALL(attr, getValue())
        .WillByDefault(::testing::Return("SecPolA_t"));

    cfgldr::ProcessConfig processConfig;
    ASSERT_EQ(cfgUtils.getProcessConfigSecurity(processNode, processConfig), StdReturnType::OK);
    ASSERT_EQ(processConfig.uid, 1);
    ASSERT_EQ(processConfig.gid, 1);
    ASSERT_STREQ(processConfig.secPolTypeName.AsStr(), "SecPolA_t");
}

TEST_F(T_ECUCFGUTILS, getProcessConfigSecurity_SecurityPolicyDetailsInvalid)
{
    ::testing::NiceMock<Mock_IDataNode> processNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> attr;

    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_securityPolicyDetails)))
        .WillByDefault(::testing::Return(&attr));
    ON_CALL(attr, getValue())
        .WillByDefault(::testing::Return(""));

    cfgldr::ProcessConfig processConfig;
    ASSERT_ERR(cfgUtils.getProcessConfigSecurity(processNode, processConfig));
}

TEST_F(T_ECUCFGUTILS, getProcessConfigSecurity_Fail_SecurityGroups)
{
    ::testing::NiceMock<Mock_IDataNode> node;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::ShortName procName;
    cfgldr::ProcessConfig procConfig;

    EXPECT_CALL(mockEcuCfgUtils, getProcessConfigSecurity(::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getProcessConfigSecurity_real));

    EXPECT_CALL(mockEcuCfgUtils, getProcessConfigSecurityGroups(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(mockEcuCfgUtils.getProcessConfigSecurity(node, procConfig));
}

////////////////////////////////////////////////////////////////////////////////////////////////
//// TEST OF getStartupConfigTimeouts()
////////////////////////////////////////////////////////////////////////////////////////////////

TEST_F(T_ECUCFGUTILS, getStartupConfigTimeouts_StartupConfigNull)
{
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::ShortName processShortName;
    cfgldr::EcuCfgUtils::ShortName startupConfigShortName;

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigTimeouts(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getStartupConfigTimeouts_real));

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(nullptr), ::testing::Return(StdReturnType::GENERAL_ERROR)));    

    cfgldr::Timeout timeouts;
    ASSERT_ERR(mockEcuCfgUtils.getStartupConfigTimeouts(processShortName, startupConfigShortName, timeouts));
    ASSERT_EQ(timeouts.enterTimeoutMs, -1);
    ASSERT_EQ(timeouts.exitTimeoutMs, -1);
}

TEST_F(T_ECUCFGUTILS, getStartupConfigTimeouts_AllAttrNull)
{
    ::testing::NiceMock<Mock_IDataNode> startupConfigNode;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::ShortName processShortName;
    cfgldr::EcuCfgUtils::ShortName startupConfigShortName;

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigTimeouts(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getStartupConfigTimeouts_real));

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&startupConfigNode), ::testing::Return(StdReturnType::OK)));    

    ON_CALL(startupConfigNode, getAttribute(::testing::_))
        .WillByDefault(::testing::Return(nullptr));

    cfgldr::Timeout timeouts;
    ASSERT_OK(mockEcuCfgUtils.getStartupConfigTimeouts(processShortName, startupConfigShortName, timeouts));
    ASSERT_EQ(timeouts.enterTimeoutMs, -1);
    ASSERT_EQ(timeouts.exitTimeoutMs, -1);
}

//EnterAttrValueNegative and ExitAttrValueNegative testc ases are removed now as they arent valid anymore.
//WHy? Studio tooling doesnt allow to provide negative values for enter/exit timeouts 
TEST_F(T_ECUCFGUTILS, getStartupConfigExeError_AttrNull)
{
    ::testing::NiceMock<Mock_IDataNode> startupConfigNode;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::ShortName processShortName;
    cfgldr::EcuCfgUtils::ShortName startupConfigShortName;

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigExecutionError(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getStartupConfigExecutionError_real));

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&startupConfigNode), ::testing::Return(StdReturnType::OK)));    

    ON_CALL(startupConfigNode, getAttribute(::testing::_))
        .WillByDefault(::testing::Return(nullptr));

    uint32_t executionError;
    ASSERT_OK(mockEcuCfgUtils.getStartupConfigExecutionError(processShortName, startupConfigShortName, executionError));
    ASSERT_EQ(executionError, 1); //default value
}


TEST_F(T_ECUCFGUTILS, getStartupConfigTimeouts_AllAttrValid)
{
    ::testing::NiceMock<Mock_IDataNode> startupConfigNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> enterAttr;
    ::testing::NiceMock<Mock_IDataNodeAttribute> exitAttr;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::ShortName processShortName;
    cfgldr::EcuCfgUtils::ShortName startupConfigShortName;

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigTimeouts(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getStartupConfigTimeouts_real));

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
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
    ASSERT_OK(mockEcuCfgUtils.getStartupConfigTimeouts(processShortName, startupConfigShortName, timeouts));
    ASSERT_EQ(timeouts.enterTimeoutMs, 10);
    ASSERT_EQ(timeouts.exitTimeoutMs, 9999999);
}

////////////////////////////////////////////////////////////////////////////////////////////////
//// TEST OF getProcessConfigExecInfo()
////////////////////////////////////////////////////////////////////////////////////////////////

TEST_F(T_ECUCFGUTILS, getProcessConfigExecInfo_ExeNameAttrNull)
{
    ::testing::NiceMock<Mock_IDataNode> processNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> ExeNameAttr;
    ::testing::NiceMock<Mock_IDataNodeAttribute> ExePathAttr;
    ::testing::NiceMock<Mock_IDataNodeAttribute> CoreMaskAttr;

    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_executable_name)))
        .WillByDefault(::testing::Return(nullptr));
    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_path)))
        .WillByDefault(::testing::Return(&ExePathAttr));
    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_coremask)))
        .WillByDefault(::testing::Return(&CoreMaskAttr));

    ON_CALL(ExeNameAttr, getValue())
        .WillByDefault(::testing::Return(""));
    ON_CALL(ExePathAttr, getValue())
        .WillByDefault(::testing::Return("path"));
    ON_CALL(CoreMaskAttr, getIntValue())
        .WillByDefault(::testing::Return(1));

    cfgldr::ProcessConfig processConfig;
    ASSERT_NE(cfgUtils.getProcessConfigExecInfo(processNode, processConfig), StdReturnType::OK);
}

TEST_F(T_ECUCFGUTILS, getProcessConfigExecInfo_PathAttrNull)
{
    ::testing::NiceMock<Mock_IDataNode> processNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> ExeNameAttr;
    ::testing::NiceMock<Mock_IDataNodeAttribute> ExePathAttr;
    ::testing::NiceMock<Mock_IDataNodeAttribute> CoreMaskAttr;

    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_executable_name)))
        .WillByDefault(::testing::Return(&ExeNameAttr));
    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_path)))
        .WillByDefault(::testing::Return(nullptr));
    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_coremask)))
        .WillByDefault(::testing::Return(&CoreMaskAttr));

    ON_CALL(ExeNameAttr, getValue())
        .WillByDefault(::testing::Return("name"));
    ON_CALL(ExePathAttr, getValue())
        .WillByDefault(::testing::Return(""));
    ON_CALL(CoreMaskAttr, getIntValue())
        .WillByDefault(::testing::Return(1));

    cfgldr::ProcessConfig processConfig;
    ASSERT_NE(cfgUtils.getProcessConfigExecInfo(processNode, processConfig), StdReturnType::OK);
}

TEST_F(T_ECUCFGUTILS, getProcessConfigExecInfo_ExeNameEmpty)
{
    ::testing::NiceMock<Mock_IDataNode> processNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> ExeNameAttr;
    ::testing::NiceMock<Mock_IDataNodeAttribute> ExePathAttr;
    ::testing::NiceMock<Mock_IDataNodeAttribute> CoreMaskAttr;

    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_executable_name)))
        .WillByDefault(::testing::Return(&ExeNameAttr));
    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_path)))
        .WillByDefault(::testing::Return(&ExePathAttr));
    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_coremask)))
        .WillByDefault(::testing::Return(&CoreMaskAttr));

    ON_CALL(ExeNameAttr, getValue())
        .WillByDefault(::testing::Return(""));
    ON_CALL(ExePathAttr, getValue())
        .WillByDefault(::testing::Return("path"));
    ON_CALL(CoreMaskAttr, getIntValue())
        .WillByDefault(::testing::Return(1));

    cfgldr::ProcessConfig processConfig;
    ASSERT_NE(cfgUtils.getProcessConfigExecInfo(processNode, processConfig), StdReturnType::OK);
}

TEST_F(T_ECUCFGUTILS, getProcessConfigExecInfo_PathEmpty)
{
    ::testing::NiceMock<Mock_IDataNode> processNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> ExeNameAttr;
    ::testing::NiceMock<Mock_IDataNodeAttribute> ExePathAttr;
    ::testing::NiceMock<Mock_IDataNodeAttribute> CoreMaskAttr;

    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_executable_name)))
        .WillByDefault(::testing::Return(&ExeNameAttr));
    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_path)))
        .WillByDefault(::testing::Return(&ExePathAttr));
    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_coremask)))
        .WillByDefault(::testing::Return(&CoreMaskAttr));

    ON_CALL(ExeNameAttr, getValue())
        .WillByDefault(::testing::Return("name"));
    ON_CALL(ExePathAttr, getValue())
        .WillByDefault(::testing::Return(""));
    ON_CALL(CoreMaskAttr, getIntValue())
        .WillByDefault(::testing::Return(1));

    cfgldr::ProcessConfig processConfig;
    ASSERT_NE(cfgUtils.getProcessConfigExecInfo(processNode, processConfig), StdReturnType::OK);
}

TEST_F(T_ECUCFGUTILS, getProcessConfigExecInfo_coreMaskNegative)
{
    ::testing::NiceMock<Mock_IDataNode> processNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> ExeNameAttr;
    ::testing::NiceMock<Mock_IDataNodeAttribute> ExePathAttr;
    ::testing::NiceMock<Mock_IDataNodeAttribute> CoreMaskAttr;

    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_executable_name)))
        .WillByDefault(::testing::Return(&ExeNameAttr));
    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_path)))
        .WillByDefault(::testing::Return(&ExePathAttr));
    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_coremask)))
        .WillByDefault(::testing::Return(&CoreMaskAttr));

    ON_CALL(ExeNameAttr, getValue())
        .WillByDefault(::testing::Return("name"));
    ON_CALL(ExePathAttr, getValue())
        .WillByDefault(::testing::Return("path"));
    ON_CALL(CoreMaskAttr, getIntValue())
        .WillByDefault(::testing::Return(-1));

    cfgldr::ProcessConfig processConfig;
    ASSERT_NE(cfgUtils.getProcessConfigExecInfo(processNode, processConfig), StdReturnType::OK);
}

TEST_F(T_ECUCFGUTILS, getProcessConfigExecInfo_exeErrorNegative)
{
    ::testing::NiceMock<Mock_IDataNode> processNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> ExeNameAttr;
    ::testing::NiceMock<Mock_IDataNodeAttribute> ExePathAttr;
    ::testing::NiceMock<Mock_IDataNodeAttribute> CoreMaskAttr;

    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_executable_name)))
        .WillByDefault(::testing::Return(&ExeNameAttr));
    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_path)))
        .WillByDefault(::testing::Return(&ExePathAttr));
    ON_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_coremask)))
        .WillByDefault(::testing::Return(&CoreMaskAttr));

    ON_CALL(ExeNameAttr, getValue())
        .WillByDefault(::testing::Return("name"));
    ON_CALL(ExePathAttr, getValue())
        .WillByDefault(::testing::Return("path"));
    ON_CALL(CoreMaskAttr, getIntValue())
        .WillByDefault(::testing::Return(-1));
    // ON_CALL(ExeErrorAttr, getIntValue())
    //     .WillByDefault(::testing::Return(-1));

    cfgldr::ProcessConfig processConfig;
    ASSERT_NE(cfgUtils.getProcessConfigExecInfo(processNode, processConfig), StdReturnType::OK);
}

TEST_F(T_ECUCFGUTILS, getProcessConfigExecInfo_executableVersionNULL)
{
    Mock_IDataNode processNode;
    Mock_IDataNodeAttribute ExeNameAttr;
    Mock_IDataNodeAttribute ExePathAttr;
    Mock_IDataNodeAttribute CoreMaskAttr;
    Mock_IDataNodeAttribute executableVersionAttr;

    EXPECT_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_executable_name)))
        .WillOnce(::testing::Return(&ExeNameAttr));
    EXPECT_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_path)))
        .WillOnce(::testing::Return(&ExePathAttr));
    EXPECT_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_vrte_coremask)))
        .WillOnce(::testing::Return(&CoreMaskAttr));
    EXPECT_CALL(processNode, getAttribute(::testing::Eq(EXM_constexpr::A_Process_executable_version)))
        .WillOnce(::testing::Return(&executableVersionAttr));

    EXPECT_CALL(ExeNameAttr, getValue())
        .WillOnce(::testing::Return("name"));
    EXPECT_CALL(ExePathAttr, getValue())
        .WillOnce(::testing::Return("path"));
    EXPECT_CALL(CoreMaskAttr, getIntValue())
        .WillOnce(::testing::Return(1));
    EXPECT_CALL(executableVersionAttr, getValue())
        .WillOnce(::testing::Return(nullptr));

    cfgldr::ProcessConfig processConfig;
    ASSERT_NE(cfgUtils.getProcessConfigExecInfo(processNode, processConfig), StdReturnType::OK);
}
////////////////////////////////////////////////////////////////////////////////////////////////
//// TEST OF parseAndSplitArguments()
////////////////////////////////////////////////////////////////////////////////////////////////
TEST_F(T_ECUCFGUTILS, parseAndSplitArguments_InvalidArguments)
{
    cfgldr::IConfigLoaderDriver::Options options;

    ASSERT_NE(cfgUtils.parseAndSplitArguments(nullptr, options), StdReturnType::OK);
}

TEST_F(T_ECUCFGUTILS, parseAndSplitArguments_OnlyWhiteSpaces)
{
    cfgldr::IConfigLoaderDriver::Options options;

    ASSERT_EQ(cfgUtils.parseAndSplitArguments("    ", options), StdReturnType::OK);
    ASSERT_TRUE(options.empty());
}

TEST_F(T_ECUCFGUTILS, parseAndSplitArguments_ArgumentsWithWhiteSpaces)
{
    cfgldr::IConfigLoaderDriver::Options options;

    ASSERT_EQ(cfgUtils.parseAndSplitArguments("  a    b     c  ", options), StdReturnType::OK);
    ASSERT_EQ(options.size(), 3);
    ASSERT_STREQ(options[0].AsStr(), "a");
    ASSERT_STREQ(options[1].AsStr(), "b");
    ASSERT_STREQ(options[2].AsStr(), "c");
}

TEST_F(T_ECUCFGUTILS, parseAndSplitArguments_ArgumentsWithQuotes)
{
    cfgldr::IConfigLoaderDriver::Options options;

    ASSERT_EQ(cfgUtils.parseAndSplitArguments("  a   \" b \"    c  ", options), StdReturnType::OK);
    ASSERT_EQ(options.size(), 3);
    ASSERT_STREQ(options[0].AsStr(), "a");
    ASSERT_STREQ(options[1].AsStr(), " b ");
    ASSERT_STREQ(options[2].AsStr(), "c");
}

TEST_F(T_ECUCFGUTILS, parseAndSplitArguments_OneArgToolLong)
{
    cfgldr::IConfigLoaderDriver::Options options;

    const char* args = "WayTooLongArgument0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000";

    ASSERT_NE(cfgUtils.parseAndSplitArguments(args, options), StdReturnType::OK);
}

TEST_F(T_ECUCFGUTILS, parseAndSplitArguments_TooMuchArgs)
{
    cfgldr::IConfigLoaderDriver::Options options;

    const char* args = "a a a a a a a a a a a a a a a a a a a a a a a a a a a a a a a a a a a a";

    ASSERT_NE(cfgUtils.parseAndSplitArguments(args, options), StdReturnType::OK);
}

TEST_F(T_ECUCFGUTILS, parseAndSplitArguments_UnfinishedQuote)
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

TEST_F(T_ECUCFGUTILS, TryPushShortNameAttr_InvalidParam)
{
    cfgldr::IConfigLoaderDriver::ShortNames names;

    ASSERT_NE(cfgUtils.TryPushShortNameAttr(nullptr, names), StdReturnType::OK);
}

TEST_F(T_ECUCFGUTILS, TryPushShortNameAttr_TooMuch)
{
    cfgldr::IConfigLoaderDriver::ShortNames names;
    cfgldr::IConfigLoaderDriver::ShortName name;

    for (uint i = 0; i < names.capacity(); i++)
    {
        ASSERT_EQ(names.try_push_back(name), StdReturnType::OK);
    }

    Mock_IDataNodeAttribute nodeAttr;

    ON_CALL(nodeAttr, getValue()).WillByDefault(::testing::Return("someName"));

    ASSERT_NE(cfgUtils.TryPushShortNameAttr(&nodeAttr, names), StdReturnType::OK);
}

TEST_F(T_ECUCFGUTILS, StringToIntsInvalidParam)
{
    cfgldr::ProcessConfig pConfig;

    ASSERT_ERR(cfgUtils.StringToInts(nullptr, ',', pConfig.sgids));
    ASSERT_EQ(pConfig.sgids.size(), 0U);
}

TEST_F(T_ECUCFGUTILS, getProcessConfigSecurityGroupsMultipleContainer)
{
    ::testing::NiceMock<Mock_IDataNode> processNode;
    cfgldr::ProcessConfig pConfig;

    ON_CALL(processNode, containerChildCount(::testing::Eq(EXM_constexpr::C_Process_vrte_sgids)))
        .WillByDefault(::testing::Return(2));

    ASSERT_ERR(cfgUtils.getProcessConfigSecurityGroups(processNode, pConfig));
    ASSERT_EQ(pConfig.sgids.size(), 0U);
}

TEST_F(T_ECUCFGUTILS, getProcessConfigSecurityGroupsNullPtrAttribute)
{
    ::testing::NiceMock<Mock_IDataNode> processNode;
    ::testing::NiceMock<Mock_IDataNode> gidsNode;

    ON_CALL(processNode, containerChildCount(::testing::Eq(EXM_constexpr::C_Process_vrte_sgids)))
        .WillByDefault(::testing::Return(1));
    ON_CALL(processNode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
        .WillByDefault(::testing::Return(&gidsNode));
    ON_CALL(gidsNode, getAttribute(::testing::Eq(EXM_constexpr::A_ProcessSgid_vrte_sgid)))
        .WillByDefault(::testing::Return(nullptr));

    cfgldr::ProcessConfig pConfig;

    ASSERT_OK(cfgUtils.getProcessConfigSecurityGroups(processNode, pConfig));
    ASSERT_EQ(pConfig.sgids.size(), 0U);
}

TEST_F(T_ECUCFGUTILS, getProcessConfigSecurityGroupsStringToIntsFails)
{
    ::testing::NiceMock<Mock_IDataNode> processNode;
    ::testing::NiceMock<Mock_IDataNode> gidsNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> attr;

    ON_CALL(processNode, containerChildCount(::testing::Eq(EXM_constexpr::C_Process_vrte_sgids)))
        .WillByDefault(::testing::Return(1));
    ON_CALL(processNode, getContainerChildNode(::testing::An<int>(), ::testing::An<int>()))
        .WillByDefault(::testing::Return(&gidsNode));
    ON_CALL(gidsNode, getAttribute(::testing::Eq(EXM_constexpr::A_ProcessSgid_vrte_sgid)))
        .WillByDefault(::testing::Return(&attr));
    ON_CALL(attr, getValue())
        .WillByDefault(::testing::Return("invalidString"));

    cfgldr::ProcessConfig pConfig;

    ASSERT_ERR(cfgUtils.getProcessConfigSecurityGroups(processNode, pConfig));
    ASSERT_EQ(pConfig.sgids.size(), 0U);
}

TEST_F(T_ECUCFGUTILS, StringToIntsAmbiguousSeparator)
{
    cfgldr::ProcessConfig pConfig;

    ASSERT_ERR(cfgUtils.StringToInts("22,4.3", ',', pConfig.sgids));
    ASSERT_EQ(pConfig.sgids.size(), 0U);
}

TEST_F(T_ECUCFGUTILS, getStartupConfigSchedulingEmptyStartupConfigName)
{
    cfgldr::IConfigLoaderDriver::ShortName pName;
    cfgldr::IConfigLoaderDriver::ShortName sName;
    cfgldr::Scheduling scheduling;

    ASSERT_EQ(pName.TrySetNonEmptyStr("Process_1_A"), StdReturnType::OK);

    ASSERT_ERR(cfgUtils.getStartupConfigScheduling(pName, sName, scheduling));
    ASSERT_EQ(scheduling.policy, -1);
    ASSERT_EQ(scheduling.prio, -1);
}

TEST_F(T_ECUCFGUTILS, getStartupConfigSchedulingStartupConfigNullPtr)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::ShortName processShortName;
    cfgldr::EcuCfgUtils::ShortName startupConfigShortName;
    cfgldr::Scheduling scheduling;
    
    mockEcuCfgUtils.rootNode = &dataNode;

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigScheduling(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getStartupConfigScheduling_real));

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(nullptr), ::testing::Return(StdReturnType::GENERAL_ERROR)));

    ASSERT_ERR(mockEcuCfgUtils.getStartupConfigScheduling(processShortName, startupConfigShortName, scheduling));
}

TEST_F(T_ECUCFGUTILS, getStartupConfigSchedulingInvalidPrio)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> dataNodeAttribute;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::ShortName processShortName;
    cfgldr::EcuCfgUtils::ShortName startupConfigShortName;
    cfgldr::Scheduling scheduling;
    
    mockEcuCfgUtils.rootNode = &dataNode;

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigScheduling(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getStartupConfigScheduling_real));

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&dataNode), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(dataNode, getAttribute(::testing::_))
        .WillOnce(::testing::Return(&dataNodeAttribute));

    EXPECT_CALL(dataNodeAttribute, getIntValue())
        .WillOnce(::testing::Return(-1));

    ASSERT_ERR(mockEcuCfgUtils.getStartupConfigScheduling(processShortName, startupConfigShortName, scheduling));
}

TEST_F(T_ECUCFGUTILS, getStartupConfigSchedulingPolicyStringTooLong)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> dataNodeAttribute;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::ShortName processShortName;
    cfgldr::EcuCfgUtils::ShortName startupConfigShortName;
    cfgldr::Scheduling scheduling;
    
    mockEcuCfgUtils.rootNode = &dataNode;

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigScheduling(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getStartupConfigScheduling_real));

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&dataNode), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(dataNode, getAttribute(::testing::_))
        .WillOnce(::testing::Return(&dataNodeAttribute));

    EXPECT_CALL(dataNodeAttribute, getIntValue())
        .WillOnce(::testing::Return(0));

    EXPECT_CALL(dataNode, getAssociationTargetKey(::testing::_))
        .WillOnce(::testing::Return(longString.AsStr()));

    ASSERT_ERR(mockEcuCfgUtils.getStartupConfigScheduling(processShortName, startupConfigShortName, scheduling));
}

TEST_F(T_ECUCFGUTILS, getStartupConfigSchedulingPolicyStringInvalid)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_IDataNodeAttribute> dataNodeAttribute;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::ShortName processShortName;
    cfgldr::EcuCfgUtils::ShortName startupConfigShortName;
    cfgldr::Scheduling scheduling;
    
    mockEcuCfgUtils.rootNode = &dataNode;

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigScheduling(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getStartupConfigScheduling_real));

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&dataNode), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(dataNode, getAttribute(::testing::_))
        .WillOnce(::testing::Return(&dataNodeAttribute));

    EXPECT_CALL(dataNodeAttribute, getIntValue())
        .WillOnce(::testing::Return(0));

    EXPECT_CALL(dataNode, getAssociationTargetKey(::testing::_))
        .WillOnce(::testing::Return("Invalid"));

    ASSERT_ERR(mockEcuCfgUtils.getStartupConfigScheduling(processShortName, startupConfigShortName, scheduling));
}

TEST_F(T_ECUCFGUTILS, ShortNameEqualsAttrValueInvalidParam)
{
    ::testing::NiceMock<Mock_IDataNodeAttribute> attr;

    ON_CALL(attr, getValue())
        .WillByDefault(::testing::Return(nullptr));

    cfgldr::IConfigLoaderDriver::ShortName sName;

    ASSERT_FALSE(cfgUtils.ShortNameEqualsAttrValue(sName, nullptr));
    ASSERT_FALSE(cfgUtils.ShortNameEqualsAttrValue(sName, &attr));
}


TEST_F(T_ECUCFGUTILS, TryPushExecDepAttrNodeNullptr)
{
    Mock_IDataNodeAttribute attr;
    ::testing::NiceMock<Mock_IDataNode> node;
    cfgldr::IConfigLoaderDriver::Dependencies deps;

    EXPECT_CALL(node, getAttribute(::testing::_))
        .WillOnce(::testing::Return(nullptr))
        .WillRepeatedly(::testing::Return(&attr));

    EXPECT_CALL(node, getContextKey())
        .WillOnce(::testing::Return(nullptr));

    ASSERT_ERR(cfgUtils.TryPushExecDepAttr(&node, deps));
    ASSERT_ERR(cfgUtils.TryPushExecDepAttr(&node, deps));
}


TEST_F(T_ECUCFGUTILS, TryPushExecDepAttrNodeWrongAttrString)
{
    Mock_IDataNodeAttribute attr;
    ::testing::NiceMock<Mock_IDataNode> node;
    cfgldr::IConfigLoaderDriver::Dependencies deps;

    EXPECT_CALL(node, getAttribute(::testing::_))
        .WillRepeatedly(::testing::Return(&attr));

    EXPECT_CALL(node, getContextKey())
        .WillRepeatedly(::testing::Return("123"));

    EXPECT_CALL(node, getAttributeValue(::testing::_))
        .WillRepeatedly(::testing::Return("123"));

    ASSERT_ERR(cfgUtils.TryPushExecDepAttr(&node, deps));
}


TEST_F(T_ECUCFGUTILS, TryPushExecDepAttrDependenciesFull)
{
    Mock_IDataNodeAttribute attr;
    ::testing::NiceMock<Mock_IDataNode> node;
    cfgldr::IConfigLoaderDriver::Dependencies deps;

    EXPECT_CALL(node, getAttribute(::testing::_))
        .WillRepeatedly(::testing::Return(&attr));

    EXPECT_CALL(node, getContextKey())
        .WillRepeatedly(::testing::Return("123"));

    EXPECT_CALL(node, getAttributeValue(::testing::_))
        .WillRepeatedly(::testing::Return("Running"));

    for (uint i=0; i<deps.capacity(); i++)
    {
        ASSERT_OK(deps.try_push_back({}));
    }

    ASSERT_ERR(cfgUtils.TryPushExecDepAttr(&node, deps));
}


TEST_F(T_ECUCFGUTILS, TryPushExecDepAttrProcessNameTooLong)
{
    Mock_IDataNodeAttribute attr;
    ::testing::NiceMock<Mock_IDataNode> node;
    cfgldr::IConfigLoaderDriver::Dependencies deps;

    EXPECT_CALL(node, getAttribute(::testing::_))
        .WillRepeatedly(::testing::Return(&attr));

    EXPECT_CALL(node, getContextKey())
        .WillRepeatedly(::testing::Return(longString.AsStr()));

    ASSERT_ERR(cfgUtils.TryPushExecDepAttr(&node, deps));
}

TEST_F(T_ECUCFGUTILS, TryPushFgDepNodeNullPtr)
{
    Mock_IDataNodeAttribute attr;
    ::testing::NiceMock<Mock_IDataNode> nodeGroup;
    ::testing::NiceMock<Mock_IDataNode> nodeModeDecl;
    cfgldr::IConfigLoaderDriver::FGDependencies deps;

    ASSERT_ERR(cfgUtils.TryPushFgDepNode(nullptr, &nodeModeDecl, deps));
    ASSERT_ERR(cfgUtils.TryPushFgDepNode(&nodeGroup, nullptr, deps));

    EXPECT_CALL(nodeGroup, getAttribute(::testing::_))
        .WillOnce(::testing::Return(nullptr));

    // TO DO: Check if this is the expected behavior
    ASSERT_OK(cfgUtils.TryPushFgDepNode(&nodeGroup, &nodeModeDecl, deps));
}


TEST_F(T_ECUCFGUTILS, TryPushFgDepNodeStringTooLong)
{
    Mock_IDataNodeAttribute attr;
    ::testing::NiceMock<Mock_IDataNode> nodeGroup;
    ::testing::NiceMock<Mock_IDataNode> nodeModeDecl;
    cfgldr::IConfigLoaderDriver::FGDependencies deps;

    EXPECT_CALL(nodeGroup, getAttribute(::testing::_))
        .WillRepeatedly(::testing::Return(&attr));

    EXPECT_CALL(attr, getValue())
        .WillOnce(::testing::Return(longString.AsStr()))
        .WillRepeatedly(::testing::Return("123"));

    EXPECT_CALL(nodeModeDecl, getContextKey())
        .WillOnce(::testing::Return(longString.AsStr()));

    ASSERT_ERR(cfgUtils.TryPushFgDepNode(&nodeGroup, &nodeModeDecl, deps));
    ASSERT_ERR(cfgUtils.TryPushFgDepNode(&nodeGroup, &nodeModeDecl, deps));
}


TEST_F(T_ECUCFGUTILS, TryPushFgDepNodeDependenciesFull)
{
    Mock_IDataNodeAttribute attr;
    ::testing::NiceMock<Mock_IDataNode> nodeGroup;
    ::testing::NiceMock<Mock_IDataNode> nodeModeDecl;
    cfgldr::IConfigLoaderDriver::FGDependencies deps;

    for (uint i=0; i<deps.capacity(); i++)
    {
        ASSERT_OK(deps.try_push_back({}));
    }

    EXPECT_CALL(nodeGroup, getAttribute(::testing::_))
        .WillOnce(::testing::Return(&attr));

    EXPECT_CALL(attr, getValue())
        .WillRepeatedly(::testing::Return("123"));

    EXPECT_CALL(nodeModeDecl, getContextKey())
        .WillRepeatedly(::testing::Return("123"));

    ASSERT_ERR(cfgUtils.TryPushFgDepNode(&nodeGroup, &nodeModeDecl, deps));
}

TEST_F(T_ECUCFGUTILS, TryPushEnvVarAttrNullPtr)
{
    cfgldr::EcuCfgUtils::EnvVars envVars;

    ASSERT_ERR(cfgUtils.TryPushEnvVarAttr(nullptr, nullptr, envVars));
}


TEST_F(T_ECUCFGUTILS, TryPushEnvVarAttrStringTooLong)
{
    ::testing::NiceMock<Mock_IDataNodeAttribute> key;
    ::testing::NiceMock<Mock_IDataNodeAttribute> val;
    cfgldr::EcuCfgUtils::EnvVars envVars;

    EXPECT_CALL(key, getValue())
        .WillRepeatedly(::testing::Return(longString.AsStr()));

    EXPECT_CALL(val, getValue())
        .WillRepeatedly(::testing::Return("123"));

    ASSERT_ERR(cfgUtils.TryPushEnvVarAttr(&key, &val, envVars));

    ASSERT_OK(longString.TryTruncate(ldr::ARG_ENV_SIZE));
    ASSERT_ERR(cfgUtils.TryPushEnvVarAttr(&key, &val, envVars));

    ASSERT_OK(longString.TryTruncate(ldr::ARG_ENV_SIZE-1U));
    ASSERT_ERR(cfgUtils.TryPushEnvVarAttr(&key, &val, envVars));
}

TEST_F(T_ECUCFGUTILS, TryPushEnvVarAttrEnvVarsFull)
{
    ::testing::NiceMock<Mock_IDataNodeAttribute> key;
    ::testing::NiceMock<Mock_IDataNodeAttribute> val;
    cfgldr::EcuCfgUtils::EnvVars envVars;

    EXPECT_CALL(key, getValue())
        .WillRepeatedly(::testing::Return("123"));

    EXPECT_CALL(val, getValue())
        .WillRepeatedly(::testing::Return("123"));

    for (uint i=0U; i<envVars.capacity(); i++)
    {
        ASSERT_OK(envVars.try_push_back({}));
    }

    ASSERT_ERR(cfgUtils.TryPushEnvVarAttr(&key, &val, envVars));
}

TEST_F(T_ECUCFGUTILS, getStartupConfigLimitsStartupConfigNullPtr)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::ShortName processShortName;
    cfgldr::EcuCfgUtils::ShortName startupConfigShortName;
    cfgldr::IConfigLoaderDriver::Limits limits;
    
    mockEcuCfgUtils.rootNode = &dataNode;

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getStartupConfigLimits_real));

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(nullptr), ::testing::Return(StdReturnType::GENERAL_ERROR)));

    ASSERT_ERR(mockEcuCfgUtils.getStartupConfigLimits(processShortName, startupConfigShortName, limits));
}

TEST_F(T_ECUCFGUTILS, getStartupConfigLimitsStartupConfigMultipleHeapLimits)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_IDataNode> startupConfig;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::ShortName processShortName;
    cfgldr::EcuCfgUtils::ShortName startupConfigShortName;
    cfgldr::IConfigLoaderDriver::Limits limits;
    
    mockEcuCfgUtils.rootNode = &dataNode;

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getStartupConfigLimits_real));

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&startupConfig), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_heapUsage)))
        .WillOnce(::testing::Return(2));

    ASSERT_ERR(mockEcuCfgUtils.getStartupConfigLimits(processShortName, startupConfigShortName, limits));
}

TEST_F(T_ECUCFGUTILS, getStartupConfigLimitsStartupConfigHeapLimitInvalid)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_IDataNode> startupConfig;
    ::testing::NiceMock<Mock_IDataNode> limitNode;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::ShortName processShortName;
    cfgldr::EcuCfgUtils::ShortName startupConfigShortName;
    cfgldr::IConfigLoaderDriver::Limits limits;
    
    mockEcuCfgUtils.rootNode = &dataNode;

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getStartupConfigLimits_real));

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&startupConfig), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_heapUsage)))
        .WillOnce(::testing::Return(1));

    EXPECT_CALL(startupConfig, getContainerChildNode(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_heapUsage), ::testing::Matcher<int>(0)))
        .WillOnce(::testing::Return(&limitNode));

    EXPECT_CALL(limitNode, getAttributeIntValue(::testing::Eq(EXM_constexpr::A_ProcessStartupConfigHeapUsage_memoryConsumption)))
        .WillOnce(::testing::Return(-1));

    EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_systemMemoryUsage)))
        .WillOnce(::testing::Return(0));

    ASSERT_OK(mockEcuCfgUtils.getStartupConfigLimits(processShortName, startupConfigShortName, limits));
}

TEST_F(T_ECUCFGUTILS, getStartupConfigLimitsStartupConfigHeapLimitNullPtr)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_IDataNode> startupConfig;
    ::testing::NiceMock<Mock_IDataNode> limitNode;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::ShortName processShortName;
    cfgldr::EcuCfgUtils::ShortName startupConfigShortName;
    cfgldr::IConfigLoaderDriver::Limits limits;
    
    mockEcuCfgUtils.rootNode = &dataNode;

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getStartupConfigLimits_real));

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&startupConfig), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_heapUsage)))
        .WillOnce(::testing::Return(1));

    EXPECT_CALL(startupConfig, getContainerChildNode(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_heapUsage), ::testing::Matcher<int>(0)))
        .WillOnce(::testing::Return(nullptr));

    EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_systemMemoryUsage)))
        .WillOnce(::testing::Return(0));

    ASSERT_OK(mockEcuCfgUtils.getStartupConfigLimits(processShortName, startupConfigShortName, limits));
}

TEST_F(T_ECUCFGUTILS, getStartupConfigLimitsStartupConfigMultipleSysMemLimits)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_IDataNode> startupConfig;
    ::testing::NiceMock<Mock_IDataNode> limitNode;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::ShortName processShortName;
    cfgldr::EcuCfgUtils::ShortName startupConfigShortName;
    cfgldr::IConfigLoaderDriver::Limits limits;
    
    mockEcuCfgUtils.rootNode = &dataNode;

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getStartupConfigLimits_real));

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&startupConfig), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_heapUsage)))
        .WillOnce(::testing::Return(0));

    EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_systemMemoryUsage)))
        .WillOnce(::testing::Return(2));

    ASSERT_ERR(mockEcuCfgUtils.getStartupConfigLimits(processShortName, startupConfigShortName, limits));
}

TEST_F(T_ECUCFGUTILS, getStartupConfigLimitsStartupConfigSysMemLimitNullPtr)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_IDataNode> startupConfig;
    ::testing::NiceMock<Mock_IDataNode> limitNode;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::ShortName processShortName;
    cfgldr::EcuCfgUtils::ShortName startupConfigShortName;
    cfgldr::IConfigLoaderDriver::Limits limits;
    
    mockEcuCfgUtils.rootNode = &dataNode;

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getStartupConfigLimits_real));

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&startupConfig), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_heapUsage)))
        .WillOnce(::testing::Return(0));

    EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_systemMemoryUsage)))
        .WillOnce(::testing::Return(1));

    EXPECT_CALL(startupConfig, getContainerChildNode(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_systemMemoryUsage), ::testing::Matcher<int>(0)))
        .WillOnce(::testing::Return(nullptr));

    ASSERT_OK(mockEcuCfgUtils.getStartupConfigLimits(processShortName, startupConfigShortName, limits));
}

TEST_F(T_ECUCFGUTILS, getStartupConfigLimitsStartupConfigSysMemLimitInvalid)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_IDataNode> startupConfig;
    ::testing::NiceMock<Mock_IDataNode> limitNode;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    cfgldr::EcuCfgUtils::ShortName processShortName;
    cfgldr::EcuCfgUtils::ShortName startupConfigShortName;
    cfgldr::IConfigLoaderDriver::Limits limits;
    
    mockEcuCfgUtils.rootNode = &dataNode;

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getStartupConfigLimits_real));

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&startupConfig), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_heapUsage)))
        .WillOnce(::testing::Return(0));

    EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_systemMemoryUsage)))
        .WillOnce(::testing::Return(1));

    EXPECT_CALL(startupConfig, getContainerChildNode(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_systemMemoryUsage), ::testing::Matcher<int>(0)))
        .WillOnce(::testing::Return(&limitNode));

    EXPECT_CALL(limitNode, getAttributeIntValue(::testing::Eq(EXM_constexpr::A_ProcessStartupConfigSysMemUsage_memoryConsumption)))
        .WillOnce(::testing::Return(-1));

    ASSERT_OK(mockEcuCfgUtils.getStartupConfigLimits(processShortName, startupConfigShortName, limits));
}

TEST_F(T_ECUCFGUTILS, getStartupConfigLimitsStartupConfigStackLimitInvalid)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_IDataNode> startupConfig;
    ::testing::NiceMock<Mock_IDataNode> limitNode;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    ::testing::NiceMock<Mock_EcuCfgUtils> dataNodeAttribute;
    cfgldr::EcuCfgUtils::ShortName processShortName;
    cfgldr::EcuCfgUtils::ShortName startupConfigShortName;
    cfgldr::IConfigLoaderDriver::Limits limits;
    
    mockEcuCfgUtils.rootNode = &dataNode;

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getStartupConfigLimits_real));

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&startupConfig), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_heapUsage)))
        .WillOnce(::testing::Return(0));

    EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_systemMemoryUsage)))
        .WillOnce(::testing::Return(0));

    // EXPECT_CALL(startupConfig, getAssociationTargetNode(::testing::Matcher<int>(0)))
    //     .WillOnce(::testing::Return(&dataNodeAttribute));

    // EXPECT_CALL(dataNodeAttribute, getAttributeIntValue(::testing::Eq(EXM_constexpr::A_ResourceGroup_memUsage)))
    //     .WillOnce(::testing::Return(-1));

    ASSERT_OK(mockEcuCfgUtils.getStartupConfigLimits(processShortName, startupConfigShortName, limits));
}

TEST_F(T_ECUCFGUTILS, getStartupConfigLimitsStartupConfigStackLimitNullPtr)
{
    ::testing::NiceMock<Mock_IDataNode> dataNode;
    ::testing::NiceMock<Mock_IDataNode> startupConfig;
    ::testing::NiceMock<Mock_IDataNode> limitNode;
    ::testing::NiceMock<Mock_EcuCfgUtils> mockEcuCfgUtils;
    ::testing::NiceMock<Mock_EcuCfgUtils> dataNodeAttribute;
    cfgldr::EcuCfgUtils::ShortName processShortName;
    cfgldr::EcuCfgUtils::ShortName startupConfigShortName;
    cfgldr::IConfigLoaderDriver::Limits limits;
    
    mockEcuCfgUtils.rootNode = &dataNode;

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Invoke(&mockEcuCfgUtils, &Mock_EcuCfgUtils::getStartupConfigLimits_real));

    EXPECT_CALL(mockEcuCfgUtils, getStartupConfigNodeFromShortnames(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(&startupConfig), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_heapUsage)))
        .WillOnce(::testing::Return(0));

    EXPECT_CALL(startupConfig, containerChildCount(::testing::Eq(EXM_constexpr::C_ProcessStartupConfig_systemMemoryUsage)))
        .WillOnce(::testing::Return(0));

    // EXPECT_CALL(startupConfig, getAssociationTargetNode(::testing::Matcher<int>(0)))
    //     .WillOnce(::testing::Return(nullptr));

    ASSERT_OK(mockEcuCfgUtils.getStartupConfigLimits(processShortName, startupConfigShortName, limits));
}

} // namespace testing
} // namespace exm
