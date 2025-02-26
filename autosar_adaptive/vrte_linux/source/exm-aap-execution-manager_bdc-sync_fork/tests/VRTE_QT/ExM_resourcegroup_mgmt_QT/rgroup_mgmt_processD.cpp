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
/// @file      rgroup_mgmt_processD.cpp
/// @brief     Application to check resource group mgmt
/// @copyright Robert Bosch GmbH 2019
/// @author    Jyothi Kuntegowda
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

    ::testing::InitGoogleTest(&argc, argv);

    int result = RUN_ALL_TESTS();
    if (0 != result)
    {
        TEST_FAILED("One or more test cases failed.");
        //FileSync::LockIfPossible("test_finished.log");
        return result;
    }

    if (FileSync::LockIfPossible("test_finished.log"))
    {
        TEST_PASSED();
    }
    return 0;
}

// Report Running
TEST(ResourceGroupMgmt_processD, ReportRunning)
{
    EXPECT_REPORT_STATE_OK(kRunning);
}

// Read the process partition id for exmd and child process
TEST(ResourceGroupMgmt_processD, CheckPartitions_id)
{
    sched_aps_query_process_parms process_params_exmd;
    APS_INIT_DATA(&process_params_exmd);

    // Get the PID of the parent process / exmd
    process_params_exmd.pid = getppid();
    ASSERT_EQ(0, SchedCtl(SCHED_APS_QUERY_PROCESS, &process_params_exmd, sizeof(process_params_exmd)));

    //Step 2: Fetch partition information based on the id got from step1 for exmd
    sched_aps_partition_info partition_info_exmd;
    APS_INIT_DATA(&partition_info_exmd);

    partition_info_exmd.id = process_params_exmd.id;
    ASSERT_EQ(SchedCtl(SCHED_APS_QUERY_PARTITION, &partition_info_exmd, sizeof(partition_info_exmd)), 0);

    sched_aps_query_process_parms process_params_child;
    APS_INIT_DATA(&process_params_child);

    // Step3: Get the PID of the current process / rgroup_mgmt_processD
    process_params_child.pid = getpid();
    ASSERT_EQ(0, SchedCtl(SCHED_APS_QUERY_PROCESS, &process_params_child, sizeof(process_params_child)));

    //Step 4: Fetch partition information based on the id got from step3
    sched_aps_partition_info partition_info;
    APS_INIT_DATA(&partition_info);

    partition_info.id = process_params_child.id;
    ASSERT_EQ(SchedCtl(SCHED_APS_QUERY_PARTITION, &partition_info, sizeof(partition_info)), 0);

    //Compare child and exmd partition Id
    ASSERT_EQ(process_params_exmd.id, process_params_child.id);
}

// Report Terminating
#if (EXM_AR_VERSION_R1911)
TEST(ResourceGroupMgmt_processD, ReportTerminating)
{
    EXPECT_REPORT_STATE_OK(kTerminating);
}
#endif