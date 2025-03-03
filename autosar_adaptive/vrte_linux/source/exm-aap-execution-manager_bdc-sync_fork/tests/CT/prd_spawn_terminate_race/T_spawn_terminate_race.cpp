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
/// @file   T_spawn_terminate_race.cpp
/// @brief  testing spawn() api of PRD
//=============================================================================

#include <fstream>
#include <string.h>
#include <spawn.h>
#include <signal.h>
#include <unistd.h>
#include <thread>
#include <malloc.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <dirent.h>
#include <fcntl.h>

#include "gtest/gtest.h"

#include "test_support.hpp"
#include "TestMacros.hpp"

#include "T_spawn_terminate_race.hpp"

#ifdef __QNX__
#include "SecurityPolicy.hpp"
#endif
namespace exm
{
namespace testing
{

/// \test In this test we use the ProcessDriver to spawn a new process which
/// immediately terminates. The termination thread of the ProcessDriver then
/// realizes the process terminated and handles the termination. For this to
/// work properly though, the process id of the process needs to be set
/// correctly, which is potentially racy as the process could already be
/// terminated before the process id is assigned to the app id at all. This test
/// verifies if this is handled correctly by spawning a process that immediately
/// terminates and then intentially delaying associating the process id to the
/// app id.
TEST_F(TC_spawn_terminate_race, DelayPIDToAppIDAssociation)
{
    AppInstId appId = static_cast<AppInstId>(10);

    const char* argv[] = {"./APPID_spawn_terminate_immediately"};
    const char* env[] = {"def"};

           EXPECT_CALL( statDataAccessor, GetProcessStaticAttributes(::testing::_, ::testing::_, ::testing::Gt(0U), ::testing::Gt(0U), ::testing::_))
            .WillOnce(
            ::testing::Invoke([&](AppInstId, size_t , uint8_t , uint8_t, utils::ProcessStaticAttributes& attr)
    
    {

        attr.execName.TrySetNonEmptyStr("APPID_spawn_terminate_immediately");

        attr.execPath.TrySetNonEmptyStr("./APPID_spawn_terminate_immediately");

        attr.execCwd.TrySetNonEmptyStr(".");

        attr.argvCount = 1U;

        attr.envCount = 1;

        attr.execArgv = const_cast<char**>(argv);

        attr.execEnvVars = const_cast<char**>(env);

        attr.appId = appId;

        return StdReturnType::OK;
     } ) );

    EXPECT_CALL(statDataAccessor, GetAppInfo(appId, ::testing::_))
        .Times(1)
        .WillOnce(::testing::Return(StdReturnType::OK));

    setExpFdsDefault(appId);
    setExpRepDefault();

    Mock_IProcess processMock;
    Mock_ISecurityPolicy securityPolicyMock;
    prd::ResourceGroupDyn machine_rgroup_mock;
    machine_rgroup_mock.SetResourceGroupName(utils::MACHINE_RESOURCE_GROUP_NAME);
    machine_rgroup_mock.SetResourceGroupId(ResourceGroupId::MACHINE_RESOURCEGROUP_ID);
    machine_rgroup_mock.SetRuntimeId(ResourceGroupDynId::MACHINE_RESOURCEGROUP_DYN_ID);

    EXPECT_CALL(processMock, running(appId)).Times(1);
    EXPECT_CALL(
        processMock, terminated(appId, apl::IProcess::AppTermState::TERM_SUCCESS, ::testing::_))
        .Times(1);
    EXPECT_CALL(iresGrpstat, GetWindowSize()).Times(1).WillOnce(::testing::Return(100));
    EXPECT_CALL(iresGrpstat,GetNumberOfResourceGroups()).WillRepeatedly(::testing::Return(1));
    EXPECT_CALL(iresGrpstat,GetResourceGroup(0U,::testing::_)).WillRepeatedly(::testing::DoAll(::testing::SetArgReferee<1>(machine_rgroup_mock), ::testing::Return(StdReturnType::OK)));

    ASSERT_OK(prd.start(&processMock, &securityPolicyMock));

    ASSERT_OK(prd.spawn(appId, false));

    // The Termination Thread only realizes that a process terminated shortly
    // after the prd.spawn(...) is done, as the lock prevents it from doing so
    // earlier. So we are not synchronizing with the process itself here, but
    // with the termination thread realizing that the process did in fact
    // terminate. Calling .cancel() and .join() too early skips that entirely,
    // which would defeat the purpose of the test.
    sleep(1);

    ASSERT_OK(prd.cancel());
    ASSERT_OK(prd.join());
}
}
}// namespaces 
