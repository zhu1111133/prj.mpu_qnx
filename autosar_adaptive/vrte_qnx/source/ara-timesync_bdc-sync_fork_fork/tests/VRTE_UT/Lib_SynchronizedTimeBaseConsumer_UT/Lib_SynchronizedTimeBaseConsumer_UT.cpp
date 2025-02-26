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
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <iostream>
#include <mutex>
#include <type_traits>

#include "bosch/vrte/tsync/tsync-ptp-lib/tsync_ptp_lib_types.h"
#include "tsync-utility-lib/TsyncIdMappingsHandler.h"
#include "matcher_operators.h"
#include "mocks/include/ConsumerTimeBaseValidationNotificationMock.h"
#include "mocks/include/TimeBaseReaderFactoryMock.h"
#include "mocks/include/TimeBaseWriterFactoryMock.h"
#include "mocks/include/SharedMemTimeBaseReaderMock.h"
#include "mocks/include/SharedMemTimeBaseWriterMock.h"

#define private public
// class under test
#include "SynchronizedTimeBaseCommon.h"
#include "ara/tsync/synchronized_time_base_consumer.h"
#undef private


namespace ara {
namespace tsync {
std::unique_ptr<TimeBaseReaderFactoryMock> reader_factory_mock;
std::unique_ptr<TimeBaseWriterFactoryMock> writer_factory_mock;
extern bool writer_factory_mock_return_real_writer;
extern bool reader_factory_mock_return_real_reader;
extern TsyncIdMappingsHandler mappings_handler;
} // namespace tsync
} // namespace ara


using ara::tsync::reader_factory_mock;
using ara::tsync::writer_factory_mock;
using ara::core::Byte;
using ara::core::Span;
using namespace ara::tsync;
using ::testing::_;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgPointee;

extern TSync_VirtualLocalTimeType tsync_ptp_lib_mock_vlt_to_inject;
extern bool tsync_ptp_lib_mock_return_invalid_handle;
extern TSync_ReturnType tsync_get_current_vlt_return_value;

class SynchronizedTimeBaseConsumerFixture : public ::testing::Test {
   public:
    void SetUp() override {
        reader_factory_mock = std::make_unique<TimeBaseReaderFactoryMock>();
        writer_factory_mock = std::make_unique<TimeBaseWriterFactoryMock>();
        ASSERT_TRUE(mappings_handler_.AddDomainMapping(1U, "one"));
        ASSERT_TRUE(mappings_handler_.AddDomainMapping(2U, "two"));
        ASSERT_TRUE(mappings_handler_.AddConsumerToDomain(1U, "consumer1"));
        ASSERT_TRUE(mappings_handler_.AddConsumerToDomain("two", "consumer2"));

        reader_factory_mock_return_real_reader = true;
        writer_factory_mock_return_real_writer = true;
        ASSERT_TRUE(mappings_handler_.CommitMappingsToSharedMemory());
        mappings_handler.DoSharedMemoryRead();
        reader_factory_mock_return_real_reader = false;
        writer_factory_mock_return_real_writer = false;
        tsync_ptp_lib_mock_return_invalid_handle = false;
        tsync_get_current_vlt_return_value = E_OK;

        // install abort handler for our death tests
        ara::core::SetAbortHandler(&AbortHandler);
        // As we use singleton mock objecty, clear expectations after each test
        ::testing::Mock::AllowLeak(reader_factory_mock.get());
        ::testing::Mock::AllowLeak(writer_factory_mock.get());
    }

    void TearDown() override {
        mappings_handler.Clear();
        mappings_handler_.Clear();
        CleanUp();
        ara::core::SetAbortHandler(nullptr);
    }

    static void CleanUp() {
        reader_factory_mock.reset();
        writer_factory_mock.reset();
    }

    static void AbortHandler() noexcept {
        CleanUp();
        std::exit(EXIT_CODE);

    }

    TsyncIdMappingsHandler mappings_handler_;
    static const int32_t EXIT_CODE;
};

const int32_t SynchronizedTimeBaseConsumerFixture::EXIT_CODE = 42;

using SynchronizedTimeBaseCommonFixture=SynchronizedTimeBaseConsumerFixture;

