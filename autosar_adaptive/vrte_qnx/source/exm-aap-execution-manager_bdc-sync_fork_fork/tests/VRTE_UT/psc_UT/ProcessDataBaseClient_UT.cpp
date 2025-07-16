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
/// @file      ProcessDataBaseClient_UT.cpp
/// @brief     Unit tests for the ProcessDataBaseClient class
/// @author    Iulian Roman
//====================================================================================

#include "exm/psc/ProcessStateClientErrorCodes.hpp"
#include "pipc_sa/shmem/MappedPtr.hpp"
#include "gtest/gtest.h"

#define protected public
#define private public

#include "exm/psc/MemoryPool.hpp"
#include "exm/psc/ProcessDataBaseClient.hpp"
#include <iostream>

namespace exm
{

namespace psc
{
#define protected public
#define private public
class ProcessDataBaseClient_Test : public ProcessDataBaseClient
{
public:
    ProcessDataBaseClient_Test() : ProcessDataBaseClient::ProcessDataBaseClient()
    {
        // left empty
    }
};
} // namespace psc

namespace testing
{
#define protected public
#define private public
/// @brief   Fixture for Process DataBase Client unit test

/// @page ProcessDataBaseClient_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProcessDataBaseClient_UT
///      :id: TS_UT_ProcessDataBaseClient
///      :status: accepted
///      :tests: SC_EXM_PSC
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
///         This unit test case is to verify the functionalities of ProcessDataBaseClient_UT class.
///
///      **Test Design**
///
///         Google test for ProcessDataBaseClient_UT class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                               | TestCase                                                        |
///         +=====================+==============+=====================================+=================================================================+
///         | f_listProcessNames  | Valid        | [empty vector, any value]           | | empty vector: `GetProcessIdsByNames_BoundaryEmptyVector`_     |
///         |                     |              |                                     | | any value: `CallDoGetProcessIdsByNames`_                      |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | f_listFgStateNames  | Valid        | [empty vector, any value]           | | empty vector: `GetFgStateIdsByNames_BoundaryEmptyVector`_     |
///         |                     |              |                                     | | any value: `CallDoGetFunctionGroupStateIdsByNames`_           |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: ProcessDataBaseClient_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ProcessDataBaseClient_UT
class ProcessDataBaseClient_UT : public ::testing::Test
{
public:

    /*! \brief  Sets up the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::SetUpTestCase() before running the first
     * test in test case Foo.  Hence a sub-class can define its own
     * SetUpTestCase() method to shadow the one defined in the super class
     */
    static void SetUpTestCase()
    {
        exm::psc::InitPscMemoryPool();
    }

    /*! \brief Tears down the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::TearDownTestCase() after running the last
     * test in test case Foo.  Hence a sub-class can define its own
     * TearDownTestCase() method to shadow the one defined in the super class
     */
    static void TearDownTestCase()
    {
        exm::psc::DeInitPscMemoryPool();
    }

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp() {}

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown() {
        ::testing::DefaultValue<pipc_sa::ReturnCode>::Clear();
        ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Clear();
        ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Clear();
    }

    psc::ProcessDataBaseClient_Test psc_linux{};
};

/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init passed**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoInitSucceed)
{
    EXPECT_CALL(psc_linux.m_unrecoverableStateHolder, open())
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kOk));
    exm::psc::ProcessDatabase* processDatabaseMap = new exm::psc::ProcessDatabase();
    ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Set(processDatabaseMap);
    ara::core::Result<void> retObject = psc_linux.Init();
    EXPECT_TRUE(retObject.HasValue());

    delete processDatabaseMap;
}

/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init failed when opening UnrecoverableState shared memory**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoInitUnrecoverableStateOpenFail)
{
    EXPECT_CALL(psc_linux.m_unrecoverableStateHolder, open())
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kQueueEmpty));
    
    ara::core::Result<void> retObject = psc_linux.Init();
    // we expect the init to have failed
    EXPECT_FALSE(retObject.HasValue());
    // with a specific error of kCommunicationError
    EXPECT_EQ(retObject.Error(), exm::psc::ProcessStateClientErrc::kCommunicationError);
}

