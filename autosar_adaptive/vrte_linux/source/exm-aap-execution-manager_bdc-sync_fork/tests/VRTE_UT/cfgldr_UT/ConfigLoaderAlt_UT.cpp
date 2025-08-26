//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief
 *  \copyright Robert Bosch GmbH  2018
 *  \author    Christopher Serr
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */

#define private public
#define protected public

#include "ldr/LoaderConfig.hpp"
// SW under test
#include "cfgldr/ConfigLoader.hpp"
#if (EXM_CONFIG_TYPE_ECUCFG)
    #include "cfgldr/EcuCfgUtils.hpp"
#else
    #include "cfgldr/FlatCfgUtils.hpp"
#endif
#undef private
#undef protected

#include "mocks/Mock_ManifestFrontEnd.hpp"
#include "mocks/Mock_InstanceIf.hpp"
#include "mocks/Mock_IProcessDataBaseProvider.hpp"

#include "mocks/Mock_IConfigLoaderDriver.hpp"
#include "mocks/Mock_IFunctionDependencies.hpp"

#include <sched.h>
#include "gtest/gtest.h"

#include <memory>
#include <string>
#include <vector>
#include <sstream>
#include <streambuf>

#define ASSERT_OK(x) ASSERT_EQ((x), StdReturnType::OK)
#define ASSERT_ERR(x) ASSERT_NE((x), StdReturnType::OK)

MATCHER_P2(ProcessLimitEq, type, value, "") {return (arg.GetLimitType() == type) && (arg.GetLimitValue() == value);}

namespace exm
{
namespace testing
{
/// @brief Fixture for ConfigLoader testing - functionality previously covered by arxml based testing
/// @page ConfigLoaderAlt_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ConfigLoaderAlt_UT
///      :id: TS_UT_ConfigLoaderAlt
///      :status: accepted
///      :tests: SC_EXM_CFGLDR
///
///      **Test Scope**
///
///          This unit test case is to verify the additional functionalities of cfgldr::ConfigLoader class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for cfgldr::ConfigLoader class.
///
///      **Test cases**
///
///      .. doxygenpage:: ConfigLoaderAlt_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ConfigLoaderAlt_UT
class ConfigLoaderAlt_UT : public ::testing::Test
{
public:
    ConfigLoaderAlt_UT()
    #if (EXM_CONFIG_TYPE_ECUCFG)
        : mfe(), ecucfgutils(), config_loader(mfe, ecucfgutils) {}
    #else
        : mfe(), flatcfgutils(), config_loader(mfe, flatcfgutils, m_pdbp) {}
    #endif

    virtual ~ConfigLoaderAlt_UT() {}
    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body
     * execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        // Default value
        Process_1_A.instance.instattr.set_sched(SCHED_RR, 1);
        Process_1_B.instance.instattr.set_sched(SCHED_RR, 1);
        Process_1_C.instance.instattr.set_sched(SCHED_RR, 1);
        Process_1_D.instance.instattr.set_sched(SCHED_RR, 1);
        Process_2.instance.instattr.set_sched(SCHED_RR, 1);
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body
     *  execution
     *
     *  \return void
     */
    virtual void TearDown()
    {
    }

    // ::testing::NiceMock<Mock_ManifestFrontEnd> mfe;
    // #if (EXM_CONFIG_TYPE_ECUCFG)
    //     cfgldr::EcuCfgUtils ecucfgutils;
    // #else
    //     cfgldr::FlatCfgUtils flatcfgutils;
    // #endif
    Mock_IFunctionDependencies mfe;
    Mock_IConfigLoaderDriver flatcfgutils;
    pdbp::ProcessDataBaseProvider m_pdbp;
    cfgldr::ConfigLoader config_loader;

    struct FuncGrpState
    {
        std::string name;
        uint32_t id;
    };

    typedef std::vector<FuncGrpState> FuncGrpStates;

    struct FuncGrp
    {
        std::string name;
        uint32_t id;
        FuncGrpStates states;
    };

    typedef std::vector<FuncGrp> FuncGrps;

    struct Dependency
    {
        ldr::Dependency::Type type;
        Mock_InstanceIf* instance;
    };

    struct Process2Sate
    {
        uint32_t fg, state;
    };

    struct ProcessLimit
    {
        utils::ProcessLimit::LimitType type;
        uint32_t value;
    };

