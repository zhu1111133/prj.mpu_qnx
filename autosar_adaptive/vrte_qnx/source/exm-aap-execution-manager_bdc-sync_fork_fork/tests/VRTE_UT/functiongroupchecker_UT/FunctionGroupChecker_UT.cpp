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
/// @file      FunctionGroupChecker_UT.cpp
/// @brief     Unit tests for the ManifestFrontEnd class
/// @author    Iulian Roman
//====================================================================================

#include "TestLogger.hpp"
#include "TestMacros.hpp"
#include "ara/core/array.h"
#include "ara/core/string.h"
#include "exm/psc/common.hpp"
#include "pipc_sa/shmem/MappedPtr.hpp"
#include "utils/StdReturnType.hpp"
#include "gtest/gtest.h"
#include "ara_exec_state_client/MemoryPool.hpp"

#define protected public
#define private public

#include "ara_exec_state_client/FuncGroupChecker.hpp"

#undef private
#undef protected

#include <iostream>

namespace exm
{

namespace state_client
{
class FuncGroupChecker_Test : public FuncGroupChecker
{
public:
    FuncGroupChecker_Test() : FuncGroupChecker::FuncGroupChecker()
    {
        // left empty
    }
};
} // namespace state_client

namespace testing
{

/// @brief   Fixture for Function Group Checker unit test

/// @page FuncGroupChecker_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FuncGroupChecker_UT
///      :id: TS_UT_FuncGroupChecker
///      :status: accepted
///      :tests: EXM::ARA_EXEC_STATE_CLIENT_SHARED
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
///         This unit test case is to verify the functionalities of FuncGroupChecker_UT class.
///
///      **Test Design**
///
///         Google test for FuncGroupChecker_UT class.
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
///      .. doxygenpage:: FuncGroupChecker_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class   FuncGroupChecker_UT
class FuncGroupChecker_UT : public ::testing::Test
{
public:
    static void SetUpTestSuite()
    {
        ara::exec::InitAraExecStateClientMemoryPool();
    }

    static void TearDownTestSuite()
    {
        ara::exec::DeInitAraExecStateClientMemoryPool();
    }

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        logger.resetLock();
    }

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown()
    {
        logger.resetLock();
    }
    exm::state_client::FuncGroupChecker_Test checker{};
};

/// @page FuncGroupChecker_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init passed**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupChecker_UT, CallDoInitSucceed)
{
    pipc_sa::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{pipc_sa::utils::StringView(utils::PROCESS_DATABASE_NAME)};
    processDatabaseMap.create(0600U);

    ASSERT_EQ(checker.Init(), StdReturnType::OK);
}

/// @page FuncGroupChecker_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init failed**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupChecker_UT, CallDoInitFailed)
{
    ASSERT_EQ(checker.Init(), StdReturnType::GENERAL_ERROR);
}

/// @page FuncGroupChecker_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for TryValidateFgName OK**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupChecker_UT, TryValidateFgNameOK)
{
    pipc_sa::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{pipc_sa::utils::StringView(utils::PROCESS_DATABASE_NAME)};
    processDatabaseMap.create(0600U);
    const ara::core::String& f_funcGroupStateArPath = "xaap/func/state";
    const exm::FuncGroupStateId f_funcGroupStateId = exm::FuncGroupStateId::FIRST_VALID_ID;
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray;

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_funcGroupStateArPath.begin(), f_funcGroupStateArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_funcGroupStateId));

    for (uint32_t i = 0U; i < exm::psc::FUNCTION_GROUP_STATE_MAX; i++)
    {
        processDatabaseMap->setState(i, prodStruct);
    }

    checker.Init();

    ASSERT_EQ(checker.TryValidateFgName("xaap/func"), StdReturnType::OK);
}

/// @page FuncGroupChecker_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for TryValidateFgName GENERAL_ERROR(no AR paths in the ProcessDatabase)**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupChecker_UT, TryValidateFgNameGENERALERROR1)
{
    pipc_sa::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{pipc_sa::utils::StringView(utils::PROCESS_DATABASE_NAME)};
    processDatabaseMap.create(0600U);
    checker.Init();

    ASSERT_EQ(checker.TryValidateFgName("xaap/func1"), StdReturnType::GENERAL_ERROR);
}

/// @page FuncGroupChecker_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for TryValidateFgName GENERAL_ERROR(empty string given as parameter)**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupChecker_UT, TryValidateFgNameGENERALERROR2)
{
    pipc_sa::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{pipc_sa::utils::StringView(utils::PROCESS_DATABASE_NAME)};
    processDatabaseMap.create(0600U);
    const ara::core::String& f_funcGroupStateArPath = "xaap/func1";
    const exm::FuncGroupStateId f_funcGroupStateId = exm::FuncGroupStateId::FIRST_VALID_ID;
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray;

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_funcGroupStateArPath.begin(), f_funcGroupStateArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_funcGroupStateId));

    processDatabaseMap->setState(0, prodStruct);
    processDatabaseMap->setState(1, prodStruct);

    checker.Init();

    ASSERT_EQ(checker.TryValidateFgName(""), StdReturnType::GENERAL_ERROR);
}

