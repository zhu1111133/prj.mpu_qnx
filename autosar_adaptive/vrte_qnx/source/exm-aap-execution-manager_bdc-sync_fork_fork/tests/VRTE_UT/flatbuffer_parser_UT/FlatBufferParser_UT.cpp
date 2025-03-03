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
/// @file      FlatBufferParser_UT.cpp
/// @brief     Unit tests for the Flatbuffer Parser class
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Masato Ieda
//====================================================================================

#define private public
#include "cfgldr/FlatBufferParser.hpp"
#undef private

#include <fcntl.h>
#include <limits.h>
#include <memory>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "cfgldr/ar-21-11/exm_flatcfg_generated.h"
#include "mocks/Mock_ExmFlatCfg.hpp"
#include "Mock_flatcfg.hpp"
#include "ara/exec/execution_client.h"
#include "utils/DaemonMemoryPool.hpp"

#include "TestMacros.hpp"

#include "gtest/gtest.h"

extern bool s_mockFlagValidExmEcuCfg;
extern void* s_mockValidExmEcuCfg_p;


namespace exm
{

namespace testing
{

/// @class FlatBufferParser_UT
/// @brief Fixture for FlatBufferParser testing
/// @page FlatBufferParser_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FlatBufferParser_UT
///      :id: TS_UT_FlatBufferParser
///      :status: accepted
///      :tests: SC_EXM_CFGLDR
///      :tags:
///         test_equi_class,
///         test_boundary,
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
///         This unit test case is to verify the functionalities of cfgldr::FlatBufferParser class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for cfgldr::FlatBufferParser class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                            | TestCase                                                        |
///         +=====================+==============+==================================+=================================================================+
///         | processName         | Valid        | ["" <= size_t]                   | | "": `getProcessNode_emptyStr`_                                |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | groupName           | Valid        | ["" <= size_t]                   | | "": `getModeGroupNode_emptyString`_                           |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | index               | Valid        | [0 <= UINT_MAX]                  | | -1: `loadConfiguration_checkBoundary`_                        |
///         |                     |              |                                  | | 0: `loadConfiguration_checkBoundary`_                         |
///         |                     |              |                                  | | UINT_MAX: `loadConfiguration_checkBoundary`_                  |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: FlatBufferParser_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FlatBufferParser_UT : public ::testing::Test
{
public:

    virtual void SetUp() {};

    virtual void TearDown() {};

    static void SetUpTestSuite()
    {
        exm::utils::InitDaemonMemoryPool();
    }

    static void TearDownTestSuite()
    {
        exm::utils::DeInitDaemonMemoryPool();
    }
};

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test call to FlatBufferParser constructor with possible responses from setenv/getenv**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, constructorGetSetEnvInEnv)
{
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});

    ara::core::Vector<ara::core::String> listSwClusters;
    EXPECT_CALL(*mockFlatCfg_p, getSwClusterList())
            .WillRepeatedly(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)));

    std::shared_ptr<void> ret_p;
    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));

    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeGroup*> flatBufferVectorMode;
    EXMFlatBuffer::ModeGroup modeGroup;
    flatBufferVectorMode.push_back(&modeGroup);

    EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(&flatBufferVectorMode));

    EXMFlatBuffer::MockModeGroup mockModeGroup;
    EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
    ara::core::String modeName = "testMode";

    EXPECT_CALL(mockModeGroup, ruleContextKey()).WillRepeatedly(::testing::Return(&modeName));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Process*> flatBufferVectorProcess;
    EXMFlatBuffer::Process process;
    flatBufferVectorProcess.push_back(&process);
    flatBufferVectorProcess.push_back(nullptr);

    EXPECT_CALL(mockExmEcuCfg, Process()).WillRepeatedly(::testing::Return(&flatBufferVectorProcess));

    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    ara::core::String processName = "testProcess";

    EXPECT_CALL(mockProcess, shortName()).WillRepeatedly(::testing::Return(&processName));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Machine*> flatBufferVectorMachine;
    EXMFlatBuffer::Machine machine;
    flatBufferVectorMachine.push_back(&machine);

    EXPECT_CALL(mockExmEcuCfg, Machine()).WillRepeatedly(::testing::Return(&flatBufferVectorMachine));

    EXMFlatBuffer::EXMEcuCfg exmEcuCfg;
    s_mockValidExmEcuCfg_p = &exmEcuCfg;
    s_mockFlagValidExmEcuCfg = true;
    setenv("ECUCFG_ENV_VAR_ROOTFOLDER", "TEST", 1);
    ::exm::cfgldr::FlatBufferParser flatbufferparser;
    unsetenv("ECUCFG_ENV_VAR_ROOTFOLDER");

    flatcfg::s_mockFlatCfg_p = nullptr;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = nullptr;
    EXMFlatBuffer::s_mockModeGroup_p = nullptr;
    EXMFlatBuffer::s_mockProcess_p = nullptr;
    s_mockValidExmEcuCfg_p = nullptr;
    s_mockFlagValidExmEcuCfg = false;
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test call to FlatBufferParser constructor with possible responses from setenv/getenv**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, constructorGetSetEnvEmptyEnv)
{
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});

    ara::core::Vector<ara::core::String> listSwClusters;
    EXPECT_CALL(*mockFlatCfg_p, getSwClusterList())
            .WillRepeatedly(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)));

    std::shared_ptr<void> ret_p;
    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));

    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeGroup*> flatBufferVectorMode;
    EXMFlatBuffer::ModeGroup modeGroup;
    flatBufferVectorMode.push_back(&modeGroup);

    EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(&flatBufferVectorMode));

    EXMFlatBuffer::MockModeGroup mockModeGroup;
    EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
    ara::core::String modeName = "testMode";

    EXPECT_CALL(mockModeGroup, ruleContextKey()).WillRepeatedly(::testing::Return(&modeName));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Process*> flatBufferVectorProcess;
    EXMFlatBuffer::Process process;
    flatBufferVectorProcess.push_back(&process);
    flatBufferVectorProcess.push_back(nullptr);

    EXPECT_CALL(mockExmEcuCfg, Process()).WillRepeatedly(::testing::Return(&flatBufferVectorProcess));

    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    ara::core::String processName = "testProcess";

    EXPECT_CALL(mockProcess, shortName()).WillRepeatedly(::testing::Return(&processName));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Machine*> flatBufferVectorMachine;
    EXMFlatBuffer::Machine machine;
    flatBufferVectorMachine.push_back(&machine);

    EXPECT_CALL(mockExmEcuCfg, Machine()).WillRepeatedly(::testing::Return(&flatBufferVectorMachine));

    EXMFlatBuffer::EXMEcuCfg exmEcuCfg;
    s_mockValidExmEcuCfg_p = &exmEcuCfg;
    s_mockFlagValidExmEcuCfg = true;
    setenv("ECUCFG_ENV_VAR_ROOTFOLDER", "", 1);
    ::exm::cfgldr::FlatBufferParser flatbufferparser;
    unsetenv("ECUCFG_ENV_VAR_ROOTFOLDER");
    flatcfg::s_mockFlatCfg_p = nullptr;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = nullptr;
    EXMFlatBuffer::s_mockModeGroup_p = nullptr;
    EXMFlatBuffer::s_mockProcess_p = nullptr;
    s_mockValidExmEcuCfg_p = nullptr;
    s_mockFlagValidExmEcuCfg = false;
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to getProcessShortNames**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, getProcessShortNamesSuccess)
{
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});

    ara::core::Vector<ara::core::String> listSwClusters;
    listSwClusters.push_back("TestSwCluster");
    EXPECT_CALL(*mockFlatCfg_p, getSwClusterList())
            .WillRepeatedly(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)));

    std::shared_ptr<void> ret_p;
    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));

    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeGroup*> flatBufferVectorMode;
    EXMFlatBuffer::ModeGroup modeGroup;
    flatBufferVectorMode.push_back(&modeGroup);

    EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(&flatBufferVectorMode));

    EXMFlatBuffer::MockModeGroup mockModeGroup;
    EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
    ara::core::String modeName = "testMode";

    EXPECT_CALL(mockModeGroup, ruleContextKey()).WillRepeatedly(::testing::Return(&modeName));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Process*> flatBufferVectorProcess;
    EXMFlatBuffer::Process process;
    flatBufferVectorProcess.push_back(&process);
    flatBufferVectorProcess.push_back(nullptr);

    EXPECT_CALL(mockExmEcuCfg, Process()).WillRepeatedly(::testing::Return(&flatBufferVectorProcess));

    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    ara::core::String processName = "testProcess";

    EXPECT_CALL(mockProcess, shortName()).WillRepeatedly(::testing::Return(&processName));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Machine*> flatBufferVectorMachine;
    EXMFlatBuffer::Machine machine;
    flatBufferVectorMachine.push_back(&machine);

    EXPECT_CALL(mockExmEcuCfg, Machine()).WillRepeatedly(::testing::Return(&flatBufferVectorMachine));

    EXMFlatBuffer::EXMEcuCfg exmEcuCfg;
    s_mockValidExmEcuCfg_p = &exmEcuCfg;
    s_mockFlagValidExmEcuCfg = true;

    ::exm::cfgldr::FlatBufferParser flatbufferparser;

    ::exm::cfgldr::IConfigLoaderDriver::ShortNames names;
    ASSERT_OK(flatbufferparser.getProcessShortNames(names));

    flatcfg::s_mockFlatCfg_p = nullptr;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = nullptr;
    EXMFlatBuffer::s_mockModeGroup_p = nullptr;
    EXMFlatBuffer::s_mockProcess_p = nullptr;
    s_mockValidExmEcuCfg_p = nullptr;
    s_mockFlagValidExmEcuCfg = false;
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getProcessShortNames fails**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, getProcessShortNamesFails)
{
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});

    ara::core::Vector<ara::core::String> listSwClusters;
    listSwClusters.push_back("TestSwCluster");
    EXPECT_CALL(*mockFlatCfg_p, getSwClusterList())
            .WillRepeatedly(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)));

    std::shared_ptr<void> ret_p;
    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));

    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    EXMFlatBuffer::EXMEcuCfg exmEcuCfg;
    ::exm::cfgldr::IConfigLoaderDriver::ShortNames names;

    // getProcessShortNames fails due to isOperational in getProcessShortNames fails
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        ASSERT_ERR(flatbufferparser.getProcessShortNames(names));
    }

    // getProcessShortNames fails due to LOCK in getProcessShortNames fails
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        flatbufferparser.rootNode = &exmEcuCfg;
        flatbufferparser.m_mapAccessMutex.working_object = false;

        ASSERT_ERR(flatbufferparser.getProcessShortNames(names));
    }

    // getProcessShortNames fails due to loadConfiguration in getProcessShortNames fails
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        flatbufferparser.rootNode = &exmEcuCfg;

        ASSERT_ERR(flatbufferparser.getProcessShortNames(names));
    }

    // getProcessShortNames fails due to TrySetNonEmptyStr in getProcessShortNames fails
    {
        EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
        EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeGroup*> flatBufferVectorMode;

        EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(&flatBufferVectorMode));

        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Process*> flatBufferVectorProcess;
        EXMFlatBuffer::Process process;
        flatBufferVectorProcess.push_back(&process);

        EXPECT_CALL(mockExmEcuCfg, Process()).WillRepeatedly(::testing::Return(&flatBufferVectorProcess));

        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        ara::core::String processName = "";

        EXPECT_CALL(mockProcess, shortName()).WillRepeatedly(::testing::Return(&processName));

        s_mockValidExmEcuCfg_p = &exmEcuCfg;
        s_mockFlagValidExmEcuCfg = true;

        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        ASSERT_ERR(flatbufferparser.getProcessShortNames(names));

        EXMFlatBuffer::s_mockEXMEcuCfg_p = nullptr;
        EXMFlatBuffer::s_mockProcess_p = nullptr;
        s_mockValidExmEcuCfg_p = nullptr;
        s_mockFlagValidExmEcuCfg = false;
    }

    // getProcessShortNames fails due to container in getProcessShortNames is full
    {
        EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
        EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeGroup*> flatBufferVectorMode;

        EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(&flatBufferVectorMode));

        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Process*> flatBufferVectorProcess;
        EXMFlatBuffer::Process process;
        flatBufferVectorProcess.push_back(&process);

        EXPECT_CALL(mockExmEcuCfg, Process()).WillRepeatedly(::testing::Return(&flatBufferVectorProcess));

        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        ara::core::String processName = "testProcess";

        EXPECT_CALL(mockProcess, shortName()).WillRepeatedly(::testing::Return(&processName));

        s_mockValidExmEcuCfg_p = &exmEcuCfg;
        s_mockFlagValidExmEcuCfg = true;

        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        names.usedElements = exm::cfgldr::IConfigLoaderDriver::SHORTNAME_LIST_MAX_SIZE;

        ASSERT_ERR(flatbufferparser.getProcessShortNames(names));

        names.usedElements = 0U;
        EXMFlatBuffer::s_mockEXMEcuCfg_p = nullptr;
        EXMFlatBuffer::s_mockProcess_p = nullptr;
        s_mockValidExmEcuCfg_p = nullptr;
        s_mockFlagValidExmEcuCfg = false;
    }

    flatcfg::s_mockFlatCfg_p = nullptr;
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to getModeGroupARPaths**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, getModeGroupARPathsSuccess)
{
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});

    ara::core::Vector<ara::core::String> listSwClusters;
    listSwClusters.push_back("TestSwCluster");
    EXPECT_CALL(*mockFlatCfg_p, getSwClusterList())
            .WillRepeatedly(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)));

    std::shared_ptr<void> ret_p;
    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));

    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeGroup*> flatBufferVectorMode;
    EXMFlatBuffer::ModeGroup modeGroup;
    flatBufferVectorMode.push_back(&modeGroup);
    flatBufferVectorMode.push_back(nullptr);

    EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(&flatBufferVectorMode));

    EXMFlatBuffer::MockModeGroup mockModeGroup;
    EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
    ara::core::String modeName = "testMode";

    EXPECT_CALL(mockModeGroup, ruleContextKey()).WillRepeatedly(::testing::Return(&modeName));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Process*> flatBufferVectorProcess;
    EXMFlatBuffer::Process process;
    flatBufferVectorProcess.push_back(&process);

    EXPECT_CALL(mockExmEcuCfg, Process()).WillRepeatedly(::testing::Return(&flatBufferVectorProcess));

    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    ara::core::String processName = "testProcess";

    EXPECT_CALL(mockProcess, shortName()).WillRepeatedly(::testing::Return(&processName));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Machine*> flatBufferVectorMachine;
    EXMFlatBuffer::Machine machine;
    flatBufferVectorMachine.push_back(&machine);

    EXPECT_CALL(mockExmEcuCfg, Machine()).WillRepeatedly(::testing::Return(&flatBufferVectorMachine));

    EXMFlatBuffer::EXMEcuCfg exmEcuCfg;
    s_mockValidExmEcuCfg_p = &exmEcuCfg;
    s_mockFlagValidExmEcuCfg = true;

    ::exm::cfgldr::FlatBufferParser flatbufferparser;

    ::exm::cfgldr::IConfigLoaderDriver::FGsArPathList names;
    ASSERT_OK(flatbufferparser.getModeGroupARPaths(names));

    flatcfg::s_mockFlatCfg_p = nullptr;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = nullptr;
    EXMFlatBuffer::s_mockModeGroup_p = nullptr;
    EXMFlatBuffer::s_mockProcess_p = nullptr;
    s_mockValidExmEcuCfg_p = nullptr;
    s_mockFlagValidExmEcuCfg = false;
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getModeGroupARPaths fails**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, getModeGroupARPathsFails)
{
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});

    ara::core::Vector<ara::core::String> listSwClusters;
    listSwClusters.push_back("TestSwCluster");
    EXPECT_CALL(*mockFlatCfg_p, getSwClusterList())
            .WillRepeatedly(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)));

    std::shared_ptr<void> ret_p;
    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));

    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    EXMFlatBuffer::EXMEcuCfg exmEcuCfg;
    ::exm::cfgldr::IConfigLoaderDriver::FGsArPathList names;

    // getModeGroupARPaths fails due to isOperational in getModeGroupARPaths fails
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        ASSERT_ERR(flatbufferparser.getModeGroupARPaths(names));
    }

    // getModeGroupARPaths fails due to LOCK in getModeGroupARPaths fails
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        flatbufferparser.rootNode = &exmEcuCfg;
        flatbufferparser.m_mapAccessMutex.working_object = false;

        ASSERT_ERR(flatbufferparser.getModeGroupARPaths(names));
    }

    // getModeGroupARPaths fails due to loadConfiguration in getModeGroupARPaths fails
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        flatbufferparser.rootNode = &exmEcuCfg;

        ASSERT_ERR(flatbufferparser.getModeGroupARPaths(names));
    }

    // getModeGroupARPaths fails due to TrySetNonEmptyStr in getModeGroupARPaths fails
    {
        EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
        EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeGroup*> flatBufferVectorMode;
        EXMFlatBuffer::ModeGroup modeGroup;
        flatBufferVectorMode.push_back(&modeGroup);

        EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(&flatBufferVectorMode));

        EXMFlatBuffer::MockModeGroup mockModeGroup;
        EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
        ara::core::String modeName = "";

        EXPECT_CALL(mockModeGroup, ruleContextKey()).WillRepeatedly(::testing::Return(&modeName));

        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Process*> flatBufferVectorProcess;

        EXPECT_CALL(mockExmEcuCfg, Process()).WillRepeatedly(::testing::Return(&flatBufferVectorProcess));

        s_mockValidExmEcuCfg_p = &exmEcuCfg;
        s_mockFlagValidExmEcuCfg = true;

        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        ASSERT_ERR(flatbufferparser.getModeGroupARPaths(names));

        EXMFlatBuffer::s_mockEXMEcuCfg_p = nullptr;
        EXMFlatBuffer::s_mockModeGroup_p = nullptr;
        s_mockValidExmEcuCfg_p = nullptr;
        s_mockFlagValidExmEcuCfg = false;
    }

    // getModeGroupARPaths fails due to container in getModeGroupARPaths is full
    {
        EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
        EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeGroup*> flatBufferVectorMode;
        EXMFlatBuffer::ModeGroup modeGroup;
        flatBufferVectorMode.push_back(&modeGroup);

        EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(&flatBufferVectorMode));

        EXMFlatBuffer::MockModeGroup mockModeGroup;
        EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
        ara::core::String modeName = "testMode";

        EXPECT_CALL(mockModeGroup, ruleContextKey()).WillRepeatedly(::testing::Return(&modeName));

        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Process*> flatBufferVectorProcess;

        EXPECT_CALL(mockExmEcuCfg, Process()).WillRepeatedly(::testing::Return(&flatBufferVectorProcess));

        s_mockValidExmEcuCfg_p = &exmEcuCfg;
        s_mockFlagValidExmEcuCfg = true;

        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        names.usedElements = exm::cfgldr::IConfigLoaderDriver::SHORTNAME_LIST_MAX_SIZE;

        ASSERT_ERR(flatbufferparser.getModeGroupARPaths(names));

        names.usedElements = 0U;
        EXMFlatBuffer::s_mockEXMEcuCfg_p = nullptr;
        EXMFlatBuffer::s_mockModeGroup_p = nullptr;
        s_mockValidExmEcuCfg_p = nullptr;
        s_mockFlagValidExmEcuCfg = false;
    }

    flatcfg::s_mockFlatCfg_p = nullptr;
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests that the getMachineNode returns value**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, getMachineNodeWorks)
{
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});

    ara::core::Vector<ara::core::String> listSwClusters;
    listSwClusters.push_back("TestSwCluster");
    EXPECT_CALL(*mockFlatCfg_p, getSwClusterList())
            .WillRepeatedly(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)));

    std::shared_ptr<void> ret_p;
    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));

    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeGroup*> flatBufferVectorMode;
    EXMFlatBuffer::ModeGroup modeGroup;
    flatBufferVectorMode.push_back(&modeGroup);

    EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(&flatBufferVectorMode));

    EXMFlatBuffer::MockModeGroup mockModeGroup;
    EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
    ara::core::String modeName = "testMode";

    EXPECT_CALL(mockModeGroup, ruleContextKey()).WillRepeatedly(::testing::Return(&modeName));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Process*> flatBufferVectorProcess;
    EXMFlatBuffer::Process process;
    flatBufferVectorProcess.push_back(&process);

    EXPECT_CALL(mockExmEcuCfg, Process()).WillRepeatedly(::testing::Return(&flatBufferVectorProcess));

    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    ara::core::String processName = "testProcess";

    EXPECT_CALL(mockProcess, shortName()).WillRepeatedly(::testing::Return(&processName));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Machine*> flatBufferVectorMachine;
    EXMFlatBuffer::Machine machine;
    flatBufferVectorMachine.push_back(&machine);

    EXPECT_CALL(mockExmEcuCfg, Machine()).WillRepeatedly(::testing::Return(&flatBufferVectorMachine));

    EXMFlatBuffer::EXMEcuCfg exmEcuCfg;
    s_mockValidExmEcuCfg_p = &exmEcuCfg;
    s_mockFlagValidExmEcuCfg = true;

    ::exm::cfgldr::FlatBufferParser flatbufferparser;

    // Whwn requiredCluster == loadedCluster
    ASSERT_NE(flatbufferparser.getMachineNode(), nullptr);

    // Whwn requiredCluster != loadedCluster
    flatbufferparser.loadedCluster = 1U;
    ASSERT_NE(flatbufferparser.getMachineNode(), nullptr);

    flatcfg::s_mockFlatCfg_p = nullptr;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = nullptr;
    EXMFlatBuffer::s_mockModeGroup_p = nullptr;
    EXMFlatBuffer::s_mockProcess_p = nullptr;
    s_mockValidExmEcuCfg_p = nullptr;
    s_mockFlagValidExmEcuCfg = false;
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getMachineNode fails**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, getMachineNodeFails)
{
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});

    ara::core::Vector<ara::core::String> listSwClusters;
    listSwClusters.push_back("TestSwCluster");
    EXPECT_CALL(*mockFlatCfg_p, getSwClusterList())
            .WillRepeatedly(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)));

    std::shared_ptr<void> ret_p;
    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));

    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    EXMFlatBuffer::EXMEcuCfg exmEcuCfg;

    // getMachineNode fails due to isOperational in getMachineNode fails
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        ASSERT_EQ(flatbufferparser.getMachineNode(), nullptr);
    }

    // getMachineNode fails due to LOCK in getMachineNode fails
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        flatbufferparser.rootNode = &exmEcuCfg;
        flatbufferparser.m_mapAccessMutex.working_object = false;

        ASSERT_EQ(flatbufferparser.getMachineNode(), nullptr);
    }

    // getMachineNode fails due to loadConfiguration in getMachineNode fails
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        flatbufferparser.rootNode = &exmEcuCfg;
        flatbufferparser.loadedCluster = 1U;

        ASSERT_EQ(flatbufferparser.getMachineNode(), nullptr);
    }

    // getMachineNode fails due to Machine returns nullptr
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        flatbufferparser.rootNode = &exmEcuCfg;

        EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
        EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;

        EXPECT_CALL(mockExmEcuCfg, Machine()).WillRepeatedly(::testing::Return(nullptr));

        ASSERT_EQ(flatbufferparser.getMachineNode(), nullptr);
    }

    flatcfg::s_mockFlatCfg_p = nullptr;
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests that the getProcessNode returns value**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, getProcessNodeWorks)
{
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});

    ara::core::Vector<ara::core::String> listSwClusters;
    listSwClusters.push_back("TestSwCluster");
    EXPECT_CALL(*mockFlatCfg_p, getSwClusterList())
            .WillRepeatedly(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)));

    std::shared_ptr<void> ret_p;
    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));

    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeGroup*> flatBufferVectorMode;
    EXMFlatBuffer::ModeGroup modeGroup;
    flatBufferVectorMode.push_back(&modeGroup);

    EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(&flatBufferVectorMode));

    EXMFlatBuffer::MockModeGroup mockModeGroup;
    EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
    ara::core::String modeName = "testMode";

    EXPECT_CALL(mockModeGroup, ruleContextKey()).WillRepeatedly(::testing::Return(&modeName));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Process*> flatBufferVectorProcess;
    EXMFlatBuffer::Process process;
    flatBufferVectorProcess.push_back(&process);

    EXPECT_CALL(mockExmEcuCfg, Process()).WillRepeatedly(::testing::Return(&flatBufferVectorProcess));

    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    ara::core::String processName = "testProcess";

    EXPECT_CALL(mockProcess, shortName()).WillRepeatedly(::testing::Return(&processName));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Machine*> flatBufferVectorMachine;
    EXMFlatBuffer::Machine machine;
    flatBufferVectorMachine.push_back(&machine);

    EXPECT_CALL(mockExmEcuCfg, Machine()).WillRepeatedly(::testing::Return(&flatBufferVectorMachine));

    EXMFlatBuffer::EXMEcuCfg exmEcuCfg;
    s_mockValidExmEcuCfg_p = &exmEcuCfg;
    s_mockFlagValidExmEcuCfg = true;

    ::exm::cfgldr::FlatBufferParser flatbufferparser;
    ::exm::cfgldr::IConfigLoaderDriver::ShortName name;
    ASSERT_OK(name.TrySetNonEmptyStr("testProcess"));

    // Whwn requiredCluster == loadedCluster
    ASSERT_NE(flatbufferparser.getProcessNode(name), nullptr);

    // Whwn requiredCluster != loadedCluster
    flatbufferparser.loadedCluster = 1U;
    ASSERT_NE(flatbufferparser.getProcessNode(name), nullptr);

    flatcfg::s_mockFlatCfg_p = nullptr;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = nullptr;
    EXMFlatBuffer::s_mockModeGroup_p = nullptr;
    EXMFlatBuffer::s_mockProcess_p = nullptr;
    s_mockValidExmEcuCfg_p = nullptr;
    s_mockFlagValidExmEcuCfg = false;
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check for empty string parameter of the getProcessNode method**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, getProcessNode_emptyStr)
{
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});

    ara::core::Vector<ara::core::String> listSwClusters;
    listSwClusters.push_back("TestSwCluster");
    EXPECT_CALL(*mockFlatCfg_p, getSwClusterList())
            .WillRepeatedly(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)));

    std::shared_ptr<void> ret_p;
    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));

    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeGroup*> flatBufferVectorMode;
    EXMFlatBuffer::ModeGroup modeGroup;
    flatBufferVectorMode.push_back(&modeGroup);

    EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(&flatBufferVectorMode));

    EXMFlatBuffer::MockModeGroup mockModeGroup;
    EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
    ara::core::String modeName = "testMode";

    EXPECT_CALL(mockModeGroup, ruleContextKey()).WillRepeatedly(::testing::Return(&modeName));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Process*> flatBufferVectorProcess;
    EXMFlatBuffer::Process process;
    flatBufferVectorProcess.push_back(&process);

    EXPECT_CALL(mockExmEcuCfg, Process()).WillRepeatedly(::testing::Return(&flatBufferVectorProcess));

    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    ara::core::String processName = "";

    EXPECT_CALL(mockProcess, shortName()).WillRepeatedly(::testing::Return(&processName));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Machine*> flatBufferVectorMachine;
    EXMFlatBuffer::Machine machine;
    flatBufferVectorMachine.push_back(&machine);

    EXPECT_CALL(mockExmEcuCfg, Machine()).WillRepeatedly(::testing::Return(&flatBufferVectorMachine));

    EXMFlatBuffer::EXMEcuCfg exmEcuCfg;
    s_mockValidExmEcuCfg_p = &exmEcuCfg;
    s_mockFlagValidExmEcuCfg = true;

    ::exm::cfgldr::FlatBufferParser flatbufferparser;
    ::exm::cfgldr::IConfigLoaderDriver::ShortName name;

    ASSERT_NE(flatbufferparser.getProcessNode(name), nullptr);

    flatbufferparser.loadedCluster = 1U;
    ASSERT_NE(flatbufferparser.getProcessNode(name), nullptr);

    flatcfg::s_mockFlatCfg_p = nullptr;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = nullptr;
    EXMFlatBuffer::s_mockModeGroup_p = nullptr;
    EXMFlatBuffer::s_mockProcess_p = nullptr;
    s_mockValidExmEcuCfg_p = nullptr;
    s_mockFlagValidExmEcuCfg = false;
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getProcessNode fails**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, getProcessNodeFails)
{
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});

    ara::core::Vector<ara::core::String> listSwClusters;
    listSwClusters.push_back("TestSwCluster");
    EXPECT_CALL(*mockFlatCfg_p, getSwClusterList())
            .WillRepeatedly(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)));

    std::shared_ptr<void> ret_p;
    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));

    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    EXMFlatBuffer::EXMEcuCfg exmEcuCfg;
    ::exm::cfgldr::IConfigLoaderDriver::ShortName name;

    // getProcessNode fails due to isOperational in getProcessNode fails
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        ASSERT_EQ(flatbufferparser.getProcessNode(name), nullptr);
    }

    // getProcessNode fails due to LOCK in getProcessNode fails
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        flatbufferparser.rootNode = &exmEcuCfg;
        flatbufferparser.m_mapAccessMutex.working_object = false;

        ASSERT_EQ(flatbufferparser.getProcessNode(name), nullptr);
    }

    // getProcessNode fails due to loadConfiguration in getProcessNode fails
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        flatbufferparser.rootNode = &exmEcuCfg;
        flatbufferparser.loadedCluster = 1U;

        ASSERT_EQ(flatbufferparser.getProcessNode(name), nullptr);
    }

    // getProcessNode fails due to the argument name is not an element of processMap
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        flatbufferparser.rootNode = &exmEcuCfg;

        ASSERT_EQ(flatbufferparser.getProcessNode(name), nullptr);
    }

    flatcfg::s_mockFlatCfg_p = nullptr;
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests that the getModeGroupNode returns value**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, getModeGroupNodeWorks)
{
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});

    ara::core::Vector<ara::core::String> listSwClusters;
    listSwClusters.push_back("TestSwCluster");
    EXPECT_CALL(*mockFlatCfg_p, getSwClusterList())
            .WillRepeatedly(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)));

    std::shared_ptr<void> ret_p;
    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));

    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeGroup*> flatBufferVectorMode;
    EXMFlatBuffer::ModeGroup modeGroup;
    flatBufferVectorMode.push_back(&modeGroup);

    EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(&flatBufferVectorMode));

    EXMFlatBuffer::MockModeGroup mockModeGroup;
    EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
    ara::core::String modeName = "testMode";

    EXPECT_CALL(mockModeGroup, ruleContextKey()).WillRepeatedly(::testing::Return(&modeName));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Process*> flatBufferVectorProcess;
    EXMFlatBuffer::Process process;
    flatBufferVectorProcess.push_back(&process);

    EXPECT_CALL(mockExmEcuCfg, Process()).WillRepeatedly(::testing::Return(&flatBufferVectorProcess));

    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    ara::core::String processName = "testProcess";

    EXPECT_CALL(mockProcess, shortName()).WillRepeatedly(::testing::Return(&processName));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Machine*> flatBufferVectorMachine;
    EXMFlatBuffer::Machine machine;
    flatBufferVectorMachine.push_back(&machine);

    EXPECT_CALL(mockExmEcuCfg, Machine()).WillRepeatedly(::testing::Return(&flatBufferVectorMachine));

    EXMFlatBuffer::EXMEcuCfg exmEcuCfg;
    s_mockValidExmEcuCfg_p = &exmEcuCfg;
    s_mockFlagValidExmEcuCfg = true;

    ::exm::cfgldr::FlatBufferParser flatbufferparser;

    ::exm::cfgldr::IConfigLoaderDriver::AutosarArPath name;
    ASSERT_OK(name.TrySetNonEmptyStr("testMode"));

    // Whwn requiredCluster == loadedCluster
    ASSERT_NE(flatbufferparser.getModeGroupNode(name), nullptr);

    // Whwn requiredCluster != loadedCluster
    flatbufferparser.loadedCluster = 1U;
    ASSERT_NE(flatbufferparser.getModeGroupNode(name), nullptr);

    flatcfg::s_mockFlatCfg_p = nullptr;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = nullptr;
    EXMFlatBuffer::s_mockModeGroup_p = nullptr;
    EXMFlatBuffer::s_mockProcess_p = nullptr;
    s_mockValidExmEcuCfg_p = nullptr;
    s_mockFlagValidExmEcuCfg = false;
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check for empty string parameter of the getModeGroupNode method**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, getModeGroupNode_emptyString)
{
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});

    ara::core::Vector<ara::core::String> listSwClusters;
    listSwClusters.push_back("TestSwCluster");
    EXPECT_CALL(*mockFlatCfg_p, getSwClusterList())
            .WillRepeatedly(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)));

    std::shared_ptr<void> ret_p;
    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));

    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeGroup*> flatBufferVectorMode;
    EXMFlatBuffer::ModeGroup modeGroup;
    flatBufferVectorMode.push_back(&modeGroup);

    EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(&flatBufferVectorMode));

    EXMFlatBuffer::MockModeGroup mockModeGroup;
    EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
    ara::core::String modeName = "testMode";

    EXPECT_CALL(mockModeGroup, ruleContextKey()).WillRepeatedly(::testing::Return(&modeName));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Process*> flatBufferVectorProcess;
    EXMFlatBuffer::Process process;
    flatBufferVectorProcess.push_back(&process);

    EXPECT_CALL(mockExmEcuCfg, Process()).WillRepeatedly(::testing::Return(&flatBufferVectorProcess));

    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    ara::core::String processName = "";

    EXPECT_CALL(mockProcess, shortName()).WillRepeatedly(::testing::Return(&processName));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Machine*> flatBufferVectorMachine;
    EXMFlatBuffer::Machine machine;
    flatBufferVectorMachine.push_back(&machine);

    EXPECT_CALL(mockExmEcuCfg, Machine()).WillRepeatedly(::testing::Return(&flatBufferVectorMachine));

    EXMFlatBuffer::EXMEcuCfg exmEcuCfg;
    s_mockValidExmEcuCfg_p = &exmEcuCfg;
    s_mockFlagValidExmEcuCfg = true;

    ::exm::cfgldr::FlatBufferParser flatbufferparser;

    ::exm::cfgldr::IConfigLoaderDriver::AutosarArPath name;

    ASSERT_EQ(flatbufferparser.getModeGroupNode(name), nullptr);

    flatcfg::s_mockFlatCfg_p = nullptr;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = nullptr;
    EXMFlatBuffer::s_mockModeGroup_p = nullptr;
    EXMFlatBuffer::s_mockProcess_p = nullptr;
    s_mockValidExmEcuCfg_p = nullptr;
    s_mockFlagValidExmEcuCfg = false;
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getModeGroupNode fails**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, getModeGroupNodeFails)
{
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});

    ara::core::Vector<ara::core::String> listSwClusters;
    listSwClusters.push_back("TestSwCluster");
    EXPECT_CALL(*mockFlatCfg_p, getSwClusterList())
            .WillRepeatedly(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)));

    std::shared_ptr<void> ret_p;
    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));

    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    EXMFlatBuffer::EXMEcuCfg exmEcuCfg;
    ::exm::cfgldr::IConfigLoaderDriver::AutosarArPath name;

    // getModeGroupNode fails due to isOperational in getModeGroupNode fails
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        ASSERT_EQ(flatbufferparser.getModeGroupNode(name), nullptr);
    }

    // getModeGroupNode fails due to LOCK in getModeGroupNode fails
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        flatbufferparser.rootNode = &exmEcuCfg;
        flatbufferparser.m_mapAccessMutex.working_object = false;

        ASSERT_EQ(flatbufferparser.getModeGroupNode(name), nullptr);
    }

    // getModeGroupNode fails due to loadConfiguration in getModeGroupNode fails
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        flatbufferparser.rootNode = &exmEcuCfg;
        flatbufferparser.loadedCluster = 1U;

        ASSERT_EQ(flatbufferparser.getModeGroupNode(name), nullptr);
    }

    // getModeGroupNode fails due to the argument name is not an element of modeGroupMap
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        flatbufferparser.rootNode = &exmEcuCfg;

        ASSERT_EQ(flatbufferparser.getModeGroupNode(name), nullptr);
    }

    flatcfg::s_mockFlatCfg_p = nullptr;
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests that the getEmProcessNode returns value**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, getEmProcessNodeWorks)
{
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});

    ara::core::Vector<ara::core::String> listSwClusters;
    listSwClusters.push_back("TestSwCluster");
    EXPECT_CALL(*mockFlatCfg_p, getSwClusterList())
            .WillRepeatedly(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)));

    std::shared_ptr<void> ret_p;
    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));

    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeGroup*> flatBufferVectorMode;
    EXMFlatBuffer::ModeGroup modeGroup;
    flatBufferVectorMode.push_back(&modeGroup);

    EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(&flatBufferVectorMode));

    EXMFlatBuffer::MockModeGroup mockModeGroup;
    EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
    ara::core::String modeName = "testMode";

    EXPECT_CALL(mockModeGroup, ruleContextKey()).WillRepeatedly(::testing::Return(&modeName));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Process*> flatBufferVectorProcess;
    EXMFlatBuffer::Process process;
    flatBufferVectorProcess.push_back(&process);

    EXPECT_CALL(mockExmEcuCfg, Process()).WillRepeatedly(::testing::Return(&flatBufferVectorProcess));

    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    ara::core::String processName = "testProcess";

    EXPECT_CALL(mockProcess, shortName()).WillRepeatedly(::testing::Return(&processName));

    ara::core::String fcAffiliation = "EXECUTION_MANAGEMENT";

    EXPECT_CALL(mockProcess, functionClusterAffiliation()).WillRepeatedly(::testing::Return(&fcAffiliation));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Machine*> flatBufferVectorMachine;
    EXMFlatBuffer::Machine machine;
    flatBufferVectorMachine.push_back(&machine);

    EXPECT_CALL(mockExmEcuCfg, Machine()).WillRepeatedly(::testing::Return(&flatBufferVectorMachine));

    EXMFlatBuffer::EXMEcuCfg exmEcuCfg;
    s_mockValidExmEcuCfg_p = &exmEcuCfg;
    s_mockFlagValidExmEcuCfg = true;

    ::exm::cfgldr::FlatBufferParser flatbufferparser;

    ASSERT_NE(flatbufferparser.getEmProcessNode(), nullptr);

    flatcfg::s_mockFlatCfg_p = nullptr;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = nullptr;
    EXMFlatBuffer::s_mockModeGroup_p = nullptr;
    EXMFlatBuffer::s_mockProcess_p = nullptr;
    s_mockValidExmEcuCfg_p = nullptr;
    s_mockFlagValidExmEcuCfg = false;
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getEmProcessNode fails**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, getEmProcessNodeFails)
{
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});

    ara::core::Vector<ara::core::String> listSwClusters;
    listSwClusters.push_back("TestSwCluster");
    EXPECT_CALL(*mockFlatCfg_p, getSwClusterList())
            .WillRepeatedly(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)));

    std::shared_ptr<void> ret_p;
    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));

    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    EXMFlatBuffer::EXMEcuCfg exmEcuCfg;

    // getEmProcessNode fails due to isOperational in getEmProcessNode fails
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        ASSERT_EQ(flatbufferparser.getEmProcessNode(), nullptr);
    }

    // getEmProcessNode fails due to LOCK in getEmProcessNode fails
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        flatbufferparser.rootNode = &exmEcuCfg;
        flatbufferparser.m_mapAccessMutex.working_object = false;

        ASSERT_EQ(flatbufferparser.getEmProcessNode(), nullptr);
    }

    // getEmProcessNode fails due to loadConfiguration in getEmProcessNode fails
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        flatbufferparser.rootNode = &exmEcuCfg;

        ASSERT_EQ(flatbufferparser.getEmProcessNode(), nullptr);
    }

    // getEmProcessNode fails due to Process returns nullptr
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        flatbufferparser.rootNode = &exmEcuCfg;

        EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
        EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeGroup*> flatBufferVectorMode;

        EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(&flatBufferVectorMode));

        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Process*> flatBufferVectorProcess;

        EXPECT_CALL(mockExmEcuCfg, Process())
                .WillOnce(::testing::Return(&flatBufferVectorProcess))
                .WillOnce(::testing::Return(&flatBufferVectorProcess))
                .WillOnce(::testing::Return(nullptr));

        EXMFlatBuffer::EXMEcuCfg exmEcuCfg;
        s_mockValidExmEcuCfg_p = &exmEcuCfg;
        s_mockFlagValidExmEcuCfg = true;

        ASSERT_EQ(flatbufferparser.getEmProcessNode(), nullptr);

        EXMFlatBuffer::s_mockEXMEcuCfg_p = nullptr;
        s_mockValidExmEcuCfg_p = nullptr;
        s_mockFlagValidExmEcuCfg = false;
    }

    // getEmProcessNode fails due to attribute is not "EXECUTION_MANAGEMENT"
    // getEmProcessNode fails due to attribute is nullptr
    // getEmProcessNode fails due to Process()->Get(i) returns nullptr
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        flatbufferparser.rootNode = &exmEcuCfg;

        EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
        EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeGroup*> flatBufferVectorMode;

        EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(&flatBufferVectorMode));

        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Process*> flatBufferVectorProcess;
        EXMFlatBuffer::Process process;
        flatBufferVectorProcess.push_back(&process);
        flatBufferVectorProcess.push_back(&process);
        flatBufferVectorProcess.push_back(nullptr);

        EXPECT_CALL(mockExmEcuCfg, Process()).WillRepeatedly(::testing::Return(&flatBufferVectorProcess));

        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        ara::core::String processName = "testProcess";

        EXPECT_CALL(mockProcess, shortName()).WillRepeatedly(::testing::Return(&processName));

        ara::core::String fcAffiliation = "Dummy";

        EXPECT_CALL(mockProcess, functionClusterAffiliation())
                .WillOnce(::testing::Return(&fcAffiliation))
                .WillOnce(::testing::Return(nullptr));

        EXMFlatBuffer::EXMEcuCfg exmEcuCfg;
        s_mockValidExmEcuCfg_p = &exmEcuCfg;
        s_mockFlagValidExmEcuCfg = true;

        ASSERT_EQ(flatbufferparser.getEmProcessNode(), nullptr);

        EXMFlatBuffer::s_mockEXMEcuCfg_p = nullptr;
        EXMFlatBuffer::s_mockProcess_p = nullptr;
        s_mockValidExmEcuCfg_p = nullptr;
        s_mockFlagValidExmEcuCfg = false;
    }

    flatcfg::s_mockFlatCfg_p = nullptr;
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to reloadConfiguration**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, reloadConfigurationSuccess)
{
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});

    ara::core::Vector<ara::core::String> listSwClusters;
    listSwClusters.push_back("TestSwCluster");
    EXPECT_CALL(*mockFlatCfg_p, getSwClusterList())
            .WillRepeatedly(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)));

    std::shared_ptr<void> ret_p;
    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));

    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeGroup*> flatBufferVectorMode;
    EXMFlatBuffer::ModeGroup modeGroup;
    flatBufferVectorMode.push_back(&modeGroup);

    EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(&flatBufferVectorMode));

    EXMFlatBuffer::MockModeGroup mockModeGroup;
    EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
    ara::core::String modeName = "testMode";

    EXPECT_CALL(mockModeGroup, ruleContextKey()).WillRepeatedly(::testing::Return(&modeName));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Process*> flatBufferVectorProcess;
    EXMFlatBuffer::Process process;
    flatBufferVectorProcess.push_back(&process);

    EXPECT_CALL(mockExmEcuCfg, Process()).WillRepeatedly(::testing::Return(&flatBufferVectorProcess));

    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    ara::core::String processName = "testProcess";

    EXPECT_CALL(mockProcess, shortName()).WillRepeatedly(::testing::Return(&processName));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Machine*> flatBufferVectorMachine;
    EXMFlatBuffer::Machine machine;
    flatBufferVectorMachine.push_back(&machine);

    EXPECT_CALL(mockExmEcuCfg, Machine()).WillRepeatedly(::testing::Return(&flatBufferVectorMachine));

    EXMFlatBuffer::EXMEcuCfg exmEcuCfg;
    s_mockValidExmEcuCfg_p = &exmEcuCfg;
    s_mockFlagValidExmEcuCfg = true;

    ::exm::cfgldr::FlatBufferParser flatbufferparser;

    ASSERT_OK(flatbufferparser.reloadConfiguration());

    flatcfg::s_mockFlatCfg_p = nullptr;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = nullptr;
    EXMFlatBuffer::s_mockModeGroup_p = nullptr;
    EXMFlatBuffer::s_mockProcess_p = nullptr;
    s_mockValidExmEcuCfg_p = nullptr;
    s_mockFlagValidExmEcuCfg = false;
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test reloadConfiguration fails**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, reloadConfigurationFails)
{
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});

    ara::core::Vector<ara::core::String> listSwClusters;
    listSwClusters.push_back("TestSwCluster");
    EXPECT_CALL(*mockFlatCfg_p, getSwClusterList())
            .WillOnce(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)))
            .WillOnce(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)))
            .WillOnce(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)))
            .WillRepeatedly(::testing::Return(
                    ara::core::Result<ara::core::Vector<ara::core::String>>::FromError(ara::exec::ExecErrc::kGeneralError)));

    std::shared_ptr<void> ret_p;
    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillOnce(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)))
            .WillOnce(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)))
            .WillOnce(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)))
            .WillOnce(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromError(ara::exec::ExecErrc::kGeneralError)))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));

    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    // reloadConfiguration fails due to loadConfiguration in reloadConfiguration fails
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
        EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeGroup*> flatBufferVectorMode;

        EXPECT_CALL(mockExmEcuCfg, ModeGroup())
                .WillOnce(::testing::Return(&flatBufferVectorMode))
                .WillOnce(::testing::Return(&flatBufferVectorMode))
                .WillOnce(::testing::Return(nullptr))
                .WillRepeatedly(::testing::Return(&flatBufferVectorMode));

        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Process*> flatBufferVectorProcess;

        EXPECT_CALL(mockExmEcuCfg, Process())
                .WillOnce(::testing::Return(&flatBufferVectorProcess))
                .WillOnce(::testing::Return(&flatBufferVectorProcess))
                .WillOnce(::testing::Return(nullptr))
                .WillRepeatedly(::testing::Return(&flatBufferVectorProcess));

        EXMFlatBuffer::EXMEcuCfg exmEcuCfg;
        s_mockValidExmEcuCfg_p = &exmEcuCfg;
        s_mockFlagValidExmEcuCfg = true;

        ASSERT_ERR(flatbufferparser.reloadConfiguration());

        EXMFlatBuffer::s_mockEXMEcuCfg_p = nullptr;
        s_mockValidExmEcuCfg_p = nullptr;
        s_mockFlagValidExmEcuCfg = false;
    }

    // reloadConfiguration fails due to LOCK in reloadConfiguration fails
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        flatbufferparser.m_mapAccessMutex.working_object = false;

        ASSERT_ERR(flatbufferparser.reloadConfiguration());
    }

    // reloadConfiguration fails due to loadSWClusters in reloadConfiguration fails
    {
        ::exm::cfgldr::FlatBufferParser flatbufferparser;

        ASSERT_ERR(flatbufferparser.reloadConfiguration());
    }

    flatcfg::s_mockFlatCfg_p = nullptr;
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test loadSWClusters fails**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, loadSWClustersFails)
{
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});

    ara::core::Vector<ara::core::String> listSwClusters;
    EXPECT_CALL(*mockFlatCfg_p, getSwClusterList())
            .WillRepeatedly(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)));

    std::shared_ptr<void> ret_p;
    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));

    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    ::exm::cfgldr::FlatBufferParser flatbufferparser;

    // loadSWClusters fails due to listSwClusters is empty
    ASSERT_ERR(flatbufferparser.loadSWClusters());

    flatcfg::s_mockFlatCfg_p = nullptr;
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test loadConfiguration fails**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, loadConfigurationFails)
{
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});

    ara::core::Vector<ara::core::String> listSwClusters;
    listSwClusters.push_back("TestSwCluster");
    EXPECT_CALL(*mockFlatCfg_p, getSwClusterList())
            .WillRepeatedly(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)));

    std::shared_ptr<void> ret_p;
    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillOnce(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromError(ara::exec::ExecErrc::kGeneralError)))
            .WillOnce(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromError(ara::exec::ExecErrc::kGeneralError)))
            .WillOnce(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromError(ara::exec::ExecErrc::kGeneralError)))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));

    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    EXMFlatBuffer::EXMEcuCfg exmEcuCfg;
    s_mockValidExmEcuCfg_p = &exmEcuCfg;
    s_mockFlagValidExmEcuCfg = true;

    ::exm::cfgldr::FlatBufferParser flatbufferparser;

    // loadConfiguration fails due to flatcfg::load fails
    {
        ASSERT_ERR(flatbufferparser.loadConfiguration(0U));
    }

    // loadConfiguration fails due to buildModeGroupMap fails
    {
        EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
        EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;

        EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(nullptr));

        ASSERT_ERR(flatbufferparser.loadConfiguration(0U));

        EXMFlatBuffer::s_mockEXMEcuCfg_p = nullptr;
    }

    // loadConfiguration fails due to buildProcessMap fails
    {
        EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
        EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeGroup*> flatBufferVectorMode;

        EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(&flatBufferVectorMode));

        ASSERT_ERR(flatbufferparser.loadConfiguration(0U));

        EXMFlatBuffer::s_mockEXMEcuCfg_p = nullptr;
    }

    flatcfg::s_mockFlatCfg_p = nullptr;
    s_mockValidExmEcuCfg_p = nullptr;
    s_mockFlagValidExmEcuCfg = false;
}

