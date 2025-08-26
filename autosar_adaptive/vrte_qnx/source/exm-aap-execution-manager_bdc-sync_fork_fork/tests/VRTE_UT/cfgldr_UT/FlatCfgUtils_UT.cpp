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
/// @file      FlatCfgUtils_UT.cpp
/// @brief     Declaration/Definition of FlatCfgUtils_UT
/// @author    Marius Rotovei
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
#include "utils/DaemonMemoryPool.hpp"
#include "TestMacros.hpp"
#include "gtest/gtest.h"
namespace
{
exm::cfgldr::IConfigLoaderDriver::EnvVar makeEnvVar(const std::string input)
{
    exm::cfgldr::IConfigLoaderDriver::EnvVar enVar;
    enVar.TrySetStr(input.c_str());
    return enVar;
}
} // namespace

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
///      :tags:
///         test_equi_class,
///         test_boundary,
///         test_fault_inj
///
///      **Test Environment**
///         The script `ut_setup.py` is used to build the unit tests for Linux and QNX. The same script then copies the built artifacts on a
///         QEMU machine, and calls the script `ut_run.py` to handle the test execution. The build artifacts are the test executables and
///         various dynamic and static libraries. The target image for the Unit tests downloads the required libraries from conan packages.
///
///      **Test Preparation**
///         The Unit Tests are run via the `ut_run.py` script. Once the tests are built, they are copied over to the QEMU machine.
///         Each test is run sequentially due to various system calls which may affect the results if run parallelly. The test script opens
///         a SSH connection to the QEMU machine and runs the test executable. The script collects both the manner in which the test
///         finishes and its output for creating the test reports which will be available as artifacts and also for generating the
///         documentation.
///
///      **Test Scope**
///
///         This unit test case is to verify the functionalities of cfgldr::FlatCfgUtils class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for cfgldr::FlatCfgUtils class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                            | TestCase                                                        |
///         +=====================+==============+==================================+=================================================================+
///         | envVars             | Valid        | [empty vector],                  | | empty: `BoundaryEnvVarsEmptyVector`_                          |
///         |                     |              | [loaded vector],                 | | loaded: `buildStartupConfigEnvVarsWorks`_                     |
///         |                     |              | [full vector]                    | | full: `BoundaryEnvVarsFullVector`_                            |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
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
protected:
    ::exm::testing::Mock_FlatBufferParser* m_mockFlatBufferParser_p;
    ::exm::cfgldr::IConfigLoaderDriver* instance;
};

FlatCfgUtils_UT::FlatCfgUtils_UT()
{
    m_mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ON_CALL(*m_mockFlatBufferParser_p, reloadConfiguration()).WillByDefault(::testing::Return(StdReturnType::OK));
    instance = new ::exm::cfgldr::FlatCfgUtils(m_mockFlatBufferParser_p);
}

FlatCfgUtils_UT::~FlatCfgUtils_UT()
{
    delete instance;
    m_mockFlatBufferParser_p = nullptr; // Should be deallocated inside FlatCfgUtils due to unique_ptr
}