/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init failed when opening process database map shared memory**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoInitFailedOpen)
{
    EXPECT_CALL(psc_linux.m_unrecoverableStateHolder, open())
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kOk));

    EXPECT_CALL(psc_linux.m_processDatabaseMap, open())
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kQueueStateCorrupt));
    
    ara::core::Result<void> retObject = psc_linux.Init();
    // we expect the init to have failed
    EXPECT_FALSE(retObject.HasValue());
    // with a specific error of kCommunicationError
    EXPECT_EQ(retObject.Error(), exm::psc::ProcessStateClientErrc::kCommunicationError);
}

/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for init to insert stateArray failure**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoInitFailedInsertstateArray)
{
    exm::psc::ProcessDatabase* processDatabaseMap = new exm::psc::ProcessDatabase();
    ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Set(processDatabaseMap);
    const ara::core::String& f_funcGroupStateArPath = "xaap/func1";
    const exm::FuncGroupStateId f_funcGroupStateId = exm::FuncGroupStateId::FIRST_VALID_ID;
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray{};

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_funcGroupStateArPath.begin(), f_funcGroupStateArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_funcGroupStateId));
    processDatabaseMap->setState(0, prodStruct);
    processDatabaseMap->setState(1, prodStruct);

    ara::core::Result<void> retObject = psc_linux.Init();
    if (retObject.HasValue())
    {
        EXPECT_EQ(0, 1);
    }
    else
    {
        EXPECT_EQ(1, 1);
    }
    delete processDatabaseMap;
}

/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for init to insert procArray failure**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoInitFailedInserprocArray)
{
    exm::psc::ProcessDatabase* processDatabaseMap = new exm::psc::ProcessDatabase();
    ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Set(processDatabaseMap);
    const ara::core::String& f_processArPath = "xaap/proc1";
    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;

    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray{};

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_processArPath.begin(), f_processArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_processId));
    processDatabaseMap->setProc(0, prodStruct);
    processDatabaseMap->setProc(1, prodStruct);

    ara::core::Result<void> retObject = psc_linux.Init();
    if (retObject.HasValue())
    {
        EXPECT_EQ(0, 1);
    }
    else
    {
        EXPECT_EQ(1, 1);
    }
    delete processDatabaseMap;
}

/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for getting the process IDs by process names**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoGetProcessIdsByNames)
{
    exm::psc::ProcessDatabase* processDatabaseMap = new exm::psc::ProcessDatabase();
    ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Set(processDatabaseMap);

    exm::psc::UnrecoverableState* unrecoverableStateHolder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverableStateHolder);

    const ara::core::String& f_processArPath = "xaap/proc1";
    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;

    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray{};

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_processArPath.begin(), f_processArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_processId));
    processDatabaseMap->setProc(0, prodStruct);

    psc_linux.Init();
    ara::core::Vector<ara::core::String> procNames = {"xaap/proc1"};

    ara::core::Result<ara::core::Vector<int16_t>> procIDs = psc_linux.GetProcessIdsByNames(procNames);

    EXPECT_TRUE(procIDs.HasValue());
    EXPECT_EQ(procIDs.Value()[0], static_cast<int16_t>(exm::AppInstId::FIRST_VALID_ID));
    delete processDatabaseMap;
    delete unrecoverableStateHolder;
}

/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for GetProcessIdsByNames with empty vector**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, GetProcessIdsByNames_BoundaryEmptyVector)
{
    exm::psc::ProcessDatabase* processDatabaseMap = new exm::psc::ProcessDatabase();
    ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Set(processDatabaseMap);

    exm::psc::UnrecoverableState* unrecoverableStateHolder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverableStateHolder);

    const ara::core::String& f_processArPath = "xaap/proc1";
    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;

    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray{};

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_processArPath.begin(), f_processArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_processId));
    processDatabaseMap->setProc(0, prodStruct);

    psc_linux.Init();
    ara::core::Vector<ara::core::String> procNames;

    ara::core::Result<ara::core::Vector<int16_t>> procIDs = psc_linux.GetProcessIdsByNames(procNames);

    EXPECT_TRUE(procIDs.HasValue());
    delete processDatabaseMap;
    delete unrecoverableStateHolder;
}

