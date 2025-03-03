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
/// @file   T_spawn_terminate_race.hpp
/// @brief  testing spawn() api of PRD
//=============================================================================

#ifndef PRD_T_SPAWNTERMINATERACE_HPP
#define PRD_T_SPAWNTERMINATERACE_HPP

#include <fcntl.h>
#include <malloc.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <dirent.h>
#include <fcntl.h>
//#include <mqueue.h>
#include <errno.h>
#include <string.h>
#include <libgen.h>

#include "prd/ProcessDriver.hpp"
#include "prd_base/ProcessDriverConfig.hpp"
#include "fds/FileDescriptorServer.hpp"
#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IProcess.hpp"
#include "mocks/Mock_ISecurityPolicy.hpp"
#include "mocks/Mock_IExecInstanceStaticDataAccessor.hpp"
#include "mocks/Mock_IResoureGroupStaticDataAccessor.hpp"
#include "mocks/Mock_IProcessFd.hpp"
#include "mocks/Mock_IFileDescriptor.hpp"
#include "mocks/Mock_IExecInfo.hpp"

#include "SleepyProcessDriver.hpp"

namespace exm
{
namespace testing
{

static constexpr uint32_t STRSIZE = 100;
static constexpr uint32_t DIRSIZE = 100;
static constexpr char WORKINGDIR_DEFAULT[] = ".";
static constexpr uid_t UID_NONROOT = 1000;
static constexpr gid_t GID_NONROOT = 2000;

class TC_spawn_terminate_race : public ::testing::Test
{
protected:
    Mock_ICriticalError icriterror;
    Mock_IProcessFd iprocfd;
    Mock_IExecInstanceStaticDataAccessor statDataAccessor;
    Mock_IResourceGroupStaticDataAccessor iresGrpstat;
    fds::FileDescriptorServer fdgetter;
    SleepyProcessDriver prd;
    //mqd_t mqdes;

    /* expect lock(), release() and GetProcessFd() successful*/
    void setExpFdsDefault(AppInstId appid)
    {
        ::testing::Expectation lock = EXPECT_CALL(iprocfd, LockServer())
                                          .Times(1)
                                          .WillOnce(::testing::Return(StdReturnType::OK));

        EXPECT_CALL(iprocfd, ReleaseServer())
            .Times(1)
            .After(lock)
            .WillOnce(::testing::Return(StdReturnType::OK));

        EXPECT_CALL(
            iprocfd,
            GetProcessFd(
                appid, ::testing::NotNull(), ::testing::Eq(prd::MAX_FD_PIPE + 1), ::testing::_))
            .Times(1)
            .After(lock)
            .WillOnce(::testing::DoAll(
                ::testing::SetArgPointee<1>(nullptr),
                ::testing::Invoke(this, &TC_spawn_terminate_race::setFileActionInit)));
    }

    /* default expectations for error reporting */
    void setExpRepDefault() { EXPECT_CALL(icriterror, report(::testing::_)).Times(0); }

public:

    TC_spawn_terminate_race() : prd(icriterror, iprocfd, fdgetter, statDataAccessor, iresGrpstat) {}

    StdReturnType
    setFileActionInit(AppInstId appId, char** fdList, uint32_t maxFd, fds::CloseFileAction& fa)
    {
        (void)appId;
        (void)fdList;
        (void)maxFd;

        fa.fds = nullptr;
        fa.n_of_fds = 0;

        return StdReturnType::OK;
    }
};
}
} /* namespaces */

#endif
