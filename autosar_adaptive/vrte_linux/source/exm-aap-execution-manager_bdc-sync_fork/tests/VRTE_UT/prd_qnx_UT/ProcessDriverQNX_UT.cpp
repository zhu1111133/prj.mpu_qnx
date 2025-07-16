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

#include "fds/FileDescriptorServer.hpp"
#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IProcessFd.hpp"
#include "mocks/Mock_IFileDescriptor.hpp"
#include "mocks/Mock_IExecInfo.hpp"
#include "mocks/Mock_IExecInstanceStaticDataAccessor.hpp"
#include "mocks/Mock_IResoureGroupStaticDataAccessor.hpp"

#include "mocks/Mock_IProcess.hpp"
#include "mocks/Mock_ISecurityPolicy.hpp"

#include "function_replacement/Process.hpp"
#include "function_replacement/Mutex.hpp"
#include "function_replacement/Unistd.hpp"
#include "function_replacement/RLimit.hpp"
#include "function_replacement/SchedCtl.hpp"

#include "TestMacros.hpp"

#include "TestLogger.hpp"
#include "TestMacros.hpp"
#include "SecurityPolicy.cpp"

#define protected public
#define private public

#include "prd/ProcessDriver.hpp"

#undef private
#undef protected

#include <iostream>

namespace exm
{

namespace prd
{
    class ProcessDriverQNX_Test : public ProcessDriver
    {
    public:
        ProcessDriverQNX_Test(
                rep::ICriticalError& rep,
                fds::IProcessFd& procFd,
                fds::IFileDescriptor& fdGetter,
                IExecInstanceStaticDataAccessor& stat,
                IResourceGroupStaticDataAccessor& resGrpstat)
            : ProcessDriver::ProcessDriver(rep, procFd, fdGetter, stat, resGrpstat )
        {
            // left empty
        }
    };
}



namespace testing
{


/// @brief   Fixture for component testing of the ProcessDriverQNX

/// @page ProcessDriverQNX_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec::  ProcessDriverQNX_UT
///      :id: TS_UT_ProcessDriverQNX
///      :status: accepted
///      :tests: SC_EXM_PRD_QNX
///
///      **Test Scope**
///
///          This unit test case is to verify the functionalities of ProcessDriverQNX_UT class.
///
///      **Test Design**
///
///          Google test with mocked interfaces for ProcessDriverQNX_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: ProcessDriverQNX_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ProcessDriverQNX_UT
class ProcessDriverQNX_UT: public ::testing::Test
{
public:
    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        logger.resetLock();

        ::testing::Mock::VerifyAndClearExpectations(&m_error);
        ::testing::Mock::VerifyAndClearExpectations(&m_procFd);
        ::testing::Mock::VerifyAndClearExpectations(&m_fileDsc);
        ::testing::Mock::VerifyAndClearExpectations(&m_stat);


