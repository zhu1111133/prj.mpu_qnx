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
/// @file      ExecInfo_UT.cpp
/// @brief     Unit tests for the ExecInfo class
/// @author    Denis Gurita
//====================================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#define protected public
#define private public

#include "prd_base/ExecInfo.hpp"
#include "function_replacement/Mutex.hpp"

namespace exm
{

namespace testing
{

/// @brief   Fixture for unit testing of ExecInfo

/// @page ExecInfo_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  ExecInfo_UT
///      :id: TS_UT_ExecInfo
///      :status: accepted
///      :tests: SC_EXM_PRD_BASE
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
///         This unit test case is to verify the functionalities of ExecInfo_UT class.
///
///      **Test Design**
///
///         Google test with mocked interfaces for ExecInfo_UT class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                               | TestCase                                                        |
///         +=====================+==============+=====================================+=================================================================+
///         | appId               | Valid        | [INT16_MIN <= 0 <= INT16_MAX]       | | INT16_MIN: `setPidUnsafe_BoundaryMIN`_                        |
///         |                     |              |                                     | | 0: `setPidUnsafe_appIdInvalid`_                               |
///         |                     |              |                                     | | INT16_MAX: `setPidUnsafe_BoundaryMAX`_                        |
///         +---------------------+--------------+-------------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: ExecInfo_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ExecInfo_UT
class ExecInfo_UT : public ::testing::Test
{
public:
    ExecInfo_UT() {}

    virtual ~ExecInfo_UT() {}

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        execInfo = new prd::ExecInfo();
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
        delete execInfo;
    }