namespace testing {
namespace lib_synchronizedtimebaseconsumer_ut {

TEST_F(SynchronizedTimeBaseCommonFixture, GetTimeBaseHandle_WithoutLeadingSlash_Succeeds) {
    auto handle = SynchronizedTimeBaseCommon::GetTimeBaseHandle("one");
    ASSERT_NE(TSYNC_INVALID_HANDLE, handle);
}

TEST_F(SynchronizedTimeBaseCommonFixture, GetTimeBaseHandle_WithNonExistingDomain_Fails) {
    auto handle = SynchronizedTimeBaseCommon::GetTimeBaseHandle("bla");
    ASSERT_EQ(TSYNC_INVALID_HANDLE, handle);
}

TEST_F(SynchronizedTimeBaseCommonFixture, GetInterpolatedTimestamp_OnGetVltFailure_ReturnsZeroTimeStamp) {
    auto handle = SynchronizedTimeBaseCommon::GetTimeBaseHandle("one");
    ASSERT_NE(TSYNC_INVALID_HANDLE, handle);
    tsync_get_current_vlt_return_value = E_NOT_OK;
    TSync_TimeStampType ts;
    TSync_VirtualLocalTimeType vlt;
    auto res = SynchronizedTimeBaseCommon::GetInterpolatedTimestamp(handle, ts, vlt);
    ASSERT_EQ(res.time_since_epoch().count(), 0);
}


TEST_F(SynchronizedTimeBaseConsumerFixture, Ctor_Succeeds) {
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));
    // defaults are checked
    ASSERT_NE(stbc.time_base_reader_.get(), nullptr);
}

TEST_F(SynchronizedTimeBaseConsumerFixture, Ctor_OnInvalidConsumerName_Aborts) {
    ASSERT_EXIT(
    {
        SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("invalid"));
    },
    ::testing::ExitedWithCode(EXIT_CODE),
    "couldn't find time domain for consumer");
}

TEST_F(SynchronizedTimeBaseConsumerFixture, Dtor_Succeeds) {
    SynchronizedTimeBaseConsumer* stbc = new SynchronizedTimeBaseConsumer(ara::core::InstanceSpecifier("consumer2"));
    delete stbc;
}

TEST_F(SynchronizedTimeBaseConsumerFixture, MoveCtor_Succeeds) {
    SynchronizedTimeBaseConsumer stbc1(ara::core::InstanceSpecifier("consumer1"));
    // for later comparision
    auto timeBaseReaderPtrComp = stbc1.time_base_reader_.get();
    SynchronizedTimeBaseConsumer stbc2(std::move(stbc1));

    ASSERT_EQ(stbc2.time_base_reader_.get(), timeBaseReaderPtrComp);
    ASSERT_EQ(stbc1.time_base_reader_, nullptr);
}

TEST_F(SynchronizedTimeBaseConsumerFixture, MoveAssignment_Succeeds) {
    SynchronizedTimeBaseConsumer stbc1(ara::core::InstanceSpecifier("consumer1"));
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    SynchronizedTimeBaseConsumer stbc2(ara::core::InstanceSpecifier("consumer2"));
    // stb1 != stc2
    ASSERT_NE(stbc1.time_base_reader_.get(), stbc2.time_base_reader_.get());

    // for later comparision
    auto timeBaseReaderPtrComp = stbc1.time_base_reader_.get();

    // values are moved form stbc1 to stbc2
    stbc2 = std::move(stbc1);

    // stb2 == stc1 after move
    ASSERT_EQ(stbc2.time_base_reader_.get(), timeBaseReaderPtrComp);

    ASSERT_EQ(stbc1.time_base_reader_, nullptr);
}

