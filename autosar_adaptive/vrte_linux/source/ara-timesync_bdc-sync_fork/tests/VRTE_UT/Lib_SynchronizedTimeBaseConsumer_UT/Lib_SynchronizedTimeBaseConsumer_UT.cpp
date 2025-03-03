// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
///  Copyright (c) 2021-2023 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
//
/// @file       Lib_SynchronizedTimeBaseConsumer_UT.cpp
/// @brief      unit tests the class SynchronizedTimeBaseConsumer
//==============================================================================

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <iostream>
#include <mutex>
#include <type_traits>

#include "bosch/vrte/tsync/tsync_ptp_lib_types.h"
#include "internal/TimeBaseReaderFactory.h"
#include "internal/TsyncIdMappingsHandler.h"
#include "matcher_operators.h"
#include "mocks/include/ConsumerTimeBaseValidationNotificationMock.h"
#include "mocks/include/SharedMemTimeBaseReaderMock.h"

#define private public
// class under test
#include "ara/tsync/synchronized_time_base_consumer.h"
#undef private

using ara::core::Byte;
using ara::core::Span;

using namespace ara::tsync;
using namespace testing;

class SynchronizedTimeBaseConsumerFixture : public ::testing::Test {
   public:
    void SetUp() override {
        mappings_handler_.AddMapping(1, "/one");
        mappings_handler_.AddMapping(2, "/two");
        mappings_handler_.CommitMappingsToSharedMemory();
    }

    void TearDown() override {
        mappings_handler_.UnlinkSharedMemory();
    }

    TsyncIdMappingsHandler mappings_handler_;
};

extern TSync_VirtualLocalTimeType tsync_ptp_lib_mock_vlt_to_inject;
extern bool tsync_ptp_return_invalid_handle;

namespace testing {
namespace lib_synchronizedtimebaseconsumer_ut {

TEST(SynchronizedTimeBaseConsumer, Ctor_Initialized_ReaderExist) {
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("test"));
    // defaults are checked
    ASSERT_NE(stbc.time_base_reader_.get(), nullptr);
}

TEST(SynchronizedTimeBaseConsumer, Dtor_Deinitialized_ReaderNotExist) {
    SynchronizedTimeBaseConsumer* stbc = new SynchronizedTimeBaseConsumer(ara::core::InstanceSpecifier("test"));
    delete stbc;
}

TEST(SynchronizedTimeBaseConsumer, MoveCtor_PointerMoved_Success) {
    SynchronizedTimeBaseConsumer stbc1(ara::core::InstanceSpecifier("test1"));
    // for later comparision
    auto timeBaseReaderPtrComp = stbc1.time_base_reader_.get();
    SynchronizedTimeBaseConsumer stbc2(std::move(stbc1));

    ASSERT_EQ(stbc2.time_base_reader_.get(), timeBaseReaderPtrComp);
    ASSERT_EQ(stbc1.time_base_reader_, nullptr);
}

TEST(SynchronizedTimeBaseConsumer, Move_PointerMoved_Success) {
    SynchronizedTimeBaseConsumer stbc1(ara::core::InstanceSpecifier("test1"));
    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    SynchronizedTimeBaseConsumer stbc2(ara::core::InstanceSpecifier("test2"));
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

TEST_F(SynchronizedTimeBaseConsumerFixture, GetCurrentTime_SuccessCase_TimeObtainedCorrect) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("one"));
    SharedMemTimeBaseReaderMock* readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());
    TSync_TimeStampType ts = {};
    TSync_VirtualLocalTimeType lt = {};
    tsync_ptp_return_invalid_handle = false;

    uint32_t ns_diff = 100000;

    ts.seconds = 43;
    ts.nanoseconds = 0;
    lt.nanosecondsLo = ns_diff;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsHi = 0;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo = ns_diff;

    EXPECT_CALL(*readerMock, GetAccessor()).WillRepeatedly(testing::ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, Open()).Times(1);
    EXPECT_CALL(*readerMock, lock()).Times(1);
    EXPECT_CALL(*readerMock, GetName()).WillOnce(testing::Return(shmem_name));
    EXPECT_CALL(*readerMock, Read(_, sizeof(TSync_TimeStampType))).WillOnce(DoAll(SetArgPointee<0>(&ts), Return(true)));
    EXPECT_CALL(*readerMock, Read(_, sizeof(TSync_VirtualLocalTimeType)))
        .WillOnce(DoAll(SetArgPointee<0>(&lt), Return(true)));
    EXPECT_CALL(*readerMock, unlock()).Times(1);

    Timestamp ts1 = stbc.GetCurrentTime();

    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo += ns_diff;

    EXPECT_CALL(*readerMock, Open()).Times(1);
    EXPECT_CALL(*readerMock, lock()).Times(1);
    EXPECT_CALL(*readerMock, Read(_, sizeof(TSync_TimeStampType))).WillOnce(DoAll(SetArgPointee<0>(&ts), Return(true)));
    EXPECT_CALL(*readerMock, Read(_, sizeof(TSync_VirtualLocalTimeType)))
        .WillOnce(DoAll(SetArgPointee<0>(&lt), Return(true)));
    EXPECT_CALL(*readerMock, unlock()).Times(1);

    Timestamp ts2 = stbc.GetCurrentTime();

    std::chrono::nanoseconds nsHelper(ns_diff);

    auto d_cmp =
        std::chrono::duration_cast<Timestamp::duration>(ts1.time_since_epoch() + std::chrono::nanoseconds(ns_diff));

    ASSERT_EQ(d_cmp.count(), ts2.time_since_epoch().count());
}

