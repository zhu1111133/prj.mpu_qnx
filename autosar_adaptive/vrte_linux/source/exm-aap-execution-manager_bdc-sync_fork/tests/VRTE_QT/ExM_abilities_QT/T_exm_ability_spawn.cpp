//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
/// @file      exm_ability_nospawn.cpp
/// @brief     Test application which shall not allowed to spawn or fork.
/// @author    Bastian Baetz
//=============================================================================

#include <libgen.h>
#include "utils/ISecurityPolicy.hpp"
#include "gtest/gtest.h"
#include "test_support.hpp"
#include <spawn.h>
#include "ara/exec/execution_client.h"
#include "integration_test_helper.hpp"
#include "AraExecMacros.hpp"

#include <secpol/secpol.h>
#include "exm_config/src/Test_Config.hpp"

int main(int largc, char* largv[])
{
    TEST_START(largv[0]);

    ::testing::InitGoogleTest(&largc, largv);
    ::testing::GTEST_FLAG(filter) = largv[1];

    int result = RUN_ALL_TESTS();
    if (result != 0)
    {
        TEST_FAILED("One or more test cases failed.");
        return result;
    }

    TEST_PASSED();
    return 0;
}


namespace exm
{
namespace testing
{

TEST( EXM_ABILITY, spawn_test )
{
    EXPECT_REPORT_STATE_OK(kRunning);

    // Get the security policy type name
    uint32_t type_id = secpol_type_id();
    secpol_file_t* secpolFileHandler = secpol_open(NULL, 0);
    ASSERT_NE(secpolFileHandler, nullptr);
    const char* secpolTypeName = secpol_get_type_name(secpolFileHandler,type_id);;

    ASSERT_STREQ(secpolTypeName, SecPolA_t);

    secpol_close(secpolFileHandler);

    // spawn an application
    pid_t childpid;
    char path[64];
    char* spawn_argv[] = { path, NULL };
    char* envp[] = { NULL };
    int ret = 0;
    strcpy(path, "./dummy_app");
    ret = posix_spawn(&childpid, path, NULL, NULL, spawn_argv, envp);
    ASSERT_EQ(ret, 0);

    #if (EXM_AR_VERSION_R1911)
    EXPECT_REPORT_STATE_OK(kTerminating);
    #endif
}

TEST( EXM_ABILITY, no_spawn_test )
{
    EXPECT_REPORT_STATE_OK(kRunning);

    // Get the security policy type name
    uint32_t type_id = secpol_type_id();
    secpol_file_t* secpolFileHandler = secpol_open(NULL, 0);
    ASSERT_NE(secpolFileHandler, nullptr);
    const char* secpolTypeName = secpol_get_type_name(secpolFileHandler,type_id);;

    ASSERT_STREQ(secpolTypeName, SecPolB_t);

    secpol_close(secpolFileHandler);

    // spawn an application
    pid_t childpid;
    char path[64];
    char* spawn_argv[] = { path, NULL };
    char* envp[] = { NULL };
    int ret = 0;
    strcpy(path, "./dummy_app");
    ret = posix_spawn(&childpid, path, NULL, NULL, spawn_argv, envp);
    ASSERT_NE(ret, 0);

    #if (EXM_AR_VERSION_R1911)
    EXPECT_REPORT_STATE_OK(kTerminating);
    #endif
}

TEST( EXM_ABILITY, no_secpol_test )
{
    EXPECT_REPORT_STATE_OK(kRunning);

    // Get the security policy type name
    uint32_t type_id = secpol_type_id();
    secpol_file_t* secpolFileHandler = secpol_open(NULL, 0);
    ASSERT_NE(secpolFileHandler, nullptr);
    const char* secpolTypeName = secpol_get_type_name(secpolFileHandler,type_id);;

    // Get the EXM's security policy type name
    FILE* file = fopen("EXM_SecPol.txt", "r");
    char exmSecPol[256U];
    (void)fgets(exmSecPol, 256U, file);
    ASSERT_EQ(fclose(file), 0);

    ASSERT_STREQ(secpolTypeName, exmSecPol);

    secpol_close(secpolFileHandler);

    // spawn an application
    pid_t childpid;
    char path[64];
    char* spawn_argv[] = { path, NULL };
    char* envp[] = { NULL };
    int ret = 0;
    strcpy(path, "./dummy_app");
    ret = posix_spawn(&childpid, path, NULL, NULL, spawn_argv, envp);
    ASSERT_EQ(ret, 0);

    #if (EXM_AR_VERSION_R1911)
    EXPECT_REPORT_STATE_OK(kTerminating);
    #endif
}

} // namespace testing
} // namespace exm

