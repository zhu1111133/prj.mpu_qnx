//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   UID_GID.cpp
/// @brief  Integration test for checking uid and gid of process
/// @copyright Robert Bosch GmbH 2019
/// @author    Jyothi Kuntegowda
//=============================================================================
//=============================================================================

#include <sys/types.h>
#include <grp.h>
#include <pwd.h>
#include <stdio.h>
#include <csignal>

#include "gtest/gtest.h"
#include "ara/exec/execution_client.h"
#include "test_support.hpp"
#include "exm_config/src/testconfig.hpp"
#include "FileSync.hpp"
#include "AraExecMacros.hpp"

volatile std::sig_atomic_t gSignalStatus;

void signal_handler(int signal)
{
  gSignalStatus = signal;
}

int main(int i32Argc, char** ppArgv)
{
    if (i32Argc > 2)
    {
        TEST_START("UID_GID_BY_NAME");
    }
    else
    {
        TEST_START("UID_GID");
    }
    TEST_PRINTF("UID_GID Integration test started\n");

    // Install a signal handler
    std::signal(SIGTERM, signal_handler);

    TEST_REPORT_STATE_OK(kRunning);

// Workaround: Setting numArgs to 1 for Linux since setting credentials by user name
// and group name currently does not work
// TODO: add the username and group name in the Linux VM and remove the workaround
#ifdef __QNX__
    int32_t numArgs = i32Argc;
#else
    int32_t numArgs = 1;
#endif

    if (numArgs > 2)
    {
        // user name and group name have been passed as arguments
        // => retrieve uid and gid for these names from /etc/passwd and
        // /etc/group and compare to the uid and gid set for this process
        const char *p_user_name = ppArgv[1];
        const char *p_group_name = ppArgv[2];

        // Read the content for p_user_name from /etc/passwd
        struct passwd* p_user_data = getpwnam(p_user_name);
        // Read the content for p_group_name from /etc/group
        struct group* p_group_data = getgrnam(p_group_name);

        if (p_user_data == nullptr)
        {
            TEST_FAILED("Invalid user name!");
        }
        else
        {
            if ( p_user_data->pw_uid != getuid() )
            {
                TEST_FAILED("Invalid User ID");
            }
        }

        if (p_group_data == nullptr)
        {
            TEST_FAILED("Invalid group name!");
        }
        else
        {
            if( p_group_data->gr_gid != getgid() )
            {
                TEST_FAILED("Invalid Group ID");
                TEST_PRINTF("%d != %d\n", p_group_data->gr_gid, getgid());
                TEST_PRINTF("getegid() -> %d\n", getegid());
            }
        }
        TEST_PRINTF("UID_GID_BY_NAME Integration test set credentials by name\n");

        #if (EXM_AR_VERSION_R1911)
        TEST_REPORT_STATE_OK(kTerminating);
        #endif

        TEST_PRINTF("UID_GID_BY_NAME terminating");

        TEST_PASSED();
    }
    else
    {
        if( APPLICATION_UID != getgid() )
        {
            TEST_FAILED("Invalid User ID");
        }
        if( APPLICATION_GID != getuid() )
        {
            TEST_FAILED("Invalid Group ID");
        }

        #if (EXM_AR_VERSION_R1911)
        TEST_REPORT_STATE_OK(kTerminating);
        #endif

        TEST_PRINTF("UID_GID terminating");

        TEST_PASSED();
    }

     return 0;
}