/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for getting the process IDs by process names failure**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoGetProcessIdsByNamesFailed)
{
    exm::psc::ProcessDatabase* processDatabaseMap = new exm::psc::ProcessDatabase();
    ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Set(processDatabaseMap);
    exm::psc::UnrecoverableState* unrecoverableStateHolder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverableStateHolder);
    const ara::core::String& f_processArPath = "xaap/proc1";
    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;

    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray{};

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_processArPath.begin(), f_processArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_processId));
    processDatabaseMap->setProc(0, prodStruct);

    psc_linux.Init();
    ara::core::Vector<ara::core::String> procNames = {"xaap/proc2"};

    ara::core::Result<ara::core::Vector<int16_t>> procIDs = psc_linux.GetProcessIdsByNames(procNames);

    EXPECT_TRUE(procIDs.HasValue());
    EXPECT_EQ(procIDs.Value()[0], -1);
    delete processDatabaseMap;
    delete unrecoverableStateHolder;
}

/// test for getting the process IDs by process names
/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for getting the function group state IDs by function group state names**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoGetFunctionGroupStateIdsByNames)
{
    exm::psc::ProcessDatabase* processDatabaseMap = new exm::psc::ProcessDatabase();
    ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Set(processDatabaseMap);
    exm::psc::UnrecoverableState* unrecoverableStateHolder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverableStateHolder);
    const ara::core::String& f_funcGroupStateArPath = "xaap/func1";
    const exm::FuncGroupStateId f_funcGroupStateId = exm::FuncGroupStateId::FIRST_VALID_ID;
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray{};

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_funcGroupStateArPath.begin(), f_funcGroupStateArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_funcGroupStateId));
    processDatabaseMap->setState(0, prodStruct);

    psc_linux.Init();
    ara::core::Vector<ara::core::String> procNames = {"xaap/func1"};

    ara::core::Result<ara::core::Vector<int16_t>> funcIDs = psc_linux.GetFunctionGroupStateIdsByNames(procNames);

    EXPECT_TRUE(funcIDs.HasValue());
    EXPECT_EQ(funcIDs.Value()[0], static_cast<int16_t>(exm::FuncGroupStateId::FIRST_VALID_ID));
    delete processDatabaseMap;
    delete unrecoverableStateHolder;
}

/// test for getting the process IDs by process names
/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for GetFunctionGroupStateIdsByNames with empty vector**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, GetFgStateIdsByNames_BoundaryEmptyVector)
{
    exm::psc::ProcessDatabase* processDatabaseMap = new exm::psc::ProcessDatabase();
    ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Set(processDatabaseMap);
    exm::psc::UnrecoverableState* unrecoverableStateHolder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverableStateHolder);
    const ara::core::String& f_funcGroupStateArPath = "xaap/func1";
    const exm::FuncGroupStateId f_funcGroupStateId = exm::FuncGroupStateId::FIRST_VALID_ID;
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray{};

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_funcGroupStateArPath.begin(), f_funcGroupStateArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_funcGroupStateId));
    processDatabaseMap->setState(0, prodStruct);

    psc_linux.Init();
    ara::core::Vector<ara::core::String> procNames;

    ara::core::Result<ara::core::Vector<int16_t>> funcIDs = psc_linux.GetFunctionGroupStateIdsByNames(procNames);

    EXPECT_TRUE(funcIDs.HasValue());
    delete processDatabaseMap;
    delete unrecoverableStateHolder;
}

/// test for getting the process IDs by process names
/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for getting the function group state IDs by function group state names failure**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoGetFunctionGroupStateIdsByNamesFailed)
{
    exm::psc::ProcessDatabase* processDatabaseMap = new exm::psc::ProcessDatabase();
    ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Set(processDatabaseMap);
    exm::psc::UnrecoverableState* unrecoverableStateHolder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverableStateHolder);
    const ara::core::String& f_funcGroupStateArPath = "xaap/func1";
    const exm::FuncGroupStateId f_funcGroupStateId = exm::FuncGroupStateId::FIRST_VALID_ID;
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray{};

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_funcGroupStateArPath.begin(), f_funcGroupStateArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_funcGroupStateId));
    processDatabaseMap->setState(0, prodStruct);

    psc_linux.Init();
    ara::core::Vector<ara::core::String> procNames = {"xaap/func2"};

    ara::core::Result<ara::core::Vector<int16_t>> funcIDs = psc_linux.GetFunctionGroupStateIdsByNames(procNames);

    EXPECT_TRUE(funcIDs.HasValue());
    EXPECT_EQ(funcIDs.Value()[0], -1);
    delete processDatabaseMap;
    delete unrecoverableStateHolder;
}