    struct Process
    {
        std::string name;
        std::string path;
        uint32_t id, uid, gid;
        std::string secPolTypeName;
        std::vector<ProcessLimit> plimits;
        uint32_t prio, policy;
        bool isReporting, isOneShot;
        uint32_t enterTimeout, exitTimeout;
        std::string exeVersion;
        bool phm, stm;
        #if (EXM_CONFIG_TYPE_ECUCFG)
        bool ecucfgutils;
        #else
        bool flatcfgutils;
        #endif
        std::vector<Dependency> dependencies;
        std::vector<Process2Sate> states;
        std::vector<std::string> args, envvars;
        bool terminationBehavior;
        ::testing::NiceMock<Mock_InstanceIf> instance;
    };

    void CheckProcess(Process& process)
    {
        ASSERT_EQ(process.instance.arguments.get_argc(), process.args.size()) << process.name << std::endl;
        ASSERT_EQ(process.instance.envars.get_envcount(), process.envvars.size()) << process.name << std::endl;

        int i = 0;
        for (auto& arg : process.args)
        {
            ASSERT_STREQ(process.instance.arguments.get_arg(i), arg.c_str()) << process.name << std::endl;
            i++;
        }

        i = 0;
        for (auto& var : process.envvars)
        {
            ASSERT_STREQ(process.instance.envars.get_env(i), var.c_str()) << process.name << std::endl;
            i++;
        }

        utils::SchedulingParameters sched;
        process.instance.instattr.get_SchedulingParameters(sched);
        printf("process policy: %d, sched.policy:%d", sched.Get_SchedulingPolicy(), process.policy);
        ASSERT_EQ(sched.Get_SchedulingPolicy(), process.policy) << process.name << std::endl;
        ASSERT_EQ(sched.Get_SchedulingPriority()->sched_priority, process.prio) << process.name << std::endl;
    }

    void ExpectProcess(Process& process)
    {
        EXPECT_CALL(mfe, getNewInstance(::testing::StrEq(process.name), ::testing::StrEq(process.path)))
            .Times(1)
            .WillRepeatedly(::testing::Return(&process.instance));

        EXPECT_CALL(mfe, GetAppInstanceByName(::testing::StrEq(process.name)))
            .WillOnce(::testing::Return(nullptr))
            .WillRepeatedly(::testing::Return(&process.instance));

        EXPECT_CALL(mfe, registerInstance(::testing::Eq(&process.instance)))
            .Times(1)
            .WillRepeatedly(::testing::Return(0));

        EXPECT_CALL(process.instance, setCredentials(::testing::Eq(process.uid), ::testing::Eq(process.gid)))
            .Times(1);

        if (!process.secPolTypeName.empty())
        {
            EXPECT_CALL(process.instance, set_qnx_secpol_type(::testing::Eq(process.secPolTypeName)))
                .Times(1);
        }

        EXPECT_CALL(process.instance, reportsProcessState(::testing::Eq(process.isReporting)))
            .Times(1);
        EXPECT_CALL(process.instance, setTimeout(::testing::Eq(process.enterTimeout), ::testing::Eq(process.exitTimeout)))
            .Times(1);

        EXPECT_CALL(process.instance, setRoleAsEarlyProcess())
            .Times(0);

        EXPECT_CALL(process.instance, setRoleAsSM())
            .Times(process.stm);

// This is from old code where the API was different
#if 0
        #if (EXM_CONFIG_TYPE_ECUCFG)
        EXPECT_CALL(process.instance, setRoleAsECUCFG())
            .Times(process.ecucfg);
        #else
        EXPECT_CALL(process.instance, setRoleAsFLATCFG())
            .Times(process.flatcfg);
        #endif
#endif

        EXPECT_CALL(process.instance, setOneShot())
            .Times(process.isOneShot);

        for (auto& dependency : process.dependencies)
        {
            EXPECT_CALL(process.instance, does_dependency_exist(::testing::Eq(dependency.instance)))
                .WillRepeatedly(::testing::Return(false));

            EXPECT_CALL(process.instance, add_dependency(::testing::Eq(dependency.instance), ::testing::Eq(dependency.type)))
                .Times(1);
        }

            for (auto& limit : process.plimits)
            {
                const utils::ProcessLimit plimit(limit.type,limit.value);
                EXPECT_CALL(process.instance, SetProcessLimit(ProcessLimitEq(limit.type,limit.value)))
                    .Times(1);
            }

        for (auto& state : process.states)
        {
            FuncGroupId fgId = static_cast<FuncGroupId>(state.fg);
            FuncGroupStateId stateId = static_cast<FuncGroupStateId>(state.state);
            EXPECT_CALL(process.instance, AddToFunctionGroupState(::testing::Eq(fgId), ::testing::Eq(stateId)))
                .Times(1);
        }
    }