        EXPECT_CALL(m_procFd, GetProcessFd(::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
                ::testing::Invoke(
                        [](AppInstId, char** const envVarList,uint32_t, fds::CloseFileAction& close_file_action)
                        {
                            envVarList[0] = "envVar";
                            envVarList[1] = nullptr;

                            close_file_action.fds = new FileDesc[fds::MAX_PROCESSES+2U+2U+2U];
                            close_file_action.n_of_fds = 0;

                            return StdReturnType::OK;
                        }));

        EXPECT_CALL(m_procFd, LockServer()).WillRepeatedly(
                ::testing::Return(StdReturnType::OK));
        EXPECT_CALL(m_procFd, ReleaseServer()).WillRepeatedly(
                ::testing::Return(StdReturnType::OK));
        ON_CALL(m_procFd, getServerGuard()).WillByDefault(
                ::testing::ReturnRef(fd_guard));

        // windows size default is 100 ms
        ON_CALL(m_resGrpstat, GetWindowSize()).WillByDefault(
                ::testing::Return(100));

        // default is one resource group
        ON_CALL(m_resGrpstat, GetNumberOfResourceGroups()).WillByDefault(
                ::testing::Return(1));

        ON_CALL(m_resGrpstat, GetResourceGroup(::testing::_, ::testing::_)).WillByDefault(
                ::testing::Invoke(
                        [](uint32_t index, utils::ResourceGroup& rgrp)
                        {
                            // default is min budget 100% and max utilization 100%
                            rgrp.SetResourceBudget(100, 100);

                            rgrp.SetResourceGroupId(ResourceGroupId::MACHINE_RESOURCEGROUP_ID);
                            rgrp.SetResourceGroupName(utils::MACHINE_RESOURCE_GROUP_NAME);
                            return StdReturnType::OK;
                        }));


        EXPECT_CALL(m_fileDsc, GetNewPipe(::testing::_)).WillRepeatedly(
                ::testing::Invoke(&server,
                        static_cast<StdReturnType (fds::FileDescriptorServer::*)(
                                utils::Pipe&)>(
                                        &fds::FileDescriptorServer::GetNewPipe)));

        EXPECT_CALL(m_fileDsc, GetNewPipe(::testing::_, ::testing::_, ::testing::_, ::testing::_))
            .WillRepeatedly(
                ::testing::Invoke(&server,
                        static_cast<StdReturnType (fds::FileDescriptorServer::*)(
                                utils::Pipe&, AppInstId,
                                fds::IFileDescriptor::PipeInheritance,
                                const char*)>(
                                        &fds::FileDescriptorServer::GetNewPipe)));

        EXPECT_CALL (m_error, report(::testing::_)).WillRepeatedly(
            ::testing::Invoke(
                [](const rep::ICriticalError::CriticalError errortype)
                {
                    (void)errortype;
                    DEBUG_ERROR_F("Critical Error", static_cast<uint8_t>(errortype));
                }));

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

    utils::Mutex fd_guard;

    Mock_ICriticalError                     m_error;
    Mock_IProcessFd                         m_procFd;
    Mock_IFileDescriptor                    m_fileDsc;
    Mock_IExecInstanceStaticDataAccessor    m_stat;
    Mock_IResourceGroupStaticDataAccessor   m_resGrpstat;

    Mock_IExecInfo m_iexecinfo;

    Mock_IProcess m_proc;
    Mock_ISecurityPolicy m_secpol;

    fds::FileDescriptorServer server;
    prd::ProcessDriverQNX_Test prd_qnx { m_error, m_procFd, m_fileDsc, m_stat, m_resGrpstat};
};


/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for destructor coverage**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, CallD0Destructor)
{
    prd::ProcessDriver *prd = new prd::ProcessDriver{ m_error, m_procFd, m_fileDsc, m_stat, m_resGrpstat };
    delete prd;
    prd = nullptr;
    delete prd;
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn for invalid AppInstId**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, InvalidAppInstIdSpawnFail)
{
    // invalid AppInstId
    StdReturnType result;
    result = prd_qnx.spawn(AppInstId::INVALID, true);
    ASSERT_EQ(StdReturnType::INVALID_ARGUMENTS, result);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn for failing get_parameters()**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, GetParameterSpawnFail)
{
    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_,::testing::_, ::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    StdReturnType result;
    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_EQ(StdReturnType::GENERAL_ERROR, result);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn for failing get_parameters()**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttributesSpawnFail)
{
    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_,::testing::_,::testing::_))
            .WillRepeatedly(::testing::Return(StdReturnType::GENERAL_ERROR));

    StdReturnType result;
    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_EQ(StdReturnType::GENERAL_ERROR, result);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn for failing process preparation**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnPrepareProcessFail)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};
    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execCwd.TrySetNonEmptyStr("/proc/boot/");
                attributes.execName.TrySetNonEmptyStr("ls");
                attributes.execPath.TrySetNonEmptyStr("/proc/boot/ls");
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                int policy = SCHED_FIFO;
                int priority = sched_get_priority_min(SCHED_FIFO);
                attributes.execInstAttrinfo.set_sched(policy, priority);
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result); // Fails because process was not started

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Spawn Success for non reporting Process**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnSuccessForNonReportingProcess)
{

//tests failing since location of ls is different in the qnx7.1 image
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));

    std::string path = "/bin/ls";
    std::string exename = "ls";
    std::string appcwd = "/bin/";
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));


    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_EQ(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Spawn Success for non reporting Process**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnSuccessForNonReportingProcessWithOneSingleEBADF)
{

    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));

    std::string path = "/bin/ls";
    std::string exename = "ls";
    std::string appcwd = "/bin/";
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));


    StdReturnType result;

    FailPosixSpawnIn(1);
    errno = EBADF;
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_EQ(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn with failing chdir**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnWithWrongChdir)
{

    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));


    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "Not a path #+~|<^^^°!$%&/()=";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_NE(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Spawn Success for reporting Process**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnSuccessForReportingProcess)
{
 //test failing as location of ls is different in qnx 7.1 image
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));
    std::string path = "/bin/ls";
    std::string exename = "ls";
    std::string appcwd = "/bin/";
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_EQ(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}


#if 0

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Spawn fails due to PostSpawnConfigAndContinue**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnPostSpawnConfigAndContinueFails)
{

    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));
    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.SetResourceGroup(static_cast<ResourceGroupId>(1));
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);

    ASSERT_NE(StdReturnType::OK, result);

    usleep(200000);

    // Process has not been started (SIGCONT) yet and is still in HALT mode.
    prd_qnx.PostSpawnConfigAndContinue(AppInstId::FIRST_VALID_ID,ResourceGroupId::MACHINE_RESOURCEGROUP_ID,false);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case for SpawnLogLockFails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnLogLockFails)
{
    EXPECT_CALL(m_error, report(::testing::_))
            .Times(1);
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    logger.LockFails();

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}
#endif