TEST_F(SynchronizedTimeBaseConsumerFixture, GetCurrentTime_Succeeds) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));
    auto reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());
    TSync_TimeStampType ts = {};
    TSync_VirtualLocalTimeType lt = {};
    const uint32_t ns_diff { 100000U };

    ts.seconds = 43;
    ts.nanoseconds = 0;
    lt.nanosecondsLo = ns_diff;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsHi = 0;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo = ns_diff;

    EXPECT_CALL(*reader_mock, GetAccessor()).WillRepeatedly(ReturnRef(*reader_mock));
    EXPECT_CALL(*reader_mock, GetName()).WillRepeatedly(Return(shmem_name));
    EXPECT_CALL(*reader_mock, Open()).Times(1);
    EXPECT_CALL(*reader_mock, lock()).Times(1);
    EXPECT_CALL(*reader_mock, Read(An<TSync_TimeStampType&>()))
            .WillRepeatedly(DoAll(SetArgReferee<0>(ts), Return(true)));
    EXPECT_CALL(*reader_mock, Read(An<TSync_VirtualLocalTimeType&>()))
        .WillRepeatedly(DoAll(SetArgReferee<0>(lt), Return(true)));
    EXPECT_CALL(*reader_mock, unlock()).Times(1);

    // return real reader for handling of timebase mappings
    // reader_factory_mock_return_real_reader = true;
    auto ts1 = stbc.GetCurrentTime();
    // reader_factory_mock_return_real_reader = false;

    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo += ns_diff;

    EXPECT_CALL(*reader_mock, Open()).Times(1);
    EXPECT_CALL(*reader_mock, lock()).Times(1);
    EXPECT_CALL(*reader_mock, Read(An<TSync_TimeStampType&>())).WillOnce(DoAll(SetArgReferee<0>(ts), Return(true)));
    EXPECT_CALL(*reader_mock, Read(An<TSync_VirtualLocalTimeType&>()))
        .WillOnce(DoAll(SetArgReferee<0>(lt), Return(true)));
    EXPECT_CALL(*reader_mock, unlock()).Times(1);

    auto ts2 = stbc.GetCurrentTime();

    std::chrono::nanoseconds nsHelper(ns_diff);

    auto d_cmp =
        std::chrono::duration_cast<Timestamp::duration>(ts1.time_since_epoch() + std::chrono::nanoseconds(ns_diff));

    ASSERT_EQ(d_cmp.count(), ts2.time_since_epoch().count());
}

TEST_F(SynchronizedTimeBaseConsumerFixture, GetCurrentTime_OnReaderFailInvalidVlt_SucceedsWithZeroTimestamp) {
    ara::core::StringView shmem_name("/two");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer2"));
    auto reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());

    EXPECT_CALL(*reader_mock, GetAccessor()).WillRepeatedly(ReturnRef(*reader_mock));
    EXPECT_CALL(*reader_mock, GetName()).WillRepeatedly(Return(shmem_name));
    EXPECT_CALL(*reader_mock, Read(An<TSync_VirtualLocalTimeType&>())).WillOnce(Return(false));

    auto ts1 = stbc.GetCurrentTime();

    ASSERT_EQ(Timestamp::duration::zero(), ts1.time_since_epoch());
}

TEST_F(SynchronizedTimeBaseConsumerFixture, GetCurrentTime_OnGetPtpOpenTimebaseFailure_ReturnsZeroTimestamp) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));
    auto reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());
    tsync_ptp_lib_mock_return_invalid_handle = true;

    EXPECT_CALL(*reader_mock, GetAccessor()).WillOnce(ReturnRef(*reader_mock));
    EXPECT_CALL(*reader_mock, GetName()).WillRepeatedly(Return(shmem_name));
    auto ts1 = stbc.GetCurrentTime();

    ASSERT_EQ(Timestamp::duration::zero(), ts1.time_since_epoch());
}

TEST_F(SynchronizedTimeBaseConsumerFixture, GetCurrentTime_OnTimeStampTypeFalse_SucceedsWithZeroTimestamp) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));
    auto reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());

    EXPECT_CALL(*reader_mock, GetAccessor()).WillRepeatedly(ReturnRef(*reader_mock));
    EXPECT_CALL(*reader_mock, GetName()).WillOnce(Return(shmem_name));
    EXPECT_CALL(*reader_mock, Open()).Times(1);
    EXPECT_CALL(*reader_mock, lock()).Times(1);
    EXPECT_CALL(*reader_mock, Read(An<TSync_TimeStampType&>())).WillOnce(Return(false));

    auto ts1 = stbc.GetCurrentTime();

    ASSERT_EQ(Timestamp::duration::zero(), ts1.time_since_epoch());
}