/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for getting the ID by process name*
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoGetIdByProcess)
{
    exm::psc::ProcessDatabase* processDatabaseMap = new exm::psc::ProcessDatabase();
    ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Set(processDatabaseMap);
    exm::psc::UnrecoverableState* unrecoverableStateHolder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverableStateHolder);
    const ara::core::String& f_processArPath = "xaap/proc1";
    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;

    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray{};

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_processArPath.begin(), f_processArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_processId));
    processDatabaseMap->setProc(0, prodStruct);

    psc_linux.Init();
    EXPECT_EQ(psc_linux.GetIdByProcess("xaap/proc1"), static_cast<int16_t>(exm::AppInstId::FIRST_VALID_ID));
    delete processDatabaseMap;
    delete unrecoverableStateHolder;
}

/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for getting the ID by process name failure*
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoGetIdByProcessFailed)
{
    exm::psc::ProcessDatabase* processDatabaseMap = new exm::psc::ProcessDatabase();
    ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Set(processDatabaseMap);
    exm::psc::UnrecoverableState* unrecoverableStateHolder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverableStateHolder);
    const ara::core::String& f_processArPath = "xaap/proc1";
    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;

    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray{};

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_processArPath.begin(), f_processArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_processId));
    processDatabaseMap->setProc(0, prodStruct);

    psc_linux.Init();

    ara::core::Result<int16_t> process_id{psc_linux.GetIdByProcess("xaap/proc2")};

    EXPECT_TRUE(process_id.HasValue());
    EXPECT_EQ(process_id.Value(), -1);
    delete processDatabaseMap;
    delete unrecoverableStateHolder;
}

/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for getting the process IDs by process names max**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoGetProcessIdsByNamesMax)
{
    exm::psc::ProcessDatabase* processDatabaseMap = new exm::psc::ProcessDatabase();
    ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Set(processDatabaseMap);
    exm::psc::UnrecoverableState* unrecoverableStateHolder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverableStateHolder);
    const ara::core::String& f_processArPath = "xaap/proc1";
    const exm::AppInstId f_processId = exm::AppInstId::FIRST_VALID_ID;

    for (uint32_t i = 0U; i < exm::psc::PROCESS_MAX; i++)
    {
        ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray{};

        exm::psc::ARPathStruct prodStruct;

        std::copy((f_processArPath + ara::core::to_string(i)).begin(), (f_processArPath + ara::core::to_string(i)).end(), pathArray.data());

        prodStruct.setArPath(pathArray);
        prodStruct.setID(static_cast<int16_t>(f_processId) + i);
        processDatabaseMap->setProc(i, prodStruct);
    }
    psc_linux.Init();
    ara::core::Vector<ara::core::String> procNames{};
    for (uint32_t i = 0U; i < exm::psc::PROCESS_MAX; i++)
    {
        procNames.push_back("xaap/proc1" + ara::core::to_string(i));
    }
    ara::core::Result<ara::core::Vector<int16_t>> procIDs = psc_linux.GetProcessIdsByNames(procNames);

    ASSERT_TRUE(procIDs.HasValue());

    for (uint32_t i = 0U; i < exm::psc::PROCESS_MAX; i++)
    {
        ASSERT_EQ(procIDs.Value()[i], static_cast<int16_t>(exm::AppInstId::FIRST_VALID_ID) + i);
    }
    delete processDatabaseMap;
    delete unrecoverableStateHolder;
}