// Problem 469178: if something goes wrong AFTER a succesful posix_spawn(),
// then we may have zombie processes running around.
#if 0 //commenting it out for now as this test times out, will be checked as part of Problem WI
//https://dev.azure.com/bosch-denso-common/VRTE-Adaptive/_workitems/edit/5144
/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case for SpawnLogUnLockFails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnLogUnlockFails)
{

    EXPECT_CALL(m_error, report(::testing::_))
            .Times(1);
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));
    char* path = "/proc/boot/ls";
    char* exename = "ls";
    char* appcwd = "/proc/boot/";
    char* envstr = "env=abc";
    utils::ProcessStaticAttributes attr;
    attr.execPath.TrySetNonEmptyStr(path);
    attr.execName.TrySetNonEmptyStr(exename);
    attr.execCwd.TrySetNonEmptyStr(appcwd);
    attr.argvCount = 1;
    attr.envCount = 1;

    utils::vector<char*, 24U>argvec;

    argvec.try_push_back(path);

    utils::vector<char*, 6U> env;
    env.try_push_back(envstr);

    attr.execArgv = argvec.data();

    attr.execEnvVars = env.data();

    attr.appId = AppInstId::FIRST_VALID_ID;

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_))
        .WillOnce
        (::testing::DoAll
        (::testing::SetArgReferee<4>(attr),
        (::testing::Return(StdReturnType::OK))));


    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    logger.UnlockFails();

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    /*
    pid_t pid = 0;
    ASSERT_EQ(prd_qnx.iexecinfo->getPid(AppInstId::FIRST_VALID_ID, pid), StdReturnType::OK);
    kill(pid, SIGKILL);
    */

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}
#endif

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn for failing LockServer**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnLockServerFails)
{

    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));

    EXPECT_CALL(m_procFd, LockServer()).WillRepeatedly(
            ::testing::Return(StdReturnType::GENERAL_ERROR));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(result, StdReturnType::OK);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_NE(result, StdReturnType::OK);

    prd_qnx.cancel();
    prd_qnx.join();
}



#if 0

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn for failing ReleaseServer**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnReleaseServerFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));

    EXPECT_CALL(m_procFd, ReleaseServer()).WillRepeatedly(
            ::testing::Return(StdReturnType::GENERAL_ERROR));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(result, StdReturnType::OK);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_NE(result, StdReturnType::OK);

    prd_qnx.cancel();
    prd_qnx.join();
}

#endif

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn for failing GetProcessFd**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnGetProcessFdFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));

    EXPECT_CALL(m_procFd, GetProcessFd(::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::GENERAL_ERROR));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(result, StdReturnType::OK);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_NE(result, StdReturnType::OK);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn with non-existing secpol**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnWithSecPolButNoTranslationInterfaceAvailable)
{

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_qnx_secpol_type("NonExistentSecPol");
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, nullptr);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_NE(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn with secpol where translation interface fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnWithSecPolButNoTranslationInterfaceFails)
{

    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::GENERAL_ERROR));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_qnx_secpol_type("NonExistentSecPol");
                return StdReturnType::OK;
            }));


    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_NE(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}


#include <secpol/secpol.h>
#if 0 //tests failing due to missing secpol in qnx7.1 imagw
/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case to check spawn with secpol successfully**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnWithSecPolSuccess)
{
    //
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
           ::testing::Invoke([](utils::IMutex& guard, const char* secpolname, uint32_t& type_id)
           {
               LOCK(guard, "error while locking", StdReturnType::FATAL_ERROR);

                //open the security policy file if available
                secpol_file_t* secpolFileHandler = secpol_open(NULL, 0);
                if( nullptr == secpolFileHandler )
                {
                    printf("failed to find secpol\n");
                    return StdReturnType::FATAL_ERROR;
                }

                type_id = secpol_get_type_id( secpolFileHandler, secpolname );
                if( SECPOL_INVALID_TYPE == type_id )
                {
                    printf("failed to find policy typename: '%s'\n", secpolname );
                    return StdReturnType::FATAL_ERROR;
                }

                if( nullptr != secpolFileHandler )

                {
                    secpol_close(secpolFileHandler);
                }

                printf("succeeded to find policy typename: '%s'\n", secpolname );

                return StdReturnType::OK;
            }));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_qnx_secpol_type("SecPolA_t");
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
    ASSERT_EQ(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}
