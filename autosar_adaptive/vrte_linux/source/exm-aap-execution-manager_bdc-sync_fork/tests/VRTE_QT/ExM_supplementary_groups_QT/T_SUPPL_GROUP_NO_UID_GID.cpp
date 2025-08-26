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
/// @file   T_SUPPL_GROUP_NO_UID_GID.cpp
/// @brief  Integration test for checking supplementary groups of process with no UID and GID
/// @copyright Robert Bosch GmbH 2019
/// @author    Jyothi Kuntegowda
//=============================================================================
//=============================================================================
#include "ara/exec/execution_client.h"

#include "gmock/gmock.h"
#include "gtest/gtest.h"
#include "test_support.hpp"
#include "FileSync.hpp"
#include "testconfig.hpp"
#include "AraExecMacros.hpp"

#include <unistd.h>
#include <vector>

TEST(T_SUPPL_GROUP_NO_UID_GID, AllChecks)
{
    EXPECT_REPORT_STATE_OK(kRunning);

    uid_t uid = getuid();
    ASSERT_EQ(uid, EXM_UID);

    uid_t gid = getgid();
    ASSERT_EQ(gid, EXM_GID);

    gid_t list[1024];
    int ret = getgroups(1024, list);
    ASSERT_EQ(ret, N_EXM_GRP);

    std::vector<gid_t> gvec;
    for(int i=0u; i<ret; i++)
    {
        gvec.push_back(list[i]);
    }

    ASSERT_THAT(gvec, ::testing::ElementsAre(LIST_OF_EXM_GRP));

    #if (EXM_AR_VERSION_R1911)
    EXPECT_REPORT_STATE_OK(kTerminating);
    #endif

    last_test_finished = true;
}