void FlatCfgUtils_UT::SetUp()
{
    setenv("ECUCFG_ENV_VAR_ROOTFOLDER", "", 1);
}
void FlatCfgUtils_UT::TearDown()
{
    unsetenv("ECUCFG_ENV_VAR_ROOTFOLDER");
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test isOperational**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testisOperational)
{
    ASSERT_EQ(instance->isOperational(), true);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test UnLoadConfiguration**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testUnLoadConfiguration)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ON_CALL(*mockFlatBufferParser_p, reloadConfiguration()).WillByDefault(::testing::Return(StdReturnType::OK));
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);
    ::exm::cfgldr::IConfigLoaderDriver::EnvVar envVar;

    envVar.TrySetStr("testVar=1");
    ASSERT_OK(flatCfgUtils.globalEnvironment.try_push_back(envVar));
    ASSERT_EQ(flatCfgUtils.globalEnvironment.size(), 1);

    flatCfgUtils.UnLoadConfiguration();
    ASSERT_EQ(flatCfgUtils.globalEnvironment.size(), 0);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getGlobalEnvVars when machineNode is not nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testgetGlobalEnvVarsWithMachineNode)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ON_CALL(*mockFlatBufferParser_p, reloadConfiguration()).WillByDefault(::testing::Return(StdReturnType::OK));
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);

    // Mock return of MockMachine struct
    EXMFlatBuffer::MockMachine mockMachine;
    EXMFlatBuffer::s_mockMachine_p = &mockMachine;
    EXMFlatBuffer::Machine machine;

    EXPECT_CALL(*mockFlatBufferParser_p, getMachineNode()).WillRepeatedly(::testing::Return(&machine));

    EXMFlatBuffer::MockEnvironmentVariable mockEnvVar;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = &mockEnvVar;

    const ara::core::String envKey = "testVar1";
    EXPECT_CALL(mockEnvVar, key()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&envKey));

    const ara::core::String envValue = "1";
    EXPECT_CALL(mockEnvVar, value()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&envValue));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::EnvironmentVariable*> flatBufferVector;
    flatBufferVector.push_back(&mockEnvVar);
    EXPECT_CALL(mockMachine, environmentVariable())
            .WillOnce(::testing::Return(nullptr))
            .WillRepeatedly(::testing::Return(&flatBufferVector));

    // Testing the function returns OK when environmentVariable is nullptr
    ::exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;
    ASSERT_OK(flatCfgUtils.getGlobalEnvVars(envVars));

    // Testing the function returns OK when container is not nullptr
    ASSERT_OK(flatCfgUtils.getGlobalEnvVars(envVars));

    // Testing the function returns ERROR when container->Get(i) is nullptr
    flatBufferVector.push_back(nullptr);
    ASSERT_ERR(flatCfgUtils.getGlobalEnvVars(envVars));

    EXMFlatBuffer::s_mockMachine_p = nullptr;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getGlobalEnvVars error in the function TRY**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testgetGlobalEnvVarsErrorInTry)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ON_CALL(*mockFlatBufferParser_p, reloadConfiguration()).WillByDefault(::testing::Return(StdReturnType::OK));
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);

    // Mock return of MockMachine struct
    EXMFlatBuffer::MockMachine mockMachine;
    EXMFlatBuffer::s_mockMachine_p = &mockMachine;
    EXMFlatBuffer::Machine machine;

    EXPECT_CALL(*mockFlatBufferParser_p, getMachineNode()).WillRepeatedly(::testing::Return(&machine));

    EXMFlatBuffer::MockEnvironmentVariable mockEnvVar;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = &mockEnvVar;

    EXPECT_CALL(mockEnvVar, key()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(nullptr));

    const ara::core::String envValue = "1";
    EXPECT_CALL(mockEnvVar, value()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&envValue));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::EnvironmentVariable*> flatBufferVector;
    flatBufferVector.push_back(&mockEnvVar);
    EXPECT_CALL(mockMachine, environmentVariable()).WillOnce(::testing::Return(&flatBufferVector));

    // Testing the function returns ERROR when envVar is nullptr
    ::exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;
    ASSERT_ERR(flatCfgUtils.getGlobalEnvVars(envVars));

    EXMFlatBuffer::s_mockMachine_p = nullptr;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to getModeGroupARPaths**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testSuccessfulCallTogetModeGroupARPaths)
{
    ::exm::cfgldr::IConfigLoaderDriver::FGsArPathList container;

    ASSERT_OK(instance->getModeGroupARPaths(container));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getModeDeclarationsOfModeGroup**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testgetModeDeclarationsOfModeGroup)
{
    // Mock return of ModeGroup struct
    EXMFlatBuffer::MockModeGroup mockModeGroup;
    EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
    EXMFlatBuffer::ModeGroup modeGroup;

    // Mock return of ModeDeclaration struct
    EXMFlatBuffer::MockModeDeclaration mockModeDeclaration;
    EXMFlatBuffer::s_mockModeDeclaration_p = &mockModeDeclaration;
    EXMFlatBuffer::ModeDeclaration modeDeclaration;

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeDeclaration*> flatBufferVector;
    flatBufferVector.push_back(&modeDeclaration);
    EXPECT_CALL(mockModeGroup, modeDeclaration()).WillRepeatedly(::testing::Return(&flatBufferVector));

    const ara::core::String key = "Item";
    EXPECT_CALL(mockModeDeclaration, ruleContextKey()).WillRepeatedly(::testing::Return(&key));

    EXPECT_CALL(*m_mockFlatBufferParser_p, getModeGroupNode(::testing::_)).WillOnce(::testing::Return(&modeGroup));

    ::exm::cfgldr::IConfigLoaderDriver::FGSsArPathList container;
    ::exm::cfgldr::IConfigLoaderDriver::AutosarArPath name;

    ASSERT_OK(name.TrySetNonEmptyStr("Item"));
    ASSERT_OK(instance->getModeDeclarationsOfModeGroup(name, container));

    EXMFlatBuffer::s_mockModeGroup_p = nullptr;
    EXMFlatBuffer::s_mockModeDeclaration_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getModeDeclarationsOfModeGroup error with nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testgetModeDeclarationsOfModeGroupErrorWithNul)
{
    ::exm::cfgldr::IConfigLoaderDriver::FGSsArPathList container;
    ::exm::cfgldr::IConfigLoaderDriver::AutosarArPath name;

    // Testing the function returns ERROR when modeGroupNode is nullptr
    ASSERT_OK(name.TrySetNonEmptyStr("Item"));
    ASSERT_ERR(instance->getModeDeclarationsOfModeGroup(name, container));

    // Mock return of ModeGroup struct
    EXMFlatBuffer::MockModeGroup mockModeGroup;
    EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
    EXMFlatBuffer::ModeGroup modeGroup;

    // Mock return of ModeDeclaration struct
    EXMFlatBuffer::MockModeDeclaration mockModeDeclaration;
    EXMFlatBuffer::s_mockModeDeclaration_p = &mockModeDeclaration;
    EXMFlatBuffer::ModeDeclaration modeDeclaration;

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeDeclaration*> flatBufferVector;
    flatBufferVector.push_back(&modeDeclaration);
    flatBufferVector.push_back(nullptr);
    EXPECT_CALL(mockModeGroup, modeDeclaration()).WillRepeatedly(::testing::Return(&flatBufferVector));

    EXPECT_CALL(mockModeDeclaration, autosarArPath()).WillOnce(::testing::Return(nullptr));

    EXPECT_CALL(*m_mockFlatBufferParser_p, getModeGroupNode(::testing::_)).WillOnce(::testing::Return(&modeGroup));

    // Testing the function returns ERROR when modeDeclarationNode is nullptr
    ASSERT_ERR(instance->getModeDeclarationsOfModeGroup(name, container));

    EXMFlatBuffer::s_mockModeGroup_p = nullptr;
    EXMFlatBuffer::s_mockModeDeclaration_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getModeDeclarationsOfModeGroup error in the function TRY_MSG**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testgetModeDeclarationsOfModeGroupErrorInTryMsg)
{
    ::exm::cfgldr::IConfigLoaderDriver::FGSsArPathList container;
    ::exm::cfgldr::IConfigLoaderDriver::AutosarArPath name;

    EXPECT_CALL(*m_mockFlatBufferParser_p, isOperational())
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR))
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    // Testing the function returns ERROR when config loader is not initialized
    ASSERT_OK(name.TrySetNonEmptyStr("Item"));
    ASSERT_ERR(instance->getModeDeclarationsOfModeGroup(name, container));

    // Mock return of ModeGroup struct
    EXMFlatBuffer::MockModeGroup mockModeGroup;
    EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
    EXMFlatBuffer::ModeGroup modeGroup;

    // Mock return of ModeDeclaration struct
    EXMFlatBuffer::MockModeDeclaration mockModeDeclaration;
    EXMFlatBuffer::s_mockModeDeclaration_p = &mockModeDeclaration;
    EXMFlatBuffer::ModeDeclaration modeDeclaration;

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeDeclaration*> flatBufferVector;
    flatBufferVector.push_back(&modeDeclaration);
    flatBufferVector.push_back(&modeDeclaration);
    EXPECT_CALL(mockModeGroup, modeDeclaration()).WillRepeatedly(::testing::Return(&flatBufferVector));

    const ara::core::String keyEmp = "";
    const ara::core::String key = "Item";
    EXPECT_CALL(mockModeDeclaration, autosarArPath())
            .WillOnce(::testing::Return(&keyEmp))
            .WillOnce(::testing::Return(&keyEmp))
            .WillOnce(::testing::Return(&key))
            .WillOnce(::testing::Return(&key));

    EXPECT_CALL(*m_mockFlatBufferParser_p, getModeGroupNode(::testing::_)).WillRepeatedly(::testing::Return(&modeGroup));

    // Testing the function returns ERROR when ruleContextKey is empty
    ASSERT_OK(name.TrySetNonEmptyStr("Item"));
    ASSERT_ERR(instance->getModeDeclarationsOfModeGroup(name, container));

    // Testing the function returns ERROR when container is full
    container.usedElements = exm::cfgldr::IConfigLoaderDriver::SHORTNAME_LIST_MAX_SIZE;
    ASSERT_ERR(instance->getModeDeclarationsOfModeGroup(name, container));

    EXMFlatBuffer::s_mockModeGroup_p = nullptr;
    EXMFlatBuffer::s_mockModeDeclaration_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getModeDeclarationArPath**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testgetModeDeclarationArPath)
{
    // Mock return of ModeGroup struct
    EXMFlatBuffer::MockModeGroup mockModeGroup;
    EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
    EXMFlatBuffer::ModeGroup modeGroup;

    // Mock return of ModeDeclaration struct
    EXMFlatBuffer::MockModeDeclaration mockModeDeclaration;
    EXMFlatBuffer::s_mockModeDeclaration_p = &mockModeDeclaration;
    EXMFlatBuffer::ModeDeclaration modeDeclaration;

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeDeclaration*> flatBufferVector;
    EXPECT_CALL(mockModeGroup, modeDeclaration()).WillRepeatedly(::testing::Return(&flatBufferVector));

    const ara::core::String path = "testpath/testpath/";
    EXPECT_CALL(mockModeDeclaration, autosarArPath()).WillRepeatedly(::testing::Return(&path));

    EXPECT_CALL(*m_mockFlatBufferParser_p, getModeGroupNode(::testing::_)).WillRepeatedly(::testing::Return(&modeGroup));

    ::exm::cfgldr::IConfigLoaderDriver::AutosarArPath fgName;
    ::exm::cfgldr::IConfigLoaderDriver::AutosarArPath fgsName;
    ::exm::cfgldr::IConfigLoaderDriver::AutosarArPath arpath;

    ASSERT_OK(fgName.TrySetNonEmptyStr("Item"));
    ASSERT_OK(fgsName.TrySetNonEmptyStr("Startup"));

    // Testing the functions returns OK when the size of modeGroupNode is 0
    ASSERT_OK(instance->getModeDeclarationArPath(fgName, fgsName, arpath));

    // Testing the functions returns OK when ruleContextKey and fgsName are not equal
    flatBufferVector.push_back(&modeDeclaration);
    ASSERT_OK(instance->getModeDeclarationArPath(fgName, fgsName, arpath));

    // Testing the functions returns OK when ruleContextKey and fgsName are equal
    ASSERT_OK(instance->getModeDeclarationArPath(fgName, fgsName, arpath));

    EXMFlatBuffer::s_mockModeGroup_p = nullptr;
    EXMFlatBuffer::s_mockModeDeclaration_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getModeDeclarationArPath error with nullptr**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testgetModeDeclarationArPathErrorWithNul)
{
    // Mock return of ModeGroup struct
    EXMFlatBuffer::MockModeGroup mockModeGroup;
    EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
    EXMFlatBuffer::ModeGroup modeGroup;

    // Mock return of ModeDeclaration struct
    EXMFlatBuffer::MockModeDeclaration mockModeDeclaration;
    EXMFlatBuffer::s_mockModeDeclaration_p = &mockModeDeclaration;
    EXMFlatBuffer::ModeDeclaration modeDeclaration;

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeDeclaration*> flatBufferVectorNul;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeDeclaration*> flatBufferVector;
    flatBufferVectorNul.push_back(nullptr);
    flatBufferVector.push_back(&modeDeclaration);
    EXPECT_CALL(mockModeGroup, modeDeclaration())
            .WillOnce(::testing::Return(&flatBufferVectorNul))
            .WillOnce(::testing::Return(&flatBufferVectorNul))
            .WillOnce(::testing::Return(&flatBufferVectorNul))
            .WillRepeatedly(::testing::Return(&flatBufferVector));

    EXPECT_CALL(mockModeDeclaration, autosarArPath()).WillRepeatedly(::testing::Return(nullptr));

    EXPECT_CALL(*m_mockFlatBufferParser_p, getModeGroupNode(::testing::_))
            .WillOnce(::testing::Return(nullptr))
            .WillRepeatedly(::testing::Return(&modeGroup));

    ::exm::cfgldr::IConfigLoaderDriver::AutosarArPath fgName;
    ::exm::cfgldr::IConfigLoaderDriver::AutosarArPath fgsName;
    ::exm::cfgldr::IConfigLoaderDriver::AutosarArPath arpath;

    ASSERT_OK(fgName.TrySetNonEmptyStr("Item"));
    ASSERT_OK(fgsName.TrySetNonEmptyStr("Startup"));

    // Testing the functions returns ERROR when modeGroupNode is nullptr
    ASSERT_ERR(instance->getModeDeclarationArPath(fgName, fgsName, arpath));

    // Testing the functions returns ERROR when modeDeclarationNode is nullptr
    ASSERT_ERR(instance->getModeDeclarationArPath(fgName, fgsName, arpath));

    // Testing the functions returns ERROR when autosarArPath is nullptr
    ASSERT_ERR(instance->getModeDeclarationArPath(fgName, fgsName, arpath));

    // Testing the functions returns ERROR when autosarArPath is nullptr
    ASSERT_ERR(instance->getModeDeclarationArPath(fgName, fgsName, arpath));

    EXMFlatBuffer::s_mockModeGroup_p = nullptr;
    EXMFlatBuffer::s_mockModeDeclaration_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getModeDeclarationArPath error in the function TRY_MSG**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testgetModeDeclarationArPathErrorInTryMsg)
{
    ::exm::cfgldr::IConfigLoaderDriver::AutosarArPath fgName;
    ::exm::cfgldr::IConfigLoaderDriver::AutosarArPath fgsName;
    ::exm::cfgldr::IConfigLoaderDriver::AutosarArPath arpath;

    EXPECT_CALL(*m_mockFlatBufferParser_p, isOperational())
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR))
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    // Testing the function returns ERROR when config loader is not initialized
    ASSERT_ERR(instance->getModeDeclarationArPath(fgName, fgsName, arpath));

    // Mock return of ModeGroup struct
    EXMFlatBuffer::MockModeGroup mockModeGroup;
    EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
    EXMFlatBuffer::ModeGroup modeGroup;

    // Mock return of ModeDeclaration struct
    EXMFlatBuffer::MockModeDeclaration mockModeDeclaration;
    EXMFlatBuffer::s_mockModeDeclaration_p = &mockModeDeclaration;
    EXMFlatBuffer::ModeDeclaration modeDeclaration;

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ModeDeclaration*> flatBufferVector;
    flatBufferVector.push_back(&modeDeclaration);
    EXPECT_CALL(mockModeGroup, modeDeclaration()).WillRepeatedly(::testing::Return(&flatBufferVector));

    const ara::core::String pathEmpty = "";
    const ara::core::String pathNotEmpty = "Startup";
    EXPECT_CALL(mockModeDeclaration, autosarArPath())
        .WillOnce(::testing::Return(&pathEmpty))
        .WillOnce(::testing::Return(&pathEmpty))
        .WillOnce(::testing::Return(&pathEmpty)) //first trymsg
        .WillOnce(::testing::Return(&pathEmpty))
        .WillOnce(::testing::Return(&pathEmpty))
        .WillOnce(::testing::Return(&pathNotEmpty))
        .WillOnce(::testing::Return(&pathEmpty)) // second trymsg
        .WillOnce(::testing::Return(&pathEmpty))
        .WillOnce(::testing::Return(&pathEmpty))
        .WillOnce(::testing::Return(&pathNotEmpty))
        .WillOnce(::testing::Return(&pathNotEmpty)); // third call


    EXPECT_CALL(*m_mockFlatBufferParser_p, getModeGroupNode(::testing::_)).WillRepeatedly(::testing::Return(&modeGroup));

    ASSERT_OK(fgName.TrySetNonEmptyStr("Item"));
    ASSERT_OK(fgsName.TrySetNonEmptyStr("Startup"));

    // Testing the functions returns OK when ruleContextKey is empty
    ASSERT_ERR(instance->getModeDeclarationArPath(fgName, fgsName, arpath));

    // Testing the functions returns OK when autosarArPath is empty
    ASSERT_ERR(instance->getModeDeclarationArPath(fgName, fgsName, arpath));

    // Testing the functions returns OK when autosarArPath is not empty
    ASSERT_OK(instance->getModeDeclarationArPath(fgName, fgsName, arpath));

    EXMFlatBuffer::s_mockModeGroup_p = nullptr;
    EXMFlatBuffer::s_mockModeDeclaration_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to getProcessShortnames**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testSuccessfulCallTogetProcessShortnames)
{
    ::exm::cfgldr::IConfigLoaderDriver::ShortNames container;

    ASSERT_OK(instance->getProcessShortnames(container));
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test successful call to getProcessConfig**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testSuccessfulCallTogetProcessConfig)
{
    // Mock return of Process struct
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    EXMFlatBuffer::Process process;

    EXPECT_CALL(*m_mockFlatBufferParser_p, getProcessNode(::testing::_)).WillRepeatedly(::testing::Return(&process));

    const ara::core::String path = "testpath/testpath/";
    EXPECT_CALL(mockProcess, vrte_path()).WillRepeatedly(::testing::Return(&path));

    const ara::core::String name = "testName";
    EXPECT_CALL(mockProcess, executable_name()).WillRepeatedly(::testing::Return(&name));

    const ara::core::String version = "1";
    EXPECT_CALL(mockProcess, executable_version()).WillOnce(::testing::Return(&version)).WillRepeatedly(::testing::Return(nullptr));

    const ara::core::String coremask = "1";
    EXPECT_CALL(mockProcess, vrte_coremask()).WillOnce(::testing::Return(&coremask)).WillRepeatedly(::testing::Return(nullptr));

    EXMFlatBuffer::ExecutionStateReportingBehaviorEnum reportsExecState =
            EXMFlatBuffer::ExecutionStateReportingBehaviorEnum::ReportsExecutionState;
    EXMFlatBuffer::ExecutionStateReportingBehaviorEnum doesNotReportsExecState =
            EXMFlatBuffer::ExecutionStateReportingBehaviorEnum::DoesNotReportExecutionState;
    EXPECT_CALL(mockProcess, executable_reportingBehavior())
            .WillOnce(::testing::Return(reportsExecState))
            .WillRepeatedly(::testing::Return(doesNotReportsExecState));

    const ara::core::String affiliation = "testAffiliation";
    EXPECT_CALL(mockProcess, functionClusterAffiliation())
            .WillOnce(::testing::Return(&affiliation))
            .WillRepeatedly(::testing::Return(nullptr));

    EXPECT_CALL(mockProcess, vrte_uid()).WillRepeatedly(::testing::Return(1));

    EXPECT_CALL(mockProcess, vrte_gid()).WillRepeatedly(::testing::Return(2));

    const ara::core::String secPolType = "testType";
    EXPECT_CALL(mockProcess, vrte_securityPolicyDetails())
            .WillOnce(::testing::Return(&secPolType))
            .WillRepeatedly(::testing::Return(nullptr));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessSgid*> flatBufferVector;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessSgid*> flatBufferVectorEmp;
    EXMFlatBuffer::ProcessSgid sgid;
    flatBufferVector.push_back(nullptr);
    flatBufferVector.push_back(&sgid);
    EXPECT_CALL(mockProcess, vrte_sgids())
            .WillOnce(::testing::Return(&flatBufferVector))
            .WillOnce(::testing::Return(nullptr))
            .WillOnce(::testing::Return(&flatBufferVectorEmp))
            .WillRepeatedly(::testing::Return(&flatBufferVector));

    // Mock return of ProcessSgid struct
    EXMFlatBuffer::MockProcessSgid mockProcessSgid;
    EXMFlatBuffer::s_mockProcessSgid_p = &mockProcessSgid;

    EXPECT_CALL(mockProcessSgid, ruleContextKey()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(1));

    EXPECT_CALL(mockProcessSgid, vrte_sgid()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(1));

    ::exm::cfgldr::ProcessConfig container;
    ::exm::cfgldr::IConfigLoaderDriver::ShortName processName;

    // Testing the function returns OK when processNode is valid
    ASSERT_OK(processName.TrySetNonEmptyStr("testProcess"));
    ASSERT_OK(instance->getProcessConfig(processName, container));

    // Testing the function returns OK when executable_version, vrte_coremask, functionClusterAffiliation, vrte_securityPolicyDetails and
    // vrte_sgids is nullptr
    ASSERT_OK(instance->getProcessConfig(processName, container));

    // Testing the function returns OK when vrte_sgids is empty
    ASSERT_OK(instance->getProcessConfig(processName, container));

    // Testing the function returns OK when either processConfig.isSetUid and processConfig.isSetGid is true
    EXPECT_CALL(mockProcess, vrte_isSetUid()).WillOnce(::testing::Return(true));
    EXPECT_CALL(mockProcess, vrte_isSetGid()).WillOnce(::testing::Return(true));

    ASSERT_OK(instance->getProcessConfig(processName, container));

    EXMFlatBuffer::s_mockProcess_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getProcessConfig error**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testgetProcessConfigError)
{
    ::exm::cfgldr::ProcessConfig container;
    ::exm::cfgldr::IConfigLoaderDriver::ShortName processName;

    EXPECT_CALL(*m_mockFlatBufferParser_p, isOperational())
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR))
            .WillOnce(::testing::Return(StdReturnType::OK))
            .WillOnce(::testing::Return(StdReturnType::OK))
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR))
            .WillOnce(::testing::Return(StdReturnType::OK))
            .WillOnce(::testing::Return(StdReturnType::OK))
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR))
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    ASSERT_OK(processName.TrySetNonEmptyStr("testProcess"));

    // Testing the function returns ERROR when config loader not initialized in getProcessConfig
    ASSERT_ERR(instance->getProcessConfig(processName, container));

    // Testing the function returns ERROR when processNode is processNode is nullptr
    ASSERT_ERR(instance->getProcessConfig(processName, container));

    // Mock return of Process struct
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    EXMFlatBuffer::Process process;

    EXPECT_CALL(*m_mockFlatBufferParser_p, getProcessNode(::testing::_)).WillRepeatedly(::testing::Return(&process));

    const ara::core::String path = "testpath/testpath/";
    const ara::core::String pathEmp = "";
    const ara::core::String pathMax =
            "AAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAAB"
            "AAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAAB"
            "AAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAAB"
            "AAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAAB"
            "AAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAAB"
            "AAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAAB"
            "AAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAAB"
            "AAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAAB"
            "AAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAAB"
            "AAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAAB"
            "AAAAAAAAABAAAAAAAAABAAAAX"; // 1025bytes
    EXPECT_CALL(mockProcess, vrte_path())
            .WillOnce(::testing::Return(&path))
            .WillOnce(::testing::Return(&path))
            .WillOnce(::testing::Return(&pathMax))
            .WillOnce(::testing::Return(&path))
            .WillOnce(::testing::Return(&pathEmp))
            .WillOnce(::testing::Return(nullptr))
            .WillRepeatedly(::testing::Return(&path));

    const ara::core::String name = "testName";
    const ara::core::String nameEmp = "";
    EXPECT_CALL(mockProcess, executable_name())
            .WillOnce(::testing::Return(&name))
            .WillOnce(::testing::Return(&name))
            .WillOnce(::testing::Return(&name))
            .WillOnce(::testing::Return(&nameEmp))
            .WillOnce(::testing::Return(nullptr))
            .WillRepeatedly(::testing::Return(&name));

    const ara::core::String version = "1";
    const ara::core::String versionMax =
            "AAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABAAAAAAAAABX"; // 101bytes
    EXPECT_CALL(mockProcess, executable_version())
            .WillOnce(::testing::Return(&version))
            .WillOnce(::testing::Return(&version))
            .WillOnce(::testing::Return(&versionMax))
            .WillRepeatedly(::testing::Return(&version));

    const ara::core::String coremask1 = "1";
    const ara::core::String coremask0 = "0";
    EXPECT_CALL(mockProcess, vrte_coremask())
            .WillOnce(::testing::Return(&coremask1))
            .WillOnce(::testing::Return(&coremask1))
            .WillOnce(::testing::Return(&coremask0))
            .WillRepeatedly(::testing::Return(&coremask1));

    EXMFlatBuffer::ExecutionStateReportingBehaviorEnum state = EXMFlatBuffer::ExecutionStateReportingBehaviorEnum::ReportsExecutionState;
    EXMFlatBuffer::ExecutionStateReportingBehaviorEnum stateInv = static_cast<EXMFlatBuffer::ExecutionStateReportingBehaviorEnum>(3);
    EXPECT_CALL(mockProcess, executable_reportingBehavior())
            .WillOnce(::testing::Return(state))
            .WillOnce(::testing::Return(stateInv))
            .WillRepeatedly(::testing::Return(state));

    const ara::core::String affiliation = "testAffiliation";
    const ara::core::String affiliationEmp = "";
    EXPECT_CALL(mockProcess, functionClusterAffiliation())
            .WillOnce(::testing::Return(&affiliation))
            .WillOnce(::testing::Return(&affiliationEmp))
            .WillRepeatedly(::testing::Return(&affiliation));

    EXPECT_CALL(mockProcess, vrte_uid()).WillRepeatedly(::testing::Return(1));

    EXPECT_CALL(mockProcess, vrte_gid()).WillRepeatedly(::testing::Return(2));

    const ara::core::String secPolType = "testType";
    const ara::core::String secPolTypeEmp = "";
    EXPECT_CALL(mockProcess, vrte_securityPolicyDetails())
            .WillOnce(::testing::Return(&secPolType))
            .WillOnce(::testing::Return(&secPolTypeEmp))
            .WillRepeatedly(::testing::Return(&secPolType));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessSgid*> flatBufferVector;
    EXMFlatBuffer::ProcessSgid sgid;
    flatBufferVector.push_back(&sgid);
    EXPECT_CALL(mockProcess, vrte_sgids()).WillRepeatedly(::testing::Return(&flatBufferVector));

    // Mock return of ProcessSgid struct
    EXMFlatBuffer::MockProcessSgid mockProcessSgid;
    EXMFlatBuffer::s_mockProcessSgid_p = &mockProcessSgid;

    EXPECT_CALL(mockProcessSgid, ruleContextKey()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(1));

    EXPECT_CALL(mockProcessSgid, vrte_sgid()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(1));

    // Testing the function returns ERROR when config loader not initialized in getProcessConfigExecClientInfo
    ASSERT_ERR(instance->getProcessConfig(processName, container));

    // Testing the function returns ERROR when config loader not initialized in getProcessConfigSecurityGroups
    ASSERT_ERR(instance->getProcessConfig(processName, container));

    // Testing the function returns ERROR when vrte_path is too long
    ASSERT_ERR(instance->getProcessConfig(processName, container));

    // Testing the function returns ERROR when executable_version is too long
    ASSERT_ERR(instance->getProcessConfig(processName, container));

    // Testing the function returns ERROR when vrte_path is an empty string
    ASSERT_ERR(instance->getProcessConfig(processName, container));

    // Testing the function returns ERROR when vrte_path is nullptr
    ASSERT_ERR(instance->getProcessConfig(processName, container));

    // Testing the function returns ERROR when executable_name is an empty string
    ASSERT_ERR(instance->getProcessConfig(processName, container));

    // Testing the function returns ERROR when executable_name is nullptr
    ASSERT_ERR(instance->getProcessConfig(processName, container));

    // Testing the function returns ERROR when vrte_coremask is 0
    ASSERT_ERR(instance->getProcessConfig(processName, container));

    // Testing the function returns ERROR when executable_reportingBehavior is unexpected value
    ASSERT_ERR(instance->getProcessConfig(processName, container));

    // Testing the function returns ERROR when functionClusterAffiliation is an empty string
    ASSERT_ERR(instance->getProcessConfig(processName, container));

    // Testing the function returns ERROR when vrte_securityPolicyDetails is an empty string
    ASSERT_ERR(instance->getProcessConfig(processName, container));

    // Testing the function returns ERROR when container is full
    container.sgids.usedElements = exm::utils::MAX_SUPPLEMENTARY_GROUPS;
    ASSERT_ERR(instance->getProcessConfig(processName, container));

    EXMFlatBuffer::s_mockProcess_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to getProcessArPath**
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testSuccessfulCallTogetProcessArPath)
{
    // Mock return of Process struct
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    EXMFlatBuffer::Process process;

    EXPECT_CALL(*m_mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

    const ara::core::String path = "testpath/testpath/";
    EXPECT_CALL(mockProcess, autosarArPath()).WillOnce(::testing::Return(&path));

    ::exm::cfgldr::IConfigLoaderDriver::ShortName processName;
    ::exm::cfgldr::IConfigLoaderDriver::AutosarArPath processPath;

    // Testing the function returns OK when processNode is valid
    ASSERT_OK(processName.TrySetNonEmptyStr("testProcess"));
    ASSERT_OK(instance->getProcessArPath(processName, processPath));

    EXMFlatBuffer::s_mockProcess_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getProcessArPath error**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testgetProcessArPathError)
{
    ::exm::cfgldr::IConfigLoaderDriver::ShortName processName;
    ::exm::cfgldr::IConfigLoaderDriver::AutosarArPath processPath;

    EXPECT_CALL(*m_mockFlatBufferParser_p, isOperational())
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR))
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    // Testing the function returns ERROR when config loader is not initialized
    ASSERT_OK(processName.TrySetNonEmptyStr("testProcess"));
    ASSERT_ERR(instance->getProcessArPath(processName, processPath));

    // Testing the function returns ERROR when processNode is nullptr
    ASSERT_ERR(instance->getProcessArPath(processName, processPath));

    // Mock return of Process struct
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    EXMFlatBuffer::Process process;

    EXPECT_CALL(*m_mockFlatBufferParser_p, getProcessNode(::testing::_)).WillRepeatedly(::testing::Return(&process));

    const ara::core::String pathEmp = "";
    EXPECT_CALL(mockProcess, autosarArPath()).WillOnce(::testing::Return(nullptr)).WillOnce(::testing::Return(&pathEmp));

    // Testing the function returns ERROR when autosarArPath is nullptr
    ASSERT_ERR(instance->getProcessArPath(processName, processPath));

    // Testing the function returns ERROR when autosarArPath is empty
    ASSERT_ERR(instance->getProcessArPath(processName, processPath));

    EXMFlatBuffer::s_mockProcess_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to getStartupConfigExecutionDependencies**
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testSuccessfulCallTogetStartupConfigExecutionDependencies)
{
    // Mock return of Process struct
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    EXMFlatBuffer::Process process;

    EXPECT_CALL(*m_mockFlatBufferParser_p, getProcessNode(::testing::_)).WillRepeatedly(::testing::Return(&process));

    //  Mock return of ProcessStartupConfig struct from Process struct
    EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
    EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
    const ara::core::String dummyNameProcessConfig = {'d', 'p', 'c', '_', 'n', 'a', 'm', 'e'};
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
    mockProcessStartupConfigVec.push_back(&processStartupConfig);

    EXPECT_CALL(mockProcess, startupConfig())
            .WillRepeatedly(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                    &mockProcessStartupConfigVec)));

    EXPECT_CALL(mockProcessStartupConfig, shortName()).WillRepeatedly(::testing::Return(&dummyNameProcessConfig));

    EXMFlatBuffer::ProcessExecutionDependency processExecutionDependency;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessExecutionDependency*> mockProcessExecutionDependencyVec;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessExecutionDependency*> mockProcessExecutionDependencyVecEmp;
    mockProcessExecutionDependencyVec.push_back(nullptr);
    mockProcessExecutionDependencyVec.push_back(&processExecutionDependency);
    EXPECT_CALL(mockProcessStartupConfig, executionDependency())
            .WillOnce(::testing::Return(&mockProcessExecutionDependencyVec))
            .WillOnce(::testing::Return(&mockProcessExecutionDependencyVec))
            .WillOnce(::testing::Return(nullptr))
            .WillOnce(::testing::Return(&mockProcessExecutionDependencyVecEmp));

    //  Mock return of ProcessExecutionDependency
    EXMFlatBuffer::MockProcessExecutionDependency mockProcessExecutionDependency;
    EXMFlatBuffer::s_mockProcessExecutionDependency_p = &mockProcessExecutionDependency;
    const ara::core::String dummyStateRunning = "Running";
    const ara::core::String dummyStateTerminated = "Terminated";
    EXPECT_CALL(mockProcessExecutionDependency, stateName())
            .WillOnce(::testing::Return(&dummyStateRunning))
            .WillOnce(::testing::Return(&dummyStateRunning))
            .WillOnce(::testing::Return(&dummyStateRunning))
            .WillOnce(::testing::Return(&dummyStateRunning))
            .WillOnce(::testing::Return(&dummyStateTerminated))
            .WillOnce(::testing::Return(&dummyStateTerminated))
            .WillOnce(::testing::Return(&dummyStateTerminated));

    EXPECT_CALL(mockProcessExecutionDependency, targetProcess()).WillRepeatedly(::testing::Return(&process));

    const ara::core::String dummyProcessName = "dummyProcessName";
    EXPECT_CALL(mockProcess, shortName()).WillRepeatedly(::testing::Return(&dummyProcessName));

    const ara::core::String startupCfgShortNames = "dpc_name";
    const ara::core::String processName = "processName";
    ::exm::cfgldr::IConfigLoaderDriver::Dependencies deps;

    // Testing the function returns OK when state is Running
    ASSERT_OK(instance->getStartupConfigExecutionDependencies(processName.c_str(), startupCfgShortNames.c_str(), deps));

    // Testing the function returns OK when state is Terminated
    ASSERT_OK(instance->getStartupConfigExecutionDependencies(processName.c_str(), startupCfgShortNames.c_str(), deps));

    // Testing the function returns OK when executionDependency is nullptr
    ASSERT_OK(instance->getStartupConfigExecutionDependencies(processName.c_str(), startupCfgShortNames.c_str(), deps));

    // Testing the function returns OK when executionDependency is empty
    ASSERT_OK(instance->getStartupConfigExecutionDependencies(processName.c_str(), startupCfgShortNames.c_str(), deps));

    EXMFlatBuffer::s_mockProcess_p = nullptr;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigExecutionDependencies error**
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testgetStartupConfigExecutionDependenciesError)
{
    EXPECT_CALL(*m_mockFlatBufferParser_p, isOperational())
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR))
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    const ara::core::String startupCfgShortNames = "dpc_name";
    const ara::core::String processName = "processName";
    ::exm::cfgldr::IConfigLoaderDriver::Dependencies deps;

    // Testing the function returns ERROR when config loader not initialized
    ASSERT_ERR(instance->getStartupConfigExecutionDependencies(processName.c_str(), startupCfgShortNames.c_str(), deps));

    // Mock return of Process struct
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    EXMFlatBuffer::Process process;

    EXPECT_CALL(*m_mockFlatBufferParser_p, getProcessNode(::testing::_)).WillRepeatedly(::testing::Return(&process));

    //  Mock return of ProcessStartupConfig struct from Process struct
    EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
    EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
    const ara::core::String dummyNameProcessConfig = {'d', 'p', 'c', '_', 'n', 'a', 'm', 'e'};
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
    mockProcessStartupConfigVec.push_back(&processStartupConfig);

    EXPECT_CALL(mockProcess, startupConfig())
            .WillRepeatedly(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                    &mockProcessStartupConfigVec)));

    EXPECT_CALL(mockProcessStartupConfig, shortName()).WillRepeatedly(::testing::Return(&dummyNameProcessConfig));

    EXMFlatBuffer::ProcessExecutionDependency processExecutionDependency;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessExecutionDependency*> mockProcessExecutionDependencyVec;
    mockProcessExecutionDependencyVec.push_back(nullptr);
    mockProcessExecutionDependencyVec.push_back(&processExecutionDependency);
    EXPECT_CALL(mockProcessStartupConfig, executionDependency()).WillRepeatedly(::testing::Return(&mockProcessExecutionDependencyVec));

    EXMFlatBuffer::MockProcessExecutionDependency mockProcessExecutionDependency;
    EXMFlatBuffer::s_mockProcessExecutionDependency_p = &mockProcessExecutionDependency;
    const ara::core::String dummyStateRunning = "Running";
    const ara::core::String dummyState = "Dummy";
    const ara::core::String dummyStateEmp = "";
    EXPECT_CALL(mockProcessExecutionDependency, stateName())
            .WillOnce(::testing::Return(nullptr))
            .WillOnce(::testing::Return(nullptr))
            .WillOnce(::testing::Return(&dummyStateEmp))
            .WillOnce(::testing::Return(&dummyStateEmp))
            .WillOnce(::testing::Return(&dummyStateEmp))
            .WillOnce(::testing::Return(&dummyStateEmp))
            .WillOnce(::testing::Return(&dummyState))
            .WillOnce(::testing::Return(&dummyState))
            .WillOnce(::testing::Return(&dummyState))
            .WillRepeatedly(::testing::Return(&dummyStateRunning));

    EXPECT_CALL(mockProcessExecutionDependency, targetProcess()).WillRepeatedly(::testing::Return(&process));

    const ara::core::String dummyProcessName = "dummyProcessName";
    const ara::core::String dummyProcessNameEmp = "";
    EXPECT_CALL(mockProcess, shortName())
            .WillOnce(::testing::Return(nullptr))
            .WillOnce(::testing::Return(&dummyProcessNameEmp))
            .WillRepeatedly(::testing::Return(&dummyProcessName));

    const ara::core::String processNameEmp = "";
    // Testing the function returns ERROR when getStartupConfigNodeFromStrings fails
    ASSERT_ERR(instance->getStartupConfigExecutionDependencies(processNameEmp.c_str(), startupCfgShortNames.c_str(), deps));

    // Testing the function returns ERROR when stateName is nullptr
    ASSERT_ERR(instance->getStartupConfigExecutionDependencies(processName.c_str(), startupCfgShortNames.c_str(), deps));

    // Testing the function returns ERROR when Process::shortName is nullptr
    ASSERT_ERR(instance->getStartupConfigExecutionDependencies(processName.c_str(), startupCfgShortNames.c_str(), deps));

    // Testing the function returns ERROR when Process::shortName is empty
    ASSERT_ERR(instance->getStartupConfigExecutionDependencies(processName.c_str(), startupCfgShortNames.c_str(), deps));

    // Testing the function returns ERROR when stateName is invalid
    ASSERT_ERR(instance->getStartupConfigExecutionDependencies(processName.c_str(), startupCfgShortNames.c_str(), deps));

    // Testing the function returns ERROR when deps is full
    deps.usedElements = exm::utils::MAX_PROCESS_DEPENDENCY;
    ASSERT_ERR(instance->getStartupConfigExecutionDependencies(processName.c_str(), startupCfgShortNames.c_str(), deps));

    EXMFlatBuffer::s_mockProcess_p = nullptr;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to getStartupConfigLimits**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testSuccessfulCallTogetStartupConfigLimits)
{
    // Mock return of Process struct
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    EXMFlatBuffer::Process process;

    EXPECT_CALL(*m_mockFlatBufferParser_p, getProcessNode(::testing::_)).WillRepeatedly(::testing::Return(&process));

    //  Mock return of ProcessStartupConfig struct from Process struct
    EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
    EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
    const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                      't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
    mockProcessStartupConfigVec.push_back(&processStartupConfig);

    EXPECT_CALL(mockProcess, startupConfig())
            .WillRepeatedly(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                    &mockProcessStartupConfigVec)));

    EXPECT_CALL(mockProcessStartupConfig, shortName()).WillRepeatedly(::testing::Return(&dummyNameProcessConfig));

    // Mock return of ProcessStartupConfigHeapUsage
    EXMFlatBuffer::MockProcessStartupConfigHeapUsage mockHeapUsage;
    EXMFlatBuffer::s_mockProcessStartupConfigHeapUsage_p = &mockHeapUsage;

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfigHeapUsage*> mockProcessStartupConfigHeapUsageVec;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfigHeapUsage*> mockProcessStartupConfigHeapUsageVecNul;
    mockProcessStartupConfigHeapUsageVecNul.push_back(nullptr);
    mockProcessStartupConfigHeapUsageVec.push_back(&mockHeapUsage);
    EXPECT_CALL(mockProcessStartupConfig, heapUsage())
            .WillOnce(::testing::Return(nullptr))
            .WillOnce(::testing::Return(&mockProcessStartupConfigHeapUsageVecNul))
            .WillRepeatedly(::testing::Return(&mockProcessStartupConfigHeapUsageVec));

    const uint32_t keyValue = 20U;
    const int32_t keyInv = -1;
    EXPECT_CALL(mockHeapUsage, memoryConsumption()).WillOnce(::testing::Return(keyInv)).WillRepeatedly(::testing::Return(keyValue));

    // Mock return of ProcessStartupConfigSysMemUsage
    EXMFlatBuffer::MockProcessStartupConfigSysMemUsage mockSysMemUsage;
    EXMFlatBuffer::s_mockProcessStartupConfigSysMemUsage_p = &mockSysMemUsage;

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfigSysMemUsage*> mockProcessStartupConfigSysMemUsageVec;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfigSysMemUsage*> mockProcessStartupConfigSysMemUsageVecNul;
    mockProcessStartupConfigSysMemUsageVecNul.push_back(nullptr);
    mockProcessStartupConfigSysMemUsageVec.push_back(&mockSysMemUsage);
    EXPECT_CALL(mockProcessStartupConfig, systemMemoryUsage())
            .WillOnce(::testing::Return(nullptr))
            .WillOnce(::testing::Return(&mockProcessStartupConfigSysMemUsageVecNul))
            .WillRepeatedly(::testing::Return(&mockProcessStartupConfigSysMemUsageVec));

    const uint32_t memValue = 20U;
    const int32_t memInv = -1;
    EXPECT_CALL(mockSysMemUsage, memoryConsumption()).WillOnce(::testing::Return(memInv)).WillRepeatedly(::testing::Return(memValue));

    // Mock return of ResourceGroup
    EXMFlatBuffer::MockResourceGroup mockResourceGroup;
    EXMFlatBuffer::s_mockResourceGroup_p = &mockResourceGroup;
    EXPECT_CALL(mockProcessStartupConfig, resourceGroup())
            .WillOnce(::testing::Return(nullptr))
            .WillRepeatedly(::testing::Return(&mockResourceGroup));

    EXPECT_CALL(mockResourceGroup, memUsage()).WillOnce(::testing::Return(memInv)).WillRepeatedly(::testing::Return(memValue));

    const uint32_t cpuValue = 2U;
    const int32_t cpuInv = -1;
    EXPECT_CALL(mockResourceGroup, cpuUsage()).WillOnce(::testing::Return(cpuInv)).WillRepeatedly(::testing::Return(cpuValue));

    ::exm::cfgldr::IConfigLoaderDriver::ShortName processName;
    ::exm::cfgldr::IConfigLoaderDriver::ShortName processStartupConfigName;
    ::exm::cfgldr::IConfigLoaderDriver::Limits container;

    ASSERT_OK(processName.TrySetNonEmptyStr("Process_1_A"));
    ASSERT_OK(processStartupConfigName.TrySetNonEmptyStr("Process_1_A_StartupConfig"));

    // Testing the function returns OK when heapUsage, systemMemoryUsage and resourceGroup are nullptr
    ASSERT_OK(instance->getStartupConfigLimits(processName, processStartupConfigName, container));

    // Testing the function returns OK when containerCHU->Get(0) and containerSMU->Get(0) are nullptr, stackSize and cpuSize is invalid
    ASSERT_OK(instance->getStartupConfigLimits(processName, processStartupConfigName, container));

    // Testing the function returns OK when heapSize and memSize are invalid
    ASSERT_OK(instance->getStartupConfigLimits(processName, processStartupConfigName, container));

    // Testing the function returns OK when arguments are valid
    ASSERT_OK(instance->getStartupConfigLimits(processName, processStartupConfigName, container));

    EXMFlatBuffer::s_mockProcess_p = nullptr;
    EXMFlatBuffer::s_mockProcessStartupConfigHeapUsage_p = nullptr;
    EXMFlatBuffer::s_mockProcessStartupConfigSysMemUsage_p = nullptr;
    EXMFlatBuffer::s_mockResourceGroup_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigLimits error**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testgetStartupConfigLimitsError)
{
    EXPECT_CALL(*m_mockFlatBufferParser_p, isOperational())
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR))
            .WillRepeatedly(::testing::Return(StdReturnType::OK));

    ::exm::cfgldr::IConfigLoaderDriver::ShortName processName;
    ::exm::cfgldr::IConfigLoaderDriver::ShortName processStartupConfigName;
    ::exm::cfgldr::IConfigLoaderDriver::Limits container;

    ASSERT_OK(processName.TrySetNonEmptyStr("Process_1_A"));
    ASSERT_OK(processStartupConfigName.TrySetNonEmptyStr("Process_1_A_StartupConfig"));

    // Testing the function returns ERROR when config loader not initialized
    ASSERT_ERR(instance->getStartupConfigLimits(processName, processStartupConfigName, container));

    // Testing the function returns ERROR when getStartupConfigNodeFromStrings fails
    ::exm::cfgldr::IConfigLoaderDriver::ShortName processNameInv;
    ASSERT_ERR(instance->getStartupConfigLimits(processNameInv, processStartupConfigName, container));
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

    ASSERT_NE(instance->parseAndSplitArguments(nullptr, options), StdReturnType::OK);
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to parseAndSplitArguments with only "\\"**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, parseAndSplitArguments_OnlyBackslash)
{
    cfgldr::IConfigLoaderDriver::Options options;

    ASSERT_EQ(instance->parseAndSplitArguments("\\", options), StdReturnType::OK);
    ASSERT_TRUE(options.empty());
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

    ASSERT_EQ(instance->parseAndSplitArguments("    ", options), StdReturnType::OK);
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

    ASSERT_EQ(instance->parseAndSplitArguments("  a    b     c  ", options), StdReturnType::OK);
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

    ASSERT_EQ(instance->parseAndSplitArguments("  a   \" b \"    c  ", options), StdReturnType::OK);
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

    const char* args =
            "WayTooLongArgument000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000"
            "000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000"
            "000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000"
            "000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000"
            "0000000000000000000000000000000000000000";

    ASSERT_NE(instance->parseAndSplitArguments(args, options), StdReturnType::OK);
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

    ASSERT_NE(instance->parseAndSplitArguments(args, options), StdReturnType::OK);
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

    ASSERT_EQ(instance->parseAndSplitArguments(args, options), StdReturnType::OK);
    ASSERT_EQ(options.size(), 3);
    ASSERT_STREQ(options[0].AsStr(), "a");
    ASSERT_STREQ(options[1].AsStr(), "b");
    ASSERT_STREQ(options[2].AsStr(), "x y z ");
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to parseAndSplitArguments with Error TryAppendChar **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, parseAndSplitArguments_Error_TryAppendChar)
{
    {
        // QUOTED TryAppendChar is error
        cfgldr::IConfigLoaderDriver::Options options;
        // Maxlen is 500
        const char* args =
                "\"aaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaab"
                "aaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaa"
                "aaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaa"
                "aaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaaaaabaaaaaa"
                "aaabaaaaaaaaabX";

        ASSERT_ERR(instance->parseAndSplitArguments(args, options));
    }
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to parseAndSplitArguments with Error try_push_back **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, parseAndSplitArguments_Error_try_push_back)
{
    {
        // QUOTED try_push_back is error
        cfgldr::IConfigLoaderDriver::Options options;
        const char* args = "\"aaa\"";
        options.usedElements = ldr::ARG_ENV_SIZE;

        ASSERT_ERR(instance->parseAndSplitArguments(args, options));
    }

    {
        // UNQUOTED try_push_back is error
        cfgldr::IConfigLoaderDriver::Options options;
        const char* args = "a ";
        options.usedElements = ldr::ARG_ENV_SIZE;

        ASSERT_ERR(instance->parseAndSplitArguments(args, options));
    }

    {
        // !buffer.IsEmpty() try_push_back is error
        cfgldr::IConfigLoaderDriver::Options options;
        const char* args = "a\0";
        options.usedElements = ldr::ARG_ENV_SIZE;

        ASSERT_ERR(instance->parseAndSplitArguments(args, options));
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////
//// TEST OF getStartupConfigNodeFromShortnames()
////////////////////////////////////////////////////////////////////////////////////////////////
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigNodeFromShortnames InvalidValue**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigNodeFromShortnames_InvalidValue)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p;
    mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils cfgUtils(mockFlatBufferParser_p);

    {
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortName, startupConfigShortname;
        const EXMFlatBuffer::ProcessStartupConfig* startupConfigNode = nullptr;

        // Testing the function fails with invalid processShortName
        processShortName.TrySetNonEmptyStr("");
        startupConfigShortname.TrySetNonEmptyStr("aaa");
        ASSERT_ERR(cfgUtils.getStartupConfigNodeFromShortnames(processShortName, startupConfigShortname, startupConfigNode));
    }

    {
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortName, startupConfigShortname;
        const EXMFlatBuffer::ProcessStartupConfig* startupConfigNode = nullptr;

        // Testing the function fails with invalid startupConfigShortname
        processShortName.TrySetNonEmptyStr("aaa");
        startupConfigShortname.TrySetNonEmptyStr("");
        ASSERT_ERR(cfgUtils.getStartupConfigNodeFromShortnames(processShortName, startupConfigShortname, startupConfigNode));
    }

    {
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortName, startupConfigShortname;
        const EXMFlatBuffer::ProcessStartupConfig* startupConfigNode = nullptr;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(nullptr));

        // Testing the function fails with invalid getProcessNode
        processShortName.TrySetNonEmptyStr("aaa");
        startupConfigShortname.TrySetNonEmptyStr("aaa");
        ASSERT_ERR(cfgUtils.getStartupConfigNodeFromShortnames(processShortName, startupConfigShortname, startupConfigNode));
    }
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigNodeFromShortnames**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigNodeFromShortnames_Success)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p;
    mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils cfgUtils(mockFlatBufferParser_p);

    {
        // Mock return of Process struct
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                          't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        // Testing the function
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortName, startupConfigShortname;
        const EXMFlatBuffer::ProcessStartupConfig* startupConfigNode = nullptr;
        processShortName.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");
        ASSERT_OK(cfgUtils.getStartupConfigNodeFromShortnames(processShortName, startupConfigShortname, startupConfigNode));
    }
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigNodeFromShortnames Error case**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigNodeFromShortnames_Err)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p;
    mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils cfgUtils(mockFlatBufferParser_p);

    {
        // processNode->startupConfig() is nullptr
        // Mock return of Process struct
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'d', 'p', 'c', '_', 'n', 'a', 'm', 'e'};
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig()).WillOnce(::testing::Return(nullptr));

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortName, startupConfigShortname;
        const EXMFlatBuffer::ProcessStartupConfig* startupConfigNode = nullptr;
        processShortName.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");
        ASSERT_ERR(cfgUtils.getStartupConfigNodeFromShortnames(processShortName, startupConfigShortname, startupConfigNode));
    }

    {
        // container->size() is 0
        // Mock return of Process struct
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'d', 'p', 'c', '_', 'n', 'a', 'm', 'e'};
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortName, startupConfigShortname;
        const EXMFlatBuffer::ProcessStartupConfig* startupConfigNode = nullptr;
        processShortName.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");
        ASSERT_ERR(cfgUtils.getStartupConfigNodeFromShortnames(processShortName, startupConfigShortname, startupConfigNode));
    }

    {
        // startupConfigNode is nullptr
        // Mock return of Process struct
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'d', 'p', 'c', '_', 'n', 'a', 'm', 'e'};
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(nullptr);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortName, startupConfigShortname;
        const EXMFlatBuffer::ProcessStartupConfig* startupConfigNode = nullptr;
        processShortName.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");
        ASSERT_ERR(cfgUtils.getStartupConfigNodeFromShortnames(processShortName, startupConfigShortname, startupConfigNode));
    }

    {
        // startupConfigNode->shortName() is nullptr
        // Mock return of Process struct
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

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

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortName, startupConfigShortname;
        const EXMFlatBuffer::ProcessStartupConfig* startupConfigNode = nullptr;
        processShortName.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");
        ASSERT_ERR(cfgUtils.getStartupConfigNodeFromShortnames(processShortName, startupConfigShortname, startupConfigNode));
    }

    {
        // Could not convert short name
        // Mock return of Process struct
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {};
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortName, startupConfigShortname;
        const EXMFlatBuffer::ProcessStartupConfig* startupConfigNode = nullptr;
        processShortName.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");
        ASSERT_ERR(cfgUtils.getStartupConfigNodeFromShortnames(processShortName, startupConfigShortname, startupConfigNode));
    }

    {
        // name.Compare(startupConfigShortname) is failed
        // Mock return of Process struct
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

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

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortName, startupConfigShortname;
        const EXMFlatBuffer::ProcessStartupConfig* startupConfigNode = nullptr;
        processShortName.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");
        ASSERT_ERR(cfgUtils.getStartupConfigNodeFromShortnames(processShortName, startupConfigShortname, startupConfigNode));
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////
//// TEST OF getStartupConfigExecutionError()
////////////////////////////////////////////////////////////////////////////////////////////////
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigExecutionError **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TestgetStartupConfigExecutionError)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p;
    mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils cfgUtils(mockFlatBufferParser_p);

    {
        // exist error

        // for Success getStartupConfigNodeFromShortnames
        // Mock return of Process struct
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                          't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        // for startupConfigNode->executionError()
        const ara::core::String dummyError = {'5'};
        EXPECT_CALL(mockProcessStartupConfig, executionError()).WillOnce(::testing::Return(&dummyError));

        // Testing the function
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortName, startupConfigShortname;
        uint32_t executionError;
        processShortName.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");
        ASSERT_OK(cfgUtils.getStartupConfigExecutionError(processShortName, startupConfigShortname, executionError));
    }

    {
        // no error

        // for Success getStartupConfigNodeFromShortnames
        // Mock return of Process struct
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                          't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        // Testing the function
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortName, startupConfigShortname;
        uint32_t executionError;
        processShortName.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");
        ASSERT_OK(cfgUtils.getStartupConfigExecutionError(processShortName, startupConfigShortname, executionError));
    }
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigExecutionError error in the function TRY_MSG**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TestgetStartupConfigExecutionError_Try_Error)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p;
    mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils cfgUtils(mockFlatBufferParser_p);

    {
        // assertion() error
        EXPECT_CALL(*mockFlatBufferParser_p, isOperational())
                .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR))
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortName, startupConfigShortname;
        uint32_t executionError;
        processShortName.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");
        ASSERT_ERR(cfgUtils.getStartupConfigExecutionError(processShortName, startupConfigShortname, executionError));
    }

    {
        // getStartupConfigNodeFromShortnames() error
        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(nullptr));

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortName, startupConfigShortname;
        uint32_t executionError;
        processShortName.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");
        ASSERT_ERR(cfgUtils.getStartupConfigExecutionError(processShortName, startupConfigShortname, executionError));
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////
//// TEST OF getNumberOfRestartAttempts()
////////////////////////////////////////////////////////////////////////////////////////////////
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getNumberOfRestartAttempts **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TestgetNumberOfRestartAttempts)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p;
    mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils cfgUtils(mockFlatBufferParser_p);

    {
        // assertion() error
        EXPECT_CALL(*mockFlatBufferParser_p, isOperational())
                .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR))
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortname;
        uint32_t numberOfRestartAttempts;
        ASSERT_ERR(cfgUtils.getNumberOfRestartAttempts(processShortname, numberOfRestartAttempts));
    }

    {
        // m_pFlatBufferParser->getProcessNode is nullptr
        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(nullptr));

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortname;
        uint32_t numberOfRestartAttempts;
        ASSERT_ERR(cfgUtils.getNumberOfRestartAttempts(processShortname, numberOfRestartAttempts));
    }

    {
        // getNumberOfRestartAttempts is success
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        EXPECT_CALL(mockProcess, numberOfRestartAttempts()).WillOnce(::testing::Return(0));

        // Testing the function
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortname;
        uint32_t numberOfRestartAttempts;
        ASSERT_OK(cfgUtils.getNumberOfRestartAttempts(processShortname, numberOfRestartAttempts));
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////
//// TEST OF getStartupConfigTimeouts()
////////////////////////////////////////////////////////////////////////////////////////////////
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigTimeouts **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TestgetStartupConfigTimeouts)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p;
    mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils cfgUtils(mockFlatBufferParser_p);

    // for getStartupConfigNodeFromShortnames
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    EXMFlatBuffer::Process process;

    EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

    //  Mock return of ProcessStartupConfig struct from Process struct
    EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
    EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
    const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                      't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
    mockProcessStartupConfigVec.push_back(&processStartupConfig);

    EXPECT_CALL(mockProcess, startupConfig())
            .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                    &mockProcessStartupConfigVec)));

    EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

    EXPECT_CALL(mockProcessStartupConfig, vrte_isSetEnterTimeout()).WillOnce(::testing::Return(true));
    EXPECT_CALL(mockProcessStartupConfig, vrte_isSetExitTimeout()).WillOnce(::testing::Return(true));

    // Testing the function
    ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortname, startupConfigShortname;
    cfgldr::Timeout timeouts;
    processShortname.TrySetNonEmptyStr("Process_1_A");
    startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");
    ASSERT_OK(cfgUtils.getStartupConfigTimeouts(processShortname, startupConfigShortname, timeouts));
}
////////////////////////////////////////////////////////////////////////////////////////////////
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigTimeouts **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TestgetStartupConfigTimeouts_DefaultValue)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p;
    mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils cfgUtils(mockFlatBufferParser_p);

    // for getStartupConfigNodeFromShortnames
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    EXMFlatBuffer::Process process;

    EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

    //  Mock return of ProcessStartupConfig struct from Process struct
    EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
    EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
    const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                      't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
    mockProcessStartupConfigVec.push_back(&processStartupConfig);

    EXPECT_CALL(mockProcess, startupConfig())
            .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                    &mockProcessStartupConfigVec)));

    EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

    EXPECT_CALL(mockProcessStartupConfig, vrte_isSetEnterTimeout()).WillOnce(::testing::Return(false));
    EXPECT_CALL(mockProcessStartupConfig, vrte_isSetExitTimeout()).WillOnce(::testing::Return(false));
    // Testing the function
    ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortname, startupConfigShortname;
    cfgldr::Timeout timeouts;
    processShortname.TrySetNonEmptyStr("Process_1_A");
    startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");
    ASSERT_OK(cfgUtils.getStartupConfigTimeouts(processShortname, startupConfigShortname, timeouts));
}
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigTimeouts error in the function TRY_MSG**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TestgetStartupConfigTimeouts_Try_Error)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p;
    mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils cfgUtils(mockFlatBufferParser_p);

    {
        // assertion() error
        EXPECT_CALL(*mockFlatBufferParser_p, isOperational())
                .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR))
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortname, startupConfigShortname;
        cfgldr::Timeout timeouts;
        processShortname.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");
        ASSERT_ERR(cfgUtils.getStartupConfigTimeouts(processShortname, startupConfigShortname, timeouts));
    }

    {
        // getStartupConfigNodeFromShortnames() error
        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(nullptr));

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortname, startupConfigShortname;
        cfgldr::Timeout timeouts;
        processShortname.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");
        ASSERT_ERR(cfgUtils.getStartupConfigTimeouts(processShortname, startupConfigShortname, timeouts));
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////
//// TEST OF TryPushShortNameAttr()
////////////////////////////////////////////////////////////////////////////////////////////////
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test TryPushShortNameAttr **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TestTryPushShortNameAttr)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p;
    mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils cfgUtils(mockFlatBufferParser_p);

    {
        // TryPushShortNameAttr success
        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'d', 'p', 'c', '_', 'n', 'a', 'm', 'e'};

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        // Testing the function
        const EXMFlatBuffer::ProcessStartupConfig startupConfigNode;
        exm::cfgldr::IConfigLoaderDriver::ShortNames shortnames;
        ASSERT_OK(cfgUtils.TryPushShortNameAttr(startupConfigNode, shortnames));
    }

    {
        // startupConfigNode->shortName() is nullptr
        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(nullptr));

        // Testing the function executionError
        const EXMFlatBuffer::ProcessStartupConfig startupConfigNode;
        exm::cfgldr::IConfigLoaderDriver::ShortNames shortnames;
        ASSERT_ERR(cfgUtils.TryPushShortNameAttr(startupConfigNode, shortnames));
    }

    {
        // assertion() error
        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'d', 'p', 'c', '_', 'n', 'a', 'm', 'e'};

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        EXPECT_CALL(*mockFlatBufferParser_p, isOperational())
                .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR))
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        // Testing the function executionError
        const EXMFlatBuffer::ProcessStartupConfig startupConfigNode;
        exm::cfgldr::IConfigLoaderDriver::ShortNames shortnames;
        ASSERT_ERR(cfgUtils.TryPushShortNameAttr(startupConfigNode, shortnames));
    }

    {
        // TrySetNonEmptyStr() error
        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        const ara::core::String dummyNameProcessConfig = {};

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        // Testing the function executionError
        const EXMFlatBuffer::ProcessStartupConfig startupConfigNode;
        exm::cfgldr::IConfigLoaderDriver::ShortNames shortnames;
        ASSERT_ERR(cfgUtils.TryPushShortNameAttr(startupConfigNode, shortnames));
    }

    {
        // try_push_back() error
        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'d', 'p', 'c', '_', 'n', 'a', 'm', 'e'};

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        // Testing the function executionError
        const EXMFlatBuffer::ProcessStartupConfig startupConfigNode;
        exm::cfgldr::IConfigLoaderDriver::ShortNames shortnames;
        shortnames.usedElements = exm::cfgldr::IConfigLoaderDriver::SHORTNAME_LIST_MAX_SIZE;
        ASSERT_ERR(cfgUtils.TryPushShortNameAttr(startupConfigNode, shortnames));
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////
//// TEST OF getStartupConfigShortnamesOfProcess()
////////////////////////////////////////////////////////////////////////////////////////////////
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigShortnamesOfProcess **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TestgetStartupConfigShortnamesOfProcess)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p;
    mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils cfgUtils(mockFlatBufferParser_p);

    {
        // getStartupConfigShortnamesOfProcess success

        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                          't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        // Testing the function
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortname;
        ::exm::cfgldr::IConfigLoaderDriver::ShortNames startupConfigShortnames;
        processShortname.TrySetNonEmptyStr("Process_1_A");
        ASSERT_OK(cfgUtils.getStartupConfigShortnamesOfProcess(processShortname, startupConfigShortnames));
    }

    {
        // startupConfig() is nullptr

        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;

        EXPECT_CALL(mockProcess, startupConfig()).WillOnce(::testing::Return(nullptr));

        // Testing the function
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortname;
        ::exm::cfgldr::IConfigLoaderDriver::ShortNames startupConfigShortnames;
        processShortname.TrySetNonEmptyStr("Process_1_A");
        ASSERT_OK(cfgUtils.getStartupConfigShortnamesOfProcess(processShortname, startupConfigShortnames));
    }
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigShortnamesOfProcess **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TestgetStartupConfigShortnamesOfProcess_Error)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p;
    mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils cfgUtils(mockFlatBufferParser_p);

    {
        // assertion() error

        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;

        EXPECT_CALL(*mockFlatBufferParser_p, isOperational())
                .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR))
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortname;
        ::exm::cfgldr::IConfigLoaderDriver::ShortNames startupConfigShortnames;
        processShortname.TrySetNonEmptyStr("Process_1_A");
        ASSERT_ERR(cfgUtils.getStartupConfigShortnamesOfProcess(processShortname, startupConfigShortnames));
    }

    {
        // getProcessNode() is nullptr

        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(nullptr));

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortname;
        ::exm::cfgldr::IConfigLoaderDriver::ShortNames startupConfigShortnames;
        processShortname.TrySetNonEmptyStr("Process_1_A");
        ASSERT_ERR(cfgUtils.getStartupConfigShortnamesOfProcess(processShortname, startupConfigShortnames));
    }

    {
        // container->Get() is nullptr

        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;

        mockProcessStartupConfigVec.push_back(nullptr);
        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortname;
        ::exm::cfgldr::IConfigLoaderDriver::ShortNames startupConfigShortnames;
        processShortname.TrySetNonEmptyStr("Process_1_A");
        ASSERT_ERR(cfgUtils.getStartupConfigShortnamesOfProcess(processShortname, startupConfigShortnames));
    }

    {
        // TryPushShortNameAttr() is failed

        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                          't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortname;
        ::exm::cfgldr::IConfigLoaderDriver::ShortNames startupConfigShortnames;
        processShortname.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortnames.usedElements = exm::cfgldr::IConfigLoaderDriver::SHORTNAME_LIST_MAX_SIZE;
        ASSERT_ERR(cfgUtils.getStartupConfigShortnamesOfProcess(processShortname, startupConfigShortnames));
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////
//// TEST OF getStartupConfigTerminationBehavior()
////////////////////////////////////////////////////////////////////////////////////////////////
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigTerminationBehavior **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TestgetStartupConfigTerminationBehavior)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p;
    mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils cfgUtils(mockFlatBufferParser_p);

    {
        // processConfig.isOneShot is false

        // for success getStartupConfigNodeFromShortnames
        // Mock return of Process struct
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                          't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        // for terminationBehavior
        EXPECT_CALL(mockProcessStartupConfig, terminationBehavior())
                .WillOnce(::testing::Return(EXMFlatBuffer::TerminationBehaviorEnum::ProcessIsNotSelfTerminating));

        // Testing the function
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortname, startupConfigShortname;
        ::exm::cfgldr::ProcessConfig processConfig;
        processShortname.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");
        ASSERT_OK(cfgUtils.getStartupConfigTerminationBehavior(processShortname, startupConfigShortname, processConfig));
    }

    {
        // processConfig.isOneShot is true

        // for success getStartupConfigNodeFromShortnames
        // Mock return of Process struct
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                          't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        // for terminationBehavior
        EXPECT_CALL(mockProcessStartupConfig, terminationBehavior())
                .WillOnce(::testing::Return(EXMFlatBuffer::TerminationBehaviorEnum::ProcessIsSelfTerminating));

        // Testing the function
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortname, startupConfigShortname;
        ::exm::cfgldr::ProcessConfig processConfig;
        processShortname.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");
        ASSERT_OK(cfgUtils.getStartupConfigTerminationBehavior(processShortname, startupConfigShortname, processConfig));
    }
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigTerminationBehavior Error case**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TestgetStartupConfigTerminationBehavior_Error)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p;
    mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils cfgUtils(mockFlatBufferParser_p);

    {
        // assertion() error

        // Mock return of Process struct
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;

        EXPECT_CALL(*mockFlatBufferParser_p, isOperational())
                .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR))
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortname, startupConfigShortname;
        ::exm::cfgldr::ProcessConfig processConfig;
        processShortname.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");
        ASSERT_ERR(cfgUtils.getStartupConfigTerminationBehavior(processShortname, startupConfigShortname, processConfig));
    }

    {
        // getStartupConfigNodeFromShortnames() is failed

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortname, startupConfigShortname;
        ::exm::cfgldr::ProcessConfig processConfig;
        ASSERT_ERR(cfgUtils.getStartupConfigTerminationBehavior(processShortname, startupConfigShortname, processConfig));
    }

    {
        // TerminationBehaviorEnum is invalid

        // for success getStartupConfigNodeFromShortnames
        // Mock return of Process struct
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                          't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        // return invalid terminationBehavior
        EXPECT_CALL(mockProcessStartupConfig, terminationBehavior())
                .WillOnce(::testing::Return(static_cast<EXMFlatBuffer::TerminationBehaviorEnum>(5)));

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::ShortName processShortname, startupConfigShortname;
        ::exm::cfgldr::ProcessConfig processConfig;
        processShortname.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");
        ASSERT_ERR(cfgUtils.getStartupConfigTerminationBehavior(processShortname, startupConfigShortname, processConfig));
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////
//// TEST OF TryPushFgDepNode()
////////////////////////////////////////////////////////////////////////////////////////////////
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test TryPushFgDepNode **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TestTryPushFgDepNode)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p;
    mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils cfgUtils(mockFlatBufferParser_p);

    {
        // Mock return of ModeGroup struct
        EXMFlatBuffer::MockModeGroup mockModeGroup;
        EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
        const ara::core::String dummyNameModeGroup = {'d', 'u', 'm', 'm', 'y', '_', 'g', 'r', 'o', 'u', 'p'};

        EXPECT_CALL(mockModeGroup, ruleContextKey()).WillOnce(::testing::Return(&dummyNameModeGroup));

        EXMFlatBuffer::MockModeDeclaration mockModeDeclaration;
        EXMFlatBuffer::s_mockModeDeclaration_p = &mockModeDeclaration;
        const ara::core::String dummyStateName = {'d', 'u', 'm', 'm', 'y', '_', 's', 't', 'a', 't', 'e'};

        EXPECT_CALL(mockModeDeclaration, autosarArPath())
                .WillOnce(::testing::Return(&dummyStateName))
                .WillOnce(::testing::Return(&dummyStateName));

        // Testing the function
        EXMFlatBuffer::ModeGroup modeGroup;
        EXMFlatBuffer::ModeDeclaration modeDeclaration;
        ::exm::cfgldr::IConfigLoaderDriver::FGDependencies fgDeps;
        ASSERT_OK(cfgUtils.TryPushFgDepNode(&modeGroup, &modeDeclaration, fgDeps));
    }

    {
        // modeGroup->ruleContextKey() is nullptr

        // Mock return of ModeGroup struct
        EXMFlatBuffer::MockModeGroup mockModeGroup;
        EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;

        EXPECT_CALL(mockModeGroup, ruleContextKey()).WillOnce(::testing::Return(nullptr));

        // Testing the function
        EXMFlatBuffer::ModeGroup modeGroup;
        EXMFlatBuffer::ModeDeclaration modeDeclaration;
        ::exm::cfgldr::IConfigLoaderDriver::FGDependencies fgDeps;
        ASSERT_OK(cfgUtils.TryPushFgDepNode(&modeGroup, &modeDeclaration, fgDeps));
    }
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test TryPushFgDepNode Error case**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TestTryPushFgDepNode_Error)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p;
    mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils cfgUtils(mockFlatBufferParser_p);

    {
        // arg modeGroup is nullptr

        // Testing the function executionError
        EXMFlatBuffer::ModeDeclaration modeDeclaration;
        ::exm::cfgldr::IConfigLoaderDriver::FGDependencies fgDeps;
        ASSERT_ERR(cfgUtils.TryPushFgDepNode(nullptr, &modeDeclaration, fgDeps));
    }

    {
        // arg modeDeclaration is nullptr

        // Testing the function executionError
        EXMFlatBuffer::ModeGroup modeGroup;
        ::exm::cfgldr::IConfigLoaderDriver::FGDependencies fgDeps;
        ASSERT_ERR(cfgUtils.TryPushFgDepNode(&modeGroup, nullptr, fgDeps));
    }

    {
        // TrySetNonEmptyStr() is failed

        // Mock return of ModeGroup struct
        EXMFlatBuffer::MockModeGroup mockModeGroup;
        EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
        const ara::core::String dummyNameModeGroup = {};

        EXPECT_CALL(mockModeGroup, ruleContextKey()).WillOnce(::testing::Return(&dummyNameModeGroup));

        // Testing the function executionError
        EXMFlatBuffer::ModeGroup modeGroup;
        EXMFlatBuffer::ModeDeclaration modeDeclaration;
        ::exm::cfgldr::IConfigLoaderDriver::FGDependencies fgDeps;
        ASSERT_ERR(cfgUtils.TryPushFgDepNode(&modeGroup, &modeDeclaration, fgDeps));
    }

    {
        // modeDeclaration->ruleContextKey() is nullptr

        // Mock return of ModeGroup struct
        EXMFlatBuffer::MockModeGroup mockModeGroup;
        EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
        const ara::core::String dummyNameModeGroup = {'d', 'u', 'm', 'm', 'y', '_', 'g', 'r', 'o', 'u', 'p'};

        EXPECT_CALL(mockModeGroup, ruleContextKey()).WillOnce(::testing::Return(&dummyNameModeGroup));

        EXMFlatBuffer::MockModeDeclaration mockModeDeclaration;
        EXMFlatBuffer::s_mockModeDeclaration_p = &mockModeDeclaration;

        EXPECT_CALL(mockModeDeclaration, autosarArPath()).WillOnce(::testing::Return(nullptr));

        // Testing the function executionError
        EXMFlatBuffer::ModeGroup modeGroup;
        EXMFlatBuffer::ModeDeclaration modeDeclaration;
        ::exm::cfgldr::IConfigLoaderDriver::FGDependencies fgDeps;
        ASSERT_ERR(cfgUtils.TryPushFgDepNode(&modeGroup, &modeDeclaration, fgDeps));
    }

    {
        // fgDeps.try_push_back() is failed

        // Mock return of ModeGroup struct
        EXMFlatBuffer::MockModeGroup mockModeGroup;
        EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
        const ara::core::String dummyNameModeGroup = {'d', 'u', 'm', 'm', 'y', '_', 'g', 'r', 'o', 'u', 'p'};

        EXPECT_CALL(mockModeGroup, ruleContextKey()).WillOnce(::testing::Return(&dummyNameModeGroup));

        EXMFlatBuffer::MockModeDeclaration mockModeDeclaration;
        EXMFlatBuffer::s_mockModeDeclaration_p = &mockModeDeclaration;
        const ara::core::String dummyStateName = {'d', 'u', 'm', 'm', 'y', '_', 's', 't', 'a', 't', 'e'};

        EXPECT_CALL(mockModeDeclaration, autosarArPath())
                .WillOnce(::testing::Return(&dummyStateName))
                .WillOnce(::testing::Return(&dummyStateName));

        // Testing the function executionError
        EXMFlatBuffer::ModeGroup modeGroup;
        EXMFlatBuffer::ModeDeclaration modeDeclaration;
        ::exm::cfgldr::IConfigLoaderDriver::FGDependencies fgDeps;
        fgDeps.usedElements = utils::MAX_PROCESS_PER_FUNC_GROUP_STATE;
        ASSERT_ERR(cfgUtils.TryPushFgDepNode(&modeGroup, &modeDeclaration, fgDeps));
    }

    {
        // TrySetNonEmptyStr() is failed

        // Mock return of ModeGroup struct
        EXMFlatBuffer::MockModeGroup mockModeGroup;
        EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
        const ara::core::String dummyNameModeGroup = {'d', 'u', 'm', 'm', 'y', '_', 'g', 'r', 'o', 'u', 'p'};

        EXPECT_CALL(mockModeGroup, ruleContextKey()).WillOnce(::testing::Return(&dummyNameModeGroup));

        EXMFlatBuffer::MockModeDeclaration mockModeDeclaration;
        EXMFlatBuffer::s_mockModeDeclaration_p = &mockModeDeclaration;
        const ara::core::String dummyStateName = {'d', 'u', 'm', 'm', 'y', '_', 's', 't', 'a', 't', 'e'};
        const ara::core::String dummyStateNameEmpty = {};

        EXPECT_CALL(mockModeDeclaration, autosarArPath())
                .WillOnce(::testing::Return(&dummyStateName))
                .WillOnce(::testing::Return(&dummyStateNameEmpty));

        // Testing the function executionError
        EXMFlatBuffer::ModeGroup modeGroup;
        EXMFlatBuffer::ModeDeclaration modeDeclaration;
        ::exm::cfgldr::IConfigLoaderDriver::FGDependencies fgDeps;
        ASSERT_ERR(cfgUtils.TryPushFgDepNode(&modeGroup, &modeDeclaration, fgDeps));
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////
//// TEST OF getStartupConfigScheduling()
////////////////////////////////////////////////////////////////////////////////////////////////
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigScheduling where startup config is default value**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigScheduling_default_value)
{
    {
        // Mock return of Process struct  process start Ok
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*m_mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        //  StartupConfigScheduling is default value
        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                          't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};

        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        // Testing the function executionError
        cfgldr::IConfigLoaderDriver::ShortName startupConfigShortname, processShortName;
        cfgldr::Scheduling scheduling;

        processShortName.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");

        ASSERT_EQ(instance->getStartupConfigScheduling(processShortName, startupConfigShortname, scheduling), StdReturnType::OK);
        ASSERT_EQ(scheduling.policy, -1);
        ASSERT_EQ(scheduling.prio, -1);
    }

    {
        // Mock return of Process struct  process start Ok
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*m_mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        //  StartupConfigScheduling is empty
        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                          't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};

        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        const ara::core::String schedPol = "";
        EXPECT_CALL(mockProcessStartupConfig, schedulingPolicy).WillOnce(::testing::Return(&schedPol));

        // Testing the function executionError
        cfgldr::IConfigLoaderDriver::ShortName startupConfigShortname, processShortName;
        cfgldr::Scheduling scheduling;

        processShortName.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");

        ASSERT_EQ(instance->getStartupConfigScheduling(processShortName, startupConfigShortname, scheduling), StdReturnType::OK);
        ASSERT_EQ(scheduling.policy, -1);
        ASSERT_EQ(scheduling.prio, -1);
    }
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigScheduling where startup config is normal scheduling**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigScheduling_set_scheduling)
{
    {
        // Mock return of Process struct  process start Ok
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*m_mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        //  StartupConfigScheduling is SCHED_RR
        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                          't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};

        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        const ara::core::String schedPol = "SCHED_RR";
        EXPECT_CALL(mockProcessStartupConfig, schedulingPolicy).WillOnce(::testing::Return(&schedPol));

        const ara::core::String schedPri = "1";
        EXPECT_CALL(mockProcessStartupConfig, schedulingPriority).WillOnce(::testing::Return(&schedPri));

        // Testing the function executionError
        cfgldr::IConfigLoaderDriver::ShortName startupConfigShortname, processShortName;
        cfgldr::Scheduling scheduling;

        processShortName.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");

        ASSERT_EQ(instance->getStartupConfigScheduling(processShortName, startupConfigShortname, scheduling), StdReturnType::OK);
        ASSERT_EQ(scheduling.policy, SCHED_RR);
        ASSERT_EQ(scheduling.prio, 1);
    }

    {
        // Mock return of Process struct  process start Ok
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*m_mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        //  StartupConfigScheduling is SCHED_FIFO
        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                          't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};

        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        const ara::core::String schedPol = "SCHED_FIFO";
        EXPECT_CALL(mockProcessStartupConfig, schedulingPolicy).WillOnce(::testing::Return(&schedPol));

        const ara::core::String schedPri = "1";
        EXPECT_CALL(mockProcessStartupConfig, schedulingPriority).WillOnce(::testing::Return(&schedPri));

        // Testing the function executionError
        cfgldr::IConfigLoaderDriver::ShortName startupConfigShortname, processShortName;
        cfgldr::Scheduling scheduling;

        processShortName.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");

        ASSERT_EQ(instance->getStartupConfigScheduling(processShortName, startupConfigShortname, scheduling), StdReturnType::OK);
        ASSERT_EQ(scheduling.policy, SCHED_FIFO);
        ASSERT_EQ(scheduling.prio, 1);
    }

    {
        // Mock return of Process struct  process start Ok
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*m_mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        //  StartupConfigScheduling is SCHED_OTHER
        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                          't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};

        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        const ara::core::String schedPol = "SCHED_OTHER";
        EXPECT_CALL(mockProcessStartupConfig, schedulingPolicy).WillOnce(::testing::Return(&schedPol));

        const ara::core::String schedPri = "0";
        EXPECT_CALL(mockProcessStartupConfig, schedulingPriority).WillOnce(::testing::Return(&schedPri));

        // Testing the function executionError
        cfgldr::IConfigLoaderDriver::ShortName startupConfigShortname, processShortName;
        cfgldr::Scheduling scheduling;

        processShortName.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");

        ASSERT_EQ(instance->getStartupConfigScheduling(processShortName, startupConfigShortname, scheduling), StdReturnType::OK);
        ASSERT_EQ(scheduling.policy, SCHED_OTHER);
        ASSERT_EQ(scheduling.prio, 0);
    }

    {
        // Mock return of Process struct  process start Ok
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*m_mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        //  StartupConfigScheduling is SCHED_OTHER
        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                          't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};

        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        const ara::core::String schedPol = "SCHED_XXXX";
        EXPECT_CALL(mockProcessStartupConfig, schedulingPolicy).WillOnce(::testing::Return(&schedPol));

        // Testing the function executionError
        cfgldr::IConfigLoaderDriver::ShortName startupConfigShortname, processShortName;
        cfgldr::Scheduling scheduling;

        processShortName.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");

        ASSERT_EQ(instance->getStartupConfigScheduling(processShortName, startupConfigShortname, scheduling), StdReturnType::OK);
        ASSERT_EQ(scheduling.policy, -1);
        ASSERT_EQ(scheduling.prio, -1);
    }
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call to getStartupConfigScheduling where startup config is error**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigScheduling_error)
{
    {
        // assertion() error
        EXPECT_CALL(*m_mockFlatBufferParser_p, isOperational())
                .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR))
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        // Testing the function
        cfgldr::IConfigLoaderDriver::ShortName startupConfigShortname, processShortName;
        cfgldr::Scheduling scheduling;
        processShortName.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");
        ASSERT_ERR(instance->getStartupConfigScheduling(processShortName, startupConfigShortname, scheduling));
    }

    {
        // getStartupConfigNodeFromShortnames() error
        EXPECT_CALL(*m_mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(nullptr));

        // Testing the function
        cfgldr::IConfigLoaderDriver::ShortName startupConfigShortname, processShortName;
        cfgldr::Scheduling scheduling;
        processShortName.TrySetNonEmptyStr("Process_1_A");
        startupConfigShortname.TrySetNonEmptyStr("Process_1_A_StartupConfig");
        ASSERT_ERR(instance->getStartupConfigScheduling(processShortName, startupConfigShortname, scheduling));
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////
//// TEST OF getStartupConfigModeDependencies()
////////////////////////////////////////////////////////////////////////////////////////////////
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigModeDependencies **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TestgetStartupConfigModeDependencies)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p;
    mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils cfgUtils(mockFlatBufferParser_p);

    {
        // for getStartupConfigNodeFromStrings
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                          't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        // for functionGroupStateDependency()
        EXMFlatBuffer::ProcessFunctionGroupStateDependency processFunctionGroupStateDependency;
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessFunctionGroupStateDependency*> mocProcessFunctionGroupStateDependencyVec;
        mocProcessFunctionGroupStateDependencyVec.push_back(&processFunctionGroupStateDependency);
        EXPECT_CALL(mockProcessStartupConfig, functionGroupStateDependency())
                .WillOnce(::testing::Return(
                        const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessFunctionGroupStateDependency*>*>(
                                &mocProcessFunctionGroupStateDependencyVec)));

        // MockProcessFunctionGroupStateDependency
        EXMFlatBuffer::MockProcessFunctionGroupStateDependency mockProcessFunctionGroupStateDependency;
        EXMFlatBuffer::s_mockProcessFunctionGroupStateDependency_p = &mockProcessFunctionGroupStateDependency;
        // for stateMachine()
        EXMFlatBuffer::ModeGroup modeGroup;
        EXPECT_CALL(mockProcessFunctionGroupStateDependency, stateMachine()).WillOnce(::testing::Return(&modeGroup));

        // for stateDeclaration()
        EXMFlatBuffer::ModeDeclaration modeDeclaration;
        EXPECT_CALL(mockProcessFunctionGroupStateDependency, stateDeclaration()).WillOnce(::testing::Return(&modeDeclaration));

        // for TryPushFgDepNode()
        EXMFlatBuffer::MockModeGroup mockModeGroup;
        EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
        const ara::core::String dummyNameModeGroup = {'d', 'u', 'm', 'm', 'y', '_', 'g', 'r', 'o', 'u', 'p'};

        EXPECT_CALL(mockModeGroup, ruleContextKey()).WillOnce(::testing::Return(&dummyNameModeGroup));

        EXMFlatBuffer::MockModeDeclaration mockModeDeclaration;
        EXMFlatBuffer::s_mockModeDeclaration_p = &mockModeDeclaration;
        const ara::core::String dummyStateName = {'d', 'u', 'm', 'm', 'y', '_', 's', 't', 'a', 't', 'e'};

        EXPECT_CALL(mockModeDeclaration, autosarArPath())
                .WillOnce(::testing::Return(&dummyStateName))
                .WillOnce(::testing::Return(&dummyStateName));

        // Testing the function
        ::exm::cfgldr::IConfigLoaderDriver::FGDependencies fgDeps;
        ASSERT_OK(cfgUtils.getStartupConfigModeDependencies("Process_1_A", "Process_1_A_StartupConfig", fgDeps));
    }

    {
        // functionGroupStateDependency() is nullptr

        // for getStartupConfigNodeFromStrings
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                          't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        // for functionGroupStateDependency()
        EXPECT_CALL(mockProcessStartupConfig, functionGroupStateDependency()).WillOnce(::testing::Return(nullptr));

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::FGDependencies fgDeps;
        ASSERT_OK(cfgUtils.getStartupConfigModeDependencies("Process_1_A", "Process_1_A_StartupConfig", fgDeps));
    }

    {
        // functionGroupStateDependency() is empty

        // for getStartupConfigNodeFromStrings
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                          't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        // for functionGroupStateDependency()
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessFunctionGroupStateDependency*> mocProcessFunctionGroupStateDependencyVec;
        mocProcessFunctionGroupStateDependencyVec.push_back(nullptr);
        EXPECT_CALL(mockProcessStartupConfig, functionGroupStateDependency())
                .WillOnce(::testing::Return(
                        const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessFunctionGroupStateDependency*>*>(
                                &mocProcessFunctionGroupStateDependencyVec)));

        // Testing the function
        ::exm::cfgldr::IConfigLoaderDriver::FGDependencies fgDeps;
        ASSERT_OK(cfgUtils.getStartupConfigModeDependencies("Process_1_A", "Process_1_A_StartupConfig", fgDeps));
    }
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigModeDependencies Error case**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TestgetStartupConfigModeDependencies_Error)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p;
    mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils cfgUtils(mockFlatBufferParser_p);

    {
        // assertion() error

        // Mock return of Process struct
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;

        EXPECT_CALL(*mockFlatBufferParser_p, isOperational())
                .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR))
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::FGDependencies fgDeps;
        ASSERT_ERR(cfgUtils.getStartupConfigModeDependencies("Process_1_A", "Process_1_A_StartupConfig", fgDeps));
    }

    {
        // getStartupConfigNodeFromStrings failed

        // Mock return of Process struct
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(nullptr));

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::FGDependencies fgDeps;
        ASSERT_ERR(cfgUtils.getStartupConfigModeDependencies("Process_1_A", "Process_1_A_StartupConfig", fgDeps));
    }

    {
        // TryPushFgDepNode failed

        // for getStartupConfigNodeFromStrings
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        //  Mock return of ProcessStartupConfig struct from Process struct
        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                          't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        // for functionGroupStateDependency()
        EXMFlatBuffer::ProcessFunctionGroupStateDependency processFunctionGroupStateDependency;
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessFunctionGroupStateDependency*> mocProcessFunctionGroupStateDependencyVec;
        mocProcessFunctionGroupStateDependencyVec.push_back(&processFunctionGroupStateDependency);
        EXPECT_CALL(mockProcessStartupConfig, functionGroupStateDependency())
                .WillOnce(::testing::Return(
                        const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessFunctionGroupStateDependency*>*>(
                                &mocProcessFunctionGroupStateDependencyVec)));

        // MockProcessFunctionGroupStateDependency
        EXMFlatBuffer::MockProcessFunctionGroupStateDependency mockProcessFunctionGroupStateDependency;
        EXMFlatBuffer::s_mockProcessFunctionGroupStateDependency_p = &mockProcessFunctionGroupStateDependency;
        // for stateMachine()
        EXMFlatBuffer::ModeGroup modeGroup;
        EXPECT_CALL(mockProcessFunctionGroupStateDependency, stateMachine()).WillOnce(::testing::Return(&modeGroup));

        // for stateDeclaration()
        EXMFlatBuffer::ModeDeclaration modeDeclaration;
        EXPECT_CALL(mockProcessFunctionGroupStateDependency, stateDeclaration()).WillOnce(::testing::Return(&modeDeclaration));

        // for TryPushFgDepNode()
        EXMFlatBuffer::MockModeGroup mockModeGroup;
        EXMFlatBuffer::s_mockModeGroup_p = &mockModeGroup;
        const ara::core::String dummyNameModeGroup = {'d', 'u', 'm', 'm', 'y', '_', 'g', 'r', 'o', 'u', 'p'};

        EXPECT_CALL(mockModeGroup, ruleContextKey()).WillOnce(::testing::Return(&dummyNameModeGroup));

        EXMFlatBuffer::MockModeDeclaration mockModeDeclaration;
        EXMFlatBuffer::s_mockModeDeclaration_p = &mockModeDeclaration;
        const ara::core::String dummyStateName = {'d', 'u', 'm', 'm', 'y', '_', 's', 't', 'a', 't', 'e'};

        EXPECT_CALL(mockModeDeclaration, autosarArPath())
                .WillOnce(::testing::Return(&dummyStateName))
                .WillOnce(::testing::Return(&dummyStateName));

        // Testing the function executionError
        ::exm::cfgldr::IConfigLoaderDriver::FGDependencies fgDeps;
        fgDeps.usedElements = utils::MAX_PROCESS_PER_FUNC_GROUP_STATE;
        ASSERT_ERR(cfgUtils.getStartupConfigModeDependencies("Process_1_A", "Process_1_A_StartupConfig", fgDeps));
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////
//// TEST OF getEmProcessConfig()
////////////////////////////////////////////////////////////////////////////////////////////////
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getEmProcessConfig **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TestgetEmProcessConfig)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p;
    mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils cfgUtils(mockFlatBufferParser_p);

    {
        EXMFlatBuffer::Process process;
        EXPECT_CALL(*mockFlatBufferParser_p, getEmProcessNode()).WillOnce(::testing::Return(&process));

        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXPECT_CALL(mockProcess, gracefulTermination()).WillOnce(::testing::Return(true));

        // Testing the function
        ::exm::cfgldr::EmProcessConfig emProcessConfig;
        ASSERT_OK(cfgUtils.getEmProcessConfig(emProcessConfig));
    }

    {
        // emProcessNode->maxPollingTime() > 0
        EXMFlatBuffer::Process process;
        EXPECT_CALL(*mockFlatBufferParser_p, getEmProcessNode()).WillOnce(::testing::Return(&process));

        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXPECT_CALL(mockProcess, gracefulTermination()).WillOnce(::testing::Return(true));
        EXPECT_CALL(mockProcess, maxPollingTime()).WillRepeatedly(::testing::Return(800));

        // Testing the function
        ::exm::cfgldr::EmProcessConfig emProcessConfig;
        ASSERT_OK(cfgUtils.getEmProcessConfig(emProcessConfig));
    }

    EXMFlatBuffer::s_mockProcess_p = nullptr;
    mockFlatBufferParser_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getEmProcessConfig error case **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, TestgetEmProcessConfig_Error)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p;
    mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils cfgUtils(mockFlatBufferParser_p);

    {
        // assertion() error

        // Mock return of Process struct
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;

        EXPECT_CALL(*mockFlatBufferParser_p, isOperational())
                .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR))
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        // Testing the function executionError
        ::exm::cfgldr::EmProcessConfig emProcessConfig;
        ASSERT_ERR(cfgUtils.getEmProcessConfig(emProcessConfig));
    }

    {
        // getEmProcessNode() is nullptr

        EXPECT_CALL(*mockFlatBufferParser_p, getEmProcessNode()).WillOnce(::testing::Return(nullptr));

        // Testing the function executionError
        ::exm::cfgldr::EmProcessConfig emProcessConfig;
        ASSERT_ERR(cfgUtils.getEmProcessConfig(emProcessConfig));
    }
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Success call to getStartupConfigEnvVars **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testgetStartupConfigEnvVarsNormal)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);

    // Testing the function returns OK when environmentVariable is nullptr
    EXMFlatBuffer::MockEnvironmentVariable mockEnvVar;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = &mockEnvVar;
    ::exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;
    ASSERT_OK(flatCfgUtils.getGlobalEnvVars(envVars));

    // Mock return of MockProcess struct
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    EXMFlatBuffer::Process process;

    EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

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

    const ara::core::String keyValue = "1";
    EXPECT_CALL(mockEnvVar, key()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&keyValue));

    const ara::core::String envValue_StartupConfig = "1";
    EXPECT_CALL(mockEnvVar, value()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&envValue_StartupConfig));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::EnvironmentVariable*> flatBufferVector;
    flatBufferVector.push_back(&mockEnvVar);
    EXPECT_CALL(mockProcessStartupConfig, environmentVariable()).WillOnce(::testing::Return(&flatBufferVector));

    // Successful call to getStartupConfigEnvVars
    const ara::core::String startupCfgShortNames = "dpc_name";
    const ara::core::String dummyNameProcess = "dpc_name";

    ASSERT_OK(flatCfgUtils.getStartupConfigEnvVars(dummyNameProcess.c_str(), startupCfgShortNames.c_str(), envVars));

    EXMFlatBuffer::s_mockProcess_p = nullptr;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = nullptr;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = nullptr;
    mockFlatBufferParser_p = nullptr;
}
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigEnvVars when assertion error **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testgetStartupConfigEnvVarsAssertionError)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    EXPECT_CALL(*mockFlatBufferParser_p, reloadConfiguration()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(*mockFlatBufferParser_p, isOperational()).WillOnce(::testing::Return(StdReturnType::OK));
    EXMFlatBuffer::MockMachine mockMachine;
    EXMFlatBuffer::s_mockMachine_p = &mockMachine;
    EXMFlatBuffer::Machine machine;
    EXPECT_CALL(*mockFlatBufferParser_p, getMachineNode()).WillOnce(::testing::Return(&machine));
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);

    // Testing the function returns OK when environmentVariable is nullptr
    ::exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;
    // Error call to getStartupConfigEnvVars
    const ara::core::String startupCfgShortNames = "dpc_name";
    const ara::core::String dummyNameProcess = "dpc_name";
    EXPECT_CALL(*mockFlatBufferParser_p, isOperational()).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    ASSERT_ERR(flatCfgUtils.getStartupConfigEnvVars(dummyNameProcess.c_str(), startupCfgShortNames.c_str(), envVars));

    EXMFlatBuffer::s_mockMachine_p = nullptr;
    mockFlatBufferParser_p = nullptr;
}
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigEnvVars when container->Get(i) is nullptr **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testgetStartupConfigEnvVarsEnvironmentVariableNull)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);

    // Testing the function returns OK when environmentVariable is nullptr
    ::exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;
    ASSERT_OK(flatCfgUtils.getGlobalEnvVars(envVars));

    // Mock return of MockProcess struct
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    EXMFlatBuffer::Process process;

    EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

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

    EXMFlatBuffer::MockEnvironmentVariable mockEnvVar;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = &mockEnvVar;

    const ara::core::String keyValue = "1";
    EXPECT_CALL(mockEnvVar, key()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&keyValue));

    const ara::core::String envValue_StartupConfig = "1";
    EXPECT_CALL(mockEnvVar, value()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&envValue_StartupConfig));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::EnvironmentVariable*> flatBufferVector;
    flatBufferVector.push_back(nullptr);
    EXPECT_CALL(mockProcessStartupConfig, environmentVariable()).WillOnce(::testing::Return(&flatBufferVector));

    // Error call to getStartupConfigEnvVars
    const ara::core::String startupCfgShortNames = "dpc_name";
    const ara::core::String dummyNameProcess = "dpc_name";

    ASSERT_ERR(flatCfgUtils.getStartupConfigEnvVars(dummyNameProcess.c_str(), startupCfgShortNames.c_str(), envVars));

    EXMFlatBuffer::s_mockProcess_p = nullptr;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = nullptr;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = nullptr;
    mockFlatBufferParser_p = nullptr;
}
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigEnvVars when container is nullptr **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testgetStartupConfigEnvVarsContainerNull)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);

    // Testing the function returns OK when environmentVariable is nullptr
    ::exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;
    ASSERT_OK(flatCfgUtils.getGlobalEnvVars(envVars));

    // Mock return of MockProcess struct
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    EXMFlatBuffer::Process process;

    EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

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

    EXMFlatBuffer::MockEnvironmentVariable mockEnvVar;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = &mockEnvVar;

    const ara::core::String keyValue = "1";
    EXPECT_CALL(mockEnvVar, key()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&keyValue));

    const ara::core::String envValue_StartupConfig = "1";
    EXPECT_CALL(mockEnvVar, value()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&envValue_StartupConfig));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::EnvironmentVariable*> flatBufferVector;
    flatBufferVector.push_back(&mockEnvVar);
    EXPECT_CALL(mockProcessStartupConfig, environmentVariable()).WillOnce(::testing::Return(nullptr));

    // Successful call to getStartupConfigEnvVars
    const ara::core::String startupCfgShortNames = "dpc_name";
    const ara::core::String dummyNameProcess = "dpc_name";

    ASSERT_OK(flatCfgUtils.getStartupConfigEnvVars(dummyNameProcess.c_str(), startupCfgShortNames.c_str(), envVars));

    EXMFlatBuffer::s_mockProcess_p = nullptr;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = nullptr;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = nullptr;
    mockFlatBufferParser_p = nullptr;
}
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigEnvVars whenbuildStartupConfigEnvVars return error **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testgetStartupConfigEnvVarsErrorInbuildStartupConfigEnvVars)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);

    // Testing the function returns OK when environmentVariable is nullptr
    ::exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;
    ASSERT_OK(flatCfgUtils.getGlobalEnvVars(envVars));

    // Mock return of MockProcess struct
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    EXMFlatBuffer::Process process;

    EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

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

    EXMFlatBuffer::MockEnvironmentVariable mockEnvVar;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = &mockEnvVar;

    const ara::core::String keyValue = "1";
    EXPECT_CALL(mockEnvVar, key()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&keyValue));

    const ara::core::String envValue_StartupConfig = "1";
    EXPECT_CALL(mockEnvVar, value()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&envValue_StartupConfig));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::EnvironmentVariable*> flatBufferVector;
    flatBufferVector.push_back(&mockEnvVar);

    ASSERT_OK(flatCfgUtils.globalEnvironment.try_push_back(makeEnvVar("Var1")));

    EXPECT_CALL(mockProcessStartupConfig, environmentVariable()).WillOnce(::testing::Return(&flatBufferVector));

    // Error call to getStartupConfigEnvVars
    const ara::core::String startupCfgShortNames = "dpc_name";
    const ara::core::String dummyNameProcess = "dpc_name";

    ASSERT_ERR(flatCfgUtils.getStartupConfigEnvVars(dummyNameProcess.c_str(), startupCfgShortNames.c_str(), envVars));

    EXMFlatBuffer::s_mockProcess_p = nullptr;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = nullptr;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = nullptr;
    mockFlatBufferParser_p = nullptr;
}
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigNodeFromStrings when process shortName is empty **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testgetStartupConfigNodeFromStringsProcessShortNameEmpty)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);

    EXMFlatBuffer::MockEnvironmentVariable mockEnvVar;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = &mockEnvVar;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::EnvironmentVariable*> flatBufferVector;
    flatBufferVector.push_back(&mockEnvVar);

    // Testing the function returns OK when environmentVariable is nullptr
    ::exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;

    // Error call to getStartupConfigEnvVars
    const ara::core::String startupCfgShortNames = "dpc_name";
    const ara::core::String dummyNameProcess = "";

    ASSERT_ERR(flatCfgUtils.getStartupConfigEnvVars(dummyNameProcess.c_str(), startupCfgShortNames.c_str(), envVars));

    EXMFlatBuffer::s_mockEnvironmentVariable_p = nullptr;
    mockFlatBufferParser_p = nullptr;
}
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigEnvVars when startupConfig shortName is empty **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testgetStartupConfigNodeFromStringsStartupConfigEmpty)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);

    EXMFlatBuffer::MockEnvironmentVariable mockEnvVar;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = &mockEnvVar;
    ::exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;
    ASSERT_OK(flatCfgUtils.getGlobalEnvVars(envVars));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::EnvironmentVariable*> flatBufferVector;
    flatBufferVector.push_back(&mockEnvVar);

    // Successful call to getStartupConfigShortnamesOfProcess
    const ara::core::String startupCfgShortNames = "";
    const ara::core::String dummyNameProcess = "dpc_name";

    ASSERT_ERR(flatCfgUtils.getStartupConfigEnvVars(dummyNameProcess.c_str(), startupCfgShortNames.c_str(), envVars));

    EXMFlatBuffer::s_mockEnvironmentVariable_p = nullptr;
    mockFlatBufferParser_p = nullptr;
}
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test getStartupConfigNodeFromStrings when startupConfig shortName is invalid **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testgetStartupConfigNodeFromStringsStartupConfigInvalid)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);

    EXMFlatBuffer::MockEnvironmentVariable mockEnvVar;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = &mockEnvVar;
    ::exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;
    ASSERT_OK(flatCfgUtils.getGlobalEnvVars(envVars));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::EnvironmentVariable*> flatBufferVector;
    flatBufferVector.push_back(&mockEnvVar);

    // Mock return of MockProcess struct
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    EXMFlatBuffer::Process process;

    EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

    EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
    EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
    mockProcessStartupConfigVec.push_back(&processStartupConfig);

    const ara::core::String keyValue = "1";
    EXPECT_CALL(mockEnvVar, key()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&keyValue));

    const ara::core::String envValue_StartupConfig = "1";
    EXPECT_CALL(mockEnvVar, value()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&envValue_StartupConfig));

    // Error call to getStartupConfigEnvVars
    const ara::core::String startupCfgShortNames = "invalid_name";
    const ara::core::String dummyNameProcess = "dpc_name";

    ASSERT_ERR(flatCfgUtils.getStartupConfigEnvVars(dummyNameProcess.c_str(), startupCfgShortNames.c_str(), envVars));

    EXMFlatBuffer::s_mockProcess_p = nullptr;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = nullptr;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = nullptr;
    mockFlatBufferParser_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test TryPushEnvVarAttr when key is empty **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testTryPushEnvVarAttrKeyEmpty)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);

    // Mock return of MockMachine struct
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    EXMFlatBuffer::Process process;

    EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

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

    EXMFlatBuffer::MockEnvironmentVariable mockEnvVar;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = &mockEnvVar;

    const ara::core::String keyValue = "";
    EXPECT_CALL(mockEnvVar, key()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&keyValue));

    const ara::core::String envValue = "1";
    EXPECT_CALL(mockEnvVar, value()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&envValue));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::EnvironmentVariable*> flatBufferVector;
    flatBufferVector.push_back(&mockEnvVar);
    EXPECT_CALL(mockProcessStartupConfig, environmentVariable()).WillOnce(::testing::Return(&flatBufferVector));

    // Testing the function returns ERROR when envVar is nullptr
    ::exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;
    // Successful call to getStartupConfigShortnamesOfProcess
    const ara::core::String startupCfgShortNames = "dpc_name";
    const ara::core::String dummyNameProcess = "dpc_name";

    ASSERT_ERR(flatCfgUtils.getStartupConfigEnvVars(dummyNameProcess.c_str(), startupCfgShortNames.c_str(), envVars));

    EXMFlatBuffer::s_mockProcess_p = nullptr;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = nullptr;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = nullptr;
    mockFlatBufferParser_p = nullptr;
}
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test TryPushEnvVarAttr when exceed capacity  **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testTryPushEnvVarAttrExceedCapacity)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);

    // Mock return of MockMachine struct
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    EXMFlatBuffer::Process process;

    EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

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

    EXMFlatBuffer::MockEnvironmentVariable mockEnvVar;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = &mockEnvVar;

    const ara::core::String keyValue = "key";
    EXPECT_CALL(mockEnvVar, key()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&keyValue));

    const ara::core::String envValue = "1";
    EXPECT_CALL(mockEnvVar, value()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&envValue));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::EnvironmentVariable*> flatBufferVector;
    flatBufferVector.push_back(&mockEnvVar);
    EXPECT_CALL(mockProcessStartupConfig, environmentVariable()).WillOnce(::testing::Return(&flatBufferVector));

    // Testing the function returns ERROR when envVar is nullptr
    ::exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;
    for (uint32_t i = 0; i < utils::MAX_ENV_VARIABLES; i++)
    {
        ::exm::cfgldr::IConfigLoaderDriver::EnvVar var;
        envVars.try_push_back(var);
    }
    // Successful call to getStartupConfigShortnamesOfProcess
    const ara::core::String startupCfgShortNames = "dpc_name";
    const ara::core::String dummyNameProcess = "dpc_name";

    ASSERT_ERR(flatCfgUtils.getStartupConfigEnvVars(dummyNameProcess.c_str(), startupCfgShortNames.c_str(), envVars));

    EXMFlatBuffer::s_mockProcess_p = nullptr;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = nullptr;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = nullptr;
    mockFlatBufferParser_p = nullptr;
}
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test TryPushEnvVarAttr when exceed value capacity  **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testTryPushEnvVarAttrValueTooLong)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);

    // Mock return of MockMachine struct
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    EXMFlatBuffer::Process process;

    EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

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

    EXMFlatBuffer::MockEnvironmentVariable mockEnvVar;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = &mockEnvVar;

    const ara::core::String keyValue = "key";
    EXPECT_CALL(mockEnvVar, key()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&keyValue));

    // set 500byte
    const ara::core::String envValue =
            "123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456"
            "789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012"
            "345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678"
            "90123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890";
    EXPECT_CALL(mockEnvVar, value()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&envValue));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::EnvironmentVariable*> flatBufferVector;
    flatBufferVector.push_back(&mockEnvVar);
    EXPECT_CALL(mockProcessStartupConfig, environmentVariable()).WillOnce(::testing::Return(&flatBufferVector));

    // Testing the function returns ERROR when envVar is nullptr
    ::exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;
    // Successful call to getStartupConfigShortnamesOfProcess
    const ara::core::String startupCfgShortNames = "dpc_name";
    const ara::core::String dummyNameProcess = "dpc_name";

    ASSERT_ERR(flatCfgUtils.getStartupConfigEnvVars(dummyNameProcess.c_str(), startupCfgShortNames.c_str(), envVars));

    EXMFlatBuffer::s_mockProcess_p = nullptr;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = nullptr;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = nullptr;
    mockFlatBufferParser_p = nullptr;
}
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test TryPushEnvVarAttr when exceed key capacity  **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testTryPushEnvVarAttrKeyTooLong)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);

    // Mock return of MockMachine struct
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    EXMFlatBuffer::Process process;

    EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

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

    EXMFlatBuffer::MockEnvironmentVariable mockEnvVar;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = &mockEnvVar;

    // set 500byte
    const ara::core::String keyValue =
            "123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456"
            "789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012"
            "345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678"
            "90123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890";
    EXPECT_CALL(mockEnvVar, key()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&keyValue));

    const ara::core::String envValue = "1";
    EXPECT_CALL(mockEnvVar, value()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&envValue));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::EnvironmentVariable*> flatBufferVector;
    flatBufferVector.push_back(&mockEnvVar);
    EXPECT_CALL(mockProcessStartupConfig, environmentVariable()).WillOnce(::testing::Return(&flatBufferVector));

    // Testing the function returns ERROR when envVar is nullptr
    ::exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;
    // Successful call to getStartupConfigShortnamesOfProcess
    const ara::core::String startupCfgShortNames = "dpc_name";
    const ara::core::String dummyNameProcess = "dpc_name";

    ASSERT_ERR(flatCfgUtils.getStartupConfigEnvVars(dummyNameProcess.c_str(), startupCfgShortNames.c_str(), envVars));

    EXMFlatBuffer::s_mockProcess_p = nullptr;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = nullptr;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = nullptr;
    mockFlatBufferParser_p = nullptr;
}
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test TryPushEnvVarAttr when exceed key capacity  **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, testTryPushEnvVarAttrValueNull)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);

    // Mock return of MockMachine struct
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    EXMFlatBuffer::Process process;

    EXPECT_CALL(*mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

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

    EXMFlatBuffer::MockEnvironmentVariable mockEnvVar;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = &mockEnvVar;

    const ara::core::String keyValue = "1";
    EXPECT_CALL(mockEnvVar, key()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&keyValue));
    // Set nullptr return
    EXPECT_CALL(mockEnvVar, value()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(nullptr));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::EnvironmentVariable*> flatBufferVector;
    flatBufferVector.push_back(&mockEnvVar);
    EXPECT_CALL(mockProcessStartupConfig, environmentVariable()).WillOnce(::testing::Return(&flatBufferVector));

    // Testing the function returns ERROR when envVar is nullptr
    ::exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;
    // Successful call to getStartupConfigShortnamesOfProcess
    const ara::core::String startupCfgShortNames = "dpc_name";
    const ara::core::String dummyNameProcess = "dpc_name";

    ASSERT_OK(flatCfgUtils.getStartupConfigEnvVars(dummyNameProcess.c_str(), startupCfgShortNames.c_str(), envVars));

    EXMFlatBuffer::s_mockProcess_p = nullptr;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = nullptr;
    EXMFlatBuffer::s_mockEnvironmentVariable_p = nullptr;
    mockFlatBufferParser_p = nullptr;
}
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to buildStartupConfigEnvVars**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, buildStartupConfigEnvVarsWorks)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);

    ASSERT_OK(flatCfgUtils.globalEnvironment.try_push_back(makeEnvVar("Var1=1")));
    ASSERT_OK(flatCfgUtils.globalEnvironment.try_push_back(makeEnvVar("Var2=1")));
    ASSERT_OK(flatCfgUtils.globalEnvironment.try_push_back(makeEnvVar("Var3=1")));
    ASSERT_OK(flatCfgUtils.globalEnvironment.try_push_back(makeEnvVar("Var4=1")));

    exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;

    ASSERT_OK(envVars.try_push_back(makeEnvVar("Var1=2")));
    ASSERT_OK(envVars.try_push_back(makeEnvVar("Var2=2")));
    ASSERT_OK(envVars.try_push_back(makeEnvVar("Var5=2")));
    ASSERT_OK(envVars.try_push_back(makeEnvVar("Var6=2")));
    ASSERT_OK(envVars.try_push_back(makeEnvVar("Var7=2")));

    ASSERT_OK(flatCfgUtils.buildStartupConfigEnvVars(envVars));
    ASSERT_EQ(envVars.size(), 7);
    mockFlatBufferParser_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test buildStartupConfigEnvVars with invalid variable in machine config**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, buildStartupConfigEnvVarsErrorInGlobalEnviromentTryGetCharIndex)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);

    ASSERT_OK(flatCfgUtils.globalEnvironment.try_push_back(makeEnvVar("Var1")));
    ASSERT_OK(flatCfgUtils.globalEnvironment.try_push_back(makeEnvVar("Var2=")));
    ASSERT_OK(flatCfgUtils.globalEnvironment.try_push_back(makeEnvVar("Var3=1")));
    ASSERT_OK(flatCfgUtils.globalEnvironment.try_push_back(makeEnvVar("Var14=1")));

    exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;

    ASSERT_OK(envVars.try_push_back(makeEnvVar("Var1=2")));
    ASSERT_OK(envVars.try_push_back(makeEnvVar("Var2=2")));
    ASSERT_OK(envVars.try_push_back(makeEnvVar("Var5=2")));
    ASSERT_OK(envVars.try_push_back(makeEnvVar("Var6=2")));
    ASSERT_OK(envVars.try_push_back(makeEnvVar("Var7=2")));

    ASSERT_ERR(flatCfgUtils.buildStartupConfigEnvVars(envVars));
    mockFlatBufferParser_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test buildStartupConfigEnvVars with invalid variable in parameter **
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, buildStartupConfigEnvVarsErrorInenvVarsTryGetCharIndex)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);

    ASSERT_OK(flatCfgUtils.globalEnvironment.try_push_back(makeEnvVar("Var1=1")));
    ASSERT_OK(flatCfgUtils.globalEnvironment.try_push_back(makeEnvVar("Var2=1")));
    ASSERT_OK(flatCfgUtils.globalEnvironment.try_push_back(makeEnvVar("Var3=1")));
    ASSERT_OK(flatCfgUtils.globalEnvironment.try_push_back(makeEnvVar("Var4=1")));

    exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;

    ASSERT_OK(envVars.try_push_back(makeEnvVar("Var1")));
    ASSERT_OK(envVars.try_push_back(makeEnvVar("Var2=2")));
    ASSERT_OK(envVars.try_push_back(makeEnvVar("Var5=2")));
    ASSERT_OK(envVars.try_push_back(makeEnvVar("Var6=2")));
    ASSERT_OK(envVars.try_push_back(makeEnvVar("Var7=2")));

    ASSERT_ERR(flatCfgUtils.buildStartupConfigEnvVars(envVars));
    mockFlatBufferParser_p = nullptr;
}
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test buildStartupConfigEnvVars when parameter and machine config are not matched**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, buildStartupConfigEnvVarsInNotEqualglobalKey)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);

    ASSERT_OK(flatCfgUtils.globalEnvironment.try_push_back(makeEnvVar("Var1=1")));
    ASSERT_OK(flatCfgUtils.globalEnvironment.try_push_back(makeEnvVar("Var2=1")));
    ASSERT_OK(flatCfgUtils.globalEnvironment.try_push_back(makeEnvVar("Var3=1")));
    ASSERT_OK(flatCfgUtils.globalEnvironment.try_push_back(makeEnvVar("Var4=1")));

    exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;

    ASSERT_OK(envVars.try_push_back(makeEnvVar("Var5=2")));
    ASSERT_OK(envVars.try_push_back(makeEnvVar("Var6=2")));
    ASSERT_OK(envVars.try_push_back(makeEnvVar("Var7=2")));
    ASSERT_OK(envVars.try_push_back(makeEnvVar("Var8=2")));
    ASSERT_OK(envVars.try_push_back(makeEnvVar("Var9=2")));

    ASSERT_OK(flatCfgUtils.buildStartupConfigEnvVars(envVars));
    mockFlatBufferParser_p = nullptr;
}
/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test buildStartupConfigEnvVars when vector is full**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, buildStartupConfigEnvVarsErrorInTryPushBack)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);

    ASSERT_OK(flatCfgUtils.globalEnvironment.try_push_back(makeEnvVar("Var1=1")));
    ASSERT_OK(flatCfgUtils.globalEnvironment.try_push_back(makeEnvVar("Var2=1")));
    ASSERT_OK(flatCfgUtils.globalEnvironment.try_push_back(makeEnvVar("Var3=1")));
    ASSERT_OK(flatCfgUtils.globalEnvironment.try_push_back(makeEnvVar("Var4=1")));

    exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;
    for (uint32_t i = 0; i < utils::MAX_ENV_VARIABLES; i++)
    {
        std::string str;
        str = std::to_string(i + 5);
        std::string envVarStr = "Var" + str + "=2";
        ASSERT_OK(envVars.try_push_back(makeEnvVar(envVarStr)));
    }

    ASSERT_ERR(flatCfgUtils.buildStartupConfigEnvVars(envVars));
    mockFlatBufferParser_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful call to getStartupConfigOptions**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigOptionsSuccessful)
{
    EXMFlatBuffer::MockProcess mockProcess;
    EXMFlatBuffer::s_mockProcess_p = &mockProcess;
    EXMFlatBuffer::Process process;

    EXPECT_CALL(*m_mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

    EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
    EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
    const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                      't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};
    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
    mockProcessStartupConfigVec.push_back(&processStartupConfig);

    EXPECT_CALL(mockProcess, startupConfig())
            .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                    &mockProcessStartupConfigVec)));

    EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

    EXMFlatBuffer::MockProcessArgument mockPorcArg;
    EXMFlatBuffer::s_mockProcessArgument_p = &mockPorcArg;

    const ara::core::String argValue = "-x";
    EXPECT_CALL(mockPorcArg, argument()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&argValue));

    EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessArgument*> flatBufferVector;
    flatBufferVector.push_back(&mockPorcArg);
    EXPECT_CALL(mockProcessStartupConfig, processArgument()).WillOnce(::testing::Return(&flatBufferVector));

    cfgldr::IConfigLoaderDriver::Options options;

    const ara::core::String dummyNameProcess = "Process_1_A";
    const ara::core::String startupCfgShortNames = "Process_1_A_StartupConfig";

    ASSERT_EQ(instance->getStartupConfigOptions(dummyNameProcess.c_str(), startupCfgShortNames.c_str(), options), StdReturnType::OK);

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
            default:
                ASSERT_TRUE(false);
        }
    }

    EXMFlatBuffer::s_mockProcess_p = nullptr;
    EXMFlatBuffer::s_mockProcessStartupConfig_p = nullptr;
    EXMFlatBuffer::s_mockProcessArgument_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: function error getStartupConfigOptions**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, getStartupConfigOptionsErr)
{
    {
        // assertion() error
        cfgldr::IConfigLoaderDriver::Options options;

        EXPECT_CALL(*m_mockFlatBufferParser_p, isOperational())
                .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR))
                .WillRepeatedly(::testing::Return(StdReturnType::OK));

        const ara::core::String dummyNameProcess = "Process_1_A";
        const ara::core::String startupCfgShortNames = "Process_1_A_StartupConfig";

        ASSERT_ERR(instance->getStartupConfigOptions(dummyNameProcess.c_str(), startupCfgShortNames.c_str(), options));
    }
    {
        // getStartupConfigNodeFromStrings() error
        cfgldr::IConfigLoaderDriver::Options options;

        EXPECT_CALL(*m_mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(nullptr));

        const ara::core::String dummyNameProcess = "Process_1_A";
        const ara::core::String startupCfgShortNames = "Process_1_A_StartupConfig";

        // Testing the function getStartupConfigNodeFromStrings -> getStartupConfigNodeFromShortnames failed
        ASSERT_ERR(instance->getStartupConfigOptions(dummyNameProcess.c_str(), startupCfgShortNames.c_str(), options));
    }
    {
        // container null
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*m_mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                          't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        EXMFlatBuffer::MockProcessArgument mockPorcArg;
        EXMFlatBuffer::s_mockProcessArgument_p = &mockPorcArg;

        const ara::core::String argValue = "";
        EXPECT_CALL(mockPorcArg, argument()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&argValue));

        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessArgument*> flatBufferVector;
        flatBufferVector.push_back(&mockPorcArg);
        EXPECT_CALL(mockProcessStartupConfig, processArgument()).WillOnce(::testing::Return(nullptr));

        cfgldr::IConfigLoaderDriver::Options options;

        const ara::core::String dummyNameProcess = "Process_1_A";
        const ara::core::String startupCfgShortNames = "Process_1_A_StartupConfig";
        ASSERT_EQ(instance->getStartupConfigOptions(dummyNameProcess.c_str(), startupCfgShortNames.c_str(), options), StdReturnType::OK);

        ASSERT_EQ(options.size(), 0);

        EXMFlatBuffer::s_mockProcess_p = nullptr;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = nullptr;
        EXMFlatBuffer::s_mockProcessArgument_p = nullptr;
    }
    {
        // try_push_back() error
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*m_mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                          't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        EXMFlatBuffer::MockProcessArgument mockPorcArg;
        EXMFlatBuffer::s_mockProcessArgument_p = &mockPorcArg;

        const ara::core::String argValue = "-x";
        EXPECT_CALL(mockPorcArg, argument()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&argValue));

        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessArgument*> flatBufferVector;
        flatBufferVector.push_back(&mockPorcArg);
        EXPECT_CALL(mockProcessStartupConfig, processArgument()).WillOnce(::testing::Return(&flatBufferVector));

        cfgldr::IConfigLoaderDriver::Options options;
        ::exm::cfgldr::IConfigLoaderDriver::Option opt;

        ASSERT_OK(options.try_push_back(opt));

        for (uint32_t i = 0; i < utils::MAX_ARGUMENTS; i++)
        {
            ASSERT_OK(options.try_push_back(opt));
        }
        const ara::core::String dummyNameProcess = "Process_1_A";
        const ara::core::String startupCfgShortNames = "Process_1_A_StartupConfig";
        ASSERT_ERR(instance->getStartupConfigOptions(dummyNameProcess.c_str(), startupCfgShortNames.c_str(), options));

        EXMFlatBuffer::s_mockProcess_p = nullptr;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = nullptr;
        EXMFlatBuffer::s_mockProcessArgument_p = nullptr;
    }
    {
        // container->Get null
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*m_mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                          't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        EXMFlatBuffer::MockProcessArgument mockPorcArg;
        EXMFlatBuffer::s_mockProcessArgument_p = &mockPorcArg;

        const ara::core::String argValue = "-x";
        EXPECT_CALL(mockPorcArg, argument()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(&argValue));

        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessArgument*> flatBufferVector;
        flatBufferVector.push_back(nullptr);
        EXPECT_CALL(mockProcessStartupConfig, processArgument()).WillOnce(::testing::Return(&flatBufferVector));

        cfgldr::IConfigLoaderDriver::Options options;

        const ara::core::String dummyNameProcess = "Process_1_A";
        const ara::core::String startupCfgShortNames = "Process_1_A_StartupConfig";
        ASSERT_EQ(instance->getStartupConfigOptions(dummyNameProcess.c_str(), startupCfgShortNames.c_str(), options), StdReturnType::OK);

        EXMFlatBuffer::s_mockProcess_p = nullptr;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = nullptr;
        EXMFlatBuffer::s_mockProcessArgument_p = nullptr;
    }
    {
        // option->argument null
        EXMFlatBuffer::MockProcess mockProcess;
        EXMFlatBuffer::s_mockProcess_p = &mockProcess;
        EXMFlatBuffer::Process process;

        EXPECT_CALL(*m_mockFlatBufferParser_p, getProcessNode(::testing::_)).WillOnce(::testing::Return(&process));

        EXMFlatBuffer::MockProcessStartupConfig mockProcessStartupConfig;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = &mockProcessStartupConfig;
        EXMFlatBuffer::ProcessStartupConfig processStartupConfig;
        const ara::core::String dummyNameProcessConfig = {'P', 'r', 'o', 'c', 'e', 's', 's', '_', '1', '_', 'A', '_', 'S',
                                                          't', 'a', 'r', 't', 'u', 'p', 'C', 'o', 'n', 'f', 'i', 'g'};
        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*> mockProcessStartupConfigVec;
        mockProcessStartupConfigVec.push_back(&processStartupConfig);

        EXPECT_CALL(mockProcess, startupConfig())
                .WillOnce(::testing::Return(const_cast<const EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessStartupConfig*>*>(
                        &mockProcessStartupConfigVec)));

        EXPECT_CALL(mockProcessStartupConfig, shortName()).WillOnce(::testing::Return(&dummyNameProcessConfig));

        EXMFlatBuffer::MockProcessArgument mockPorcArg;
        EXMFlatBuffer::s_mockProcessArgument_p = &mockPorcArg;

        const ara::core::String argValue = "-X";
        EXPECT_CALL(mockPorcArg, argument()).Times(::testing::AnyNumber()).WillRepeatedly(::testing::Return(nullptr));

        EXMFlatBuffer::FlatBufferVector<EXMFlatBuffer::ProcessArgument*> flatBufferVector;
        flatBufferVector.push_back(&mockPorcArg);
        EXPECT_CALL(mockProcessStartupConfig, processArgument()).WillOnce(::testing::Return(&flatBufferVector));

        cfgldr::IConfigLoaderDriver::Options options;

        const ara::core::String dummyNameProcess = "Process_1_A";
        const ara::core::String startupCfgShortNames = "Process_1_A_StartupConfig";
        ASSERT_EQ(instance->getStartupConfigOptions(dummyNameProcess.c_str(), startupCfgShortNames.c_str(), options), StdReturnType::OK);

        ASSERT_EQ(options.size(), 0);

        EXMFlatBuffer::s_mockProcess_p = nullptr;
        EXMFlatBuffer::s_mockProcessStartupConfig_p = nullptr;
        EXMFlatBuffer::s_mockProcessArgument_p = nullptr;
    }
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check of the envVars parameter of the buildStartupConfigEnvVars method**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, BoundaryEnvVarsEmptyVector)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);
    exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;

    ASSERT_OK(flatCfgUtils.buildStartupConfigEnvVars(envVars));
    ASSERT_EQ(envVars.size(), 0);
    mockFlatBufferParser_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary check of the envVars parameter of the buildStartupConfigEnvVars method**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, BoundaryEnvVarsFullVector)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);
    exm::cfgldr::IConfigLoaderDriver::EnvVars envVars;

    for (auto i = 0U; i < envVars.size() ; i++)
    {
        std::string envVarName = "Var" + i;
        ASSERT_OK(envVars.try_push_back(makeEnvVar(envVarName)));
    }
    ASSERT_OK(envVars.try_push_back(makeEnvVar("Var1=2")));

    ASSERT_OK(flatCfgUtils.buildStartupConfigEnvVars(envVars));
    ASSERT_EQ(envVars.size(), 1);
    mockFlatBufferParser_p = nullptr;
}

/// @page FlatCfgUtils_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for preCleanup call**
///
/// @endverbatim
/// @}
TEST_F(FlatCfgUtils_UT, preCleanupOK)
{
    ::exm::testing::Mock_FlatBufferParser* mockFlatBufferParser_p = new Mock_FlatBufferParser();
    ::exm::cfgldr::FlatCfgUtils flatCfgUtils(mockFlatBufferParser_p);
    flatCfgUtils.preCleanup();
    EXPECT_EQ(flatCfgUtils.m_pFlatBufferParser, nullptr);
}

} // namespace testing
} // namespace exm