/// test for getting the process IDs by process names
/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for getting the function group state IDs by function group state names max**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoGetFunctionGroupStateIdsByNamesMax)
{
    exm::psc::ProcessDatabase* processDatabaseMap = new exm::psc::ProcessDatabase();
    ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Set(processDatabaseMap);
    exm::psc::UnrecoverableState* unrecoverableStateHolder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverableStateHolder);
    const ara::core::String& f_funcGroupStateArPath = "xaap/func1";
    const exm::FuncGroupStateId f_funcGroupStateId = exm::FuncGroupStateId::FIRST_VALID_ID;

    for (uint32_t i = 0U; i < exm::psc::FUNCTION_GROUP_STATE_MAX; i++)
    {
        ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray{};

        exm::psc::ARPathStruct prodStruct;

        std::copy(
                (f_funcGroupStateArPath + ara::core::to_string(i)).begin(),
                (f_funcGroupStateArPath + ara::core::to_string(i)).end(),
                pathArray.data());

        prodStruct.setArPath(pathArray);
        prodStruct.setID(static_cast<int16_t>(f_funcGroupStateId) + i);
        processDatabaseMap->setState(i, prodStruct);
    }
    psc_linux.Init();
    ara::core::Vector<ara::core::String> stateNames{};

    for (uint32_t i = 0U; i < exm::psc::FUNCTION_GROUP_STATE_MAX; i++)
    {
        stateNames.push_back("xaap/func1" + ara::core::to_string(i));
    }
    ara::core::Result<ara::core::Vector<int16_t>> funcIDs = psc_linux.GetFunctionGroupStateIdsByNames(stateNames);

    ASSERT_TRUE(funcIDs.HasValue());
    for (uint32_t i = 0U; i < exm::psc::FUNCTION_GROUP_STATE_MAX; i++)
    {
        ASSERT_EQ(funcIDs.Value()[i], static_cast<int16_t>(exm::FuncGroupStateId::FIRST_VALID_ID) + i);
    }
    delete processDatabaseMap;
    delete unrecoverableStateHolder;
}

/// test for getting the process IDs by process names
/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test returning error if unrecoverable state is true**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoGetFunctionGroupStateIdsByNamesInState)
{
    exm::psc::UnrecoverableState* unrecoverable_state_holder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverable_state_holder);

    // psc_linux.Init();
    EXPECT_CALL(psc_linux.m_unrecoverableStateHolder, operatorArrow_())
        .WillRepeatedly(::testing::Return(unrecoverable_state_holder));
    exm::psc::ProcessStateClientErrc error_state{exm::psc::ProcessStateClientErrc::kGeneralError};    
    unrecoverable_state_holder->SetUnrecoverableState(error_state);
    ara::core::Vector<ara::core::String> stateNames{};
    ara::core::Result<ara::core::Vector<int16_t>> procIDs = psc_linux.GetFunctionGroupStateIdsByNames(stateNames);
    EXPECT_FALSE(procIDs.HasValue());
    delete unrecoverable_state_holder;
}

/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test returning error if unrecoverable state is true**
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoGetProcessIdsByNamesInState)
{
    exm::psc::UnrecoverableState* unrecoverable_state_holder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverable_state_holder);

    EXPECT_CALL(psc_linux.m_unrecoverableStateHolder, operatorArrow_())
        .WillRepeatedly(::testing::Return(unrecoverable_state_holder));
    exm::psc::ProcessStateClientErrc error_state{exm::psc::ProcessStateClientErrc::kGeneralError};    
    unrecoverable_state_holder->SetUnrecoverableState(error_state);
    ara::core::Vector<ara::core::String> procNames = {"xaap/proc1"};
    ara::core::Result<ara::core::Vector<int16_t>> procIDs = psc_linux.GetProcessIdsByNames(procNames);

    EXPECT_FALSE(procIDs.HasValue());

    delete unrecoverable_state_holder;
}

/// @page ProcessDataBaseClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test returning error if unrecoverable state is true*
///
/// @endverbatim
/// @}
TEST_F(ProcessDataBaseClient_UT, CallDoGetIdByProcessInState)
{
    exm::psc::UnrecoverableState* unrecoverable_state_holder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverable_state_holder);
    const ara::core::String& f_processArPath = "xaap/proc1";

    EXPECT_CALL(psc_linux.m_unrecoverableStateHolder, operatorArrow_())
        .WillRepeatedly(::testing::Return(unrecoverable_state_holder));
    exm::psc::ProcessStateClientErrc error_state{exm::psc::ProcessStateClientErrc::kGeneralError};    
    unrecoverable_state_holder->SetUnrecoverableState(error_state);
    ara::core::Vector<ara::core::String> procNames = {"xaap/proc1"};

    ara::core::Result<int16_t> process_id{psc_linux.GetIdByProcess("xaap/proc2")};

    EXPECT_FALSE(process_id.HasValue());

    delete unrecoverable_state_holder;
}

} // namespace testing
} // namespace exm
