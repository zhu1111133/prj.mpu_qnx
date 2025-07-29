// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
// (c) [2021-2024] by Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
// =============================================================================
#include <gtest/gtest.h>
#include <signal.h>

#include <memory>
#include <thread>

#include "daemon/TimeBaseConfiguration.h"
#include "mocks/include/AraHouseKeepingMock.h"
#include "mocks/include/SysCallsMiscMock.h"
#include "mocks/include/TimeBaseReaderFactoryMock.h"
#include "mocks/include/TimeBaseWriterFactoryMock.h"
#include "mocks/include/SharedMemTimeBaseReaderMock.h"
#include "mocks/include/SharedMemTimeBaseWriterMock.h"

#define private public
#include "daemon/TsyncWorker.h"
#undef public
#include "mocks/include/HouseKeepingMock.h"

// flatcfg mock reference
flatcfg::Mock_Flatcfg* flatcfg::FlatCfg::mock_flat_cfg_ = nullptr;

namespace ara {
namespace tsync {
std::unique_ptr<TimeBaseReaderFactoryMock> reader_factory_mock;
std::unique_ptr<TimeBaseWriterFactoryMock> writer_factory_mock;
extern bool writer_factory_mock_return_real_writer;
extern bool reader_factory_mock_return_real_reader;
std::unique_ptr<::testing::NiceMock<SysCallsMiscMock>> misc_mock;
} // namespace tsync
} // namespace ara

using ara::tsync::TimeBaseConfigData;
using ara::tsync::TsyncTimeDomainConfig;
using ara::tsync::TimeBaseConfiguration;
using ara::tsync::TimeBaseReaderFactory;
using ara::tsync::TimeBaseWriterFactory;
using ara::tsync::TimeBaseReaderFactoryMock;
using ara::tsync::TimeBaseWriterFactoryMock;
using ara::tsync::SharedMemTimeBaseReaderMock;
using ara::tsync::SharedMemTimeBaseWriterMock;
using ara::tsync::SysCallsMiscMock;
using ara::tsync::kSharedMemPageSize;
using ara::tsync::reader_factory_mock;
using ara::tsync::writer_factory_mock;
using ara::tsync::misc_mock;
using ara::tsync::writer_factory_mock_return_real_writer;
using ara::tsync::reader_factory_mock_return_real_reader;

using ::testing::_;
using ::testing::An;
using ::testing::AnyNumber;
using ::testing::InSequence;
using ::testing::DoAll;
using ::testing::SetArgReferee;
using ::testing::ReturnRef;

using WorkerMock = ara::tsync::TsyncWorker<ara::tsync::AraHouseKeepingMock>;

extern TSync_ReturnType tsync_get_current_vlt_return_value;
extern bool tsync_ptp_lib_mock_return_invalid_handle;
extern TSync_VirtualLocalTimeType tsync_ptp_lib_mock_vlt_to_inject;

namespace testing {
namespace daemon_worker_ut {

class DaemonWorkerFixture : public ::testing::Test {
   public:
    static const int32_t EXIT_CODE;

   protected:
    void SetUp() override {
        writer_factory_mock_return_real_writer = false;
        reader_factory_mock_return_real_reader = false;
        reader_factory_mock = std::make_unique<TimeBaseReaderFactoryMock>();
        writer_factory_mock = std::make_unique<TimeBaseWriterFactoryMock>();
        misc_mock = std::make_unique<::testing::NiceMock<SysCallsMiscMock>>();
        tsync_ptp_lib_mock_return_invalid_handle = false;
        tsync_get_current_vlt_return_value = E_OK;
        TimeBaseConfigData cfg{"TEST", TsyncTimeDomainConfig{{}, {}, {}, {}, {}, 1}};
        TimeBaseConfiguration::GetInstance().AddConfigData(cfg);

        // install abort handler for our death tests
        ara::core::SetAbortHandler(&AbortHandler);
        // As we use singleton mock objecty, clear expectations after each test
        ::testing::Mock::AllowLeak(misc_mock.get());
        ::testing::Mock::AllowLeak(reader_factory_mock.get());
        ::testing::Mock::AllowLeak(writer_factory_mock.get());
    }

