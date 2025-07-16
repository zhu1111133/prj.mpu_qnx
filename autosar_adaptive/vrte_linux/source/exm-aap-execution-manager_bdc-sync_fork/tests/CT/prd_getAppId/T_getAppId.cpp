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
/// @file   TC_getAppId.cpp
/// @brief  test for translation between appid and pid
//=============================================================================

#include <unistd.h>

#include "prd_base/ExecInfo.hpp"
#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include "Config.hpp"
#include "utils/Try.hpp"

#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IProcess.hpp"
#include "mocks/Mock_IExecInstanceStaticDataAccessor.hpp"
#include "mocks/Mock_IProcessFd.hpp"
#include "mocks/Mock_IFileDescriptor.hpp"
#include "mocks/Mock_IExecInstanceStaticDataAccessor.hpp"
#include "mocks/Mock_IResoureGroupStaticDataAccessor.hpp"

#include "helper/Helper_ProcessDriver.hpp"


namespace exm {
namespace testing {

class FDesc
{
    public:
        StdReturnType GetNewPipe(utils::Pipe& pipe_)
        {
            int pipefd[2];
            
            if(pipe(pipefd) != 0)
            {
                return StdReturnType::FATAL_ERROR;
            }
            
            const int read_end = pipefd[0];
            const int write_end = pipefd[1];
                    
            pipe_.read_fd = read_end;
            pipe_.write_fd = write_end;
            
            return StdReturnType::OK;
        }

};



ACTION(setFileActionInit)
{
    arg3.fds = nullptr;
    arg3.n_of_fds = 0;

    return StdReturnType::OK;
}

ACTION_P(terminatedSuccess, p) {
    pid_t procid;
    StdReturnType ret = p->Helper_getPid(APPID_testapp, procid);
    ASSERT_NE(StdReturnType::OK, ret);

    ret = p->cancel();
    ASSERT_EQ(StdReturnType::OK, ret);
}

/* call getPid() for invalid appid */
TEST(TC_getAppId, appidInvalid) {
    prd::ExecInfo execinfo;

    pid_t pid;
    StdReturnType ret = execinfo.getPid(AppInstId::INVALID, pid);
    ASSERT_EQ( StdReturnType::INVALID_ARGUMENTS, ret );

    ret = execinfo.getPid(APPID_UNKNOWN, pid);
    ASSERT_EQ( StdReturnType::GENERAL_ERROR, ret );
}

/* call getAppId() for a process started by ExM which is already terminated */
TEST(TC_getAppId, pidTerminated)
{
    Mock_ICriticalError icriterror;
    Mock_IProcess iprocess;
    Mock_IProcessFd iprocfd;
    ::testing::NiceMock<Mock_IFileDescriptor> fdgetter;
    Mock_IExecInstanceStaticDataAccessor statDataAccessor;
    Mock_IResourceGroupStaticDataAccessor resGrpstatDataAccessor;
    ::exm::prd::ResourceGroupDyn machine_rgroup_mock;

    AppInstId appid = APPID_testapp;

    std::string path = "./APPID_testapp";
    std::string exename = "APPID_testapp";
    std::string appcwd = WORKINGDIR_DEFAULT;

    const char* argv_tmp[] = {"./APPID_testapp"};

    const char* env_tmp[] = {"def"};

    FDesc fdesc;
    ON_CALL(fdgetter, GetNewPipe(::testing::_))
             .WillByDefault(::testing::Invoke(&fdesc, &FDesc::GetNewPipe));

    EXPECT_CALL( statDataAccessor, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::Gt(0U), ::testing::Gt(0U), ::testing::_))
            .WillOnce(
            ::testing::Invoke([&](AppInstId, size_t , uint8_t , uint8_t, utils::ProcessStaticAttributes& attr)
    
    {

        attr.execName.TrySetNonEmptyStr(exename.c_str());

        attr.execPath.TrySetNonEmptyStr(path.c_str());

        attr.execCwd.TrySetNonEmptyStr(appcwd.c_str());

        attr.argvCount = 1;

        attr.envCount = 1;

        attr.execArgv = const_cast<char**>(argv_tmp);

        attr.execEnvVars = const_cast<char**>(env_tmp); 

        attr.appId = static_cast<AppInstId>(1U);

        return StdReturnType::OK;
     } ) );
  


    utils::ApplicationInfo appinfo;
    
    appinfo.isReporting = false;
    EXPECT_CALL( statDataAccessor, GetAppInfo(appid, ::testing::_) )
            .Times(1)
            .WillOnce( ::testing::DoAll(
                            ::testing::SetArgReferee<1>(appinfo),
                            ::testing::Return(StdReturnType::OK)
                        ) );

    ::testing::Expectation lock = EXPECT_CALL( iprocfd, LockServer() )
            .Times(1)
            .WillOnce( ::testing::Return(StdReturnType::OK) );

    EXPECT_CALL( iprocfd, ReleaseServer() )
            .Times(1)
            .After(lock)
            .WillOnce( ::testing::Return(StdReturnType::OK) );

    EXPECT_CALL( iprocfd, GetProcessFd(appid, ::testing::_, ::testing::Eq(prd::MAX_FD_PIPE+1), ::testing::_) )
            .Times(1)
            .After(lock)
            .WillOnce( ::testing::DoAll(
                                 ::testing::SetArgPointee<1>(nullptr),
                                  setFileActionInit()
                            ));

    EXPECT_CALL( icriterror, report(::testing::_) ).Times(0);

    Helper_ProcessDriver prd(icriterror, iprocfd, fdgetter, statDataAccessor, resGrpstatDataAccessor);

    EXPECT_CALL( iprocess, running(appid) ).Times(1);
    EXPECT_CALL( iprocess, terminating(appid) ).Times(1);
    EXPECT_CALL( iprocess, terminated(appid, apl::IProcess::AppTermState::TERM_SUCCESS, ::testing::_) )
        .Times(1)
        .WillOnce( terminatedSuccess(&prd) );

    machine_rgroup_mock.SetResourceGroupName("MachineResourceGroup");
    machine_rgroup_mock.SetResourceGroupId(ResourceGroupId::MACHINE_RESOURCEGROUP_ID);
    machine_rgroup_mock.SetRuntimeId(ResourceGroupDynId::MACHINE_RESOURCEGROUP_DYN_ID);

    EXPECT_CALL(resGrpstatDataAccessor, GetWindowSize()).Times(1).WillOnce(::testing::Return(100));
    EXPECT_CALL(resGrpstatDataAccessor,GetResourceGroup(0U,::testing::_)).WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(machine_rgroup_mock), ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(resGrpstatDataAccessor,GetNumberOfResourceGroups()).WillRepeatedly(::testing::Return(1));

    StdReturnType ret = prd.start(&iprocess, nullptr);
    ASSERT_EQ(StdReturnType::OK, ret);

    ret = prd.spawn(appid, false);
    ASSERT_EQ(StdReturnType::OK, ret);

    ret = prd.join();
    ASSERT_EQ(StdReturnType::OK, ret);
}

/* call getAppId() for a process not started by ExM. */
TEST(TC_getAppId, pidUnknown) {
    prd::ExecInfo execinfo;
    pid_t pid = fork();

    switch(pid) {
        case -1:
            FAIL() << "Could not fork";

        case 0: // child
            while(1) usleep(1000);
            break;

        default: // parent
            AppInstId appid = execinfo.getAppId(pid);
            ASSERT_EQ( AppInstId::INVALID, appid );
            kill(pid, SIGKILL);
    }
}



}} /* namespaces */