#endif

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn with secpol security attributes when setting type id fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnWithSecPolSetTypeIdFails)
{

   EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
           ::testing::Invoke([](utils::IMutex& guard, const char* secpolname, uint32_t& type_id)
           {
               LOCK(guard, "error while locking", StdReturnType::FATAL_ERROR);

               //open the security policy file if available
               secpol_file_t* secpolFileHandler = secpol_open(NULL, 0);
               if( nullptr == secpolFileHandler )
               {
                   printf("failed to find secpol\n");
                   return StdReturnType::FATAL_ERROR;
               }

               type_id = secpol_get_type_id( secpolFileHandler, secpolname );
               if( SECPOL_INVALID_TYPE == type_id )
               {
                   printf("failed to find policy typename: '%s'\n", secpolname );
                   return StdReturnType::FATAL_ERROR;
               }

               if( nullptr != secpolFileHandler )
               {
                   secpol_close(secpolFileHandler);
               }
               return StdReturnType::OK;
           }));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                attributes.execInstAttrinfo.set_qnx_secpol_type("SecPolA_t");
                return StdReturnType::OK;
            }));

   StdReturnType result;

   FailPosixSpawnattrSettypeidIn(1);
   result = prd_qnx.start(&m_proc, &m_secpol);
   ASSERT_EQ(StdReturnType::OK, result);

   result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, false);
   ASSERT_NE(StdReturnType::OK, result);

   usleep(200000);

   prd_qnx.cancel();
   prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn when Getxflags fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttrGetxflagsFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));

    StdReturnType result;

    // Getxflags fails
    FailPosixSpawnattrGetxflagsIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn when Setxflags fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttrSetxflagsFails)
{

    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));
    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));

    StdReturnType result;

    // Setxflags fails
    FailPosixSpawnattrSetxflagsIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn when Setrunmask fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttrSetrunmaskFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));
    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));

    StdReturnType result;

    // Setrunmask fails
    FailPosixSpawnattrSetrunmaskIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);
    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn when Setcred fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttrSetcredFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));
    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));

    StdReturnType result;

    // setcred fails
    FailPosixSpawnattrSetcredIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check spawn when init fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttrInitFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));
    StdReturnType result;

    // init fails
    FailPosixSpawnattrInitIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check spawn when Setschedparam fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttrSetschedparamFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));

    StdReturnType result;

    // set scheduling parameters fails
    FailPosixSpawnattrSetschedparamIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check spawn when Setschedpolicy fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttrSetschedpolicyFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));

    StdReturnType result;

    // set sched policy fails
    FailPosixSpawnattrSetschedpolicyIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check spawn when Setpgroup fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttrSetpgroupFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));
    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));

    StdReturnType result;

    // set pgroug fails
    FailPosixSpawnattrSetpgroupIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check spawn when Getflags fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttrGetflagsFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));
    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));

    StdReturnType result;

    // getflags fails
    FailPosixSpawnattrGetxflagsIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check spawn when Setflags fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttrSetflagsFails)
{

    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));

    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));

    StdReturnType result;

    // Set flags fails
    FailPosixSpawnattrSetxflagsIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check spawn with invalid ExecInfo**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, AtomicallySpawnFailsInvalidExecInfo)
{
    // fails because iexecinfo is nullptr
    prd::spawn_param params;
    posix_spawnattr_t attr;
    posix_spawn_file_actions_t fa;
    prd_qnx.iexecinfo = nullptr;
    StdReturnType result = prd_qnx.AtomicallySpawnProcess(params, attr, fa);
    ASSERT_EQ(result, StdReturnType::FATAL_ERROR);
}


#if 0

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check atomic spawn fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, AtomicallySpawnFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));
    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));

    StdReturnType result;

    // posix_spawn() fails
    FailPosixSpawnIn(1);
    errno = EBADE; // we want to be sure, that this is not EBADF (Bad file descriptor)
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}


#endif

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check atomic spawn fails when adding close file action.**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, AtomicallySpawnFailsWhenAddingCloseFileActions)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));
    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));
    EXPECT_CALL(m_procFd, GetProcessFd(::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Invoke(
                [](AppInstId, char** const envVarList,uint32_t, fds::CloseFileAction& close_file_action)
                {
                    envVarList[0] = "envVar";
                    envVarList[1] = nullptr;

                    close_file_action.fds = new FileDesc[fds::MAX_PROCESSES+2U+2U+2U];
                    close_file_action.n_of_fds = 1;

                    return StdReturnType::OK;
                }));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    FailPosixSpawnFileActionsAddCloseIn(1);
    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Spawn fails when ExecInfo mutex locking fails.**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SpawnFailsWhenExecInfoMutexLockingFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));
    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));

    StdReturnType result;

    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    FailLockingIn(1);
    EXPECT_NE(StdReturnType::OK, prd_qnx.execinfo.getMutex().Lock());

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

#if 0

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: check spawn when posix_spawn_file_actions_destroy fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, PosixSpawnFileActionsFail)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));
    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));

    StdReturnType result;

    // posix_spawn_file_actions_destroy() fails
    FailPosixSpawnFileActionsDestroyIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

#endif

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case for PosixSpawnFileActionsInit**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, PosixSpawnFileActionsInit)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
           ::testing::Return(StdReturnType::OK));
    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));
    StdReturnType result;
    // posix_spawn_file_actions_init() fails
    FailPosixSpawnFileActionsInitIn(1);
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_NE(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}