/// @page FuncGroupChecker_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for TryValidateFgName INVALID_STATE**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupChecker_UT, TryValidateFgNameINVALID_STATE)
{
    pipc_sa::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{pipc_sa::utils::StringView(utils::PROCESS_DATABASE_NAME)};
    processDatabaseMap.create(0600U);
    const ara::core::String& f_funcGroupStateArPath = "xaap/func1";
    const exm::FuncGroupStateId f_funcGroupStateId = exm::FuncGroupStateId::FIRST_VALID_ID;
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray;

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_funcGroupStateArPath.begin(), f_funcGroupStateArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_funcGroupStateId));

    processDatabaseMap->setState(0, prodStruct);
    processDatabaseMap->setState(1, prodStruct);

    checker.Init();

    ASSERT_EQ(checker.TryValidateFgName("xaap/function"), StdReturnType::INVALID_STATE);
}

/// @page FuncGroupChecker_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for TryValidateFGStateForGrp OK**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupChecker_UT, TryValidateFGStateForGrpOK)
{
    pipc_sa::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{pipc_sa::utils::StringView(utils::PROCESS_DATABASE_NAME)};
    processDatabaseMap.create(0600U);
    const ara::core::String& f_funcGroupStateArPath = "xaap/func/state";
    const exm::FuncGroupStateId f_funcGroupStateId = exm::FuncGroupStateId::FIRST_VALID_ID;
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray;

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_funcGroupStateArPath.begin(), f_funcGroupStateArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_funcGroupStateId));

    processDatabaseMap->setState(0, prodStruct);
    processDatabaseMap->setState(1, prodStruct);

    checker.Init();

    ASSERT_EQ(checker.TryValidateFGStateForGrp("xaap/func/state", "xaap/func"), StdReturnType::OK);
}

/// @page FuncGroupChecker_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for TryValidateFgName GENERAL_ERROR(no AR paths in the ProcessDatabase)**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupChecker_UT, TryValidateFGStateForGrpGENERALERROR1)
{
    pipc_sa::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{pipc_sa::utils::StringView(utils::PROCESS_DATABASE_NAME)};
    processDatabaseMap.create(0600U);
    checker.Init();

    ASSERT_EQ(checker.TryValidateFGStateForGrp("xaap/func/state", "xaap/func"), StdReturnType::GENERAL_ERROR);
}

/// @page FuncGroupChecker_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for TryValidateFgName GENERAL_ERROR(function group string empty)**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupChecker_UT, TryValidateFGStateForGrpGENERALERROR2)
{
    pipc_sa::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{pipc_sa::utils::StringView(utils::PROCESS_DATABASE_NAME)};
    processDatabaseMap.create(0600U);
    const ara::core::String& f_funcGroupStateArPath = "xaap/func/state";
    const exm::FuncGroupStateId f_funcGroupStateId = exm::FuncGroupStateId::FIRST_VALID_ID;
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray;

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_funcGroupStateArPath.begin(), f_funcGroupStateArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_funcGroupStateId));

    processDatabaseMap->setState(0, prodStruct);
    processDatabaseMap->setState(1, prodStruct);

    checker.Init();

    ASSERT_EQ(checker.TryValidateFGStateForGrp("xaap/func/state", ""), StdReturnType::GENERAL_ERROR);
}

/// @page FuncGroupChecker_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for TryValidateFgName GENERAL_ERROR(function group state string empty)**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupChecker_UT, TryValidateFGStateForGrpGENERALERROR3)
{
    pipc_sa::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{pipc_sa::utils::StringView(utils::PROCESS_DATABASE_NAME)};
    processDatabaseMap.create(0600U);
    const ara::core::String& f_funcGroupStateArPath = "xaap/func/state";
    const exm::FuncGroupStateId f_funcGroupStateId = exm::FuncGroupStateId::FIRST_VALID_ID;
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray;

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_funcGroupStateArPath.begin(), f_funcGroupStateArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_funcGroupStateId));

    processDatabaseMap->setState(0, prodStruct);
    processDatabaseMap->setState(1, prodStruct);

    checker.Init();

    ASSERT_EQ(checker.TryValidateFGStateForGrp("", "xaap/func"), StdReturnType::GENERAL_ERROR);
}

/// @page FuncGroupChecker_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for TryValidateFGStateForGrp INVALID_STATE**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupChecker_UT, TryValidateFGStateForGrpINVALID_STATE)
{
    pipc_sa::shmem::MappedPtr<exm::psc::ProcessDatabase> processDatabaseMap{pipc_sa::utils::StringView(utils::PROCESS_DATABASE_NAME)};
    processDatabaseMap.create(0600U);
    const ara::core::String& f_funcGroupStateArPath = "xaap/func/state";
    const exm::FuncGroupStateId f_funcGroupStateId = exm::FuncGroupStateId::FIRST_VALID_ID;
    ara::core::Array<char, utils::MAX_LENGTH_OF_PATH + 1U> pathArray;

    exm::psc::ARPathStruct prodStruct;

    std::copy(f_funcGroupStateArPath.begin(), f_funcGroupStateArPath.end(), pathArray.data());

    prodStruct.setArPath(pathArray);
    prodStruct.setID(static_cast<int16_t>(f_funcGroupStateId));

    processDatabaseMap->setState(0, prodStruct);
    processDatabaseMap->setState(1, prodStruct);

    checker.Init();

    ASSERT_EQ(checker.TryValidateFGStateForGrp("xaap/func/state2", "xaap/func"), StdReturnType::INVALID_STATE);
}
} // namespace testing
} // namespace exm
