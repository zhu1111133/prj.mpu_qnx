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
/// @file      ConfigLoaderAlt_UT.cpp
/// @brief     Unit tests for the ConfigLoader class
/// @author    Christopher Serr
//====================================================================================

#define private public
#define protected public

#include "ldr/LoaderConfig.hpp"
// SW under test
#include "cfgldr/ConfigLoader.hpp"
#include "cfgldr/FlatCfgUtils.hpp"
#include "utils/DaemonMemoryPool.hpp"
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

#define ASSERT_OK(x)  ASSERT_EQ((x), StdReturnType::OK)
#define ASSERT_ERR(x) ASSERT_NE((x), StdReturnType::OK)

MATCHER_P2(ProcessLimitEq, type, value, "")
{
    return (arg.GetLimitType() == type) && (arg.GetLimitValue() == value);
}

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
///         This unit test case is to verify the additional functionalities of cfgldr::ConfigLoader class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for cfgldr::ConfigLoader class.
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
///      .. doxygenpage:: ConfigLoaderAlt_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ConfigLoaderAlt_UT
class ConfigLoaderAlt_UT : public ::testing::Test
{
public:
    ConfigLoaderAlt_UT() : mfe(), flatcfgutils(), config_loader(mfe, flatcfgutils, m_pdbp) {}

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
        shortNames.clear();
        arPathFGs.clear();
        arPathFGSs.clear();
        deps.clear();
        deps2.clear();
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body
     *  execution
     *
     *  \return void
     */
    virtual void TearDown() {}

    /*! \brief  Sets up the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::SetUpTestCase() before running the first
     * test in test case Foo.  Hence a sub-class can define its own
     * SetUpTestCase() method to shadow the one defined in the super class
     */
    static void SetUpTestCase()
    {
        exm::utils::InitDaemonMemoryPool();
    }

    /*! \brief Tears down the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::TearDownTestCase() after running the last
     * test in test case Foo.  Hence a sub-class can define its own
     * TearDownTestCase() method to shadow the one defined in the super class
     */
    static void TearDownTestCase()
    {
        exm::utils::DeInitDaemonMemoryPool();
    }