#if 0//test failing in qnx 7.1 image: to be looked into if it has a link to missing test data
/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case to check successful spawn with failing lock**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SuccessWithLockFailBeforeHandleFileAndSpawn)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
           ::testing::Return(StdReturnType::OK));
    std::string path = "/bin/ls";
    std::string exename = "ls";
    std::string appcwd = "/bin/";
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));

    StdReturnType result;
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    // This number may need to be changed if the source code has changed.
    // At this point of time, a total of 37 lock will be made thread local
    // before the interesting lock happens. Many of these locks happen in
    // gtest etc. so this number is also dependent on external libraries
    // The 38th lock is the lock before HandleFileAndSpawn()
    FailLockingInThreadLocal(39);
    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_EQ(StdReturnType::OK, result);

    usleep(200000);

    prd_qnx.cancel();
    prd_qnx.join();
}
#endif

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check spawn when the state reporter fails. A state reporter fail is provoked in this test by an lock fail**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, StateReporterFails)
{
    // Story 448384: fix with a mutex mock
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Fail resetPid**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, FailResetPid)
{
        // Story 448384: fix
        // Story 448384: replace by a mock!!!
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Terminate**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, Terminate)
{
    StdReturnType result;
    result = prd_qnx.terminate(AppInstId::INVALID, true);
    ASSERT_EQ(result, StdReturnType::INVALID_ARGUMENTS);

    result = prd_qnx.terminateForced(AppInstId::INVALID, true);
    ASSERT_EQ(result, StdReturnType::INVALID_ARGUMENTS);
}
#if 0 //tests failing on qnx 7.1 with seg fault: because of users and group data currently not present in qnx image
/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for successful call to ScopedSetGroups**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, ScopedSetGroups_setgroupsPasses)
{
    prd::spawn_param spawn_parameters;
    constexpr uint32_t MAX_GRP = 1;
    gid_t glist[MAX_GRP] = {0};
    spawn_parameters.instattr.set_credentials(0,0,MAX_GRP,glist);
    const char* exename = "name";
    spawn_parameters.execArgv[0] = const_cast<char*>(exename);
    prd_qnx.exm_credentials.setCredentials(0,0,MAX_GRP,glist);

    EXPECT_CALL(m_error, report(::testing::Eq(rep::ICriticalError::CriticalError::POSIX_ERROR)))
            .Times(0);

    StdReturnType retVal = prd_qnx.ScopedSetGroups(spawn_parameters, [&]
            {
                return StdReturnType::OK;
            }
        );

    ASSERT_EQ(StdReturnType::OK, retVal);
}
/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for call to ScopedSetGroups correctly handling failure to set groups**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, ScopedSetGroups_setgroupsFails)
{
    prd::spawn_param spawn_parameters;
    constexpr uint32_t MAX_GRP = 1;
    gid_t glist[MAX_GRP] = {0};
    spawn_parameters.instattr.set_credentials(0,0,MAX_GRP,glist);
    const char* exename = "name";
    spawn_parameters.execArgv[0] = const_cast<char*>(exename);
    prd_qnx.exm_credentials.setCredentials(0,0,MAX_GRP,glist);

    EXPECT_CALL(m_error, report(::testing::Eq(rep::ICriticalError::CriticalError::POSIX_ERROR)))
            .Times(0);

    FailSetGroupsIn(1);
    StdReturnType retVal = prd_qnx.ScopedSetGroups(spawn_parameters, [&]
            {
                return StdReturnType::OK;
            }
        );

    ASSERT_NE(StdReturnType::OK, retVal);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for call to ScopedSetGroups correctly handling failure to set groups on second set**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, ScopedSetGroups_secondSetgroupsFails)
{
    prd::spawn_param spawn_parameters;
    constexpr uint32_t MAX_GRP = 1;
    gid_t glist[MAX_GRP] = {0};
    FailSetGroupsIn(2);
    spawn_parameters.instattr.set_credentials(0,0,MAX_GRP,glist);
    const char* exename = "name";
    spawn_parameters.execArgv[0] = const_cast<char*>(exename);
    prd_qnx.exm_credentials.setCredentials(0,0,MAX_GRP,glist);

    EXPECT_CALL(m_error, report(::testing::Eq(rep::ICriticalError::CriticalError::POSIX_ERROR)))
            .Times(1);

    StdReturnType retVal = prd_qnx.ScopedSetGroups(spawn_parameters, [&]
            {
                return StdReturnType::OK;
            }
        );

    ASSERT_NE(StdReturnType::OK, retVal);
}
#endif

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case for ScopedSetProcessLimits_GetExMProcessLimitsFails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, ScopedSetProcessLimits_GetExMProcessLimitsFails)
{
    utils::ProcessLimits plimits;

    utils::ProcessLimit plimitAs(utils::ProcessLimit::LimitType::ADDRESSSPACE,22222222U);

    ASSERT_EQ(plimits.PushLimit(plimitAs),StdReturnType::OK);

    FailGetRlimitIn(1);
    StdReturnType retVal = prd_qnx.ScopedSetProcessLimits(plimits, [&]
            {
                return StdReturnType::OK;
            }
        );

    ASSERT_NE(StdReturnType::OK, retVal);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case for ScopedSetProcessLimits_SetProcessLimitsFails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, ScopedSetProcessLimits_SetProcessLimitsFails)
{
    utils::ProcessLimits plimits;

    utils::ProcessLimit plimitAs(utils::ProcessLimit::LimitType::ADDRESSSPACE,22222222U);

    ASSERT_EQ(plimits.PushLimit(plimitAs),StdReturnType::OK);

    FailSetRlimitIn(1);
    StdReturnType retVal = prd_qnx.ScopedSetProcessLimits(plimits, [&]
            {
                return StdReturnType::OK;
            }
        );

    ASSERT_NE(StdReturnType::OK, retVal);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case for ScopedSetProcessLimits_SetExMProcessLimitsFails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, ScopedSetProcessLimits_SetExMProcessLimitsFails)
{
    utils::ProcessLimits plimits;

    utils::ProcessLimit plimitAs(utils::ProcessLimit::LimitType::ADDRESSSPACE,22222222U);

    ASSERT_EQ(plimits.PushLimit(plimitAs),StdReturnType::OK);

    FailSetRlimitIn(2);
    StdReturnType retVal = prd_qnx.ScopedSetProcessLimits(plimits, [&]
            {
                return StdReturnType::OK;
            }
        );

    ASSERT_NE(StdReturnType::OK, retVal);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case for initAllResourceGroups**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, initAllResourceGroups)
{
        // default is one resource group
        ON_CALL(m_resGrpstat, GetNumberOfResourceGroups()).WillByDefault(
                ::testing::Return(3));

        ON_CALL(m_resGrpstat, GetResourceGroup(0, ::testing::_)).WillByDefault(
                ::testing::Invoke(
                        [](uint32_t index, utils::ResourceGroup& rgrp)
                        {
                                // default is min budget 100% and max utilization 100%
                                rgrp.SetResourceBudget(100, 100);

                                rgrp.SetResourceGroupId(ResourceGroupId::MACHINE_RESOURCEGROUP_ID);
                                rgrp.SetResourceGroupName(utils::MACHINE_RESOURCE_GROUP_NAME);
                                return StdReturnType::OK;
                        }));

        ON_CALL(m_resGrpstat, GetResourceGroup(1, ::testing::_)).WillByDefault(
                ::testing::Invoke(
                        [](uint32_t index, utils::ResourceGroup& rgrp)
                        {
                                // default is min budget 1% and max utilization 1%
                                rgrp.SetResourceBudget(1, 1);

                                rgrp.SetResourceGroupId(static_cast<ResourceGroupId>(1));
                                rgrp.SetResourceGroupName("ResourceGroup00");
                                return StdReturnType::OK;
                        }));

        ON_CALL(m_resGrpstat, GetResourceGroup(2, ::testing::_)).WillByDefault(
                ::testing::Invoke(
                        [](uint32_t index, utils::ResourceGroup& rgrp)
                        {
                                // default is min budget 1% and max utilization 1%
                                rgrp.SetResourceBudget(1, 1);

                                rgrp.SetResourceGroupId(static_cast<ResourceGroupId>(2));
                                rgrp.SetResourceGroupName("ResourceGroup10");
                                return StdReturnType::OK;
                        }));

    ASSERT_OK(prd_qnx.initResourceGroupOsService());

    ASSERT_OK(prd_qnx.initAllResourceGroups());

    // Init in case group already exists
    ASSERT_OK(prd_qnx.initAllResourceGroups());
}