// TODO: The following 4 tests could be converted to a parametrized test
TEST_F(SynchronizedTimeBaseConsumerFixture, GetTimeWithStatus_Succeeds) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));
    auto reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());

    const Byte ud_arr[3] = {Byte(static_cast<unsigned char>(1)), Byte(static_cast<unsigned char>(2)),
                            Byte(static_cast<unsigned char>(3))};
    ara::core::Span<const Byte> ud_span = ud_arr;

    EXPECT_CALL(*reader_mock, GetAccessor()).WillRepeatedly(ReturnRef(*reader_mock));
    EXPECT_CALL(*reader_mock, GetName()).WillRepeatedly(Return(shmem_name));
    EXPECT_CALL(*reader_mock, SetPosition(_)).WillRepeatedly(Return(true));
    EXPECT_CALL(*reader_mock, Read(An<ara::core::Span<const Byte>&>())).WillOnce(DoAll(SetArgReferee<0>(ud_span), Return(true)));

    auto status = stbc.GetTimeWithStatus();
    auto ud = status.GetUserData();

    ASSERT_EQ(ud, ud_span);
}

TEST_F(SynchronizedTimeBaseConsumerFixture, GetTimeWithStatus_WithEmptyUserData_Succeeds) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));
    auto reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());

    ara::core::Span<const Byte> ud_span;
    ara::core::Span<const Byte> empty_span;

    EXPECT_CALL(*reader_mock, GetAccessor()).WillRepeatedly(ReturnRef(*reader_mock));
    EXPECT_CALL(*reader_mock, GetName()).WillRepeatedly(Return(shmem_name));
    EXPECT_CALL(*reader_mock, SetPosition(_))
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*reader_mock, Read(empty_span)).WillOnce(DoAll(SetArgReferee<0>(ud_span), Return(true)));

    auto status = stbc.GetTimeWithStatus();
    auto ud = status.GetUserData();

    ASSERT_TRUE(ud.empty());
}

TEST_F(SynchronizedTimeBaseConsumerFixture, GetTimeWithStatus_WithOneByteUserData_Succeeds) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));
    auto reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());

    const Byte ud_arr[1] = {Byte(static_cast<unsigned char>(1))};
    ara::core::Span<const Byte> ud_span = ud_arr;
    ara::core::Span<const Byte> empty_span;

    EXPECT_CALL(*reader_mock, GetAccessor()).WillRepeatedly(ReturnRef(*reader_mock));
    EXPECT_CALL(*reader_mock, GetName()).WillRepeatedly(Return(shmem_name));
    EXPECT_CALL(*reader_mock, SetPosition(_)).WillRepeatedly(Return(true));
    EXPECT_CALL(*reader_mock, Read(empty_span)).WillOnce(DoAll(SetArgReferee<0>(ud_span), Return(true)));

    auto status = stbc.GetTimeWithStatus();
    auto ud = status.GetUserData();

    ASSERT_EQ(ud, ud_span);
}

TEST_F(SynchronizedTimeBaseConsumerFixture, GetTimeWithStatus_WithTwoByteUserData_Succeeds) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));
    auto reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());

    const Byte ud_arr[2] = {Byte(static_cast<unsigned char>(1)), Byte(static_cast<unsigned char>(2))};
    ara::core::Span<const Byte> ud_span = ud_arr;
    ara::core::Span<const Byte> empty_span;

    EXPECT_CALL(*reader_mock, GetAccessor()).WillRepeatedly(ReturnRef(*reader_mock));
    EXPECT_CALL(*reader_mock, GetName()).WillRepeatedly(Return(shmem_name));
    EXPECT_CALL(*reader_mock, SetPosition(_)).WillRepeatedly(Return(true));
    EXPECT_CALL(*reader_mock, Read(empty_span)).WillOnce(DoAll(SetArgReferee<0>(ud_span), Return(true)));

    auto status = stbc.GetTimeWithStatus();
    auto ud = status.GetUserData();

    ASSERT_EQ(ud, ud_span);
}

