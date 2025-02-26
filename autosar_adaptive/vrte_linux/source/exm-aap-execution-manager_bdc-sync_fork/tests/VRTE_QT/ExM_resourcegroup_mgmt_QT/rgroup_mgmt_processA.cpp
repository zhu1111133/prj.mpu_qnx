//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      rgroup_mgmt_processA.cpp
/// @brief     Application to check resource group mgmt
/// @copyright Robert Bosch GmbH 2019
/// @author    Yohan Pistor
//=============================================================================
#include "FileSync.hpp"
#include "ara/exec/execution_client.h"
#include "exm_config/src/testconfig.hpp"
#include "test_support.hpp"
#include "gtest/gtest.h"
#include "AraExecMacros.hpp"

int main(int argc, char* argv[])
{
    TEST_START(argv[0]);
    TEST_PRINTF("%s Started\n", argv[0]);

    if (argc < 2)
    {
        TEST_FAILED("Arguments not passed correctly to test application");
    }
    else
    {
        expected_partition_name = argv[1];
    }
    ::testing::InitGoogleTest(&argc, argv);

    int result = RUN_ALL_TESTS();
    if (0 != result)
    {
        TEST_FAILED("One or more test cases failed.");

        return result;
    }
    if (FileSync::LockIfPossible("rgroup_mgmt_processA_lock"))
    {
        TEST_PASSED();
    }

    return 0;
}

// Report Running
TEST(ResourceGroupMgmt_processA, ReportRunning)
{
    EXPECT_REPORT_STATE_OK(kRunning);
}

// Read the process partition id
TEST(ResourceGroupMgmt_processA, CheckPartitions_name)
{
    // Step1: Fetch the partition id for a process
    sched_aps_query_process_parms process_params;
    APS_INIT_DATA(&process_params);

    process_params.pid = getpid();
    ASSERT_EQ(0, SchedCtl(SCHED_APS_QUERY_PROCESS, &process_params, sizeof(process_params)));

    //Step 2: Fetch partition information based on the id got from step1
    sched_aps_partition_info partition_info;
    APS_INIT_DATA(&partition_info);

    partition_info.id = process_params.id;
    ASSERT_EQ(SchedCtl(SCHED_APS_QUERY_PARTITION, &partition_info, sizeof(partition_info)), 0);

    ASSERT_STREQ(partition_info.name, expected_partition_name);
}
// Read the APS Window size
TEST(ResourceGroupMgmt_processA, Query_WindowSize)
{
    sched_aps_info aps_info;
    APS_INIT_DATA(&aps_info);

    ASSERT_EQ(0, SchedCtl(SCHED_APS_QUERY_PARMS, &aps_info, sizeof(aps_info)));
    ASSERT_EQ(aps_info.windowsize_ms, window_size);
}
// Report Terminating
#if (EXM_AR_VERSION_R1911)
TEST(ResourceGroupMgmt_processA, ReportTerminating)
{
    EXPECT_REPORT_STATE_OK(kTerminating);
}
#endif