TEST_F(SynchronizedTimeBaseConsumerFixture, GetCurrentTime_ReaderFailInvalidTimebase_TimeStampZero) {
    ara::core::StringView shmem_name("/three");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("three"));
    SharedMemTimeBaseReaderMock* readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());

    EXPECT_CALL(*readerMock, GetAccessor()).WillRepeatedly(testing::ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, GetName()).WillRepeatedly(testing::Return(shmem_name));

    Timestamp ts1 = stbc.GetCurrentTime();

    ASSERT_EQ(Timestamp::duration::zero(), ts1.time_since_epoch());
}

TEST_F(SynchronizedTimeBaseConsumerFixture, GetCurrentTime_GetPtpTimebaseIdFail_TimeStampZero) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("one"));
    SharedMemTimeBaseReaderMock* readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());
    tsync_ptp_return_invalid_handle = true;

    EXPECT_CALL(*readerMock, GetAccessor()).WillOnce(testing::ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, GetName()).WillRepeatedly(testing::Return(shmem_name));
    Timestamp ts1 = stbc.GetCurrentTime();

    ASSERT_EQ(Timestamp::duration::zero(), ts1.time_since_epoch());
}

TEST_F(SynchronizedTimeBaseConsumerFixture, GetCurrentTime_TimeStampTypeFalse_TimeStampZero) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("one"));
    SharedMemTimeBaseReaderMock* readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());
    tsync_ptp_return_invalid_handle = false;

    EXPECT_CALL(*readerMock, GetAccessor()).WillRepeatedly(testing::ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, Open()).Times(1);
    EXPECT_CALL(*readerMock, lock()).Times(1);
    EXPECT_CALL(*readerMock, GetName()).WillOnce(testing::Return(shmem_name));
    EXPECT_CALL(*readerMock, Read(_, sizeof(TSync_TimeStampType))).WillOnce(Return(false));

    Timestamp ts1 = stbc.GetCurrentTime();

    ASSERT_EQ(Timestamp::duration::zero(), ts1.time_since_epoch());
}

// TODO: The following 4 tests could be converted to a parametrized test
TEST_F(SynchronizedTimeBaseConsumerFixture, GetTimeWithStatus_SuccessCase_UserDataCorrect) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("one"));
    SharedMemTimeBaseReaderMock* readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());

    const Byte ud_arr[3] = {Byte(static_cast<unsigned char>(1)), Byte(static_cast<unsigned char>(2)),
                            Byte(static_cast<unsigned char>(3))};
    ara::core::Span<const Byte> ud_span = ud_arr;
    ara::core::Span<const Byte> empty_span;

    EXPECT_CALL(*readerMock, GetAccessor()).WillRepeatedly(testing::ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, GetName()).WillRepeatedly(testing::Return(shmem_name));
    EXPECT_CALL(*readerMock, Open()).Times(1);
    EXPECT_CALL(*readerMock, lock()).Times(1);
    EXPECT_CALL(*readerMock, Skip(sizeof(TSync_TimeStampType) + sizeof(TSync_VirtualLocalTimeType)))
        .WillOnce(testing::Return(true));
    EXPECT_CALL(*readerMock, Read(empty_span)).WillOnce(DoAll(SetArgReferee<0>(ud_span), Return(true)));
    EXPECT_CALL(*readerMock, unlock()).Times(1);

    SynchronizedTimeBaseStatus status = stbc.GetTimeWithStatus();
    ara::core::Span<const ara::core::Byte> ud = status.GetUserData();

    ASSERT_EQ(ud, ud_span);
}