TEST_F(SynchronizedTimeBaseConsumerFixture, GetTimeWithStatus_OnNotSynchronized_SucceedsWithCorrectStatus) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));
    auto reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());

    // None of the status bits set
    TSync_TimeBaseStatusType status_to_inject = 0u;

    EXPECT_CALL(*reader_mock, GetAccessor()).WillRepeatedly(ReturnRef(*reader_mock));
    EXPECT_CALL(*reader_mock, GetName()).WillRepeatedly(Return(shmem_name));
    EXPECT_CALL(*reader_mock, Read(An<TSync_TimeBaseStatusType&>()))
        .WillOnce(DoAll(SetArgReferee<0>(status_to_inject), Return(true)));
    auto status = stbc.GetTimeWithStatus();

    ASSERT_EQ(SynchronizationStatus::kNotSynchronizedUntilStartup, status.GetSynchronizationStatus());
}

TEST_F(SynchronizedTimeBaseConsumerFixture, GetTimeWithStatus_OnTimeout_SucceedsWithCorrectStatus) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));
    auto reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());

    // Mock Timeout
    TSync_TimeBaseStatusType status_to_inject = (1 << TIMEBASE_STATUS_BIT_TIMEOUT);

    EXPECT_CALL(*reader_mock, GetAccessor()).WillRepeatedly(ReturnRef(*reader_mock));
    EXPECT_CALL(*reader_mock, GetName()).WillRepeatedly(Return(shmem_name));
    EXPECT_CALL(*reader_mock, Read(An<TSync_TimeBaseStatusType&>()))
        .WillOnce(DoAll(SetArgReferee<0>(status_to_inject), Return(true)));
    auto status = stbc.GetTimeWithStatus();

    ASSERT_EQ(SynchronizationStatus::kTimeOut, status.GetSynchronizationStatus());
}

TEST_F(SynchronizedTimeBaseConsumerFixture, GetTimeWithStatus_OnNotSynchronizedToGateway_SucceedsWithCorrectStatus) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));
    auto reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());

    // Mock SynctoGateway
    TSync_TimeBaseStatusType status_to_inject = (1 << TIMEBASE_STATUS_BIT_SYNC_TO_GATEWAY);

    EXPECT_CALL(*reader_mock, GetAccessor()).WillRepeatedly(ReturnRef(*reader_mock));
    EXPECT_CALL(*reader_mock, GetName()).WillRepeatedly(Return(shmem_name));
    EXPECT_CALL(*reader_mock, Read(An<TSync_TimeBaseStatusType&>()))
        .WillOnce(DoAll(SetArgReferee<0>(status_to_inject), Return(true)));
    auto status = stbc.GetTimeWithStatus();

    ASSERT_EQ(SynchronizationStatus::kSynchToGateway, status.GetSynchronizationStatus());
}

TEST_F(SynchronizedTimeBaseConsumerFixture, GetTimeWithStatus_OnSynchronized_SucceedsWithCorrectStatus) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));
    auto reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());

    // Mock GlobalSync
    TSync_TimeBaseStatusType status_to_inject = (1 << TIMEBASE_STATUS_BIT_GLOBAL_SYNC);

    EXPECT_CALL(*reader_mock, GetAccessor()).WillRepeatedly(ReturnRef(*reader_mock));
    EXPECT_CALL(*reader_mock, GetName()).WillRepeatedly(Return(shmem_name));
    EXPECT_CALL(*reader_mock, Read(An<TSync_TimeBaseStatusType&>()))
        .WillOnce(DoAll(SetArgReferee<0>(status_to_inject), Return(true)));
    auto status = stbc.GetTimeWithStatus();

    ASSERT_EQ(SynchronizationStatus::kSynchronized, status.GetSynchronizationStatus());
}

TEST_F(SynchronizedTimeBaseConsumerFixture, GetTimeWithStatus_OnReadStatusFailure_FailWithInvalidStatus) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));
    auto reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());

    // Mock GlobalSync
    TSync_TimeBaseStatusType status_to_inject = 2u;

    EXPECT_CALL(*reader_mock, GetAccessor()).WillRepeatedly(ReturnRef(*reader_mock));
    EXPECT_CALL(*reader_mock, GetName()).WillRepeatedly(Return(shmem_name));
    EXPECT_CALL(*reader_mock, Read(An<TSync_TimeBaseStatusType&>()))
        .WillOnce(DoAll(SetArgReferee<0>(status_to_inject), Return(false)));
    auto status = stbc.GetTimeWithStatus();

    ASSERT_EQ(SynchronizationStatus::kNotSynchronizedUntilStartup, status.GetSynchronizationStatus());
}