/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case for initAllResourceGroupsModifyResourceGroupFails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, initAllResourceGroupsModifyResourceGroupFails)
{
        // default is one resource group
        ON_CALL(m_resGrpstat, GetNumberOfResourceGroups()).WillByDefault(
                ::testing::Return(3));

        ON_CALL(m_resGrpstat, GetResourceGroup(0, ::testing::_)).WillByDefault(
                ::testing::Invoke(
                        [](uint32_t index, utils::ResourceGroup& rgrp)
                        {
                                // default is min budget 100% and max utilization 100%
                                rgrp.SetResourceBudget(100, 100);

                                rgrp.SetResourceGroupId(ResourceGroupId::MACHINE_RESOURCEGROUP_ID);
                                rgrp.SetResourceGroupName(utils::MACHINE_RESOURCE_GROUP_NAME);
                                return StdReturnType::OK;
                        }));

        ON_CALL(m_resGrpstat, GetResourceGroup(1, ::testing::_)).WillByDefault(
                ::testing::Invoke(
                        [](uint32_t index, utils::ResourceGroup& rgrp)
                        {
                                // default is min budget 1% and max utilization 1%
                                rgrp.SetResourceBudget(1, 1);

                                rgrp.SetResourceGroupId(static_cast<ResourceGroupId>(1));
                                rgrp.SetResourceGroupName("ResourceGroup01");
                                return StdReturnType::OK;
                        }));

        ON_CALL(m_resGrpstat, GetResourceGroup(2, ::testing::_)).WillByDefault(
                ::testing::Invoke(
                        [](uint32_t index, utils::ResourceGroup& rgrp)
                        {
                                // default is min budget 1% and max utilization 1%
                                rgrp.SetResourceBudget(1, 1);

                                rgrp.SetResourceGroupId(static_cast<ResourceGroupId>(2));
                                rgrp.SetResourceGroupName("ResourceGroup11");
                                return StdReturnType::OK;
                        }));

    ASSERT_OK(prd_qnx.initResourceGroupOsService());

    ASSERT_OK(prd_qnx.initAllResourceGroups());

    FailSchedCtl(1);

    // Init in case group already exists
    ASSERT_ERR(prd_qnx.initAllResourceGroups());
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case for initAllResourceGroupsCreateResourceGroupFails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, initAllResourceGroupsCreateResourceGroupFails)
{
        // default is one resource group
        ON_CALL(m_resGrpstat, GetNumberOfResourceGroups()).WillByDefault(
                ::testing::Return(3));

        ON_CALL(m_resGrpstat, GetResourceGroup(0, ::testing::_)).WillByDefault(
                ::testing::Invoke(
                        [](uint32_t index, utils::ResourceGroup& rgrp)
                        {
                                // default is min budget 100% and max utilization 100%
                                rgrp.SetResourceBudget(100, 100);

                                rgrp.SetResourceGroupId(ResourceGroupId::MACHINE_RESOURCEGROUP_ID);
                                rgrp.SetResourceGroupName(utils::MACHINE_RESOURCE_GROUP_NAME);
                                return StdReturnType::OK;
                        }));

        ON_CALL(m_resGrpstat, GetResourceGroup(1, ::testing::_)).WillByDefault(
                ::testing::Invoke(
                        [](uint32_t index, utils::ResourceGroup& rgrp)
                        {
                                // default is min budget 1% and max utilization 1%
                                rgrp.SetResourceBudget(1, 1);

                                rgrp.SetResourceGroupId(static_cast<ResourceGroupId>(1));
                                rgrp.SetResourceGroupName("ResourceGroup02");
                                return StdReturnType::OK;
                        }));

        ON_CALL(m_resGrpstat, GetResourceGroup(2, ::testing::_)).WillByDefault(
                ::testing::Invoke(
                        [](uint32_t index, utils::ResourceGroup& rgrp)
                        {
                                // default is min budget 1% and max utilization 1%
                                rgrp.SetResourceBudget(1, 1);

                                rgrp.SetResourceGroupId(static_cast<ResourceGroupId>(2));
                                rgrp.SetResourceGroupName("ResourceGroup12");
                                return StdReturnType::OK;
                        }));

    ASSERT_OK(prd_qnx.initResourceGroupOsService());

    FailSchedCtl(1);

    ASSERT_ERR(prd_qnx.initAllResourceGroups());
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test case for initResourceGroupOsServiceFails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, initResourceGroupOsServiceFails)
{
        // default is one resource group
        ON_CALL(m_resGrpstat, GetNumberOfResourceGroups()).WillByDefault(
                ::testing::Return(3));

        ON_CALL(m_resGrpstat, GetResourceGroup(0, ::testing::_)).WillByDefault(
                ::testing::Invoke(
                        [](uint32_t index, utils::ResourceGroup& rgrp)
                        {
                                // default is min budget 100% and max utilization 100%
                                rgrp.SetResourceBudget(100, 100);

                                rgrp.SetResourceGroupId(ResourceGroupId::MACHINE_RESOURCEGROUP_ID);
                                rgrp.SetResourceGroupName(utils::MACHINE_RESOURCE_GROUP_NAME);
                                return StdReturnType::OK;
                        }));

        ON_CALL(m_resGrpstat, GetResourceGroup(1, ::testing::_)).WillByDefault(
                ::testing::Invoke(
                        [](uint32_t index, utils::ResourceGroup& rgrp)
                        {
                                // default is min budget 1% and max utilization 1%
                                rgrp.SetResourceBudget(1, 1);

                                rgrp.SetResourceGroupId(static_cast<ResourceGroupId>(1));
                                rgrp.SetResourceGroupName("ResourceGroup03");
                                return StdReturnType::OK;
                        }));

        ON_CALL(m_resGrpstat, GetResourceGroup(2, ::testing::_)).WillByDefault(
                ::testing::Invoke(
                        [](uint32_t index, utils::ResourceGroup& rgrp)
                        {
                                // default is min budget 1% and max utilization 1%
                                rgrp.SetResourceBudget(1, 1);

                                rgrp.SetResourceGroupId(static_cast<ResourceGroupId>(2));
                                rgrp.SetResourceGroupName("ResourceGroup13");
                                return StdReturnType::OK;
                        }));

    FailSchedCtl(1);

    ASSERT_ERR(prd_qnx.initResourceGroupOsService());
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: to check set_spawn_attributes_security fails while PosixSpawnattrSetxflags fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttributesSsecurity_posix_spawnattr_setxflags)
{
    posix_spawnattr_t spawn_attributes;
    utils::ExecInstanceAttr inst_attributes;

    int ret = posix_spawnattr_init(&spawn_attributes);
    ASSERT_EQ(ret, EOK);

    FailPosixSpawnattrSetxflagsIn(1);
    ASSERT_EQ(prd_qnx.set_spawn_attributes_security(spawn_attributes, inst_attributes), StdReturnType::FATAL_ERROR);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: to check set_spawn_attributes_security fails while PosixSpawnattrGetxflags fails**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, SetSpawnAttributesSsecurity_posix_spawnattr_getxflags)
{
    posix_spawnattr_t spawn_attributes;
    utils::ExecInstanceAttr inst_attributes;

    int ret = posix_spawnattr_init(&spawn_attributes);
    ASSERT_EQ(ret, EOK);

    FailPosixSpawnattrGetxflagsIn(1);
    ASSERT_EQ(prd_qnx.set_spawn_attributes_security(spawn_attributes, inst_attributes), StdReturnType::FATAL_ERROR);
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: to cover failure of getcwd while creating object**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, ProcessDriver_getcwd)
{
    Mock_ICriticalError                     m_error;
    Mock_IProcessFd                         m_procFd;
    Mock_IFileDescriptor                    m_fileDsc;
    Mock_IExecInstanceStaticDataAccessor    m_stat;
    Mock_IResourceGroupStaticDataAccessor   m_resGrpstat;

    FailGetcwdIn(1);
    prd::ProcessDriverQNX_Test::ProcessDriver test_obj{m_error, m_procFd, m_fileDsc, m_stat, m_resGrpstat};
    ASSERT_STREQ(test_obj.exm_dir, "");
}

