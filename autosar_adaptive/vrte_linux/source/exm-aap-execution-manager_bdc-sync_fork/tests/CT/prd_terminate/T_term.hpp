//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   TC_term.hpp
/// @brief  Definition of class TC_term
//=============================================================================

#ifndef TEST_COMPONENT_PRD_T_TERM_HPP_
#define TEST_COMPONENT_PRD_T_TERM_HPP_

#include <libgen.h>

#include "prd/ProcessDriver.hpp"
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IProcess.hpp"
#include "mocks/Mock_IExecInstanceStaticDataAccessor.hpp"
#include "mocks/Mock_IResoureGroupStaticDataAccessor.hpp"
#include "mocks/Mock_IProcessFd.hpp"
#include "mocks/Mock_IFileDescriptor.hpp"
#include "mocks/Mock_IExecInfo.hpp"
#include "ExpectationsWrapper.hpp"

#include "helper/Helper_ProcessDriver.hpp"


namespace exm
{
namespace testing
{

class TC_term: public ::testing::Test
{
protected:
    Mock_ICriticalError icriterror;
    Mock_IExecInstanceStaticDataAccessor statDataAccessor;
    Mock_IProcessFd iprocfd;
    Mock_IExecInfo iexecinfo;
    Mock_IProcess iprocess;
    Mock_IExecInstanceStaticDataAccessor istat;
    Mock_IResourceGroupStaticDataAccessor iresGrpstat;

    ::testing::NiceMock<Mock_IFileDescriptor> fdGetter;

    pid_t childpid;

    void waitPrepare(char* path)
    {
        char semname[STRSIZE];
        sprintf(semname, "/%s", basename(path));

        if (0 != sem_unlink(semname))
        {
            ASSERT_EQ(ENOENT, errno);
        }

    }

    void waitForChild(char* path)
    {
        char semname[STRSIZE];
        sprintf(semname, "/%s", basename(path));

        if (0 != sem_unlink(semname))
        {
            ASSERT_EQ(ENOENT, errno);
        }

        sem_t* sem = sem_open(semname, O_RDONLY | O_CREAT, 0666, 0);
        ASSERT_NE(SEM_FAILED, sem);

        ASSERT_EQ(0, sem_wait(sem));
    }

public:

    virtual void SetUp()
    {
        ON_CALL(fdGetter, GetNewPipe(::testing::_)).WillByDefault(
                ::testing::Invoke(this, &TC_term::GetNewPipe));
    }

    StdReturnType GetNewPipe(utils::Pipe& pipe_)
    {
        int pipefd[2];

        if (pipe(pipefd) != 0)
        {
            return StdReturnType::FATAL_ERROR;
        }

        const int read_end = pipefd[0];
        const int write_end = pipefd[1];

        pipe_.read_fd = read_end;
        pipe_.write_fd = write_end;

        return StdReturnType::OK;
    }
    void Helper_terminated_Success(AppInstId appid,
            apl::IProcess::AppTermState status, const siginfo_t* const errorinfo)
    {
        (void)appid;
        ASSERT_EQ(SIGCHLD, errorinfo->si_signo);
        ASSERT_EQ(childpid, errorinfo->si_pid);
        ASSERT_EQ(EXIT_SUCCESS, errorinfo->si_status);
        ASSERT_EQ(apl::IProcess::AppTermState::TERM_SUCCESS, status);
    }

    void Helper_terminated_TERM(AppInstId appid,
            apl::IProcess::AppTermState status, const siginfo_t* const errorinfo)
    {
        (void)appid;
        ASSERT_EQ(SIGCHLD, errorinfo->si_signo);
        ASSERT_EQ(childpid, errorinfo->si_pid);
        ASSERT_EQ(SIGTERM, errorinfo->si_status);
        ASSERT_EQ(apl::IProcess::AppTermState::TERM_SUCCESS, status);
    }
    void Helper_terminated_KILL(AppInstId appid,
            apl::IProcess::AppTermState status, const siginfo_t* const errorinfo)
    {
        (void)appid;
        ASSERT_EQ(SIGCHLD, errorinfo->si_signo);
        ASSERT_EQ(childpid, errorinfo->si_pid);
        ASSERT_EQ(SIGKILL, errorinfo->si_status);
        ASSERT_EQ(apl::IProcess::AppTermState::TERM_FAILURE, status);
    }
    ExpectationsWrapper waiter;
};

}
} /* namespaces */

#endif /* header include protection */