TEST_F(SynchronizedTimeBaseConsumerFixture, GetTimeWithStatus_OnEmptyUserData_Succeeds) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));
    auto reader_mock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());

    ara::core::Span<const Byte> empty_span;

    EXPECT_CALL(*reader_mock, GetAccessor()).WillRepeatedly(ReturnRef(*reader_mock));
    EXPECT_CALL(*reader_mock, GetName()).WillRepeatedly(Return(shmem_name));
    EXPECT_CALL(*reader_mock, SetPosition(_))
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*reader_mock, Read(empty_span)).WillOnce(Return(false));

    auto status = stbc.GetTimeWithStatus();
    auto ud = status.GetUserData();

    ASSERT_EQ(ud, empty_span);
}

TEST_F(SynchronizedTimeBaseConsumerFixture, GetRateDeviation_Succeeds) {
    // Arrange
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));

    // Act
    auto result = stbc.GetRateDeviation();

    // Assert
    ASSERT_EQ(result, 0.0);
}

TEST_F(SynchronizedTimeBaseConsumerFixture, RegisterStatusChangeNotifier_Succeeds) {
    // Arrange
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));

    // Act and assert
    EXPECT_NO_THROW(stbc.RegisterStatusChangeNotifier(nullptr));
}

TEST_F(SynchronizedTimeBaseConsumerFixture, UnregisterStatusChangeNotifier_Succeeds) {
    // Arrange
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));

    // Act and assert
    EXPECT_NO_THROW(stbc.UnregisterStatusChangeNotifier());
}

TEST_F(SynchronizedTimeBaseConsumerFixture, RegisterSynchronizationStateChangeNotifier_Succeeds) {
    // Arrange
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));

    // Act and assert
    EXPECT_NO_THROW(stbc.RegisterSynchronizationStateChangeNotifier(nullptr));
}

TEST_F(SynchronizedTimeBaseConsumerFixture, UnregisterSynchronizationStateChangeNotifier_Succeeds) {
    // Arrange
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));

    // Act and assert
    EXPECT_NO_THROW(stbc.UnregisterSynchronizationStateChangeNotifier());
}

TEST_F(SynchronizedTimeBaseConsumerFixture, RegisterTimeLeapNotifier_Succeeds) {
    // Arrange
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));

    // Act and assert
    EXPECT_NO_THROW(stbc.RegisterTimeLeapNotifier(nullptr));
}

TEST_F(SynchronizedTimeBaseConsumerFixture, UnregisterTimeLeapNotifier_Succeeds) {
    // Arrange
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));

    // Act and assert
    EXPECT_NO_THROW(stbc.UnregisterTimeLeapNotifier());
}

TEST_F(SynchronizedTimeBaseConsumerFixture, RegisterTimeValidationNotification_Succeeds) {
    // Arrange

    ConsumerTimeBaseValidationNotificationMock notification;
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));

    // Act and assert
    EXPECT_NO_THROW(stbc.RegisterTimeValidationNotification(notification));
}

TEST_F(SynchronizedTimeBaseConsumerFixture, UnregisterTimeValidationNotification_Succeeds) {
    // Arrange
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));

    // Act and assert
    EXPECT_NO_THROW(stbc.UnregisterTimeValidationNotification());
}

TEST_F(SynchronizedTimeBaseConsumerFixture, RegisterTimePrecisionMeasurementNotifier_Succeeds) {
    // Arrange
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));

    // Act and assert
    EXPECT_NO_THROW(stbc.RegisterTimePrecisionMeasurementNotifier(nullptr));
}

TEST_F(SynchronizedTimeBaseConsumerFixture, UnregisterTimePrecisionMeasurementNotifier_Succeeds) {
    // Arrange
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("consumer1"));

    // Act and assert
    EXPECT_NO_THROW(stbc.UnregisterTimePrecisionMeasurementNotifier());
}

}  // namespace lib_synchronizedtimebaseconsumer_ut
}  // namespace testing