#if 0

//test fails as location of ls is different on qnx 7.1
/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test check AtomicallySpawnProcess fails while restoring exm current working directory**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, AtomicallySpawnProcessChdirFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));
    std::string path = "/bin/ls";
    std::string exename = "ls";
    std::string appcwd = "/bin/";
    const char* argv_test[] = {"/bin/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));

    StdReturnType result;
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    FailChdirIn(2);
    result = prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true);
    ASSERT_EQ(StdReturnType::GENERAL_ERROR, result);

    usleep(200000);

    prd_qnx.cancel();
    // TODO: At the moment there is no way to kill the spawned process, because we do not know its pid. The QNX image does not provide the necessary tools for getting it.
    //prd_qnx.join();
}

/// @page ProcessDriverQNX_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test check AtomicallySpawnProcess fails while setting the pid**
///
/// @endverbatim
/// @}
TEST_F(ProcessDriverQNX_UT, AtomicallySpawnProcessSetPidUnsafeFails)
{
    EXPECT_CALL(m_secpol, getQNXSecpol(::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::OK));
    std::string path = "/proc/boot/ls";
    std::string exename = "ls";
    std::string appcwd = "/proc/boot/";
    const char* argv_test[] = {"/proc/boot/ls"};
    const char* env_test[] = {"env=abc"};

    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillOnce(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execName.TrySetNonEmptyStr(exename.c_str());
                attributes.execPath.TrySetNonEmptyStr(path.c_str());
                attributes.execCwd.TrySetNonEmptyStr(appcwd.c_str());
                attributes.argvCount = 1;
                attributes.envCount = 1;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                attributes.appId = AppInstId::FIRST_VALID_ID;
                return StdReturnType::OK;
            }));

    // Mock execinfo
    utils::Mutex dummy;
    prd_qnx.iexecinfo=&m_iexecinfo;
    EXPECT_CALL(m_iexecinfo, getMutex()).WillRepeatedly(
            ::testing::ReturnRef(dummy));
    EXPECT_CALL(m_iexecinfo, setPidUnsafe(::testing::_, ::testing::_)).WillRepeatedly(
            ::testing::Return(StdReturnType::GENERAL_ERROR));

    StdReturnType result;
    result = prd_qnx.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    ASSERT_EQ(prd_qnx.spawn(AppInstId::FIRST_VALID_ID, true), StdReturnType::FATAL_ERROR);

    usleep(200000);

    prd_qnx.cancel();
    // TODO: At the moment there is no way to kill the spawned process, because we do not know its pid. The QNX image does not provide the necessary tools for getting it.
    //prd_qnx.join();
}
#endif
}   // testing
}   // exm