TEST_F(SynchronizedTimeBaseConsumerFixture, GetTimeWithStatus_EmptyUserData_Success) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("one"));
    SharedMemTimeBaseReaderMock* readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());

    ara::core::Span<const Byte> ud_span;
    ara::core::Span<const Byte> empty_span;

    EXPECT_CALL(*readerMock, GetAccessor()).WillRepeatedly(testing::ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, GetName()).WillRepeatedly(testing::Return(shmem_name));
    EXPECT_CALL(*readerMock, Open()).Times(1);
    EXPECT_CALL(*readerMock, lock()).Times(1);
    EXPECT_CALL(*readerMock, Skip(sizeof(TSync_TimeStampType) + sizeof(TSync_VirtualLocalTimeType)))
        .WillOnce(testing::Return(true));
    EXPECT_CALL(*readerMock, Read(empty_span)).WillOnce(DoAll(SetArgReferee<0>(ud_span), Return(true)));
    EXPECT_CALL(*readerMock, unlock()).Times(1);

    SynchronizedTimeBaseStatus status = stbc.GetTimeWithStatus();
    ara::core::Span<const ara::core::Byte> ud = status.GetUserData();

    ASSERT_TRUE(ud.empty());
}

TEST_F(SynchronizedTimeBaseConsumerFixture, GetTimeWithStatus_OneByteUserData_Success) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("one"));
    SharedMemTimeBaseReaderMock* readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());

    const Byte ud_arr[1] = {Byte(static_cast<unsigned char>(1))};
    ara::core::Span<const Byte> ud_span = ud_arr;
    ara::core::Span<const Byte> empty_span;

    EXPECT_CALL(*readerMock, GetAccessor()).WillRepeatedly(testing::ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, GetName()).WillRepeatedly(testing::Return(shmem_name));
    EXPECT_CALL(*readerMock, Open()).Times(1);
    EXPECT_CALL(*readerMock, lock()).Times(1);
    EXPECT_CALL(*readerMock, Skip(sizeof(TSync_TimeStampType) + sizeof(TSync_VirtualLocalTimeType)))
        .WillOnce(testing::Return(true));
    EXPECT_CALL(*readerMock, Read(empty_span)).WillOnce(DoAll(SetArgReferee<0>(ud_span), Return(true)));
    EXPECT_CALL(*readerMock, unlock()).Times(1);

    SynchronizedTimeBaseStatus status = stbc.GetTimeWithStatus();
    ara::core::Span<const ara::core::Byte> ud = status.GetUserData();

    ASSERT_EQ(ud, ud_span);
}

TEST_F(SynchronizedTimeBaseConsumerFixture, GetTimeWithStatus_TwoByteUserData_Success) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("one"));
    SharedMemTimeBaseReaderMock* readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());

    const Byte ud_arr[2] = {Byte(static_cast<unsigned char>(1)), Byte(static_cast<unsigned char>(2))};
    ara::core::Span<const Byte> ud_span = ud_arr;
    ara::core::Span<const Byte> empty_span;

    EXPECT_CALL(*readerMock, GetAccessor()).WillRepeatedly(testing::ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, GetName()).WillRepeatedly(testing::Return(shmem_name));
    EXPECT_CALL(*readerMock, Open()).Times(1);
    EXPECT_CALL(*readerMock, lock()).Times(1);
    EXPECT_CALL(*readerMock, Skip(sizeof(TSync_TimeStampType) + sizeof(TSync_VirtualLocalTimeType)))
        .WillOnce(testing::Return(true));
    EXPECT_CALL(*readerMock, Read(empty_span)).WillOnce(DoAll(SetArgReferee<0>(ud_span), Return(true)));
    EXPECT_CALL(*readerMock, unlock()).Times(1);

    SynchronizedTimeBaseStatus status = stbc.GetTimeWithStatus();
    ara::core::Span<const ara::core::Byte> ud = status.GetUserData();

    ASSERT_EQ(ud, ud_span);
}

