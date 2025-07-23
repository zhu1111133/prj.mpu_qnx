//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file
 *  \brief
 *  \copyright Robert Bosch GmbH  2019
 *  \author
 *  \version
 *  \remarks   to be changed by user: no <BR>
 *             platform dependent:    no
 */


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
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of ExecInfo_UT class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for ExecInfo_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: ExecInfo_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ExecInfo_UT
class ExecInfo_UT: public ::testing::Test
{
public:

    ExecInfo_UT()
    {
    }

    virtual ~ExecInfo_UT()
    {
    }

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


    prd::ExecInfo*  execInfo;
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
        ASSERT_OK(execInfo->setPidUnsafe(
            app_inst_id::FromId(static_cast<int32_t>(i)), static_cast<pid_t>(i + 1)));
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
        ASSERT_OK(execInfo->setPidUnsafe(
            app_inst_id::FromId(static_cast<int32_t>(i + 1)), static_cast<pid_t>(i + 1)));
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

}   // testing
}   // exm