    Mock_IFunctionDependencies mfe;
    Mock_IConfigLoaderDriver flatcfgutils;
    pdbp::ProcessDataBaseProvider m_pdbp;
    cfgldr::ConfigLoader config_loader;
    Mock_InstanceIf mockInstance;
    utils::vector<exm::cfgldr::IConfigLoaderDriver::ShortName, exm::cfgldr::IConfigLoaderDriver::SHORTNAME_LIST_MAX_SIZE> shortNames;
    exm::cfgldr::IConfigLoaderDriver::AutosarArPath arPathAu1, arPathAu2;
    exm::cfgldr::IConfigLoaderDriver::FGsArPathList arPathFGs;
    exm::cfgldr::IConfigLoaderDriver::FGSsArPathList arPathFGSs;
    exm::cfgldr::IConfigLoaderDriver::FGDependency dep;
    exm::cfgldr::IConfigLoaderDriver::FGDependencies deps;
    exm::cfgldr::IConfigLoaderDriver::FGDependencies deps2;
    exm::cfgldr::ProcessConfig configObj;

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
        bool flatcfgutils;
        std::vector<Dependency> dependencies;
        std::vector<Process2Sate> states;
        std::vector<std::string> args, envvars;
        bool terminationBehavior;
        ::testing::NiceMock<Mock_InstanceIf> instance;
    };

    void CheckProcess(Process& process)
    {
        ASSERT_EQ(process.instance.arguments.get_argc(), process.args.size()) << process.name << std::endl;

        int i = 0;
        for (auto& arg : process.args)
        {
            ASSERT_STREQ(process.instance.arguments.get_arg(i), arg.c_str()) << process.name << std::endl;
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

        EXPECT_CALL(mfe, registerInstance(::testing::Eq(&process.instance))).Times(1).WillRepeatedly(::testing::Return(0));

        EXPECT_CALL(process.instance, setCredentials(::testing::Eq(process.uid), ::testing::Eq(process.gid))).Times(1);

        if (!process.secPolTypeName.empty())
        {
            EXPECT_CALL(process.instance, set_qnx_secpol_type(::testing::Eq(process.secPolTypeName))).Times(1);
        }

        EXPECT_CALL(process.instance, reportsProcessState(::testing::Eq(process.isReporting))).Times(1);
        EXPECT_CALL(process.instance, setTimeout(::testing::Eq(process.enterTimeout), ::testing::Eq(process.exitTimeout))).Times(1);

        EXPECT_CALL(process.instance, setRoleAsEarlyProcess()).Times(0);

        EXPECT_CALL(process.instance, setRoleAsSM()).Times(process.stm);

        EXPECT_CALL(process.instance, setOneShot()).Times(process.isOneShot);

        for (auto& dependency : process.dependencies)
        {
            EXPECT_CALL(process.instance, does_dependency_exist(::testing::Eq(dependency.instance)))
                    .WillRepeatedly(::testing::Return(false));

            EXPECT_CALL(process.instance, add_dependency(::testing::Eq(dependency.instance), ::testing::Eq(dependency.type))).Times(1);
        }

        for (auto& limit : process.plimits)
        {
            const utils::ProcessLimit plimit(limit.type, limit.value);
            EXPECT_CALL(process.instance, SetProcessLimit(ProcessLimitEq(limit.type, limit.value))).Times(1);
        }

        for (auto& state : process.states)
        {
            FuncGroupId fgId = static_cast<FuncGroupId>(state.fg);
            FuncGroupStateId stateId = static_cast<FuncGroupStateId>(state.state);
            EXPECT_CALL(process.instance, AddToFunctionGroupState(::testing::Eq(fgId), ::testing::Eq(stateId))).Times(1);
        }
    }

    void ExpectFG(FuncGrps& funcGrps)
    {
        for (auto& fg : funcGrps)
        {
            const FuncGroupId fg_id = static_cast<FuncGroupId>(fg.id);
            EXPECT_CALL(mfe, FuncGroup_GetOrCreate(::testing::StrEq(fg.name))).Times(1).WillRepeatedly(::testing::Return(fg_id));

            ON_CALL(mfe, GetFuncGroupId(::testing::StrEq(fg.name))).WillByDefault(::testing::Return(fg_id));

            for (auto& state : fg.states)
            {
                const FuncGroupStateId state_id = static_cast<FuncGroupStateId>(state.id);
                EXPECT_CALL(mfe, FuncGroupState_GetOrCreate(::testing::StrEq(state.name), ::testing::Eq(fg_id)))
                        .Times(1)
                        .WillRepeatedly(::testing::Return(state_id));

                ON_CALL(mfe, GetFuncGroupStateId(fg_id, ::testing::StrEq(state.name))).WillByDefault(::testing::Return(state_id));
            }
        }
    }

    FuncGrpState MachineStateStartup = {"Startup", 2000};
    FuncGrpState MachineStateRestart = {"Restart", 2001};
    FuncGrpState MachineStateShutdown = {"Shutdown", 2002};
    FuncGrpState MachineStateOff = {"Off", 2003};
    FuncGrp MachineState = {"MachineState", 1000, {MachineStateOff, MachineStateStartup, MachineStateRestart, MachineStateShutdown}};

    FuncGrpState SomeFGOff = {"Off", 3002};
    FuncGrpState SomeFGState1 = {"SomeFG_State1", 3000};
    FuncGrpState SomeFGState2 = {"SomeFG_State2", 3001};
    FuncGrp SomeFG = {"SomeFG", 1001, {SomeFGState1, SomeFGState2, SomeFGOff}};

    FuncGrps FGs = {MachineState, SomeFG};

    Process Process_2 = {// name, path
                         "Process_2",
                         "/path/to/Executable_2",
                         // id, uid, gid
                         10003,
                         1234,
                         5678,
                         // SecPol Type Name
                         "",
                         // plimits
                         {{utils::ProcessLimit::LimitType::HEAP, 234567}, {utils::ProcessLimit::LimitType::ADDRESSSPACE, 123456}},
                         // prio, policy
                         5,
                         SCHED_RR,
                         // isReporting, isOneShot
                         false,
                         true,
                         // enter, exit timeouts
                         123,
                         567,
                         // executable version
                         "",
                         // phm, stm, ecu/flatcfg
                         true,
                         false,
                         false,
                         // dependencies
                         {},
                         // states
                         {{MachineState.id, MachineStateStartup.id}},
                         // args
                         {},
                         // env vars
                         {"Empty_var="},
                         // terminationBehavior - seemingly unset when added to the struct?!
                         false,
                         // instance (mocked)
                         {}};
    Process Process_1_D = {// name, path
                           "Process_1_D",
                           "/path/to/Executable_1",
                           // id, uid, gid
                           10002,
                           3,
                           3,
                           // SecPol Type Name
                           "",
                           // plimits
                           {},
                           // prio, policy
                           30,
                           SCHED_RR,
                           // isReporting, isOneShot
                           true,
                           false,
                           // enter, exit timeouts
                           3,
                           4,
                           // executable version
                           "14.32.266.23253",
                           // phm, stm, ecu/flatcfg
                           false,
                           false,
                           false,
                           // dependencies
                           {},
                           // states
                           {{SomeFG.id, SomeFGState1.id}, {SomeFG.id, SomeFGState2.id}},
                           // args
                           {},
                           // env vars
                           {},
                           // terminationBehavior - seemingly unset when added to the struct?!
                           false,
                           // instance (mocked)
                           {}};
    Process Process_1_C = {
            "Process_1_C",
            "/path/to/Executable_1",
            10002,
            3,
            3,
            "",
            {},
            1,
            SCHED_RR,
            true,
            false,
            ldr::DEFAULT_PROCESS_ENTER_TIMEOUT_MS,
            2,
            "14.32.266.23253",
            false,
            false,
            false,
            {},
            {{SomeFG.id, SomeFGState1.id}},
            {},
            {"KEY=value"},
            // terminationBehavior - seemingly unset when added to the struct?!
            false,
            {}};
    Process Process_1_B = {
            "Process_1_B",
            "/path/to/Executable_1",
            10001,
            0,
            0,
            "",
            {{utils::ProcessLimit::LimitType::HEAP, 0}, {utils::ProcessLimit::LimitType::ADDRESSSPACE, 0}},
            1,
            SCHED_RR,
            true,
            true,
            1,
            ldr::DEFAULT_PROCESS_EXIT_TIMEOUT_MS,
            "14.32.266.23253",
            false,
            false,
            false,
            {{ldr::Dependency::Type::RUNNING, &Process_1_C.instance}, {ldr::Dependency::Type::RUNNING, &Process_2.instance}},
            {{SomeFG.id, SomeFGState2.id}},
            {},
            {"A=1", "B=2", "C=3"},
            // terminationBehavior - seemingly unset when added to the struct?!
            false,
            {}};
    Process Process_1_A = {
            "Process_1_A",
            "/path/to/Executable_1",
            10000,
            1,
            1,
            "Process_1_A_t",
            {},
            31,
            SCHED_RR,
            true,
            false,
            0,
            0,
            "14.32.266.23253",
            false,
            false,
            false,
            {{ldr::Dependency::Type::TERMINATED, &Process_1_B.instance}},
            {{SomeFG.id, SomeFGState1.id}},
            //{ "-x", "-y", " some \" value ", "a\"b" }, //to be fixed in parseAndSplitARguments()
            {"-x", "-y", "some", "\\value", "a\\b", "\"c\""}, // to be fixed by STUDIO team
            {"A=1", "B=2"},
            // terminationBehavior - seemingly unset when added to the struct?!
            false,
            {}};

    void preparation_ConfigureFuncGroups(
            uint32_t fgIdListSize,
            fga::FuncGroupStateArPath fgStateName,
            FuncGroupStateId fgGroupStateStorageIds,
            StdReturnType stdReturnType)
    {
        EXPECT_CALL(flatcfgutils, isOperational()).WillOnce(::testing::Return(true));

        EXPECT_CALL(flatcfgutils, getModeGroupARPaths(::testing::_))
                .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(arPathFGs), ::testing::Return(StdReturnType::OK)));

        EXPECT_CALL(mfe, GetListOfFuncGroupIds(::testing::_, ::testing::_, utils::MAX_FUNC_GROUP))
                .WillRepeatedly(::testing::DoAll(::testing::SetArgPointee<1>(fgIdListSize), ::testing::Return(StdReturnType::OK)));

        EXPECT_CALL(mfe, FuncGroupState_GetOrCreate(::testing::_, ::testing::_))
                .WillOnce(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));

        if (stdReturnType != StdReturnType::OK)
        {
            EXPECT_CALL(mfe, GetFuncGroup(::testing::_, ::testing::_))
                    .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(arPathAu1), ::testing::Return(StdReturnType::OK)))
                    .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(arPathAu1), ::testing::Return(StdReturnType::OK)))
                    .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(arPathAu1), ::testing::Return(StdReturnType::OK)))
                    .WillOnce(::testing::Return(stdReturnType));
        }
        else
        {
            EXPECT_CALL(mfe, GetFuncGroup(::testing::_, ::testing::_))
                    .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(arPathAu1), ::testing::Return(StdReturnType::OK)));
        }

        EXPECT_CALL(flatcfgutils, getModeDeclarationArPath(::testing::_, ::testing::_, ::testing::_))
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        EXPECT_CALL(mfe, FuncGroup_GetOrCreate(::testing::_)).WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));

        EXPECT_CALL(flatcfgutils, getModeDeclarationsOfModeGroup(::testing::_, ::testing::_))
                .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(arPathFGSs), ::testing::Return(StdReturnType::OK)));

        EXPECT_CALL(mfe, GetListOfFuncGroupStateIds(::testing::_, ::testing::_, ::testing::_, utils::MAX_FUNC_GROUP_STATE_PER_FG))
                .WillOnce(::testing::DoAll(
                        ::testing::SetArgPointee<1>(fgGroupStateStorageIds),
                        ::testing::SetArgPointee<2>(fgIdListSize),
                        ::testing::Return(StdReturnType::OK)));

        EXPECT_CALL(mfe, GetFuncGroupState(::testing::_, ::testing::_, ::testing::_))
                .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<2>(fgStateName), ::testing::Return(StdReturnType::OK)));

        EXPECT_CALL(mfe, UnlinkApplicationsFromState(::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));

        EXPECT_CALL(mfe, FuncGroupState_Remove(::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));
    }

    void preparation_ConfigureProcessStartup(
            uint32_t fgIdListSize,
            fga::FuncGroupStateArPath fgStateName,
            FuncGroupStateId fgGroupStateStorageIds,
            AppInstIds appList,
            ldr::Instance* p_ldrInstance)
    {
        preparation_ConfigureFuncGroups(fgIdListSize, fgStateName, fgGroupStateStorageIds, StdReturnType::OK);

        EXPECT_CALL(flatcfgutils, getProcessShortnames(::testing::_))
                .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(shortNames), ::testing::Return(StdReturnType::OK)));

        EXPECT_CALL(mfe, GetFullListOfApps(::testing::_))
                .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(appList), ::testing::Return(StdReturnType::OK)));

        EXPECT_CALL(mfe, GetAppInstanceById(::testing::_)).WillOnce(::testing::Return(&mockInstance));

        EXPECT_CALL(mfe, unregisterInstance(::testing::_)).WillRepeatedly(::testing::Return(0));

        EXPECT_CALL(flatcfgutils, getProcessConfig(::testing::_, ::testing::_))
                .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(configObj), ::testing::Return(StdReturnType::OK)));

        EXPECT_CALL(flatcfgutils, getStartupConfigTerminationBehavior(::testing::_, ::testing::_, ::testing::_))
                .WillOnce(::testing::Return(StdReturnType::OK));

        EXPECT_CALL(mfe, getNewInstance(::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(p_ldrInstance));
    }

    void preparation_AddFuncGroupStatesToLoader(
            uint32_t fgIdListSize,
            fga::FuncGroupStateArPath fgStateName,
            FuncGroupStateId fgGroupStateStorageIds,
            AppInstIds appList,
            ldr::Instance* p_ldrInstance,
            exm::cfgldr::Timeout timeouts,
            cfgldr::Scheduling scheduling,
            StdReturnType stdReturnType)
    {
        preparation_ConfigureProcessStartup(
                fgIdListSize, fgStateName, fgGroupStateStorageIds, appList, p_ldrInstance);

        EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_))
                .WillOnce(::testing::Return(nullptr))
                .WillOnce(::testing::Return(p_ldrInstance));

        EXPECT_CALL(flatcfgutils, getStartupConfigModeDependencies(::testing::_, ::testing::_, ::testing::_))
                .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(deps), ::testing::Return(StdReturnType::OK)))
                .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR))
                .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(deps), ::testing::Return(stdReturnType)));

        EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
                .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(shortNames), ::testing::Return(StdReturnType::OK)));

        EXPECT_CALL(flatcfgutils, getNumberOfRestartAttempts(::testing::_, ::testing::_))
                .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

        EXPECT_CALL(flatcfgutils, getStartupConfigTimeouts(::testing::_, ::testing::_, ::testing::_))
                .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(timeouts), ::testing::Return(StdReturnType::OK)));

        EXPECT_CALL(flatcfgutils, getStartupConfigEnvVars(::testing::_, ::testing::_, ::testing::_))
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        EXPECT_CALL(flatcfgutils, getStartupConfigOptions(::testing::_, ::testing::_, ::testing::_))
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        EXPECT_CALL(flatcfgutils, getStartupConfigExecutionDependencies(::testing::_, ::testing::_, ::testing::_))
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        EXPECT_CALL(flatcfgutils, getStartupConfigScheduling(::testing::_, ::testing::_, ::testing::_))
                .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<2>(scheduling), ::testing::Return(StdReturnType::OK)));

        EXPECT_CALL(flatcfgutils, getStartupConfigExecutionError(::testing::_, ::testing::_, ::testing::_))
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        EXPECT_CALL(flatcfgutils, getStartupConfigLimits(::testing::_, ::testing::_, ::testing::_))
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        EXPECT_CALL(mfe, registerInstance(::testing::_)).WillOnce(::testing::Return(0));
    }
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
    EXPECT_CALL(flatcfgutils, isOperational()).WillOnce(::testing::Return(false));

    ASSERT_OK(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the Configure method with failed ConfigureFuncGroups.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, Configure_FailedConfigureFuncGroups)
{
    EXPECT_CALL(flatcfgutils, isOperational()).WillOnce(::testing::Return(true));

    EXPECT_CALL(flatcfgutils, getModeGroupARPaths(::testing::_)).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the Configure method with failed ConfigureProcesses.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, Configure_FailedConfigureProcesses)
{
    uint32_t fgIdListSize = 1U;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);

    EXPECT_CALL(flatcfgutils, isOperational()).WillOnce(::testing::Return(true));

    EXPECT_CALL(flatcfgutils, getModeGroupARPaths(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(arPathFGs), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetListOfFuncGroupIds(::testing::_, ::testing::_, utils::MAX_FUNC_GROUP))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgPointee<1>(fgIdListSize), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, FuncGroupState_GetOrCreate(::testing::_, ::testing::_)).WillOnce(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));

    EXPECT_CALL(mfe, GetFuncGroup(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(arPathAu1), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getModeDeclarationArPath(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(flatcfgutils, getProcessShortnames(::testing::_)).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(mfe, FuncGroup_GetOrCreate(::testing::_)).WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));

    EXPECT_CALL(flatcfgutils, getModeDeclarationsOfModeGroup(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(arPathFGSs), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetListOfFuncGroupStateIds(::testing::_, ::testing::_, ::testing::_, utils::MAX_FUNC_GROUP_STATE_PER_FG))
            .WillOnce(::testing::DoAll(::testing::SetArgPointee<2>(fgIdListSize), ::testing::Return(StdReturnType::OK)));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the ConfigureFuncGroup method with invalid FuncGroupId.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, ConfigureFuncGroup_InvalidFuncGroupId)
{
    uint32_t fgIdListSize = 1U;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_OK(arPathAu2.TrySetNonEmptyStr("NAME2"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);

    EXPECT_CALL(flatcfgutils, isOperational()).WillOnce(::testing::Return(true));

    EXPECT_CALL(flatcfgutils, getModeGroupARPaths(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(arPathFGs), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetListOfFuncGroupIds(::testing::_, ::testing::_, utils::MAX_FUNC_GROUP))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgPointee<1>(fgIdListSize), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetFuncGroup(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(arPathAu2), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, FuncGroup_GetOrCreate(::testing::_)).WillOnce(::testing::Return(FuncGroupId::INVALID));

    EXPECT_CALL(mfe, FuncGroup_Remove(::testing::_)).Times(1);

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the ConfigureFuncGroupState method with invalid FuncGroupStateId.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, ConfigureFuncGroupState_InvalidFuncGroupStateId)
{
    uint32_t fgIdListSize = 1U;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);

    EXPECT_CALL(flatcfgutils, isOperational()).WillOnce(::testing::Return(true));

    EXPECT_CALL(flatcfgutils, getModeGroupARPaths(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(arPathFGs), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetListOfFuncGroupIds(::testing::_, ::testing::_, utils::MAX_FUNC_GROUP))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgPointee<1>(fgIdListSize), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, FuncGroupState_GetOrCreate(::testing::_, ::testing::_)).WillOnce(::testing::Return(FuncGroupStateId::INVALID));

    EXPECT_CALL(mfe, GetFuncGroup(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(arPathAu1), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, FuncGroup_GetOrCreate(::testing::_)).WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));

    EXPECT_CALL(flatcfgutils, getModeDeclarationsOfModeGroup(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(arPathFGSs), ::testing::Return(StdReturnType::OK)));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the ConfigureFuncGroupState method with Failed GenerateId().**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, ConfigureFuncGroupState_FailedGenerateId)
{
    uint32_t fgIdListSize = 1U;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);

    EXPECT_CALL(flatcfgutils, isOperational()).WillOnce(::testing::Return(true));

    EXPECT_CALL(flatcfgutils, getModeGroupARPaths(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(arPathFGs), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, FuncGroup_GetOrCreate(::testing::_)).WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));

    EXPECT_CALL(mfe, GetListOfFuncGroupIds(::testing::_, ::testing::_, utils::MAX_FUNC_GROUP))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgPointee<1>(fgIdListSize), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, FuncGroupState_GetOrCreate(::testing::_, ::testing::_)).WillOnce(::testing::Return(static_cast<FuncGroupStateId>(32767)));

    EXPECT_CALL(mfe, GetFuncGroup(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(arPathAu1), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getModeDeclarationArPath(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(flatcfgutils, getModeDeclarationsOfModeGroup(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(arPathFGSs), ::testing::Return(StdReturnType::OK)));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the ConfigureFuncGroupState method with failed GetFuncGroup.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, ConfigureFuncGroupState_FailedGetFuncGroup)
{
    uint32_t fgIdListSize = 1U;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);

    EXPECT_CALL(flatcfgutils, isOperational()).WillOnce(::testing::Return(true));

    EXPECT_CALL(flatcfgutils, getModeGroupARPaths(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(arPathFGs), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetListOfFuncGroupIds(::testing::_, ::testing::_, utils::MAX_FUNC_GROUP))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgPointee<1>(fgIdListSize), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, FuncGroupState_GetOrCreate(::testing::_, ::testing::_)).WillOnce(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));

    EXPECT_CALL(mfe, GetFuncGroup(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(arPathAu1), ::testing::Return(StdReturnType::OK)))
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(mfe, FuncGroup_GetOrCreate(::testing::_)).WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));

    EXPECT_CALL(flatcfgutils, getModeDeclarationsOfModeGroup(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(arPathFGSs), ::testing::Return(StdReturnType::OK)));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the ConfigureFuncGroupState method with failed getModeDeclarationArPath.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, ConfigureFuncGroupState_FailedgetModeDeclarationArPath)
{
    uint32_t fgIdListSize = 1U;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);

    EXPECT_CALL(flatcfgutils, isOperational()).WillOnce(::testing::Return(true));

    EXPECT_CALL(flatcfgutils, getModeGroupARPaths(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(arPathFGs), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetListOfFuncGroupIds(::testing::_, ::testing::_, utils::MAX_FUNC_GROUP))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgPointee<1>(fgIdListSize), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, FuncGroupState_GetOrCreate(::testing::_, ::testing::_)).WillOnce(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));

    EXPECT_CALL(mfe, GetFuncGroup(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(arPathAu1), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getModeDeclarationArPath(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(mfe, FuncGroup_GetOrCreate(::testing::_)).WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));

    EXPECT_CALL(flatcfgutils, getModeDeclarationsOfModeGroup(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(arPathFGSs), ::testing::Return(StdReturnType::OK)));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the RemoveSurplusStates method with cannot get list of funcgroup ids.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, RemoveSurplusStates_CannotGetListOfFuncgroupIds)
{
    uint32_t fgIdListSize = 1U;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);

    EXPECT_CALL(flatcfgutils, isOperational()).WillOnce(::testing::Return(true));

    EXPECT_CALL(flatcfgutils, getModeGroupARPaths(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(arPathFGs), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetListOfFuncGroupIds(::testing::_, ::testing::_, utils::MAX_FUNC_GROUP))
            .WillOnce(::testing::DoAll(::testing::SetArgPointee<1>(fgIdListSize), ::testing::Return(StdReturnType::OK)))
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(mfe, FuncGroupState_GetOrCreate(::testing::_, ::testing::_)).WillOnce(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));

    EXPECT_CALL(mfe, GetFuncGroup(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(arPathAu1), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getModeDeclarationArPath(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(mfe, FuncGroup_GetOrCreate(::testing::_)).WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));

    EXPECT_CALL(flatcfgutils, getModeDeclarationsOfModeGroup(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(arPathFGSs), ::testing::Return(StdReturnType::OK)));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the RemoveSurplusStates method with could not get function group for state removal.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, RemoveSurplusStates_CouldNotGetFunctionGroupForStateRemoval)
{
    uint32_t fgIdListSize = 1U;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);

    EXPECT_CALL(flatcfgutils, isOperational()).WillOnce(::testing::Return(true));

    EXPECT_CALL(flatcfgutils, getModeGroupARPaths(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(arPathFGs), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetListOfFuncGroupIds(::testing::_, ::testing::_, utils::MAX_FUNC_GROUP))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgPointee<1>(fgIdListSize), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, FuncGroupState_GetOrCreate(::testing::_, ::testing::_)).WillOnce(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));

    EXPECT_CALL(mfe, GetFuncGroup(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(arPathAu1), ::testing::Return(StdReturnType::OK)))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(arPathAu1), ::testing::Return(StdReturnType::OK)))
            .WillOnce(::testing::Return(StdReturnType::INVALID_ARGUMENTS));

    EXPECT_CALL(flatcfgutils, getModeDeclarationArPath(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(mfe, FuncGroup_GetOrCreate(::testing::_)).WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));

    EXPECT_CALL(flatcfgutils, getModeDeclarationsOfModeGroup(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(arPathFGSs), ::testing::Return(StdReturnType::OK)));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the RemoveSurplusStates method with could not get list of states.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, RemoveSurplusStates_CouldNotGetListOfStates)
{
    uint32_t fgIdListSize = 1U;
    uint32_t fgIdListSize2 = 2U;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);

    EXPECT_CALL(flatcfgutils, isOperational()).WillOnce(::testing::Return(true));

    EXPECT_CALL(flatcfgutils, getModeGroupARPaths(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(arPathFGs), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetListOfFuncGroupIds(::testing::_, ::testing::_, utils::MAX_FUNC_GROUP))
            .WillOnce(::testing::DoAll(::testing::SetArgPointee<1>(fgIdListSize), ::testing::Return(StdReturnType::OK)))
            .WillOnce(::testing::DoAll(::testing::SetArgPointee<1>(fgIdListSize2), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, FuncGroupState_GetOrCreate(::testing::_, ::testing::_)).WillOnce(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));

    EXPECT_CALL(mfe, GetFuncGroup(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(arPathAu1), ::testing::Return(StdReturnType::OK)))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(arPathAu1), ::testing::Return(StdReturnType::OK)))
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR))
            .WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(flatcfgutils, getModeDeclarationArPath(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(mfe, FuncGroup_GetOrCreate(::testing::_)).WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));

    EXPECT_CALL(flatcfgutils, getModeDeclarationsOfModeGroup(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(arPathFGSs), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetListOfFuncGroupStateIds(::testing::_, ::testing::_, ::testing::_, utils::MAX_FUNC_GROUP_STATE_PER_FG))
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the RemoveSurplusStates method with cannot get list of funcgroup ids.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, RemoveSurplusStates_CannotGetFunctionGroupStateName)
{
    uint32_t fgIdListSize = 1U;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);
    FuncGroupStateId fgGroupStateStorageIds = FuncGroupStateId::FIRST_VALID_ID;

    EXPECT_CALL(flatcfgutils, isOperational()).WillOnce(::testing::Return(true));

    EXPECT_CALL(flatcfgutils, getModeGroupARPaths(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(arPathFGs), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetListOfFuncGroupIds(::testing::_, ::testing::_, utils::MAX_FUNC_GROUP))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgPointee<1>(fgIdListSize), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, FuncGroupState_GetOrCreate(::testing::_, ::testing::_)).WillOnce(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));

    EXPECT_CALL(mfe, GetFuncGroup(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(arPathAu1), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getModeDeclarationArPath(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(mfe, FuncGroup_GetOrCreate(::testing::_)).WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));

    EXPECT_CALL(flatcfgutils, getModeDeclarationsOfModeGroup(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(arPathFGSs), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetListOfFuncGroupStateIds(::testing::_, ::testing::_, ::testing::_, utils::MAX_FUNC_GROUP_STATE_PER_FG))
            .WillOnce(::testing::DoAll(
                    ::testing::SetArgPointee<1>(fgGroupStateStorageIds),
                    ::testing::SetArgPointee<2>(fgIdListSize),
                    ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetFuncGroupState(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the RemoveSurplusStates method with IsStateNameInConfigurationFuncGroup found.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, RemoveSurplusStates_IsStateNameInConfigurationFuncGroup_Found)
{
    uint32_t fgIdListSize = 1U;
    fga::FuncGroupStateArPath fgStateName;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_OK(fgStateName.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);
    FuncGroupStateId fgGroupStateStorageIds = FuncGroupStateId::FIRST_VALID_ID;

    EXPECT_CALL(flatcfgutils, isOperational()).WillOnce(::testing::Return(true));

    EXPECT_CALL(flatcfgutils, getModeGroupARPaths(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(arPathFGs), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetListOfFuncGroupIds(::testing::_, ::testing::_, utils::MAX_FUNC_GROUP))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgPointee<1>(fgIdListSize), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, FuncGroupState_GetOrCreate(::testing::_, ::testing::_)).WillOnce(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));

    EXPECT_CALL(mfe, GetFuncGroup(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(arPathAu1), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getModeDeclarationArPath(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(mfe, FuncGroup_GetOrCreate(::testing::_)).WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));

    EXPECT_CALL(flatcfgutils, getModeDeclarationsOfModeGroup(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(arPathFGSs), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetListOfFuncGroupStateIds(::testing::_, ::testing::_, ::testing::_, utils::MAX_FUNC_GROUP_STATE_PER_FG))
            .WillOnce(::testing::DoAll(
                    ::testing::SetArgPointee<1>(fgGroupStateStorageIds),
                    ::testing::SetArgPointee<2>(fgIdListSize),
                    ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetFuncGroupState(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<2>(fgStateName), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getProcessShortnames(::testing::_)).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the RemoveSurplusStates method with could not unlink applications from state.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, RemoveSurplusStates_CouldNotUnlinkApplicationsFromState)
{
    uint32_t fgIdListSize = 1U;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);
    FuncGroupStateId fgGroupStateStorageIds = FuncGroupStateId::FIRST_VALID_ID;

    EXPECT_CALL(flatcfgutils, isOperational()).WillOnce(::testing::Return(true));

    EXPECT_CALL(flatcfgutils, getModeGroupARPaths(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(arPathFGs), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetListOfFuncGroupIds(::testing::_, ::testing::_, utils::MAX_FUNC_GROUP))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgPointee<1>(fgIdListSize), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, FuncGroupState_GetOrCreate(::testing::_, ::testing::_)).WillOnce(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));

    EXPECT_CALL(mfe, GetFuncGroup(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(arPathAu1), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getModeDeclarationArPath(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(mfe, FuncGroup_GetOrCreate(::testing::_)).WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));

    EXPECT_CALL(flatcfgutils, getModeDeclarationsOfModeGroup(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(arPathFGSs), ::testing::Return(StdReturnType::OK)))
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(mfe, GetListOfFuncGroupStateIds(::testing::_, ::testing::_, ::testing::_, utils::MAX_FUNC_GROUP_STATE_PER_FG))
            .WillOnce(::testing::DoAll(
                    ::testing::SetArgPointee<1>(fgGroupStateStorageIds),
                    ::testing::SetArgPointee<2>(fgIdListSize),
                    ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetFuncGroupState(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(mfe, UnlinkApplicationsFromState(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the RemoveSurplusStates method with cannot remove state.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, RemoveSurplusStates_CannotRemoveState)
{
    uint32_t fgIdListSize = 1U;
    fga::FuncGroupStateArPath fgStateName;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_OK(fgStateName.TrySetNonEmptyStr("NAME2"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);
    FuncGroupStateId fgGroupStateStorageIds = FuncGroupStateId::FIRST_VALID_ID;

    EXPECT_CALL(flatcfgutils, isOperational()).WillOnce(::testing::Return(true));

    EXPECT_CALL(flatcfgutils, getModeGroupARPaths(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(arPathFGs), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetListOfFuncGroupIds(::testing::_, ::testing::_, utils::MAX_FUNC_GROUP))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgPointee<1>(fgIdListSize), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, FuncGroupState_GetOrCreate(::testing::_, ::testing::_)).WillOnce(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));

    EXPECT_CALL(mfe, GetFuncGroup(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(arPathAu1), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getModeDeclarationArPath(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(mfe, FuncGroup_GetOrCreate(::testing::_)).WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));

    EXPECT_CALL(flatcfgutils, getModeDeclarationsOfModeGroup(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(arPathFGSs), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetListOfFuncGroupStateIds(::testing::_, ::testing::_, ::testing::_, utils::MAX_FUNC_GROUP_STATE_PER_FG))
            .WillOnce(::testing::DoAll(
                    ::testing::SetArgPointee<1>(fgGroupStateStorageIds),
                    ::testing::SetArgPointee<2>(fgIdListSize),
                    ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetFuncGroupState(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<2>(fgStateName), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, UnlinkApplicationsFromState(::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(mfe, FuncGroupState_Remove(::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the ConfigureProcesses method with could not get function group.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, ConfigureProcesses_CouldNotGetFunctionGroup)
{
    uint32_t fgIdListSize = 1U;
    fga::FuncGroupStateArPath fgStateName;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_OK(fgStateName.TrySetNonEmptyStr("NAME2"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName2;
    ASSERT_OK(shortName2.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(shortNames.Push_back(shortName2), true);
    ldr::Instance ldrInstance;
    ldrInstance.init("NAME2", "PATH1");
    FuncGroupStateId fgGroupStateStorageIds = FuncGroupStateId::FIRST_VALID_ID;
    AppInstIds appList;
    ASSERT_EQ(appList.Push_back(AppInstId::FIRST_VALID_ID), true);

    preparation_ConfigureFuncGroups(
            fgIdListSize, fgStateName, fgGroupStateStorageIds, StdReturnType::INVALID_ARGUMENTS);

    EXPECT_CALL(flatcfgutils, getProcessShortnames(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetFullListOfApps(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(appList), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetAppInstanceById(::testing::_)).WillOnce(::testing::Return(&ldrInstance));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the ConfigureProcesses method with invalidated fg.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, ConfigureProcesses_InvalidatedFg)
{
    uint32_t fgIdListSize = 1U;
    fga::FuncGroupStateArPath fgStateName;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_OK(fgStateName.TrySetNonEmptyStr("NAME2"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName2;
    ASSERT_OK(shortName2.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(shortNames.Push_back(shortName2), true);
    ldr::Instance ldrInstance;
    ldrInstance.init("NAME2", "PATH1");
    FuncGroupStateId fgGroupStateStorageIds = FuncGroupStateId::FIRST_VALID_ID;
    AppInstIds appList;
    ASSERT_EQ(appList.Push_back(AppInstId::FIRST_VALID_ID), true);

    preparation_ConfigureFuncGroups(fgIdListSize, fgStateName, fgGroupStateStorageIds, StdReturnType::GENERAL_ERROR);

    EXPECT_CALL(flatcfgutils, getProcessShortnames(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(mfe, GetFullListOfApps(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(appList), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetAppInstanceById(::testing::_)).WillOnce(::testing::Return(&ldrInstance));

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).WillOnce(::testing::Return(&ldrInstance));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the CreateProcess method with failed to get Process Config.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, CreateProcess_FailedToGetProcessConfig)
{
    uint32_t fgIdListSize = 1U;
    fga::FuncGroupStateArPath fgStateName;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_OK(fgStateName.TrySetNonEmptyStr("NAME2"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName2;
    ASSERT_OK(shortName2.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(shortNames.Push_back(shortName2), true);
    ldr::Instance ldrInstance;
    ldrInstance.init("NAME1", "PATH1");
    FuncGroupStateId fgGroupStateStorageIds = FuncGroupStateId::FIRST_VALID_ID;
    AppInstIds appList;
    ASSERT_EQ(appList.Push_back(AppInstId::FIRST_VALID_ID), true);

    preparation_ConfigureFuncGroups(fgIdListSize, fgStateName, fgGroupStateStorageIds, StdReturnType::OK);

    EXPECT_CALL(flatcfgutils, getProcessShortnames(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getProcessConfig(::testing::_, ::testing::_)).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(mfe, GetFullListOfApps(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(appList), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetAppInstanceById(::testing::_)).WillOnce(::testing::Return(&ldrInstance));

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).WillOnce(::testing::Return(&ldrInstance));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the CreateProcess method with failed to get Process StartupConfigs.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, CreateProcess_FailedToGetProcessStartupConfigs)
{
    uint32_t fgIdListSize = 1U;
    fga::FuncGroupStateArPath fgStateName;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_OK(fgStateName.TrySetNonEmptyStr("NAME2"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName2;
    ASSERT_OK(shortName2.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(shortNames.Push_back(shortName2), true);
    ldr::Instance ldrInstance;
    ldrInstance.init("NAME1", "PATH1");
    FuncGroupStateId fgGroupStateStorageIds = FuncGroupStateId::FIRST_VALID_ID;
    AppInstIds appList;
    ASSERT_EQ(appList.Push_back(AppInstId::FIRST_VALID_ID), true);

    ASSERT_OK(configObj.secPolTypeName.TrySetNonEmptyStr("NAME1"));

    preparation_ConfigureFuncGroups(fgIdListSize, fgStateName, fgGroupStateStorageIds, StdReturnType::OK);

    EXPECT_CALL(flatcfgutils, getProcessShortnames(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getProcessConfig(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(configObj), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(mfe, GetFullListOfApps(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(appList), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetAppInstanceById(::testing::_)).WillOnce(::testing::Return(&ldrInstance));

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).WillOnce(::testing::Return(&ldrInstance));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the CreateProcess method with failed to get termination behavior(for valid instance).**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, CreateProcess_FailedToGetTerminationBehavior_validInstance)
{
    uint32_t fgIdListSize = 1U;
    fga::FuncGroupStateArPath fgStateName;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_OK(fgStateName.TrySetNonEmptyStr("NAME2"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName2;
    ASSERT_OK(shortName2.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(shortNames.Push_back(shortName2), true);
    ldr::Instance ldrInstance;
    ldrInstance.init("NAME1", "PATH1");
    FuncGroupStateId fgGroupStateStorageIds = FuncGroupStateId::FIRST_VALID_ID;
    AppInstIds appList;
    ASSERT_EQ(appList.Push_back(AppInstId::FIRST_VALID_ID), true);

    ASSERT_OK(configObj.secPolTypeName.TrySetNonEmptyStr("NAME1"));

    preparation_ConfigureFuncGroups(fgIdListSize, fgStateName, fgGroupStateStorageIds, StdReturnType::OK);

    EXPECT_CALL(flatcfgutils, getProcessShortnames(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getProcessConfig(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(configObj), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigTerminationBehavior(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(mfe, GetFullListOfApps(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(appList), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetAppInstanceById(::testing::_)).WillOnce(::testing::Return(&ldrInstance));

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).WillOnce(::testing::Return(&ldrInstance));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the CreateProcess method with failed to reload register instance.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, CreateProcess_FailedToReloadRegisterInstance)
{
    uint32_t fgIdListSize = 1U;
    fga::FuncGroupStateArPath fgStateName;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_OK(fgStateName.TrySetNonEmptyStr("NAME2"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName2;
    ASSERT_OK(shortName2.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(shortNames.Push_back(shortName2), true);
    ldr::Instance ldrInstance;
    ldrInstance.init("NAME1", "PATH1");
    FuncGroupStateId fgGroupStateStorageIds = FuncGroupStateId::FIRST_VALID_ID;
    AppInstIds appList;
    ASSERT_EQ(appList.Push_back(AppInstId::FIRST_VALID_ID), true);

    ASSERT_OK(configObj.secPolTypeName.TrySetNonEmptyStr("NAME1"));

    preparation_ConfigureFuncGroups(fgIdListSize, fgStateName, fgGroupStateStorageIds, StdReturnType::OK);

    EXPECT_CALL(flatcfgutils, getProcessShortnames(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getProcessConfig(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(configObj), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigTerminationBehavior(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(mfe, reloadregisterInstance(::testing::_, ::testing::_, ::testing::_)).WillOnce(::testing::Return(-1));

    EXPECT_CALL(mfe, GetFullListOfApps(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(appList), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetAppInstanceById(::testing::_)).WillOnce(::testing::Return(&ldrInstance));

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).WillOnce(::testing::Return(&ldrInstance));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the CreateProcess method with ConfigureProcess Failed.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, CreateProcess_ConfigureProcessFailed)
{
    uint32_t fgIdListSize = 1U;
    fga::FuncGroupStateArPath fgStateName;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_OK(fgStateName.TrySetNonEmptyStr("NAME2"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName2;
    ASSERT_OK(shortName2.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(shortNames.Push_back(shortName2), true);
    FuncGroupStateId fgGroupStateStorageIds = FuncGroupStateId::FIRST_VALID_ID;
    AppInstIds appList;
    ASSERT_EQ(appList.Push_back(AppInstId::FIRST_VALID_ID), true);

    ASSERT_OK(dep.functionGroupState.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(deps.Push_back(dep), true);

    ASSERT_OK(configObj.secPolTypeName.TrySetNonEmptyStr("NAME1"));
    configObj.coreMask = 64U;
    configObj.reportsProcessState = false;
    configObj.isOneShot = true;

    preparation_ConfigureFuncGroups(fgIdListSize, fgStateName, fgGroupStateStorageIds, StdReturnType::OK);

    EXPECT_CALL(flatcfgutils, getProcessShortnames(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getProcessConfig(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(configObj), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, reloadregisterInstance(::testing::_, ::testing::_, ::testing::_)).WillOnce(::testing::Return(0));

    EXPECT_CALL(mfe, GetFullListOfApps(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(appList), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetAppInstanceById(::testing::_)).WillOnce(::testing::Return(&mockInstance));

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).WillOnce(::testing::Return(&mockInstance));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the CreateProcess method with GetProcessArPath failed(for valid instance).**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, CreateProcess_GetProcessArPathFailed_validInstance)
{
    uint32_t fgIdListSize = 1U;
    fga::FuncGroupStateArPath fgStateName;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_OK(fgStateName.TrySetNonEmptyStr("NAME2"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName2;
    ASSERT_OK(shortName2.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(shortNames.Push_back(shortName2), true);
    FuncGroupStateId fgGroupStateStorageIds = FuncGroupStateId::FIRST_VALID_ID;
    AppInstIds appList;
    ASSERT_EQ(appList.Push_back(AppInstId::FIRST_VALID_ID), true);

    ASSERT_OK(dep.functionGroupState.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(deps.Push_back(dep), true);

    ASSERT_OK(configObj.secPolTypeName.TrySetNonEmptyStr("NAME1"));
    configObj.coreMask = 1U;
    configObj.reportsProcessState = true;
    configObj.isOneShot = false;

    preparation_ConfigureFuncGroups(fgIdListSize, fgStateName, fgGroupStateStorageIds, StdReturnType::OK);

    EXPECT_CALL(flatcfgutils, getProcessShortnames(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getProcessConfig(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(configObj), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, reloadregisterInstance(::testing::_, ::testing::_, ::testing::_)).WillOnce(::testing::Return(0));

    EXPECT_CALL(mfe, GetFullListOfApps(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(appList), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetAppInstanceById(::testing::_)).WillOnce(::testing::Return(&mockInstance));

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).WillOnce(::testing::Return(&mockInstance));

    EXPECT_CALL(flatcfgutils, getProcessArPath(::testing::_, ::testing::_)).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the CreateProcess method with not report process(for valid instance).**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, CreateProcess_NotReportProcess_validInstance)
{
    uint32_t fgIdListSize = 1U;
    fga::FuncGroupStateArPath fgStateName;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_OK(fgStateName.TrySetNonEmptyStr("NAME2"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName2;
    ASSERT_OK(shortName2.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(shortNames.Push_back(shortName2), true);
    FuncGroupStateId fgGroupStateStorageIds = FuncGroupStateId::FIRST_VALID_ID;
    AppInstIds appList;
    ASSERT_EQ(appList.Push_back(AppInstId::FIRST_VALID_ID), true);

    ASSERT_OK(dep.functionGroupState.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(deps.Push_back(dep), true);

    ASSERT_OK(configObj.secPolTypeName.TrySetNonEmptyStr("NAME1"));
    configObj.coreMask = 1U;
    configObj.reportsProcessState = false;
    configObj.isOneShot = true;

    preparation_ConfigureFuncGroups(fgIdListSize, fgStateName, fgGroupStateStorageIds, StdReturnType::OK);

    EXPECT_CALL(flatcfgutils, getProcessShortnames(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getProcessConfig(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(configObj), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, reloadregisterInstance(::testing::_, ::testing::_, ::testing::_)).WillOnce(::testing::Return(0));

    EXPECT_CALL(mfe, GetFullListOfApps(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(appList), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetAppInstanceById(::testing::_)).WillOnce(::testing::Return(&mockInstance));

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).WillOnce(::testing::Return(&mockInstance)).WillOnce(::testing::Return(nullptr));

    EXPECT_CALL(mockInstance, setCredentials(::testing::_, ::testing::_)).Times(1);

    EXPECT_CALL(mockInstance, set_qnx_secpol_type(::testing::_)).WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(mockInstance, setOneShot()).Times(1);

    EXPECT_CALL(mockInstance, reportsProcessState(::testing::_)).Times(1);

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the CreateProcess method with failed to get termination behavior(for invalid instance).**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, CreateProcess_FailedToGetTerminationBehavior_InvalidInstance)
{
    uint32_t fgIdListSize = 1U;
    fga::FuncGroupStateArPath fgStateName;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_OK(fgStateName.TrySetNonEmptyStr("NAME2"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName2;
    ASSERT_OK(shortName2.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(shortNames.Push_back(shortName2), true);
    FuncGroupStateId fgGroupStateStorageIds = FuncGroupStateId::FIRST_VALID_ID;
    AppInstIds appList;
    ASSERT_EQ(appList.Push_back(AppInstId::FIRST_VALID_ID), true);

    ASSERT_OK(dep.functionGroupState.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(deps.Push_back(dep), true);

    preparation_ConfigureFuncGroups(fgIdListSize, fgStateName, fgGroupStateStorageIds, StdReturnType::OK);

    EXPECT_CALL(flatcfgutils, getProcessShortnames(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetFullListOfApps(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(appList), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetAppInstanceById(::testing::_)).WillOnce(::testing::Return(&mockInstance));

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).WillOnce(::testing::Return(nullptr));

    EXPECT_CALL(mfe, unregisterInstance(::testing::_)).WillRepeatedly(::testing::Return(0));

    EXPECT_CALL(flatcfgutils, getProcessConfig(::testing::_, ::testing::_)).WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigTerminationBehavior(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the ConfigureProcess method with failed to set SecPol Type.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, ConfigureProcess_FailedToSetSecPolType)
{
    uint32_t fgIdListSize = 1U;
    fga::FuncGroupStateArPath fgStateName;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_OK(fgStateName.TrySetNonEmptyStr("NAME2"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName2;
    ASSERT_OK(shortName2.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(shortNames.Push_back(shortName2), true);
    FuncGroupStateId fgGroupStateStorageIds = FuncGroupStateId::FIRST_VALID_ID;
    AppInstIds appList;
    ASSERT_EQ(appList.Push_back(AppInstId::FIRST_VALID_ID), true);

    ASSERT_OK(dep.functionGroupState.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(deps.Push_back(dep), true);

    ASSERT_OK(configObj.secPolTypeName.TrySetNonEmptyStr("NAME1"));

    preparation_ConfigureFuncGroups(fgIdListSize, fgStateName, fgGroupStateStorageIds, StdReturnType::OK);

    EXPECT_CALL(flatcfgutils, getProcessShortnames(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetFullListOfApps(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(appList), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetAppInstanceById(::testing::_)).WillOnce(::testing::Return(&mockInstance));

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).WillOnce(::testing::Return(nullptr));

    EXPECT_CALL(mfe, unregisterInstance(::testing::_)).WillRepeatedly(::testing::Return(0));

    EXPECT_CALL(flatcfgutils, getProcessConfig(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(configObj), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigTerminationBehavior(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(mfe, getNewInstance(::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(&mockInstance));

    EXPECT_CALL(mockInstance, setCredentials(::testing::_, ::testing::_)).Times(1);

    EXPECT_CALL(mockInstance, set_qnx_secpol_type(::testing::_)).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the CreateProcess method with  GetProcessArPath failed(for invalid instance).**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, CreateProcess_GetProcessArPathFailed_InvalidInstance)
{
    uint32_t fgIdListSize = 1U;
    fga::FuncGroupStateArPath fgStateName;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_OK(fgStateName.TrySetNonEmptyStr("NAME2"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName2;
    ASSERT_OK(shortName2.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(shortNames.Push_back(shortName2), true);
    ldr::Instance ldrInstance;
    ldrInstance.init("NAME1", "PATH1");
    FuncGroupStateId fgGroupStateStorageIds = FuncGroupStateId::FIRST_VALID_ID;
    AppInstIds appList;
    ASSERT_EQ(appList.Push_back(AppInstId::FIRST_VALID_ID), true);

    ASSERT_OK(dep.functionGroupState.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(deps.Push_back(dep), true);

    ASSERT_OK(configObj.secPolTypeName.TrySetNonEmptyStr("NAME1"));
    configObj.coreMask = 1U;
    configObj.reportsProcessState = true;
    configObj.isOneShot = false;

    preparation_ConfigureFuncGroups(fgIdListSize, fgStateName, fgGroupStateStorageIds, StdReturnType::OK);

    EXPECT_CALL(flatcfgutils, getProcessShortnames(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetFullListOfApps(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(appList), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetAppInstanceById(::testing::_)).WillOnce(::testing::Return(&mockInstance));

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).WillOnce(::testing::Return(nullptr));

    EXPECT_CALL(mfe, unregisterInstance(::testing::_)).WillRepeatedly(::testing::Return(0));

    EXPECT_CALL(flatcfgutils, getProcessConfig(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(configObj), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigTerminationBehavior(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(mfe, getNewInstance(::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(&mockInstance));

    EXPECT_CALL(mockInstance, setCredentials(::testing::_, ::testing::_)).Times(1);

    EXPECT_CALL(mockInstance, set_qnx_secpol_type(::testing::_)).WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(mockInstance, reportsProcessState(::testing::_)).Times(1);

    EXPECT_CALL(flatcfgutils, getProcessArPath(::testing::_, ::testing::_)).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the CreateProcess method with not report process(for invalid instance).**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, CreateProcess_NotReportProcess_InvalidInstance)
{
    uint32_t fgIdListSize = 1U;
    fga::FuncGroupStateArPath fgStateName;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_OK(fgStateName.TrySetNonEmptyStr("NAME2"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName2;
    ASSERT_OK(shortName2.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(shortNames.Push_back(shortName2), true);
    ldr::Instance ldrInstance;
    ldrInstance.init("NAME1", "PATH1");
    FuncGroupStateId fgGroupStateStorageIds = FuncGroupStateId::FIRST_VALID_ID;
    AppInstIds appList;
    ASSERT_EQ(appList.Push_back(AppInstId::FIRST_VALID_ID), true);

    ASSERT_OK(dep.functionGroupState.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(deps.Push_back(dep), true);

    ASSERT_OK(configObj.secPolTypeName.TrySetNonEmptyStr("NAME1"));
    configObj.coreMask = 1U;
    configObj.reportsProcessState = true;
    configObj.isOneShot = false;

    preparation_ConfigureFuncGroups(fgIdListSize, fgStateName, fgGroupStateStorageIds, StdReturnType::OK);

    EXPECT_CALL(flatcfgutils, getProcessShortnames(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetFullListOfApps(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(appList), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetAppInstanceById(::testing::_)).WillOnce(::testing::Return(&mockInstance));

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).WillRepeatedly(::testing::Return(nullptr));

    EXPECT_CALL(mfe, unregisterInstance(::testing::_)).WillRepeatedly(::testing::Return(0));

    EXPECT_CALL(flatcfgutils, getProcessConfig(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(configObj), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigTerminationBehavior(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(mfe, getNewInstance(::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(&ldrInstance));

    EXPECT_CALL(flatcfgutils, getProcessArPath(::testing::_, ::testing::_)).WillOnce(::testing::Return(StdReturnType::OK));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the ConfigureProcessStartup method with failed to get Process Startup States.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, ConfigureProcessStartup_FailedToGetProcessStartupStates)
{
    uint32_t fgIdListSize = 1U;
    fga::FuncGroupStateArPath fgStateName;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_OK(fgStateName.TrySetNonEmptyStr("NAME2"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName2;
    ASSERT_OK(shortName2.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(shortNames.Push_back(shortName2), true);
    ldr::Instance ldrInstance;
    ldrInstance.init("NAME1", "PATH1");
    FuncGroupStateId fgGroupStateStorageIds = FuncGroupStateId::FIRST_VALID_ID;
    AppInstIds appList;
    ASSERT_EQ(appList.Push_back(AppInstId::FIRST_VALID_ID), true);

    ASSERT_OK(configObj.secPolTypeName.TrySetNonEmptyStr("NAME1"));
    configObj.coreMask = 1U;
    configObj.reportsProcessState = false;
    configObj.isOneShot = true;

    preparation_ConfigureProcessStartup(
            fgIdListSize, fgStateName, fgGroupStateStorageIds, appList, &ldrInstance);

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).WillOnce(::testing::Return(nullptr)).WillOnce(::testing::Return(&ldrInstance));

    EXPECT_CALL(flatcfgutils, getStartupConfigModeDependencies(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(shortNames), ::testing::Return(StdReturnType::OK)));

    ASSERT_ERR(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the ConfigureProcessStartup method with failed to configure process states.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, ConfigureProcessStartup_FailedToConfigureProcessStates)
{
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName2;
    ASSERT_OK(shortName2.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(shortNames.Push_back(shortName2), true);
    ldr::Instance ldrInstance;
    ldrInstance.init("NAME1", "PATH1");

    ASSERT_OK(dep.functionGroupState.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(deps.Push_back(dep), true);
    ASSERT_EQ(deps2.Push_back(dep), true);
    ASSERT_EQ(deps2.Push_back(dep), true);

    const uint32_t enterTO = 123U, exitTO = 456U;
    exm::cfgldr::Timeout timeouts;
    timeouts.enterTimeoutMs = enterTO;
    timeouts.exitTimeoutMs = exitTO;

    cfgldr::Scheduling scheduling;
    scheduling.isSetPrio = true;
    scheduling.isSetPolicy = true;

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).WillOnce(::testing::Return(&ldrInstance));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigModeDependencies(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(deps), ::testing::Return(StdReturnType::OK)))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(deps2), ::testing::Return(StdReturnType::OK)))
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(flatcfgutils, getNumberOfRestartAttempts(::testing::_, ::testing::_))
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(flatcfgutils, getStartupConfigExecutionDependencies(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(mfe, registerInstance(::testing::_)).WillOnce(::testing::Return(0));

    EXPECT_CALL(mfe, GetFuncGroupId(::testing::_))
            .WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID))
            .WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID))
            .WillOnce(::testing::Return(static_cast<FuncGroupId>(static_cast<uint16_t>(FuncGroupId::FIRST_VALID_ID) + 1)));

    EXPECT_CALL(mfe, GetFuncGroupStateId(::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));

    ASSERT_OK(config_loader.ConfigureProcessStartup(shortName2));
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the ConfigureProcessStartup method with success.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, ConfigureProcessStartup_Success)
{
    uint32_t fgIdListSize = 1U;
    fga::FuncGroupStateArPath fgStateName;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_OK(fgStateName.TrySetNonEmptyStr("NAME2"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName2;
    ASSERT_OK(shortName2.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(shortNames.Push_back(shortName2), true);
    ldr::Instance ldrInstance;
    ldrInstance.init("NAME1", "PATH1");
    FuncGroupStateId fgGroupStateStorageIds = FuncGroupStateId::FIRST_VALID_ID;
    AppInstIds appList;
    ASSERT_EQ(appList.Push_back(AppInstId::FIRST_VALID_ID), true);

    ASSERT_OK(configObj.secPolTypeName.TrySetNonEmptyStr("NAME1"));
    configObj.coreMask = 1U;
    configObj.reportsProcessState = false;
    configObj.isOneShot = true;

    preparation_ConfigureProcessStartup(
            fgIdListSize, fgStateName, fgGroupStateStorageIds, appList, &ldrInstance);

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).WillOnce(::testing::Return(nullptr)).WillOnce(::testing::Return(&ldrInstance));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(shortNames), ::testing::Return(StdReturnType::OK)))
            .WillOnce(::testing::Return(StdReturnType::OK));

    ASSERT_OK(config_loader.Configure());
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the ConfigureProcessStates method with failed to get process startup states.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, ConfigureProcessStates_FailedToGetProcessStartupStates)
{
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName;
    ASSERT_OK(shortName.TrySetNonEmptyStr("NAME1"));
    ldr::Instance ldrInstance;
    ldrInstance.init("NAME1", "PATH1");

    EXPECT_CALL(flatcfgutils, getStartupConfigModeDependencies(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(config_loader.ConfigureProcessStates(ldrInstance, shortName, shortName));
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the AddFuncGroupStatesToLoader method with failed to get Process Startup States.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, AddFuncGroupStatesToLoader_FailedToGetProcessStartupStates)
{
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName2;
    ASSERT_OK(shortName2.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(shortNames.Push_back(shortName2), true);
    ldr::Instance ldrInstance;
    ldrInstance.init("NAME1", "PATH1");
    ASSERT_EQ(ldrInstance.AddToFunctionGroupState(static_cast<FuncGroupId>(1), FuncGroupStateId::INVALID), -1);
    ASSERT_EQ(ldrInstance.AddToFunctionGroupState(static_cast<FuncGroupId>(2), FuncGroupStateId::INVALID), -1);

    ASSERT_OK(dep.functionGroupState.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(deps.Push_back(dep), true);

    EXPECT_CALL(flatcfgutils, getStartupConfigModeDependencies(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(deps), ::testing::Return(StdReturnType::GENERAL_ERROR)));

    config_loader.AddFuncGroupStatesToLoader(&ldrInstance, shortName2, shortNames);
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the AddFuncGroupStatesToLoader method with failed to get function group id.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, AddFuncGroupStatesToLoader_FailedToGetFunctionGroupId)
{
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName2;
    ASSERT_OK(shortName2.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(shortNames.Push_back(shortName2), true);
    ldr::Instance ldrInstance;
    ldrInstance.init("NAME1", "PATH1");
    ASSERT_EQ(ldrInstance.AddToFunctionGroupState(static_cast<FuncGroupId>(1), FuncGroupStateId::INVALID), -1);
    ASSERT_EQ(ldrInstance.AddToFunctionGroupState(static_cast<FuncGroupId>(2), FuncGroupStateId::INVALID), -1);

    ASSERT_OK(dep.functionGroupState.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(deps.Push_back(dep), true);

    EXPECT_CALL(flatcfgutils, getStartupConfigModeDependencies(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(deps), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetFuncGroupId(::testing::_)).WillOnce(::testing::Return(FuncGroupId::INVALID));

    config_loader.AddFuncGroupStatesToLoader(&ldrInstance, shortName2, shortNames);
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the AddFuncGroupStatesToLoader method with failed to get function group state id.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, AddFuncGroupStatesToLoader_FailedToGetFunctionGroupStateId)
{
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName2;
    ASSERT_OK(shortName2.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(shortNames.Push_back(shortName2), true);
    ldr::Instance ldrInstance;
    ldrInstance.init("NAME1", "PATH1");
    ASSERT_EQ(ldrInstance.AddToFunctionGroupState(static_cast<FuncGroupId>(1), FuncGroupStateId::INVALID), -1);
    ASSERT_EQ(ldrInstance.AddToFunctionGroupState(static_cast<FuncGroupId>(2), FuncGroupStateId::INVALID), -1);

    ASSERT_OK(dep.functionGroupState.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(deps.Push_back(dep), true);

    EXPECT_CALL(flatcfgutils, getStartupConfigModeDependencies(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(deps), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetFuncGroupId(::testing::_)).WillRepeatedly(::testing::Return(FuncGroupId::FIRST_VALID_ID));

    EXPECT_CALL(mfe, GetFuncGroupStateId(::testing::_, ::testing::_)).WillOnce(::testing::Return(FuncGroupStateId::INVALID));

    config_loader.AddFuncGroupStatesToLoader(&ldrInstance, shortName2, shortNames);
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the AddFuncGroupStatesToLoader method with failed to add function group state id.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, AddFuncGroupStatesToLoader_FailedToAddFunctionGroupStateId)
{
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName2;
    ASSERT_OK(shortName2.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(shortNames.Push_back(shortName2), true);
    ldr::Instance ldrInstance;
    ldrInstance.init("NAME1", "PATH1");
    ASSERT_EQ(ldrInstance.AddToFunctionGroupState(static_cast<FuncGroupId>(1), FuncGroupStateId::INVALID), -1);
    ASSERT_EQ(ldrInstance.AddToFunctionGroupState(static_cast<FuncGroupId>(2), FuncGroupStateId::INVALID), -1);

    ASSERT_OK(dep.functionGroupState.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(deps.Push_back(dep), true);

    EXPECT_CALL(flatcfgutils, getStartupConfigModeDependencies(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(deps), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetFuncGroupId(::testing::_)).WillRepeatedly(::testing::Return(FuncGroupId::FIRST_VALID_ID));

    EXPECT_CALL(mfe, GetFuncGroupStateId(::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));

    EXPECT_CALL(mfe, AddFuncGroupState(::testing::_, ::testing::_, ::testing::_)).WillOnce(::testing::Return(-1));

    config_loader.AddFuncGroupStatesToLoader(&ldrInstance, shortName2, shortNames);
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for the AddFuncGroupStatesToLoader method that exercises the success code path.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, AddFuncGroupStatesToLoader_Success)
{
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName2;
    ASSERT_OK(shortName2.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(shortNames.Push_back(shortName2), true);
    ldr::Instance ldrInstance;
    ldrInstance.init("NAME1", "PATH1");
    ASSERT_EQ(ldrInstance.AddToFunctionGroupState(static_cast<FuncGroupId>(1), FuncGroupStateId::INVALID), -1);
    ASSERT_EQ(ldrInstance.AddToFunctionGroupState(static_cast<FuncGroupId>(2), FuncGroupStateId::INVALID), -1);

    ASSERT_OK(dep.functionGroupState.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(deps.Push_back(dep), true);

    EXPECT_CALL(flatcfgutils, getStartupConfigModeDependencies(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(deps), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetFuncGroupId(::testing::_)).WillRepeatedly(::testing::Return(FuncGroupId::FIRST_VALID_ID));

    EXPECT_CALL(mfe, GetFuncGroupStateId(::testing::_, ::testing::_)).WillRepeatedly(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));

    EXPECT_CALL(mfe, AddFuncGroupState(::testing::_, ::testing::_, ::testing::_)).WillOnce(::testing::Return(0));

    config_loader.AddFuncGroupStatesToLoader(&ldrInstance, shortName2, shortNames);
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
    uint32_t fgIdListSize = 1U;
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(arPathFGs.Push_back(arPathAu1), true);
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName2;
    ASSERT_OK(shortName2.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(shortNames.Push_back(shortName2), true);
    ldr::Instance ldrInstance;
    AppInstIds appList;
    ASSERT_EQ(appList.Push_back(AppInstId::FIRST_VALID_ID), true);

    EXPECT_CALL(flatcfgutils, isOperational()).WillOnce(::testing::Return(true));

    EXPECT_CALL(flatcfgutils, getModeGroupARPaths(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(arPathFGs), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetListOfFuncGroupIds(::testing::_, ::testing::_, utils::MAX_FUNC_GROUP))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgPointee<1>(fgIdListSize), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, FuncGroupState_GetOrCreate(::testing::_, ::testing::_)).WillOnce(::testing::Return(FuncGroupStateId::FIRST_VALID_ID));

    EXPECT_CALL(mfe, GetFuncGroup(::testing::_, ::testing::_))
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(arPathAu1), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getModeDeclarationArPath(::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(flatcfgutils, getProcessShortnames(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, FuncGroup_GetOrCreate(::testing::_)).WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));

    EXPECT_CALL(flatcfgutils, getModeDeclarationsOfModeGroup(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(arPathFGSs), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetListOfFuncGroupStateIds(::testing::_, ::testing::_, ::testing::_, utils::MAX_FUNC_GROUP_STATE_PER_FG))
            .WillOnce(::testing::DoAll(::testing::SetArgPointee<2>(fgIdListSize), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
            .WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(mfe, GetFullListOfApps(::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<0>(appList), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetAppInstanceById(::testing::_)).WillOnce(::testing::Return(&ldrInstance));

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).WillOnce(::testing::Return(&ldrInstance));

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
//     EXPECT_CALL(flatcfgutils, getModeGroupARPaths(::testing::_))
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
    ASSERT_OK(processName.TrySetNonEmptyStr("Process1"));
    bool needsConfiguring = false;
    ldr::Instance ldrInstance;

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).WillOnce(::testing::Return(nullptr));

    EXPECT_CALL(flatcfgutils, getProcessConfig(::testing::_, ::testing::_)).WillOnce(::testing::Return(StdReturnType::OK));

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
    EXPECT_NE(processNameNull.TrySetNonEmptyStr(""), StdReturnType::OK);
    exm::cfgldr::IConfigLoaderDriver::ShortName processNameValid;
    ASSERT_OK(processNameValid.TrySetNonEmptyStr("ProcessValid"));
    ldr::Instance ldrInstance;
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName;
    ASSERT_OK(shortName.TrySetNonEmptyStr("Name3"));
    ASSERT_EQ(shortNames.Push_back(shortName), true);
    bool needsConfiguring = true;
    AppInstIds appList;
    ASSERT_EQ(appList.Push_back(AppInstId::FIRST_VALID_ID), true);
    configObj.reportsProcessState = true;
    configObj.isOneShot = false;

    // This test calls CreateProcess 2 times (to avoid duplicating unit test code).
    // The first time the getNewInstance() call returns nullptr and the second time a real pointer.
    // Consequently, some calls are expected 2 times.

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).Times(2).WillRepeatedly(::testing::Return(nullptr));

    EXPECT_CALL(flatcfgutils, getProcessConfig(::testing::_, ::testing::_)).Times(2).WillRepeatedly(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
            .Times(2)
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigTerminationBehavior(::testing::_, ::testing::_, ::testing::_))
            .Times(2)
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<2>(configObj), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, getNewInstance(processNameNull.AsStr(), ::testing::_)).Times(1).WillRepeatedly(::testing::Return(nullptr));

    EXPECT_CALL(mfe, getNewInstance(processNameValid.AsStr(), ::testing::_)).Times(1).WillRepeatedly(::testing::Return(&ldrInstance));

    EXPECT_CALL(flatcfgutils, getProcessArPath(::testing::_, ::testing::_)).Times(1).WillRepeatedly(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(mfe, GetAppIDByName(::testing::_)).Times(1).WillRepeatedly(::testing::Return(AppInstId::FIRST_VALID_ID));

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
    ASSERT_OK(shortName.TrySetNonEmptyStr("Name3"));
    ASSERT_EQ(shortNames.Push_back(shortName), true);
    bool needsConfiguring = false;
    ldr::Instance ldrInstance;
    AppInstIds appList;
    ASSERT_EQ(appList.Push_back(AppInstId::FIRST_VALID_ID), true);
    configObj.reportsProcessState = true;
    configObj.isOneShot = false;

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).WillOnce(::testing::Return(&ldrInstance));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(shortNames), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(flatcfgutils, getStartupConfigTerminationBehavior(::testing::_, ::testing::_, ::testing::_))
            .Times(1)
            .WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<2>(configObj), ::testing::Return(StdReturnType::OK)));

    ASSERT_OK(config_loader.CreateProcess(shortName, needsConfiguring));
    ASSERT_TRUE(needsConfiguring);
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
    ASSERT_OK(shortName1.TrySetNonEmptyStr("Name1"));

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).WillOnce(::testing::Return(nullptr));

    ASSERT_ERR(config_loader.ConfigureProcessStartup(shortName1));
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ConfigureProcessStartup invalid FuncGroupId.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, ConfigureProcessStartup_invalidFuncGroupId)
{
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName1;
    ASSERT_OK(shortName1.TrySetNonEmptyStr("Name1"));
    ASSERT_EQ(shortNames.Push_back(shortName1), true);
    ldr::Instance ldrInstance;

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).WillOnce(::testing::Return(&ldrInstance));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(shortNames), ::testing::Return(StdReturnType::OK)));

    ASSERT_OK(dep.functionGroupState.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(deps.Push_back(dep), true);

    EXPECT_CALL(flatcfgutils, getStartupConfigModeDependencies(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(deps), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetFuncGroupId(::testing::_)).WillOnce(::testing::Return(FuncGroupId::INVALID));
    ASSERT_ERR(config_loader.ConfigureProcessStartup(shortName1));
}

/// @page ConfigLoaderAlt_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ConfigureProcessStartup invalid FuncGroupStateId.**
///
/// @endverbatim
/// @}
TEST_F(ConfigLoaderAlt_UT, ConfigureProcessStartup_invalidFuncGroupStateId)
{
    exm::cfgldr::IConfigLoaderDriver::ShortName shortName1;
    ASSERT_OK(shortName1.TrySetNonEmptyStr("Name1"));
    ASSERT_EQ(shortNames.Push_back(shortName1), true);
    ldr::Instance ldrInstance;

    EXPECT_CALL(mfe, GetAppInstanceByName(::testing::_)).WillOnce(::testing::Return(&ldrInstance));

    EXPECT_CALL(flatcfgutils, getStartupConfigShortnamesOfProcess(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(shortNames), ::testing::Return(StdReturnType::OK)));

    ASSERT_OK(dep.functionGroupState.TrySetNonEmptyStr("NAME1"));
    ASSERT_EQ(deps.Push_back(dep), true);

    EXPECT_CALL(flatcfgutils, getStartupConfigModeDependencies(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<2>(deps), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetFuncGroupId(::testing::_)).WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));

    EXPECT_CALL(mfe, GetFuncGroupStateId(::testing::_, ::testing::_)).WillOnce(::testing::Return(FuncGroupStateId::INVALID));
    ASSERT_ERR(config_loader.ConfigureProcessStartup(shortName1));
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
    ASSERT_OK(arPathAu1.TrySetNonEmptyStr("Name4"));
    ASSERT_EQ(arPathFGSs.Push_back(arPathAu1), true);
    ASSERT_OK(arPathAu2.TrySetNonEmptyStr("Irrelevant"));
    bool found = false;

    EXPECT_CALL(flatcfgutils, getModeDeclarationsOfModeGroup(::testing::_, ::testing::_))
            .WillOnce(::testing::DoAll(::testing::SetArgReferee<1>(arPathFGSs), ::testing::Return(StdReturnType::OK)));

    ASSERT_EQ(StdReturnType::OK, config_loader.IsStateNameInConfigurationFuncGroup(arPathAu1, arPathAu2, found));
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
    uint32_t fgIdListSize = 1U;

    EXPECT_CALL(mfe, GetListOfFuncGroupIds(::testing::_, ::testing::_, utils::MAX_FUNC_GROUP))
            .WillOnce(::testing::DoAll(::testing::SetArgPointee<1>(fgIdListSize), ::testing::Return(StdReturnType::OK)));

    EXPECT_CALL(mfe, GetFuncGroup(::testing::_, ::testing::_)).WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(mfe, GetListOfFuncGroupStateIds(::testing::_, ::testing::_, ::testing::_, utils::MAX_FUNC_GROUP_STATE_PER_FG))
            .WillOnce(::testing::DoAll(::testing::SetArgPointee<2>(fgIdListSize), ::testing::Return(StdReturnType::OK)));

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