    prd::ExecInfo* execInfo;
};

/// @page ExecInfo_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to getMutex.**
///
/// @endverbatim
/// @}
TEST_F(ExecInfo_UT, getMutex)
{
    utils::Mutex& rm = execInfo->getMutex();
    ASSERT_EQ(&execInfo->mutex, &rm);
}

/// @page ExecInfo_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: getAppId function LOCK fails.**
///
/// @endverbatim
/// @}
TEST_F(ExecInfo_UT, getAppId_LOCKFails)
{
    pid_t pid = 0;

    FailLockingIn(1);

    AppInstId rv = execInfo->getAppId(pid);
    ASSERT_EQ(rv, AppInstId::INVALID);
}

/// @page ExecInfo_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail getAppId when pid does not exist, but lots of others do.**
///
/// @endverbatim
/// @}
TEST_F(ExecInfo_UT, FailGetAppIdWhenPidDoesNotExistButLotsOfOthersDo)
{
    pid_t pid = 0;

    // We want to exhaust all the slots here, but never insert anything with a
    // pid with the value 0.
    for (uint32_t i = 0U; i < prd::MAX_PROCESSES; i++)
    {
        ASSERT_OK(execInfo->setPidUnsafe(app_inst_id::FromId(static_cast<int32_t>(i)), static_cast<pid_t>(i + 1)));
    }

    AppInstId rv = execInfo->getAppId(pid);
    EXPECT_EQ(rv, AppInstId::INVALID);
}

/// @page ExecInfo_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail setPidUnsafe on resource exhaustion.**
///
/// @endverbatim
/// @}
TEST_F(ExecInfo_UT, FailSetPidUnsafeOnResourceExhaustion)
{
    for (uint32_t i = 0U; i < prd::MAX_PROCESSES; i++)
    {
        ASSERT_OK(execInfo->setPidUnsafe(app_inst_id::FromId(static_cast<int32_t>(i + 1)), static_cast<pid_t>(i + 1)));
    }
    EXPECT_ERR(execInfo->setPidUnsafe(app_inst_id::FromId(0), 0));
}

/// @page ExecInfo_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Successful call to PidPrv::getPid.**
///
/// @endverbatim
/// @}
TEST_F(ExecInfo_UT, PidPrvGetPidWorks)
{
    pid_t pid = 0;

    prd::ExecInfo::PidPrv pidPrv;
    pidPrv.isValid = false;
    pidPrv.appid = AppInstId::INVALID;

    EXPECT_ERR(pidPrv.getPidPrv(pid));
    pidPrv.isValid = true;
    EXPECT_ERR(pidPrv.getPidPrv(pid));
    pidPrv.appid = AppInstId::FIRST_VALID_ID;
    EXPECT_OK(pidPrv.getPidPrv(pid));
    pidPrv.isValid = false;
    EXPECT_ERR(pidPrv.getPidPrv(pid));
}

/// @page ExecInfo_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: getPid function fails due to appId being invalid**
///
/// @endverbatim
/// @}
TEST_F(ExecInfo_UT, getPid_appIdInvalid)
{
    AppInstId appId = AppInstId::INVALID;
    pid_t pid = 0;

    StdReturnType rv = execInfo->getPid(appId, pid);
    ASSERT_EQ(rv, StdReturnType::INVALID_ARGUMENTS);
}

/// @page ExecInfo_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: getPid function LOCK fails**
///
/// @endverbatim
/// @}
TEST_F(ExecInfo_UT, getPid_LOCKFails)
{
    AppInstId appId = AppInstId::FIRST_VALID_ID;
    pid_t pid = 0;

    FailLockingIn(1);

    StdReturnType rv = execInfo->getPid(appId, pid);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page ExecInfo_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: getPid function fails due to failed call to appContainer.Get**
///
/// @endverbatim
/// @}
TEST_F(ExecInfo_UT, getPid_appContainerGetFails)
{
    AppInstId appId = AppInstId::FIRST_VALID_ID;
    pid_t pid = 0;

    FailLockingIn(2);

    StdReturnType rv = execInfo->getPid(appId, pid);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page ExecInfo_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: ggetPid function fails due to pidprv being nullptr**
///
/// @endverbatim
/// @}
TEST_F(ExecInfo_UT, getPid_pidprvNullptr)
{
    AppInstId appId = AppInstId::FIRST_VALID_ID;
    pid_t pid = 0;

    execInfo->appContainer.next_free_instance = 0;

    StdReturnType rv = execInfo->getPid(appId, pid);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page ExecInfo_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: setPidUnsafe function fails due to appId being invalid**
///
/// @endverbatim
/// @}
TEST_F(ExecInfo_UT, setPidUnsafe_appIdInvalid)
{
    AppInstId appId = AppInstId::INVALID;
    pid_t pid = 0;

    StdReturnType rv = execInfo->setPidUnsafe(appId, pid);
    ASSERT_EQ(rv, StdReturnType::INVALID_ARGUMENTS);
}

/// @page ExecInfo_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for setPidUnsafe with MAX value**
///
/// @endverbatim
/// @}
TEST_F(ExecInfo_UT, setPidUnsafe_BoundaryMAX)
{
    AppInstId appId = static_cast<AppInstId>(INT16_MAX);
    pid_t pid = 0;

    ASSERT_OK(execInfo->setPidUnsafe(appId, pid));
}

/// @page ExecInfo_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Boundary test for setPidUnsafe with MIN value**
///
/// @endverbatim
/// @}
TEST_F(ExecInfo_UT, setPidUnsafe_BoundaryMIN)
{
    AppInstId appId = static_cast<AppInstId>(INT16_MIN);
    pid_t pid = 0;

    ASSERT_OK(execInfo->setPidUnsafe(appId, pid));
}

/// @page ExecInfo_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: setPidUnsafe function fails due to appContainer.GetOrCreate**
///
/// @endverbatim
/// @}
TEST_F(ExecInfo_UT, setPidUnsafe_appContainerGetOrCreateFails)
{
    AppInstId appId = AppInstId::FIRST_VALID_ID;
    pid_t pid = 0;

    FailLockingIn(1);

    StdReturnType rv = execInfo->setPidUnsafe(appId, pid);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page ExecInfo_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: resetPid function fails due to appId being invalid**
///
/// @endverbatim
/// @}
TEST_F(ExecInfo_UT, resetPid_appIdInvalid)
{
    AppInstId appId = AppInstId::INVALID;

    StdReturnType rv = execInfo->resetPid(appId);
    ASSERT_EQ(rv, StdReturnType::INVALID_ARGUMENTS);
}

/// @page ExecInfo_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: resetPid function LOCK fails**
///
/// @endverbatim
/// @}
TEST_F(ExecInfo_UT, resetPid_LOCKFails)
{
    AppInstId appId = AppInstId::FIRST_VALID_ID;

    FailLockingIn(1);

    StdReturnType rv = execInfo->resetPid(appId);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page ExecInfo_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: resetPid function fails due to appContainer.Get**
///
/// @endverbatim
/// @}
TEST_F(ExecInfo_UT, resetPid_appContainerGetFails)
{
    AppInstId appId = AppInstId::FIRST_VALID_ID;

    FailLockingIn(2);

    StdReturnType rv = execInfo->resetPid(appId);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page ExecInfo_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: gresetPid function fails due to pidprv being nullptr**
///
/// @endverbatim
/// @}
TEST_F(ExecInfo_UT, resetPid_pidprvNullptr)
{
    AppInstId appId = AppInstId::FIRST_VALID_ID;

    execInfo->appContainer.next_free_instance = 0;

    StdReturnType rv = execInfo->resetPid(appId);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

} // namespace testing
} // namespace exm
