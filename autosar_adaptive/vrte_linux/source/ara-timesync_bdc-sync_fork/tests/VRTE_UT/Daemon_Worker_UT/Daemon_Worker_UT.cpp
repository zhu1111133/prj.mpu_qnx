// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include <gtest/gtest.h>
#include <signal.h>

#include "TimeBaseConfiguration.h"
#include "mocks/include/AraHouseKeepingMock.h"
#include "mocks/include/SharedMemTimeBaseWriterMock.h"
#define private public
#include "TsyncWorker.h"
#undef public

using namespace ara::tsync;
using ::testing::_;
using testing::InSequence;

using WorkerMock = TsyncWorker<AraHouseKeepingMock, SharedMemTimeBaseWriterMock>;

namespace testing {
namespace daemon_worker_ut {

TEST(Daemon_Worker_UT, InIt_InitOnce_Success) {
    // Arrange
    TimeBaseConfigData cfg{"TEST", 1, TimeBaseConfigData::TimeBaseType::Synchronized, ""};
    TimeBaseConfiguration::GetInstance().AddConfigData(cfg);

    WorkerMock workerMock;
    InSequence seq;

    EXPECT_CALL(workerMock.ara_helper_, InitCore()).Times(1);
    EXPECT_CALL(workerMock.ara_helper_, NotifyExecutionManager(ara::exec::ExecutionState::kRunning)).Times(1);

    // Act
    workerMock.Init();

    // Assert
    EXPECT_TRUE(workerMock.is_initialized_);
}

TEST(Daemon_Worker_UT, Init_InitTwice_Success) {
    // Arrange
    TimeBaseConfigData cfg{"TEST", 1, TimeBaseConfigData::TimeBaseType::Synchronized, ""};
    TimeBaseConfiguration::GetInstance().AddConfigData(cfg);

    WorkerMock workerMock;
    InSequence seq;

    EXPECT_CALL(workerMock.ara_helper_, InitCore()).Times(1);
    EXPECT_CALL(workerMock.ara_helper_, NotifyExecutionManager(ara::exec::ExecutionState::kRunning)).Times(1);

    // Act and Assert
    workerMock.Init();
    EXPECT_TRUE(workerMock.is_initialized_);
    workerMock.Init();
    EXPECT_TRUE(workerMock.is_initialized_);
}

TEST(Daemon_Worker_UT, Run_RunUntilExit_Success) {
    // Arrange
    TimeBaseConfigData cfg{"TEST", 1, TimeBaseConfigData::TimeBaseType::Synchronized, ""};
    TimeBaseConfiguration::GetInstance().AddConfigData(cfg);

    WorkerMock workerMock;
    InSequence seq;

    EXPECT_CALL(workerMock.ara_helper_, InitCore()).Times(1);
    EXPECT_CALL(workerMock.ara_helper_, NotifyExecutionManager(ara::exec::ExecutionState::kRunning)).Times(1);

    // Act
    workerMock.Init();
    EXPECT_TRUE(workerMock.is_initialized_);

    // Assert
    // This should make the Run method finish immediately
    exitFlag = 1;
    workerMock.Run();
    EXPECT_CALL(*workerMock.time_base_writers_[0], Close()).Times(1);
    EXPECT_CALL(workerMock.ara_helper_, DeinitCore()).Times(1);
    workerMock.ShutDown();
}

TEST(Daemon_Worker_UT, Run_CallRunBeforeInit_Aborts) {
    // Assert
    ASSERT_EXIT(
        {
            // Act
            WorkerMock workerMock;
            workerMock.Run();
        },
        ::testing::ExitedWithCode(EXIT_FAILURE),
        "tsyncd: TsyncWorker::Run - TsyncWorker::Init must be called before TsyncWorker::Run");
}

TEST(Daemon_Worker_UT, ShutDown_Return_Success) {
    // This test verifies that the process returns from ShoutDown().
    // Act
    WorkerMock workerMock;
    workerMock.ShutDown();

    // Assert
    // ShutDown() doesn't have return value. Make success with SUCCEED().
    SUCCEED();
}

}  // namespace daemon_worker_ut
}  // namespace testing