    void ExpectFG(FuncGrps& funcGrps)
    {
        for (auto& fg : funcGrps)
        {
            const FuncGroupId fg_id = static_cast<FuncGroupId>(fg.id);
            EXPECT_CALL(mfe, FuncGroup_GetOrCreate(::testing::StrEq(fg.name)))
                .Times(1)
                .WillRepeatedly(::testing::Return(fg_id));

            ON_CALL(mfe, GetFuncGroupId(::testing::StrEq(fg.name)))
                .WillByDefault(::testing::Return(fg_id));

            for (auto& state : fg.states)
            {
                const FuncGroupStateId state_id = static_cast<FuncGroupStateId>(state.id);
                EXPECT_CALL(mfe, FuncGroupState_GetOrCreate(::testing::StrEq(state.name), ::testing::Eq(fg_id)))
                    .Times(1)
                    .WillRepeatedly(::testing::Return(state_id));

                ON_CALL(mfe, GetFuncGroupStateId(fg_id, ::testing::StrEq(state.name)))
                    .WillByDefault(::testing::Return(state_id));
            }
        }
    }

    FuncGrpState MachineStateStartup = { "Startup", 2000 };
    FuncGrpState MachineStateRestart = { "Restart", 2001 };
    FuncGrpState MachineStateShutdown = { "Shutdown", 2002 };
    FuncGrpState MachineStateOff = { "Off", 2003 };
    FuncGrp MachineState = { "MachineState", 1000, { MachineStateOff, MachineStateStartup, MachineStateRestart, MachineStateShutdown } };

    FuncGrpState SomeFGOff = { "Off", 3002 };
    FuncGrpState SomeFGState1 = { "SomeFG_State1", 3000 };
    FuncGrpState SomeFGState2 = { "SomeFG_State2", 3001 };
    FuncGrp SomeFG = { "SomeFG", 1001, { SomeFGState1, SomeFGState2, SomeFGOff } };

    FuncGrps FGs = { MachineState, SomeFG };