TEST_F(SynchronizedTimeBaseConsumerFixture, GetUserData_ReaderReadFalse_EmptySpan) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("one"));
    SharedMemTimeBaseReaderMock* readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());

    ara::core::Span<const Byte> empty_span;

    EXPECT_CALL(*readerMock, GetAccessor()).WillRepeatedly(testing::ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, GetName()).WillRepeatedly(testing::Return(shmem_name));
    EXPECT_CALL(*readerMock, Open()).Times(1);
    EXPECT_CALL(*readerMock, lock()).Times(1);
    EXPECT_CALL(*readerMock, Skip(sizeof(TSync_TimeStampType) + sizeof(TSync_VirtualLocalTimeType)))
        .WillOnce(testing::Return(true));
    EXPECT_CALL(*readerMock, Read(empty_span)).WillOnce(Return(false));
    EXPECT_CALL(*readerMock, unlock()).Times(1);

    SynchronizedTimeBaseStatus status = stbc.GetTimeWithStatus();
    ara::core::Span<const ara::core::Byte> ud = status.GetUserData();

    ASSERT_EQ(ud, empty_span);
}

TEST_F(SynchronizedTimeBaseConsumerFixture, GetRateDeviation_SuccessCase_ReturnsZero) {
    // Arrange
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("one"));

    // Act
    auto result = stbc.GetRateDeviation();

    // Assert
    ASSERT_EQ(result, 0.0);
}

TEST_F(SynchronizedTimeBaseConsumerFixture, RegisterStatusChangeNotifier_SuccessCase_DoesntThrow) {
    // Arrange
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("one"));

    // Act and assert
    EXPECT_NO_THROW(stbc.RegisterStatusChangeNotifier(nullptr));
}

TEST_F(SynchronizedTimeBaseConsumerFixture, UnregisterStatusChangeNotifier_SuccessCase_DoesntThrow) {
    // Arrange
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("one"));

    // Act and assert
    EXPECT_NO_THROW(stbc.UnregisterStatusChangeNotifier());
}

TEST_F(SynchronizedTimeBaseConsumerFixture, RegisterSynchronizationStateChangeNotifier_SuccessCase_DoesntThrow) {
    // Arrange
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("one"));

    // Act and assert
    EXPECT_NO_THROW(stbc.RegisterSynchronizationStateChangeNotifier(nullptr));
}

TEST_F(SynchronizedTimeBaseConsumerFixture, UnregisterSynchronizationStateChangeNotifier_SuccessCase_DoesntThrow) {
    // Arrange
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("one"));

    // Act and assert
    EXPECT_NO_THROW(stbc.UnregisterSynchronizationStateChangeNotifier());
}

TEST_F(SynchronizedTimeBaseConsumerFixture, RegisterTimeLeapNotifier_SuccessCase_DoesntThrow) {
    // Arrange
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("one"));

    // Act and assert
    EXPECT_NO_THROW(stbc.RegisterTimeLeapNotifier(nullptr));
}

TEST_F(SynchronizedTimeBaseConsumerFixture, UnregisterTimeLeapNotifier_SuccessCase_DoesntThrow) {
    // Arrange
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("one"));

    // Act and assert
    EXPECT_NO_THROW(stbc.UnregisterTimeLeapNotifier());
}

TEST_F(SynchronizedTimeBaseConsumerFixture, RegisterTimeValidationNotification_SuccessCase_DoesntThrow) {
    // Arrange

    ConsumerTimeBaseValidationNotificationMock notification;
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("one"));

    // Act and assert
    EXPECT_NO_THROW(stbc.RegisterTimeValidationNotification(notification));
}

TEST_F(SynchronizedTimeBaseConsumerFixture, UnregisterTimeValidationNotification_SuccessCase_DoesntThrow) {
    // Arrange
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("one"));

    // Act and assert
    EXPECT_NO_THROW(stbc.UnregisterTimeValidationNotification());
}

TEST_F(SynchronizedTimeBaseConsumerFixture, RegisterTimePrecisionMeasurementNotifier_SuccessCase_DoesntThrow) {
    // Arrange
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("one"));

    // Act and assert
    EXPECT_NO_THROW(stbc.RegisterTimePrecisionMeasurementNotifier(nullptr));
}

TEST_F(SynchronizedTimeBaseConsumerFixture, UnregisterTimePrecisionMeasurementNotifier_SuccessCase_DoesntThrow) {
    // Arrange
    SynchronizedTimeBaseConsumer stbc(ara::core::InstanceSpecifier("one"));

    // Act and assert
    EXPECT_NO_THROW(stbc.UnregisterTimePrecisionMeasurementNotifier());
}

}  // namespace lib_synchronizedtimebaseconsumer_ut
}  // namespace testing
