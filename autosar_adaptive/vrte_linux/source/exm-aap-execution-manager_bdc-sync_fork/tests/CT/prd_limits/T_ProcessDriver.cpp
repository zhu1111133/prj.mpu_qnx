//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      T_ProcessLimitDriver.cpp
 *  \brief
 *  \copyright DENSO Corporation 2022
 *  \author    Puscas Paul Marian
 *  \version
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

#include "TestMacros.hpp"

#include "TestLogger.hpp"
#include "TestMacros.hpp"

#define protected public
#define private public

#include "prd/ProcessDriver.hpp"

#undef private
#undef protected

#include <iostream>
#include <sys/resource.h>

namespace exm
{

namespace prd
{
    class ProcessDriverLinux_Test : public ProcessDriver
    {
    public:
        ProcessDriverLinux_Test(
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
/// @brief   Fixture for component testing of the prd_linux

/// @page PRD_LINUX_CompTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProcessDriver Component Test
///      :id: TS_COMPONENT_PRD_LINUX
///      :status: accepted
///      :tests: SC_EXM_PRD_LINUX
/// 
///      **Test Scope**
/// 
///          This component test is focusing on the  Process Driver Linux.
/// 
///      **Test Design**
/// 
///          The following test was used without modification:
///             - Process Driver Linux
///
/// 
///      **Test cases**
/// 
///      .. doxygenpage:: PRD_LINUX_CT
///         :project: exm_aap_execution_manager
/// 
/// @endverbatim
/// @}
/// @class    T_ProcessDriverLinux

class T_ProcessDriverLinux: public ::testing::Test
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
    prd::ProcessDriverLinux_Test prd_linux { m_error, m_procFd, m_fileDsc, m_stat, m_resGrpstat};
};

/// @page PRD_LINUX_CT
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Heap limit application**
///                                                                                                         
/// @endverbatim
/// @}
TEST_F(T_ProcessDriverLinux, SpawnProcessHeap)
{
    const char* argv_test[] = {"/bin/cat"};
    const char* env_test[] = {NULL};
    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execCwd.TrySetNonEmptyStr("/bin/");
                attributes.execName.TrySetNonEmptyStr("cat");
                attributes.execPath.TrySetNonEmptyStr("/bin/cat");
                attributes.argvCount = 1;
                attributes.envCount = 0;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                int policy = SCHED_FIFO;
                int priority = sched_get_priority_min(SCHED_FIFO);
                attributes.execInstAttrinfo.set_sched(policy, priority);
                
                utils::ProcessLimit plimit_heap(utils::ProcessLimit::LimitType::HEAP, 10000);

                attributes.execInstAttrinfo.SetProcessLimit(plimit_heap);
                
                return StdReturnType::OK;
            }));

    StdReturnType result;
    struct rlimit curr_limits;

    result = prd_linux.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_linux.spawn((AppInstId)0, false);
    ASSERT_EQ(StdReturnType::OK, result);

    usleep(2000);

    pid_t childPid;
    prd_linux.iexecinfo->getPid((AppInstId)0, childPid);
    ASSERT_NE(childPid, 0);

    uint8_t ret = prlimit(childPid,RLIMIT_DATA, NULL, &curr_limits);

    ASSERT_EQ(curr_limits.rlim_cur, 10000);
    ASSERT_EQ(curr_limits.rlim_max, 10000);

    usleep(2000);

    result = prd_linux.terminateForced((AppInstId)0, false);
    ASSERT_EQ(result, StdReturnType::OK);

    prd_linux.cancel();
    prd_linux.join();
}

/// @page PRD_LINUX_CT
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test System limit application**
///                                                                                                         
/// @endverbatim
/// @}
TEST_F(T_ProcessDriverLinux, SpawnProcessData)
{
    const char* argv_test[] = {"/bin/cat"};
    const char* env_test[] = {NULL};
    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execCwd.TrySetNonEmptyStr("/bin/");
                attributes.execName.TrySetNonEmptyStr("cat");
                attributes.execPath.TrySetNonEmptyStr("/bin/cat");
                attributes.argvCount = 1;
                attributes.envCount = 0;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                int policy = SCHED_FIFO;
                int priority = sched_get_priority_min(SCHED_FIFO);
                attributes.execInstAttrinfo.set_sched(policy, priority);
                
                utils::ProcessLimit plimit_data(utils::ProcessLimit::LimitType::ADDRESSSPACE, 10000);

                attributes.execInstAttrinfo.SetProcessLimit(plimit_data);
                
                return StdReturnType::OK;
            }));

    StdReturnType result;
    struct rlimit curr_limits;

    result = prd_linux.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_linux.spawn((AppInstId)0, false);
    ASSERT_EQ(StdReturnType::OK, result);

    usleep(2000);

    pid_t childPid;
    prd_linux.iexecinfo->getPid((AppInstId)0, childPid);
    ASSERT_NE(childPid, 0);

    uint8_t ret = prlimit(childPid,RLIMIT_AS, NULL, &curr_limits);

    ASSERT_EQ(curr_limits.rlim_cur, 10000);
    ASSERT_EQ(curr_limits.rlim_max, 10000);

    usleep(2000);

    result = prd_linux.terminateForced((AppInstId)0, false);
    ASSERT_EQ(result, StdReturnType::OK);

    prd_linux.cancel();
    prd_linux.join();
}

/// @page PRD_LINUX_CT
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test Stack limit application**
///                                                                                                         
/// @endverbatim
/// @}
TEST_F(T_ProcessDriverLinux, SpawnProcessStack)
{
    const char* argv_test[] = {"/bin/cat"};
    const char* env_test[] = {NULL};
    EXPECT_CALL(m_stat, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::_, ::testing::_, ::testing::_)).WillRepeatedly(
           ::testing::Invoke([&](AppInstId , size_t , uint8_t , uint8_t , utils::ProcessStaticAttributes& attributes)
            {
                attributes.execCwd.TrySetNonEmptyStr("/bin/");
                attributes.execName.TrySetNonEmptyStr("cat");
                attributes.execPath.TrySetNonEmptyStr("/bin/cat");
                attributes.argvCount = 1;
                attributes.envCount = 0;
                attributes.execArgv = const_cast<char**>(argv_test);
                attributes.execEnvVars = const_cast<char**>(env_test);
                int policy = SCHED_FIFO;
                int priority = sched_get_priority_min(SCHED_FIFO);
                attributes.execInstAttrinfo.set_sched(policy, priority);
                
                utils::ProcessLimit plimit_stack(utils::ProcessLimit::LimitType::STACK, 10000);

                attributes.execInstAttrinfo.SetProcessLimit(plimit_stack);
                
                return StdReturnType::OK;
            }));

    StdReturnType result;
    struct rlimit curr_limits;

    result = prd_linux.start(&m_proc, &m_secpol);
    ASSERT_EQ(StdReturnType::OK, result);

    result = prd_linux.spawn((AppInstId)0, false);
    ASSERT_EQ(StdReturnType::OK, result);

    usleep(2000);

    pid_t childPid;
    prd_linux.iexecinfo->getPid((AppInstId)0, childPid);
    ASSERT_NE(childPid, 0);

    uint8_t ret = prlimit(childPid,RLIMIT_STACK, NULL, &curr_limits);

    ASSERT_EQ(curr_limits.rlim_cur, 10000);
    ASSERT_EQ(curr_limits.rlim_max, 10000);

    usleep(2000);

    result = prd_linux.terminateForced((AppInstId)0, false);
    ASSERT_EQ(result, StdReturnType::OK);

    prd_linux.cancel();
    prd_linux.join();
}}}