/// @page FlatBufferParser_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
///  **Test case: Boundary checks of the index parameter of the loadConfiguration method**
///
/// @endverbatim
/// @}
TEST_F(FlatBufferParser_UT, loadConfiguration_checkBoundary)
{
    std::unique_ptr<flatcfg::MockFlatCfg> mockFlatCfg_p{};
    mockFlatCfg_p = std::make_unique<flatcfg::MockFlatCfg>(flatbuffers::vrte::EXM{});

    ara::core::Vector<ara::core::String> listSwClusters;
    listSwClusters.push_back("TestSwCluster");
    EXPECT_CALL(*mockFlatCfg_p, getSwClusterList())
            .WillRepeatedly(::testing::Return(ara::core::Result<ara::core::Vector<ara::core::String>>::FromValue(listSwClusters)));

    std::shared_ptr<void> ret_p;
    EXPECT_CALL(*mockFlatCfg_p, load(::testing::_))
            .WillRepeatedly(::testing::Return(ara::core::Result<std::shared_ptr<void>>::FromValue(ret_p)));

    flatcfg::s_mockFlatCfg_p = std::move(mockFlatCfg_p);

    EXMFlatBuffer::MockEXMEcuCfg mockExmEcuCfg;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = &mockExmEcuCfg;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeGroup*> flatBufferVectorMode;

    EXPECT_CALL(mockExmEcuCfg, ModeGroup()).WillRepeatedly(::testing::Return(&flatBufferVectorMode));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::Process*> flatBufferVectorProcess;

    EXPECT_CALL(mockExmEcuCfg, Process())
            .WillOnce(::testing::Return(&flatBufferVectorProcess))
            .WillOnce(::testing::Return(&flatBufferVectorProcess))
            .WillOnce(::testing::Return(nullptr))
            .WillRepeatedly(::testing::Return(&flatBufferVectorProcess));

    EXMFlatBuffer::EXMEcuCfg exmEcuCfg;
    s_mockValidExmEcuCfg_p = &exmEcuCfg;
    s_mockFlagValidExmEcuCfg = true;

    ::exm::cfgldr::FlatBufferParser flatbufferparser;

    ASSERT_EQ(flatbufferparser.loadConfiguration(-1), StdReturnType::OK);
    ASSERT_EQ(flatbufferparser.loadConfiguration(0), StdReturnType::OK);
    ASSERT_EQ(flatbufferparser.loadConfiguration(UINT_MAX), StdReturnType::OK);

    EXMFlatBuffer::s_mockEXMEcuCfg_p = nullptr;
    EXMFlatBuffer::s_mockEXMEcuCfg_p = nullptr;
    flatcfg::s_mockFlatCfg_p = nullptr;
    s_mockValidExmEcuCfg_p = nullptr;
    s_mockFlagValidExmEcuCfg = false;
}

} // namespace testing

} // namespace exm