    Process Process_2 = { // name, path
                          "Process_2", "/path/to/Executable_2",
                          // id, uid, gid
                          10003, 1234, 5678,
                          // SecPol Type Name
                          "",
                          // plimits
                          {{utils::ProcessLimit::LimitType::HEAP, 234567}, {utils::ProcessLimit::LimitType::ADDRESSSPACE, 123456}},
                          // prio, policy
                          5, SCHED_RR,
                          // isReporting, isOneShot
                          false, true,
                          // enter, exit timeouts
                          123, 567,
                          // executable version
                          "",
                          // phm, stm, ecu/flatcfg
                          true, false, false,
                          // dependencies
                          {},
                          // states
                          { { MachineState.id, MachineStateStartup.id } },
                          // args
                          {},
                          // env vars
                          {"Empty_var="},
                          // terminationBehavior - seemingly unset when added to the struct?!
                          false,
                          // instance (mocked)
                          {}
                        };
    Process Process_1_D = { // name, path
                            "Process_1_D", "/path/to/Executable_1",
                            // id, uid, gid
                            10002, 3, 3,
                            // SecPol Type Name
                            "",
                            // plimits
                            {},
                            // prio, policy
                            30, SCHED_RR,
                            // isReporting, isOneShot
                            true, false,
                            // enter, exit timeouts
                            3, 4,
                            // executable version
                            "14.32.266.23253",
                            // phm, stm, ecu/flatcfg
                            false, false, false,
                            // dependencies
                            {},
                            // states
                            { { SomeFG.id, SomeFGState1.id }, { SomeFG.id, SomeFGState2.id } },
                            // args
                            {},
                            // env vars
                            {},
                            // terminationBehavior - seemingly unset when added to the struct?!
                            false,
                            // instance (mocked)
                            {}
                          };
    Process Process_1_C = {
                            "Process_1_C", "/path/to/Executable_1",
                            10002, 3, 3,
                            "",
                            {},
                            1, SCHED_RR,
                            true, false,
                            ldr::DEFAULT_PROCESS_ENTER_TIMEOUT_MS, 2,
                            "14.32.266.23253",
                            false, false, false,
                            {},
                            { { SomeFG.id, SomeFGState1.id } },
                            {},
                            { "KEY=value" },
                            // terminationBehavior - seemingly unset when added to the struct?!
                            false,
                            {}
                          };
    Process Process_1_B = {
                            "Process_1_B", "/path/to/Executable_1",
                            10001, 0, 0,
                            "",
                            {{utils::ProcessLimit::LimitType::HEAP, 0}, {utils::ProcessLimit::LimitType::ADDRESSSPACE, 0}},
                            1, SCHED_RR,
                            true, true,
                            1, ldr::DEFAULT_PROCESS_EXIT_TIMEOUT_MS,
                            "14.32.266.23253",
                            false, false, false,
                            { { ldr::Dependency::Type::RUNNING, &Process_1_C.instance }, { ldr::Dependency::Type::RUNNING, &Process_2.instance } },
                            { { SomeFG.id, SomeFGState2.id } },
                            {},
                            { "A=1", "B=2", "C=3" },
                            // terminationBehavior - seemingly unset when added to the struct?!
                            false,
                            {}
                          };
    Process Process_1_A = {
                            "Process_1_A", "/path/to/Executable_1",
                            10000, 1, 1,
                            "Process_1_A_t",
                            {},
                            31, SCHED_RR,
                            true, false,
                            0, 0,
                            "14.32.266.23253",
                            false, false, false,
                            { { ldr::Dependency::Type::TERMINATED, &Process_1_B.instance } },
                            { { SomeFG.id, SomeFGState1.id } },
                            //{ "-x", "-y", " some \" value ", "a\"b" }, //to be fixed in parseAndSplitARguments()
                            { "-x", "-y", "some", "\\value", "a\\b", "\"c\"" }, //to be fixed by STUDIO team
                            { "A=1", "B=2" },
                            // terminationBehavior - seemingly unset when added to the struct?!
                            false,
                            {}
                          };
};

// ============ Configure everything ==================

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the most basic call to Configure which does no real work.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, DoNothing)
{
    EXPECT_CALL(flatcfgutils, isOperational())
                .WillOnce(::testing::Return(false));

    ASSERT_OK(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the Configure method that exercises the basic code path.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, Configure_Basic)
{
    uint32_t fgIdListSize = 1;
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName;
    shortName.TrySetNonEmptyStr("NAME1");
    utils::vector<exm::cfgldr::IConfigLoaderDriver::ShortName,
        exm::cfgldr::IConfigLoaderDriver::SHORTNAME_LIST_MAX_SIZE> shortNames;
    shortNames.Push_back(shortName);
    ldr::Instance ldrInstance;
    AppInstIds appList;
    appList.Push_back(AppInstId::FIRST_VALID_ID);

    EXPECT_CALL(flatcfgutils, isOperational())
        .WillOnce(::testing::Return(true));

    EXPECT_CALL(flatcfgutils, getModeGroupShortnames(::testing::_))
        .WillOnce(::testing::DoAll(
            ::testing::SetArgReferee<0>(shortNames),
            ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetListOfFuncGroupIds(::testing::_, ::testing::_, utils::MAX_FUNC_GROUP))
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgPointee<1>(fgIdListSize),
            ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, FuncGroupState_GetOrCreate(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));

    EXPECT_CALL(mfe, GetFuncGroup(::testing::_, ::testing::_))
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgReferee<1>(shortName),
            ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getModeDeclarationArPath(::testing::_, ::testing::_, ::testing::_))
        .WillRepeatedly(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(flatcfgutils, getProcessShortnames(::testing::_))
        .WillOnce(::testing::DoAll(
            ::testing::SetArgReferee<0>(shortNames),
            ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, FuncGroup_GetOrCreate(::testing::_))
        .WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));

    EXPECT_CALL(flatcfgutils, getModeDeclarationsOfModeGroup(::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(
            ::testing::SetArgReferee<1>(shortNames),
            ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetListOfFuncGroupStateIds(::testing::_, ::testing::_,  ::testing::_, utils::MAX_FUNC_GROUP_STATE_PER_FG))
        .WillOnce(::testing::DoAll(
            ::testing::SetArgPointee<2>(fgIdListSize),
            ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(mfe, GetFullListOfApps(::testing::_))
        .WillOnce(::testing::DoAll(
            ::testing::SetArgReferee<0>(appList),
            ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetAppInstanceById(::testing::_))
        .WillOnce(::testing::Return(&ldrInstance));

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_))
        .WillOnce(::testing::Return(&ldrInstance));

    ASSERT_OK(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Configure when ConfigureFuncGroups fails.**
///
/// @endverbatim
/// @}
// One of either of the tests "Configure_FailFuncGroups" and/or
// "Configure_FailProcesses" causes a SEGFAULT on QNX.
// Both tests work fine on Linux, but on the pipeline there is a problem.
// The QNX debug environment is not working in my VM so I cannot debug it.
// When someone has a working QNX debug environment, please debug it... ;-)
// TEST_F(ConfigLoaderAlt_UT, Configure_FailFuncGroups)
// {
//     EXPECT_CALL(flatcfgutils, isOperational())
//         .WillOnce(::testing::Return(true));
//     EXPECT_CALL(flatcfgutils, getModeGroupShortnames(::testing::_))
//         .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

//     ASSERT_ERR(config_loader.Configure());
// }

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Configure when ConfigureProcesses fails.**
///
/// @endverbatim
/// @}
// One of either of the tests "Configure_FailFuncGroups" and/or
// "Configure_FailProcesses" causes a SEGFAULT on QNX.
// Both tests work fine on Linux, but on the pipeline there is a problem.
// The QNX debug environment is not working in my VM so I cannot debug it.
// When someone has a working QNX debug environment, please debug it... ;-)
// TEST_F(ConfigLoaderAlt_UT, Configure_FailProcesses)
// {
//     EXPECT_CALL(flatcfgutils, isOperational())
//         .WillOnce(::testing::Return(true));
//     EXPECT_CALL(flatcfgutils, getProcessShortnames(::testing::_))
//         .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

//     ASSERT_ERR(config_loader.Configure());
// }

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for CreateProcess where the instance and startup names are both empty.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, CreateProcess_nullInstance_startupNamesEmpty)
{
    exm::cfgldr::IConfigLoaderDriver::ShortName processName;
    processName.TrySetNonEmptyStr("Process1");
    bool needsConfiguring = false;
    ldr::Instance ldrInstance;

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_))
        .WillOnce(::testing::Return(nullptr));

    EXPECT_CALL(flatcfgutils, getProcessConfig(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::OK));

    ASSERT_OK(config_loader.CreateProcess(processName, needsConfiguring));
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for CreateProcess where the startup names collection is populated.
/// There are two passes through the code, to exercise different paths.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, CreateProcess_startupNamesPopulated)
{
    exm::cfgldr::IConfigLoaderDriver::ShortName processNameNull;
    processNameNull.TrySetNonEmptyStr("");
    exm::cfgldr::IConfigLoaderDriver::ShortName processNameValid;
    processNameValid.TrySetNonEmptyStr("ProcessValid");
    ldr::Instance ldrInstance;
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName;
    exm::cfgldr::IConfigLoaderDriver::ShortNames startupNames;
    shortName.TrySetNonEmptyStr("Name3");
    startupNames.Push_back(shortName);
    bool needsConfiguring = true;
    AppInstIds appList;
    appList.Push_back(AppInstId::FIRST_VALID_ID);
    exm::cfgldr::ProcessConfig configObj;
    configObj.reportsProcessState = true;
    configObj.isOneShot = false;

    // This test calls CreateProcess 2 times (to avoid duplicating unit test code).
    // The first time the getNewInstance() call returns nullptr and the second time a real pointer.
    // Consequently, some calls are expected 2 times.

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_))
        .Times(2)
        .WillRepeatedly(::testing::Return(nullptr));

    EXPECT_CALL(flatcfgutils, getProcessConfig(::testing::_, ::testing::_))
        .Times(2)
        .WillRepeatedly(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
        .Times(2)
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgReferee<1>(startupNames),
            ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigTerminationBehavior(::testing::_, ::testing::_, ::testing::_))
        .Times(2)
        .WillRepeatedly(::testing::DoAll(
            ::testing::SetArgReferee<2>(configObj),
            ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, getNewInstance(processNameNull.AsStr(), ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(nullptr));

    EXPECT_CALL(mfe, getNewInstance(processNameValid.AsStr(), ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(&ldrInstance));

    EXPECT_CALL(flatcfgutils, getProcessArPath(::testing::_, ::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(mfe, GetAppIDByName(::testing::_))
        .Times(1)
        .WillRepeatedly(::testing::Return(AppInstId::FIRST_VALID_ID));

    // See the comment above - there are two scenarios being tested here
    ASSERT_ERR(config_loader.CreateProcess(processNameNull, needsConfiguring));
    ASSERT_OK(config_loader.CreateProcess(processNameValid, needsConfiguring));
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for CreateProcess where the instance is valid.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, CreateProcess_validInstance)
{
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName;
    exm::cfgldr::IConfigLoaderDriver::ShortNames startupNames;
    shortName.TrySetNonEmptyStr("Name3");
    startupNames.Push_back(shortName);
    bool needsConfiguring = true;
    ldr::Instance ldrInstance;
    AppInstIds appList;
    appList.Push_back(AppInstId::FIRST_VALID_ID);

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_))
        .WillOnce(::testing::Return(&ldrInstance));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(
            ::testing::SetArgReferee<1>(startupNames),
            ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigModeDependencies(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::OK));

    ASSERT_OK(config_loader.CreateProcess(shortName, needsConfiguring));
    ASSERT_FALSE(needsConfiguring);
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for CreateProcessExecutionError where the execution error is raised.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, CreateProcessExecutionError_ExecutionErrorRaised)
{
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName1, shortName2;
    shortName1.TrySetNonEmptyStr("Name1");
    shortName2.TrySetNonEmptyStr("Name2");
    Mock_InstanceIf mockInstance;
    uint32_t exError = 1;

    EXPECT_CALL(flatcfgutils, getStartupConfigExecutionError(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(
            ::testing::SetArgReferee<2>(exError),
            ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mockInstance, SetProcessExecutionError(exError))
        .WillOnce(::testing::Return(StdReturnType::OK));

    ASSERT_OK(config_loader.ConfigureProcessExecutionError(mockInstance, shortName1, shortName2));
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ConfigureProcessStartup where the instance is a nullptr.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, ConfigureProcessStartup_nullptrInstance)
{
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName1;
    shortName1.TrySetNonEmptyStr("Name1");

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_))
        .WillOnce(::testing::Return(nullptr));

    ASSERT_ERR(config_loader.ConfigureProcessStartup(shortName1));
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ConfigureProcessTimeouts where the timeout values are non-zero.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, ConfigureProcessTimeouts_nonZeroTimeouts)
{
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName1;
    shortName1.TrySetNonEmptyStr("Name1");
    Mock_InstanceIf mockInstance;
    const uint32_t enterTO = 123, exitTO = 456;
    exm::cfgldr::Timeout timeouts;
    timeouts.enterTimeoutMs = enterTO;
    timeouts.exitTimeoutMs = exitTO;

    EXPECT_CALL(flatcfgutils, getStartupConfigTimeouts(::testing::_, ::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(
            ::testing::SetArgReferee<2>(timeouts),
            ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mockInstance, setTimeout(enterTO, exitTO));

    ASSERT_OK(config_loader.ConfigureProcessTimeouts(mockInstance, shortName1, shortName1));
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for IsStateNameInConfigurationFuncGroup where the entry is found in the list.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, IsStateNameInGroup_validList)
{
    exm::cfgldr::IConfigLoaderDriver::ShortName irrelevantName;
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName;
    exm::cfgldr::IConfigLoaderDriver::ShortNames shortNames;
    irrelevantName.TrySetNonEmptyStr("Irrelevant");
    shortName.TrySetNonEmptyStr("Name4");
    shortNames.Push_back(shortName);
    bool found = false;

    EXPECT_CALL(flatcfgutils, getModeDeclarationsOfModeGroup(::testing::_, ::testing::_))
        .WillOnce(::testing::DoAll(
            ::testing::SetArgReferee<1>(shortNames),
            ::testing::Return(StdReturnType::OK)));

    ASSERT_EQ(StdReturnType::OK,
        config_loader.IsStateNameInConfigurationFuncGroup(shortName, irrelevantName, &found));
    ASSERT_TRUE(found);
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for RemoveSurplusStates where the list is populated.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, RemoveSurplusStates_Basic)
{
    uint32_t fgIdListSize = 1;

    EXPECT_CALL(mfe, GetListOfFuncGroupIds(::testing::_, ::testing::_, utils::MAX_FUNC_GROUP))
                .WillOnce(::testing::DoAll(
                ::testing::SetArgPointee<1>(fgIdListSize),
                ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetFuncGroup(::testing::_, ::testing::_))
                .WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(mfe, GetListOfFuncGroupStateIds(::testing::_, ::testing::_,  ::testing::_, utils::MAX_FUNC_GROUP_STATE_PER_FG))
                .WillOnce(::testing::DoAll(
                ::testing::SetArgPointee<2>(fgIdListSize),
                ::testing::Return(StdReturnType::OK)));

    ASSERT_OK(config_loader.RemoveSurplusStates());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test to check arxml config.**
///
/// @endverbatim
/// @}
// TEST_F(ConfigLoaderAlt_UT, CheckConfig)
// {
//     ExpectFG(FGs);
//     ExpectProcess(Process_1_A);
//     ExpectProcess(Process_1_B);
//     ExpectProcess(Process_1_C);
//     ExpectProcess(Process_1_D);
//     ExpectProcess(Process_2);

//     EXPECT_CALL(flatcfgutils, isOperational())
//         .Times(1)
//         .WillRepeatedly(::testing::Return(true));

//     ASSERT_OK(config_loader.Configure());

//     CheckProcess(Process_1_A);
//     CheckProcess(Process_1_B);
//     CheckProcess(Process_1_C);
//     CheckProcess(Process_1_D);
//     CheckProcess(Process_2);
// }

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test that Configure fails due to nullptr app instance**
///
/// @endverbatim
/// @}
// TEST_F(ConfigLoaderAlt_UT, ConfigureProcessStartupFails)
// {
//     EXPECT_CALL(flatcfgutils, isOperational())
//         .Times(1)
//         .WillRepeatedly(::testing::Return(true));

//     EXPECT_CALL(mfe, getNewInstance(::testing::_, ::testing::_))
//         .WillRepeatedly(::testing::Return(&Process_1_A.instance));

//     EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_))
//         .WillRepeatedly(::testing::Return(nullptr));

//     ASSERT_ERR(config_loader.Configure());
// }

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test that Configure fails due to FuncGroup_GetOrCreate returning error**
///
/// @endverbatim
/// @}
// TEST_F(ConfigLoaderAlt_UT, FuncGroupGetOrCreateFails)
// {
//     EXPECT_CALL(flatcfgutils, isOperational())
//         .Times(1)
//         .WillRepeatedly(::testing::Return(true));

//     EXPECT_CALL(mfe, FuncGroup_GetOrCreate(::testing::_))
//         .Times(1)
//         .WillRepeatedly(::testing::Return(FuncGroupId::INVALID));

//     ASSERT_ERR(config_loader.Configure());
// }

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test that Configure fails due to FuncGroupState_GetOrCreate returning error**
///
/// @endverbatim
/// @}
// TEST_F(ConfigLoaderAlt_UT, FuncGroupStateGetOrCreateFails)
// {
//     EXPECT_CALL(flatcfgutils, isOperational())
//         .Times(1)
//         .WillRepeatedly(::testing::Return(true));

//     EXPECT_CALL(mfe, FuncGroupState_GetOrCreate(::testing::_, ::testing::_))
//         .Times(1)
//         .WillRepeatedly(::testing::Return(FuncGroupStateId::INVALID));

//     ASSERT_ERR(config_loader.Configure());
// }

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test that Configure fails due to getNewInstance returning nullptr**
///
/// @endverbatim
/// @}
// TEST_F(ConfigLoaderAlt_UT, getNewInstanceFails)
// {
//     ExpectFG(FGs);

//     EXPECT_CALL(flatcfgutils, isOperational())
//         .Times(1)
//         .WillRepeatedly(::testing::Return(true));

//     EXPECT_CALL(mfe, getNewInstance(::testing::_, ::testing::_))
//         .Times(1)
//         .WillRepeatedly(::testing::Return(nullptr));

//     ASSERT_ERR(config_loader.Configure());
// }

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test that Configure fails due to processes already being installed**
///
/// @endverbatim
/// @}
// TEST_F(ConfigLoaderAlt_UT, allProcessesAlreadyInstalled)
// {
//     EXPECT_CALL(flatcfgutils, isOperational())
//         .Times(1)
//         .WillRepeatedly(::testing::Return(true));

//     ExpectFG(FGs);

//     ON_CALL(mfe, GetAppInstanceByName(::testing::_))
//         .WillByDefault(::testing::Return(&Process_2.instance));

//     ASSERT_OK(config_loader.Configure());
// }

} // namespace testing
} // namespace exm