    void TearDown() override {
        CleanUp();
        ara::core::SetAbortHandler(nullptr);
    }

    static void CleanUp() {
        TimeBaseConfiguration::GetInstance().Clear();

        // these mocks have to be reset here, otherwise the expectations for our death tests
        // will never be met/evaluated.
        reader_factory_mock.reset();
        writer_factory_mock.reset();
        misc_mock.reset();
    }

    static void AbortHandler() noexcept {
        CleanUp();
        std::exit(EXIT_CODE);
    }
};

const int32_t DaemonWorkerFixture::EXIT_CODE = 42;

TEST_F(DaemonWorkerFixture, InIt_InitOnce_Success) {
    // Arrange
    WorkerMock worker_mock;
    InSequence seq;

    EXPECT_CALL(worker_mock.ara_helper_, InitCore()).Times(1);
    EXPECT_CALL(worker_mock.ara_helper_, NotifyExecutionManager(ara::exec::ExecutionState::kRunning)).Times(1);


    // Act
    worker_mock.Init();

    // Assert
    EXPECT_TRUE(worker_mock.is_initialized_);
}

TEST_F(DaemonWorkerFixture, Init_InitTwice_Success) {
    // Arrange
    WorkerMock worker_mock;
    InSequence seq;

    EXPECT_CALL(worker_mock.ara_helper_, InitCore()).Times(1);
    EXPECT_CALL(worker_mock.ara_helper_, NotifyExecutionManager(ara::exec::ExecutionState::kRunning)).Times(1);

    // Act and Assert
    worker_mock.Init();
    EXPECT_TRUE(worker_mock.is_initialized_);
    worker_mock.Init();
    EXPECT_TRUE(worker_mock.is_initialized_);
}

TEST_F(DaemonWorkerFixture, Init_OnCommitMappingsToSharedMemoryFailure_Aborts) {
    ASSERT_EXIT(
    {
        // Arrange
        auto writer_mock = writer_factory_mock->Create(TSYNC_ID_MAPPING_SHMEM_FILENAME, TSYNC_ID_MAPPING_SHMEM_SIZE, true);
        auto raw_writer_mock = static_cast<SharedMemTimeBaseWriterMock*>(writer_mock.get());
        ::testing::Mock::AllowLeak(raw_writer_mock);
        EXPECT_CALL(*raw_writer_mock, Write(::testing::An<uint32_t>())).WillOnce(::testing::Return(false));
        EXPECT_CALL(*writer_factory_mock, Create(::testing::_, ::testing::_, ::testing::_)).WillOnce(::testing::Return(testing::ByMove(std::move(writer_mock))));

        // Act
        WorkerMock worker_mock;
        worker_mock.Init();
    },
    ::testing::ExitedWithCode(EXIT_CODE),
    "CommitMappingsToSharedMemory failed");
}

TEST_F(DaemonWorkerFixture, Init_OnAddDomainMappingFailure_Aborts) {
    // Arrange
    // Same domain id as in SetUp
    TimeBaseConfigData cfg{"TEST2", TsyncTimeDomainConfig{{}, {}, {}, {}, {}, 1}};
    TimeBaseConfiguration::GetInstance().AddConfigData(cfg);

    ASSERT_EXIT(
    {
        auto writer_mock = writer_factory_mock->Create(TSYNC_ID_MAPPING_SHMEM_FILENAME, TSYNC_ID_MAPPING_SHMEM_SIZE, true);
        auto raw_writer_mock = static_cast<SharedMemTimeBaseWriterMock*>(writer_mock.get());
        ::testing::Mock::AllowLeak(raw_writer_mock);
        EXPECT_CALL(*raw_writer_mock, Write(::testing::An<uint32_t>())).WillOnce(::testing::Return(false));
        EXPECT_CALL(*writer_factory_mock, Create(::testing::_, ::testing::_, ::testing::_)).WillOnce(::testing::Return(testing::ByMove(std::move(writer_mock))));

        // Act
        WorkerMock worker_mock;
        worker_mock.Init();
    },
    ::testing::ExitedWithCode(EXIT_CODE),
    "Error adding domain mapping");
}

TEST_F(DaemonWorkerFixture, Run_RunUntilExit_Success) {
    // Arrange
    WorkerMock worker_mock;
    InSequence seq;

    EXPECT_CALL(worker_mock.ara_helper_, InitCore()).Times(1);
    EXPECT_CALL(worker_mock.ara_helper_, NotifyExecutionManager(ara::exec::ExecutionState::kRunning)).Times(1);

    // Act
    worker_mock.Init();
    EXPECT_TRUE(worker_mock.is_initialized_);

    // Assert
    // This should make the Run method finish immediately
    exitFlag = 1;
    worker_mock.Run();
    SharedMemTimeBaseWriterMock* mock_ptr = static_cast<SharedMemTimeBaseWriterMock*>(worker_mock.time_base_writers_[0].get());
    EXPECT_CALL(*mock_ptr, Close()).Times(1);
    EXPECT_CALL(worker_mock.ara_helper_, DeinitCore()).Times(1);
    worker_mock.ShutDown();
}

TEST_F(DaemonWorkerFixture, Run_WithTimeoutCheck_Succeeds) {
    // Arrange
    TimeBaseConfigData cfg_valid{"TEST2", TsyncTimeDomainConfig{{}, {}, {}, {}, {}, 2}};
    // The negative timeout value forces the timeout check in TsyncWorker::CheckTimeouts to kick in
    cfg_valid.timebase_config.sync_loss_timeout = std::chrono::milliseconds(-1);
    // We require a valid consumer config for this test
    cfg_valid.timebase_config.consumer_config.time_slave_config.is_valid = true;
    TimeBaseConfiguration::GetInstance().AddConfigData(cfg_valid);

    WorkerMock worker_mock;
    InSequence seq;

    EXPECT_CALL(worker_mock.ara_helper_, InitCore()).Times(1);
    EXPECT_CALL(worker_mock.ara_helper_, NotifyExecutionManager(ara::exec::ExecutionState::kRunning)).Times(1);

    // Act
    worker_mock.Init();
    EXPECT_TRUE(worker_mock.is_initialized_);

    exitFlag = 0;

    std::thread exit_toggler_thread([]() {
        std::this_thread::sleep_for(5000ms);
        exitFlag = 1;
    });

    exit_toggler_thread.detach();
    worker_mock.Run();
    SharedMemTimeBaseWriterMock* mock_ptr = static_cast<SharedMemTimeBaseWriterMock*>(worker_mock.time_base_writers_[0].get());
    EXPECT_CALL(*mock_ptr, Close()).Times(1);
    EXPECT_CALL(worker_mock.ara_helper_, DeinitCore()).Times(1);
    worker_mock.ShutDown();
}

TEST_F(DaemonWorkerFixture, Run_WithTimeStampSkipError_Aborts) {
    // Arrange
    TimeBaseConfigData cfg_valid{"TEST2", TsyncTimeDomainConfig{{}, {}, {}, {}, {}, 2}};
    // The negative timeout value forces the timeout check in TsyncWorker::CheckTimeouts to kick in
    cfg_valid.timebase_config.sync_loss_timeout = std::chrono::milliseconds(-1);
    // We require a valid consumer config for this test
    cfg_valid.timebase_config.consumer_config.time_slave_config.is_valid = true;
    TimeBaseConfiguration::GetInstance().AddConfigData(cfg_valid);

    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsHi = 0U;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo = 0U;

    ASSERT_EXIT(
    {

        WorkerMock worker_mock;
        InSequence seq;

        EXPECT_CALL(worker_mock.ara_helper_, InitCore()).Times(1);
        EXPECT_CALL(worker_mock.ara_helper_, NotifyExecutionManager(ara::exec::ExecutionState::kRunning)).Times(1);

        // Act
        worker_mock.Init();
        EXPECT_TRUE(worker_mock.is_initialized_);

        exitFlag = 0;

        std::thread exit_toggler_thread([]() {
            std::this_thread::sleep_for(5000ms);
            exitFlag = 1;
        });

        exit_toggler_thread.detach();
        auto raw_reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(worker_mock.time_base_readers_[1].get());
        EXPECT_CALL(*raw_reader_mock, SetPosition(_)).WillOnce(::testing::Return(false));
        worker_mock.Run();
    },
    ::testing::ExitedWithCode(EXIT_FAILURE),
    "Skip failed");
}



TEST_F(DaemonWorkerFixture, GetTimestampCurrentVlt_TsyncOpen_Fails) {
    // Act
    WorkerMock worker_mock;
    worker_mock.Init();
    EXPECT_TRUE(worker_mock.is_initialized_);
    tsync_ptp_lib_mock_return_invalid_handle = true;

    auto res = worker_mock.GetTimestampCurrentVlt(1);
    EXPECT_EQ(res.count(), 0);
}

TEST_F(DaemonWorkerFixture, GetTimestampCurrentVlt_Fails) {
    // Act
    WorkerMock worker_mock;
    worker_mock.Init();
    EXPECT_TRUE(worker_mock.is_initialized_);
    tsync_get_current_vlt_return_value = E_NOT_OK;

    auto res = worker_mock.GetTimestampCurrentVlt(1);
    EXPECT_EQ(res.count(), 0);
}

TEST_F(DaemonWorkerFixture, GetTimestampLastUpdateTime_Succeeds) {
    auto p = TimeBaseReaderFactory::Create("TEST", kSharedMemPageSize);
    SharedMemTimeBaseReaderMock *mock = static_cast<SharedMemTimeBaseReaderMock*>(p.get());
    EXPECT_CALL(*mock, SetPosition(_)).WillOnce(::testing::Return(true));
    EXPECT_CALL(*mock, Read(::testing::An<TSync_VirtualLocalTimeType&>())).WillOnce(::testing::Return(true));

    // Act
    WorkerMock worker_mock;
    worker_mock.Init();
    EXPECT_TRUE(worker_mock.is_initialized_);
    worker_mock.GetTimestampLastUpdateTime(p);
}

TEST_F(DaemonWorkerFixture, GetTimestampLastUpdateTime_Read_Fails) {
    auto p = TimeBaseReaderFactory::Create("TEST", kSharedMemPageSize);
    SharedMemTimeBaseReaderMock *mock = static_cast<SharedMemTimeBaseReaderMock*>(p.get());
    EXPECT_CALL(*mock, SetPosition(_)).WillOnce(::testing::Return(true));
    EXPECT_CALL(*mock, Read(::testing::An<TSync_VirtualLocalTimeType&>())).WillOnce(::testing::Return(false));

    // Act
    WorkerMock worker_mock;
    worker_mock.Init();
    EXPECT_TRUE(worker_mock.is_initialized_);
    worker_mock.GetTimestampLastUpdateTime(p);
}

TEST_F(DaemonWorkerFixture, Run_CallRunBeforeInit_Aborts) {
    // Assert
    ASSERT_EXIT(
        {
            // Act
            WorkerMock worker_mock;
            worker_mock.Run();
        },
        ::testing::ExitedWithCode(EXIT_CODE),
        "tsyncd: TsyncWorker::Run - TsyncWorker::Init must be called before TsyncWorker::Run");
}

TEST_F(DaemonWorkerFixture, ShutDown_Return_Success) {
    // This test verifies that the process returns from ShutDown().
    // Act
    WorkerMock worker_mock;
    worker_mock.ShutDown();

    // Assert
    // ShutDown() doesn't have return value. Make success with SUCCEED().
    SUCCEED();
}

TEST_F(DaemonWorkerFixture, InitIdMappings_OnAddConsumerFailure_Exit) {
        
    // Arrange
    TimeBaseConfigData cfg_valid1{"TEST2", TsyncTimeDomainConfig{{}, {}, {}, {}, {}, 2}};
    
    // The negative timeout value forces the timeout check in TsyncWorker::CheckTimeouts to kick in
    cfg_valid1.timebase_config.sync_loss_timeout = std::chrono::milliseconds(-1);
    // We require a valid consumer config for this test
    cfg_valid1.timebase_config.consumer_config.time_slave_config.is_valid = true;
    cfg_valid1.timebase_config.consumer_config.name = "consumer";

    TimeBaseConfigData cfg_valid2{"TEST3", TsyncTimeDomainConfig{{}, {}, {}, {}, {}, 3}};
    
    // The negative timeout value forces the timeout check in TsyncWorker::CheckTimeouts to kick in
    cfg_valid2.timebase_config.sync_loss_timeout = std::chrono::milliseconds(-1);
    // We require a valid consumer config for this test
    cfg_valid2.timebase_config.consumer_config.time_slave_config.is_valid = true;
    cfg_valid2.timebase_config.consumer_config.name = "consumer";
    TimeBaseConfiguration::GetInstance().AddConfigData(cfg_valid1);
    TimeBaseConfiguration::GetInstance().AddConfigData(cfg_valid2);
    
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsHi = 0U;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo = 0U;

    ASSERT_EXIT(
    {
        WorkerMock worker_mock;
        worker_mock.InitIdMappings();
    },
    ::testing::ExitedWithCode(EXIT_CODE),
    "Error adding consumer to time domain mapping");
}

TEST_F(DaemonWorkerFixture, InitIdMappings_OnAddProviderFailure_Exit) {
        
    // Arrange
    TimeBaseConfigData cfg_valid1{"TEST2", TsyncTimeDomainConfig{{}, {}, {}, {}, {}, 2}};
    
    // The negative timeout value forces the timeout check in TsyncWorker::CheckTimeouts to kick in
    cfg_valid1.timebase_config.sync_loss_timeout = std::chrono::milliseconds(-1);
    // We require a valid consumer config for this test
    cfg_valid1.timebase_config.provider_config.time_master_config.is_valid = true;
    cfg_valid1.timebase_config.provider_config.name = "provider";

    TimeBaseConfigData cfg_valid2{"TEST3", TsyncTimeDomainConfig{{}, {}, {}, {}, {}, 3}};
    
    // The negative timeout value forces the timeout check in TsyncWorker::CheckTimeouts to kick in
    cfg_valid2.timebase_config.sync_loss_timeout = std::chrono::milliseconds(-1);
    // We require a valid consumer config for this test
    cfg_valid2.timebase_config.provider_config.time_master_config.is_valid = true;
    cfg_valid2.timebase_config.provider_config.name = "provider";
    TimeBaseConfiguration::GetInstance().AddConfigData(cfg_valid1);
    TimeBaseConfiguration::GetInstance().AddConfigData(cfg_valid2);
    
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsHi = 0U;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo = 0U;

    ASSERT_EXIT(
    {
        WorkerMock worker_mock;
        worker_mock.InitIdMappings();
    },
    ::testing::ExitedWithCode(EXIT_CODE),
    "Error adding provider to time domain mapping");
}

TEST_F(DaemonWorkerFixture, CheckTimeouts_GetTimestampStatusReturnsInvalidStatus_Succeeds) {
        
    // Arrange
    TimeBaseConfigData cfg_valid1{"TEST2", TsyncTimeDomainConfig{{}, {}, {}, {}, {}, 2}};
    
    // The negative timeout value forces the timeout check in TsyncWorker::CheckTimeouts to kick in
    cfg_valid1.timebase_config.sync_loss_timeout = std::chrono::milliseconds(-1);
    // We require a valid consumer config for this test
    cfg_valid1.timebase_config.consumer_config.time_slave_config.is_valid = true;
    cfg_valid1.timebase_config.consumer_config.name = "consumer";
    TimeBaseConfiguration::GetInstance().AddConfigData(cfg_valid1);
    
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsHi = 0U;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo = 0U;

    WorkerMock worker_mock;

    EXPECT_CALL(worker_mock.ara_helper_, InitCore()).Times(1);
    EXPECT_CALL(worker_mock.ara_helper_, NotifyExecutionManager(ara::exec::ExecutionState::kRunning)).Times(1);
    // Act
    worker_mock.Init();
    EXPECT_TRUE(worker_mock.is_initialized_);

    auto reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(worker_mock.time_base_readers_[1].get());

    TSync_TimeBaseStatusType status_to_inject{0u};

    EXPECT_CALL(*reader_mock, lock()).Times(1);
    EXPECT_CALL(*reader_mock, Read(An<TSync_TimeBaseStatusType&>())).WillOnce(DoAll(SetArgReferee<0>(status_to_inject), Return(true)));
    EXPECT_CALL(*reader_mock, unlock()).Times(1);
    worker_mock.CheckTimeouts();

    SUCCEED();
}

TEST_F(DaemonWorkerFixture, CheckTimeouts_NoTimeDiff_Succeeds) {
        
    // Arrange
    TimeBaseConfigData cfg_valid1{"TEST2", TsyncTimeDomainConfig{{}, {}, {}, {}, {}, 2}};
    
    // The negative timeout value forces the timeout check in TsyncWorker::CheckTimeouts to kick in
    cfg_valid1.timebase_config.sync_loss_timeout = std::chrono::milliseconds(0);
    // We require a valid consumer config for this test
    cfg_valid1.timebase_config.consumer_config.time_slave_config.is_valid = true;
    cfg_valid1.timebase_config.consumer_config.name = "consumer";
    TimeBaseConfiguration::GetInstance().AddConfigData(cfg_valid1);
    
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsHi = 0U;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo = 0U;

    WorkerMock worker_mock;
    EXPECT_CALL(worker_mock.ara_helper_, InitCore()).Times(1);
    EXPECT_CALL(worker_mock.ara_helper_, NotifyExecutionManager(ara::exec::ExecutionState::kRunning)).Times(1);
    // Act
    worker_mock.Init();
    EXPECT_TRUE(worker_mock.is_initialized_);

    auto reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(worker_mock.time_base_readers_[1].get());

    TSync_TimeBaseStatusType status_to_inject{8u}; // global sync
    TSync_VirtualLocalTimeType vlt_to_inject{};
    vlt_to_inject.nanosecondsHi = 0u;
    vlt_to_inject.nanosecondsLo = 0u;

    EXPECT_CALL(*reader_mock, lock()).Times(2);
    EXPECT_CALL(*reader_mock, Read(An<TSync_TimeBaseStatusType&>())).WillOnce(DoAll(SetArgReferee<0>(status_to_inject), Return(true)));
    EXPECT_CALL(*reader_mock, Read(An<TSync_VirtualLocalTimeType&>())).WillOnce(DoAll(SetArgReferee<0>(vlt_to_inject), Return(true)));
    EXPECT_CALL(*reader_mock, unlock()).Times(2);
    worker_mock.CheckTimeouts();

    SUCCEED();
}

TEST_F(DaemonWorkerFixture, CheckTimeouts_OnWriteTimeBaseStatusFailure_Fails) {
        
    // Arrange
    TimeBaseConfigData cfg_valid1{"TEST2", TsyncTimeDomainConfig{{}, {}, {}, {}, {}, 2}};
    
    // The negative timeout value forces the timeout check in TsyncWorker::CheckTimeouts to kick in
    cfg_valid1.timebase_config.sync_loss_timeout = std::chrono::milliseconds(0);
    // We require a valid consumer config for this test
    cfg_valid1.timebase_config.consumer_config.time_slave_config.is_valid = true;
    cfg_valid1.timebase_config.consumer_config.name = "consumer";
    TimeBaseConfiguration::GetInstance().AddConfigData(cfg_valid1);
    
    WorkerMock worker_mock;
    EXPECT_CALL(worker_mock.ara_helper_, InitCore()).Times(1);
    EXPECT_CALL(worker_mock.ara_helper_, NotifyExecutionManager(ara::exec::ExecutionState::kRunning)).Times(1);
    // Act
    worker_mock.Init();
    EXPECT_TRUE(worker_mock.is_initialized_);

    auto reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(worker_mock.time_base_readers_[1].get());
    auto writer_mock = static_cast<SharedMemTimeBaseWriterMock*>(worker_mock.time_base_writers_[1].get());

    TSync_TimeBaseStatusType status_to_inject{8u}; // global sync
    TSync_VirtualLocalTimeType vlt_to_inject{};

    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsHi = 1U;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo = 0U;

    vlt_to_inject.nanosecondsHi = 0u;
    vlt_to_inject.nanosecondsLo = 0u;

    EXPECT_CALL(*reader_mock, lock()).Times(2);
    EXPECT_CALL(*reader_mock, Read(An<TSync_TimeBaseStatusType&>())).WillOnce(DoAll(SetArgReferee<0>(status_to_inject), Return(true)));
    EXPECT_CALL(*reader_mock, Read(An<TSync_VirtualLocalTimeType&>())).WillOnce(DoAll(SetArgReferee<0>(vlt_to_inject), Return(true)));
    EXPECT_CALL(*reader_mock, unlock()).Times(2);

    EXPECT_CALL(*writer_mock, lock()).Times(1);
    EXPECT_CALL(*writer_mock, Write(An<int32_t>())).WillOnce(Return(false));
    EXPECT_CALL(*writer_mock, unlock()).Times(1);

    worker_mock.CheckTimeouts();

    SUCCEED();
}

TEST_F(DaemonWorkerFixture, CheckTimeouts_OnWriteTimeBaseStatusSuccess_Succeed) {
        
    // Arrange
    TimeBaseConfigData cfg_valid1{"TEST2", TsyncTimeDomainConfig{{}, {}, {}, {}, {}, 2}};
    
    // The negative timeout value forces the timeout check in TsyncWorker::CheckTimeouts to kick in
    cfg_valid1.timebase_config.sync_loss_timeout = std::chrono::milliseconds(0);
    // We require a valid consumer config for this test
    cfg_valid1.timebase_config.consumer_config.time_slave_config.is_valid = true;
    cfg_valid1.timebase_config.consumer_config.name = "consumer";
    TimeBaseConfiguration::GetInstance().AddConfigData(cfg_valid1);
    
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsHi = 1U;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo = 0U;

    WorkerMock worker_mock;
    // Act
    worker_mock.Init();
    EXPECT_TRUE(worker_mock.is_initialized_);

    auto reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(worker_mock.time_base_readers_[1].get());
    auto writer_mock = static_cast<SharedMemTimeBaseWriterMock*>(worker_mock.time_base_writers_[1].get());
    ::testing::Mock::AllowLeak(reader_mock);
    ::testing::Mock::AllowLeak(writer_mock);
    
    TSync_TimeBaseStatusType status_to_inject{8u}; // global sync
    TSync_VirtualLocalTimeType vlt_to_inject{};
    vlt_to_inject.nanosecondsHi = 0u;
    vlt_to_inject.nanosecondsLo = 0u;

    ara::core::StringView reader_name("/reader_one");

    EXPECT_CALL(*reader_mock, lock()).Times(2);
    EXPECT_CALL(*reader_mock, GetAccessor()).WillOnce(ReturnRef(*reader_mock));
    EXPECT_CALL(*reader_mock, GetName()).WillOnce(Return(reader_name));
    EXPECT_CALL(*reader_mock, Read(An<TSync_TimeBaseStatusType&>())).WillOnce(DoAll(SetArgReferee<0>(status_to_inject), Return(true)));
    EXPECT_CALL(*reader_mock, Read(An<TSync_VirtualLocalTimeType&>())).WillOnce(DoAll(SetArgReferee<0>(vlt_to_inject), Return(true)));
    EXPECT_CALL(*reader_mock, unlock()).Times(2);

    EXPECT_CALL(*writer_mock, lock()).Times(1);
    EXPECT_CALL(*writer_mock, Write(An<int32_t>())).WillOnce(Return(true));
    EXPECT_CALL(*writer_mock, unlock()).Times(1);
    
    worker_mock.CheckTimeouts();

    SUCCEED();
}

}  // namespace daemon_worker_ut
}  // namespace testing
