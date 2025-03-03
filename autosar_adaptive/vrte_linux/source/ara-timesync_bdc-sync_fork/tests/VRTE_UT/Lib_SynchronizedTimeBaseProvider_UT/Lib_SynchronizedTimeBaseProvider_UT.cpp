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
/// @file       Lib_SynchronizedTimeBaseProvider_UT.cpp
/// @brief      unit tests the class SynchronizedTimeBaseProvider
//==============================================================================

#include <gmock/gmock.h>

#include <type_traits>

#include "ara/tsync/lib/SynchronizedTimeBaseCommon.h"
#include "ara/tsync/tsync_error_domain.h"
#include "internal/TsyncIdMappingsHandler.h"
#include "matcher_operators.h"
#include "mocks/include/SharedMemTimeBaseReaderMock.h"
#include "mocks/include/SharedMemTimeBaseWriterMock.h"

#define private public
// class under test
#include "ara/tsync/synchronized_time_base_provider.h"
#undef private

using namespace ara::tsync;
using namespace testing;

class SynchronizedTimeBaseProviderFixture : public ::testing::Test {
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
extern TSync_ReturnType tsync_transmit_global_time_retrun_value;

namespace testing {
namespace lib_synchronizedtimebaseprovider_ut {

TEST(SynchronizedTimeBaseProvider, Ctor_Initialized_ReaderExist) {
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("one"));
    ASSERT_NE(stbp.time_base_writer_.get(), nullptr);
}

TEST(SynchronizedTimeBaseProvider, Dtor_Deinitialized_ReaderNotExist) {
    SynchronizedTimeBaseProvider* stbp = new SynchronizedTimeBaseProvider(ara::core::InstanceSpecifier("test"));
    delete stbp;
}

TEST(SynchronizedTimeBaseProvider, MoveCtor_PointerMoved_Success) {
    SynchronizedTimeBaseProvider stbp1(ara::core::InstanceSpecifier("test1"));
    auto writer = stbp1.time_base_writer_.get();
    auto reader = stbp1.time_base_reader_.get();
    ASSERT_NE(writer, nullptr);
    ASSERT_NE(reader, nullptr);
    SynchronizedTimeBaseProvider stbp2(std::move(stbp1));
    ASSERT_EQ(stbp1.time_base_writer_, nullptr);
    ASSERT_EQ(stbp1.time_base_reader_, nullptr);
    ASSERT_EQ(writer, stbp2.time_base_writer_.get());
    ASSERT_EQ(reader, stbp2.time_base_reader_.get());
}

TEST(SynchronizedTimeBaseProvider, Move_PointerMoved_Success) {
    SynchronizedTimeBaseProvider stbp1(ara::core::InstanceSpecifier("test1"));
    auto writer = stbp1.time_base_writer_.get();
    auto reader = stbp1.time_base_reader_.get();
    ASSERT_NE(writer, nullptr);
    ASSERT_NE(reader, nullptr);
    SynchronizedTimeBaseProvider stbp2(ara::core::InstanceSpecifier("test2"));
    ASSERT_NE(writer, stbp2.time_base_writer_.get());
    ASSERT_NE(reader, stbp2.time_base_reader_.get());
    stbp2 = std::move(stbp1);
    ASSERT_EQ(stbp1.time_base_writer_, nullptr);
    ASSERT_EQ(stbp1.time_base_reader_, nullptr);
    ASSERT_EQ(writer, stbp2.time_base_writer_.get());
    ASSERT_EQ(reader, stbp2.time_base_reader_.get());
}

TEST_F(SynchronizedTimeBaseProviderFixture, GetCurrentTime_SuccessCase_TimeObtainedCorrect) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("one"));
    SharedMemTimeBaseReaderMock* readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbp.time_base_reader_.get());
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

    Timestamp ts1 = stbp.GetCurrentTime();

    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo += ns_diff;

    EXPECT_CALL(*readerMock, Open()).Times(1);
    EXPECT_CALL(*readerMock, lock()).Times(1);
    EXPECT_CALL(*readerMock, Read(_, sizeof(TSync_TimeStampType))).WillOnce(DoAll(SetArgPointee<0>(&ts), Return(true)));
    EXPECT_CALL(*readerMock, Read(_, sizeof(TSync_VirtualLocalTimeType)))
        .WillOnce(DoAll(SetArgPointee<0>(&lt), Return(true)));
    EXPECT_CALL(*readerMock, unlock()).Times(1);

    Timestamp ts2 = stbp.GetCurrentTime();

    std::chrono::nanoseconds nsHelper(ns_diff);

    auto d_cmp =
        std::chrono::duration_cast<Timestamp::duration>(ts1.time_since_epoch() + std::chrono::nanoseconds(ns_diff));

    ASSERT_EQ(d_cmp.count(), ts2.time_since_epoch().count());
}

TEST_F(SynchronizedTimeBaseProviderFixture, GetCurrentTime_ReaderFailInvalidTimebase_ZeroTimebase) {
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("three"));
    SharedMemTimeBaseReaderMock* readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbp.time_base_reader_.get());

    EXPECT_CALL(*readerMock, GetAccessor()).WillRepeatedly(testing::ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, GetName()).WillOnce(testing::Return("/three"));

    Timestamp ts1 = stbp.GetCurrentTime();

    ASSERT_EQ(Timestamp::duration::zero(), ts1.time_since_epoch());
}

TEST_F(SynchronizedTimeBaseProviderFixture, GetCurrentTime_ReaderFail_ZeroTimebase) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("one"));
    SharedMemTimeBaseReaderMock* readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbp.time_base_reader_.get());
    TSync_TimeStampType ts = {};

    EXPECT_CALL(*readerMock, GetAccessor()).WillRepeatedly(testing::ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, GetName()).WillRepeatedly(testing::Return(shmem_name));
    EXPECT_CALL(*readerMock, Open()).Times(1);
    EXPECT_CALL(*readerMock, lock()).Times(1);
    EXPECT_CALL(*readerMock, Read(_, sizeof(TSync_TimeStampType))).WillOnce(DoAll(SetArgPointee<0>(&ts), Return(true)));
    EXPECT_CALL(*readerMock, Read(_, sizeof(TSync_VirtualLocalTimeType)))
        .WillOnce(DoAll(SetArgPointee<0>(nullptr), Return(false)));
    EXPECT_CALL(*readerMock, unlock()).Times(1);

    Timestamp ts1 = stbp.GetCurrentTime();

    ASSERT_EQ(Timestamp::duration::zero(), ts1.time_since_epoch());
}

TEST_F(SynchronizedTimeBaseProviderFixture, GetCurrentTime_GetPtpTimebaseIdFail_ZeroTimebase) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("one"));
    SharedMemTimeBaseReaderMock* readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbp.time_base_reader_.get());
    tsync_ptp_return_invalid_handle = true;

    EXPECT_CALL(*readerMock, GetAccessor()).WillOnce(testing::ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, GetName()).WillRepeatedly(testing::Return(shmem_name));

    Timestamp ts1 = stbp.GetCurrentTime();

    ASSERT_EQ(Timestamp::duration::zero(), ts1.time_since_epoch());
}

TEST_F(SynchronizedTimeBaseProviderFixture, GetCurrentTime_TimeStampTypeFalse_TimeStampZero) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbc(ara::core::InstanceSpecifier("one"));
    SharedMemTimeBaseReaderMock* readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());
    tsync_ptp_return_invalid_handle = false;

    EXPECT_CALL(*readerMock, GetAccessor()).WillRepeatedly(testing::ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, Open()).Times(1);
    EXPECT_CALL(*readerMock, lock()).Times(1);
    EXPECT_CALL(*readerMock, GetName()).WillOnce(testing::Return(shmem_name));
    EXPECT_CALL(*readerMock, Read(_, sizeof(TSync_TimeStampType))).WillOnce(Return(false));
    std::cout << __func__ << " " << __LINE__ << std::endl;
    Timestamp ts1 = stbc.GetCurrentTime();
    std::cout << __func__ << " " << __LINE__ << std::endl;
    ASSERT_EQ(Timestamp::duration::zero(), ts1.time_since_epoch());
}

TEST_F(SynchronizedTimeBaseProviderFixture, UpdateTime_Success) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("one"));
    SharedMemTimeBaseWriterMock* writerMock = static_cast<SharedMemTimeBaseWriterMock*>(stbp.time_base_writer_.get());

    // setup of ptp lib mock
    uint32_t ns_diff = 100000;
    tsync_ptp_return_invalid_handle = false;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsHi = 0;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo = ns_diff;

    std::chrono::nanoseconds ts_ns(56789);
    Timestamp ts{ts_ns};
    TSync_TimeStampType tst = SynchronizedTimeBaseCommon::GetTimestampFromNs(ts_ns);
    ara::core::Array<ara::core::Byte, 4> span_data = {ara::core::Byte(3), ara::core::Byte(1), ara::core::Byte(2),
                                                      ara::core::Byte(3)};
    ara::core::Span<const ara::core::Byte> byte_span(span_data);

    EXPECT_CALL(*writerMock, GetAccessor()).WillRepeatedly(testing::ReturnRef(*writerMock));
    EXPECT_CALL(*writerMock, GetName()).WillRepeatedly(testing::Return(shmem_name));
    EXPECT_CALL(*writerMock, Open()).Times(1);
    EXPECT_CALL(*writerMock, lock()).Times(1);
    EXPECT_CALL(*writerMock, Write(Matcher<const TSync_TimeStampType&>(tst))).WillOnce(testing::Return(true));
    EXPECT_CALL(*writerMock, Write(Matcher<const TSync_VirtualLocalTimeType&>(tsync_ptp_lib_mock_vlt_to_inject)))
        .WillOnce(testing::Return(true));
    EXPECT_CALL(*writerMock, Write(Matcher<const ara::core::Span<const ara::core::Byte>&>(_)))
        .WillOnce(testing::Return(true));
    EXPECT_CALL(*writerMock, unlock()).Times(1);

    ara::core::Result<void> res = stbp.UpdateTime(ts, byte_span);
    ASSERT_TRUE(res.HasValue());

    // a bit of a sanity check here to verify symmetry of UpdateTime and GetCurrentTime
    SharedMemTimeBaseReaderMock* readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbp.time_base_reader_.get());

    EXPECT_CALL(*readerMock, GetAccessor()).WillRepeatedly(testing::ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, Open()).Times(1);
    EXPECT_CALL(*readerMock, lock()).Times(1);
    EXPECT_CALL(*readerMock, Read(_, sizeof(TSync_TimeStampType)))
        .WillOnce(DoAll(SetArgPointee<0>(&tst), Return(true)));
    EXPECT_CALL(*readerMock, Read(_, sizeof(TSync_VirtualLocalTimeType)))
        .WillOnce(DoAll(SetArgPointee<0>(&tsync_ptp_lib_mock_vlt_to_inject), Return(true)));
    EXPECT_CALL(*readerMock, unlock()).Times(1);

    Timestamp ts_read = stbp.GetCurrentTime();

    ASSERT_EQ(ts.time_since_epoch(), ts_read.time_since_epoch());
}

TEST_F(SynchronizedTimeBaseProviderFixture, UpdateTime_Failure_InvalidTimebase) {
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("three"));
    SharedMemTimeBaseWriterMock* writerMock = static_cast<SharedMemTimeBaseWriterMock*>(stbp.time_base_writer_.get());

    EXPECT_CALL(*writerMock, GetAccessor()).WillRepeatedly(testing::ReturnRef(*writerMock));
    EXPECT_CALL(*writerMock, GetName()).WillOnce(testing::Return("/three"));

    Timestamp ts{std::chrono::nanoseconds(56789)};

    ara::core::Result<void> res = stbp.UpdateTime(ts);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), TsyncErrc::kDaemonConnectionLost);
}

TEST_F(SynchronizedTimeBaseProviderFixture, UpdateTime_Failure_OnVltRead) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("one"));
    SharedMemTimeBaseWriterMock* writerMock = static_cast<SharedMemTimeBaseWriterMock*>(stbp.time_base_writer_.get());

    TSync_TimeStampType tst = {};
    tsync_ptp_return_invalid_handle = false;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsHi = 0;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo = 0;

    EXPECT_CALL(*writerMock, GetAccessor()).WillRepeatedly(testing::ReturnRef(*writerMock));
    EXPECT_CALL(*writerMock, GetName()).WillRepeatedly(testing::Return(shmem_name));
    EXPECT_CALL(*writerMock, Open()).Times(1);
    EXPECT_CALL(*writerMock, lock()).Times(1);
    EXPECT_CALL(*writerMock, Write(Matcher<const TSync_TimeStampType&>(tst))).WillOnce(testing::Return(true));
    EXPECT_CALL(*writerMock, Write(Matcher<const TSync_VirtualLocalTimeType&>(tsync_ptp_lib_mock_vlt_to_inject)))
        .WillOnce(testing::Return(false));
    EXPECT_CALL(*writerMock, unlock()).Times(1);

    Timestamp ts{std::chrono::nanoseconds(0)};

    ara::core::Result<void> res = stbp.UpdateTime(ts);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), TsyncErrc::kDaemonConnectionLost);
}

TEST_F(SynchronizedTimeBaseProviderFixture, UpdateTime_Failure_OnGetPtpTimebaseId) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("one"));
    SharedMemTimeBaseWriterMock* writerMock = static_cast<SharedMemTimeBaseWriterMock*>(stbp.time_base_writer_.get());
    tsync_ptp_return_invalid_handle = true;

    EXPECT_CALL(*writerMock, GetAccessor()).WillOnce(testing::ReturnRef(*writerMock));
    EXPECT_CALL(*writerMock, GetName()).WillRepeatedly(testing::Return(shmem_name));

    Timestamp ts{std::chrono::nanoseconds(0)};
    ara::core::Result<void> res = stbp.UpdateTime(ts);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), TsyncErrc::kDaemonConnectionLost);
}

TEST_F(SynchronizedTimeBaseProviderFixture, SetTime_Success) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("one"));
    SharedMemTimeBaseWriterMock* writerMock = static_cast<SharedMemTimeBaseWriterMock*>(stbp.time_base_writer_.get());

    // setup of ptp lib mock
    uint32_t ns_diff = 100000;
    tsync_ptp_return_invalid_handle = false;
    tsync_transmit_global_time_retrun_value = E_OK;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsHi = 0;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo = ns_diff;

    std::chrono::nanoseconds ts_ns(56789);
    Timestamp ts{ts_ns};
    TSync_TimeStampType tst = SynchronizedTimeBaseCommon::GetTimestampFromNs(ts_ns);

    ara::core::Array<ara::core::Byte, 4> span_data = {ara::core::Byte(3), ara::core::Byte(1), ara::core::Byte(2),
                                                      ara::core::Byte(3)};
    ara::core::Span<const ara::core::Byte> byte_span(span_data);

    // expected calls from successful UpdateTime call
    EXPECT_CALL(*writerMock, GetAccessor()).WillRepeatedly(testing::ReturnRef(*writerMock));
    EXPECT_CALL(*writerMock, GetName()).WillRepeatedly(testing::Return(shmem_name));
    EXPECT_CALL(*writerMock, Open()).Times(1);
    EXPECT_CALL(*writerMock, lock()).Times(1);
    EXPECT_CALL(*writerMock, Write(Matcher<const TSync_TimeStampType&>(tst))).WillOnce(testing::Return(true));
    EXPECT_CALL(*writerMock, Write(Matcher<const TSync_VirtualLocalTimeType&>(tsync_ptp_lib_mock_vlt_to_inject)))
        .WillOnce(testing::Return(true));
    EXPECT_CALL(*writerMock, Write(Matcher<const ara::core::Span<const ara::core::Byte>&>(_)))
        .WillOnce(testing::Return(true));

    EXPECT_CALL(*writerMock, unlock()).Times(1);

    ara::core::Result<void> res = stbp.SetTime(ts, byte_span);
    ASSERT_TRUE(res.HasValue());
}

TEST_F(SynchronizedTimeBaseProviderFixture, SetTime_Failure_OnUpdateTime) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("one"));
    SharedMemTimeBaseWriterMock* writerMock = static_cast<SharedMemTimeBaseWriterMock*>(stbp.time_base_writer_.get());
    tsync_ptp_return_invalid_handle = true;

    // expected calls from unsuccessful UpdateTime due to invalid_handle
    EXPECT_CALL(*writerMock, GetAccessor()).WillOnce(testing::ReturnRef(*writerMock));
    EXPECT_CALL(*writerMock, GetName()).WillRepeatedly(testing::Return(shmem_name));

    Timestamp ts{std::chrono::nanoseconds(0)};
    ara::core::Result<void> res = stbp.SetTime(ts);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), TsyncErrc::kDaemonConnectionLost);
}

TEST_F(SynchronizedTimeBaseProviderFixture, SetTime_Failure_OnTransmitGlobalTime) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("one"));
    SharedMemTimeBaseWriterMock* writerMock = static_cast<SharedMemTimeBaseWriterMock*>(stbp.time_base_writer_.get());

    // setup of ptp lib mock
    uint32_t ns_diff = 100000;
    tsync_ptp_return_invalid_handle = false;
    tsync_transmit_global_time_retrun_value = E_NOT_OK;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsHi = 0;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo = ns_diff;

    std::chrono::nanoseconds ts_ns(56789);
    Timestamp ts{ts_ns};
    TSync_TimeStampType tst = SynchronizedTimeBaseCommon::GetTimestampFromNs(ts_ns);
    ara::core::Array<ara::core::Byte, 4> span_data = {ara::core::Byte(3), ara::core::Byte(1), ara::core::Byte(2),
                                                      ara::core::Byte(3)};
    ara::core::Span<const ara::core::Byte> byte_span(span_data);

    // expected calls from successful UpdateTime call
    EXPECT_CALL(*writerMock, GetAccessor()).WillRepeatedly(testing::ReturnRef(*writerMock));
    EXPECT_CALL(*writerMock, GetName()).WillRepeatedly(testing::Return(shmem_name));
    EXPECT_CALL(*writerMock, Open()).Times(1);
    EXPECT_CALL(*writerMock, lock()).Times(1);
    EXPECT_CALL(*writerMock, Write(Matcher<const TSync_TimeStampType&>(tst))).WillOnce(testing::Return(true));
    EXPECT_CALL(*writerMock, Write(Matcher<const TSync_VirtualLocalTimeType&>(tsync_ptp_lib_mock_vlt_to_inject)))
        .WillOnce(testing::Return(true));
    EXPECT_CALL(*writerMock, Write(Matcher<const ara::core::Span<const ara::core::Byte>&>(_)))
        .WillOnce(testing::Return(true));
    EXPECT_CALL(*writerMock, unlock()).Times(1);

    ara::core::Result<void> res = stbp.SetTime(ts, byte_span);
    ASSERT_EQ(res.Error(), TsyncErrc::kDaemonConnectionLost);
}

TEST_F(SynchronizedTimeBaseProviderFixture, SetGetUserData_Success) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("one"));
    SharedMemTimeBaseWriterMock* writerMock = static_cast<SharedMemTimeBaseWriterMock*>(stbp.time_base_writer_.get());

    ara::core::Array<ara::core::Byte, 4> span_data = {ara::core::Byte(3), ara::core::Byte(1), ara::core::Byte(2),
                                                      ara::core::Byte(3)};
    ara::core::Span<const ara::core::Byte> byte_span(span_data);
    TSync_UserDataType ud = SynchronizedTimeBaseCommon::GetUserDataFromByteSpan(byte_span);

    EXPECT_CALL(*writerMock, GetAccessor()).WillRepeatedly(testing::ReturnRef(*writerMock));
    EXPECT_CALL(*writerMock, GetName()).WillRepeatedly(testing::Return(shmem_name));
    EXPECT_CALL(*writerMock, Open()).Times(1);
    EXPECT_CALL(*writerMock, lock()).Times(1);
    EXPECT_CALL(*writerMock, Skip(sizeof(TSync_TimeStampType) + sizeof(TSync_VirtualLocalTimeType)))
        .WillOnce(testing::Return(true));
    EXPECT_CALL(*writerMock, Write(Matcher<const TSync_UserDataType&>(ud))).WillOnce(testing::Return(true));
    EXPECT_CALL(*writerMock, unlock()).Times(1);

    ara::core::Result<void> res = stbp.SetUserData(byte_span);
    ASSERT_TRUE(res.HasValue());

    SharedMemTimeBaseReaderMock* readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbp.time_base_reader_.get());

    EXPECT_CALL(*readerMock, GetAccessor()).WillRepeatedly(testing::ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, Open()).Times(1);
    EXPECT_CALL(*readerMock, lock()).Times(1);
    EXPECT_CALL(*readerMock, Skip(sizeof(TSync_TimeStampType) + sizeof(TSync_VirtualLocalTimeType)))
        .WillOnce(testing::Return(true));
    EXPECT_CALL(*readerMock, Read(Matcher<ara::core::Span<const ara::core::Byte>&>(_))).WillOnce(testing::Return(true));
    EXPECT_CALL(*readerMock, unlock()).Times(1);

    stbp.GetUserData();
}

TEST_F(SynchronizedTimeBaseProviderFixture, SetGetUserData_Failure) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("one"));
    SharedMemTimeBaseWriterMock* writerMock = static_cast<SharedMemTimeBaseWriterMock*>(stbp.time_base_writer_.get());

    ara::core::Array<ara::core::Byte, 4> span_data = {ara::core::Byte(3), ara::core::Byte(1), ara::core::Byte(2),
                                                      ara::core::Byte(3)};
    ara::core::Span<const ara::core::Byte> byte_span(span_data);
    TSync_UserDataType ud = SynchronizedTimeBaseCommon::GetUserDataFromByteSpan(byte_span);

    EXPECT_CALL(*writerMock, GetAccessor()).WillRepeatedly(testing::ReturnRef(*writerMock));
    EXPECT_CALL(*writerMock, GetName()).WillRepeatedly(testing::Return(shmem_name));
    EXPECT_CALL(*writerMock, Open()).Times(1);
    EXPECT_CALL(*writerMock, lock()).Times(1);
    EXPECT_CALL(*writerMock, Skip(sizeof(TSync_TimeStampType) + sizeof(TSync_VirtualLocalTimeType)))
        .WillOnce(testing::Return(true));
    EXPECT_CALL(*writerMock, Write(Matcher<const TSync_UserDataType&>(ud))).WillOnce(testing::Return(true));
    EXPECT_CALL(*writerMock, unlock()).Times(1);

    ara::core::Result<void> res = stbp.SetUserData(byte_span);
    ASSERT_TRUE(res.HasValue());

    SharedMemTimeBaseReaderMock* readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbp.time_base_reader_.get());

    EXPECT_CALL(*readerMock, GetAccessor()).WillRepeatedly(testing::ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, Open()).Times(1);
    EXPECT_CALL(*readerMock, lock()).Times(1);
    EXPECT_CALL(*readerMock, Skip(sizeof(TSync_TimeStampType) + sizeof(TSync_VirtualLocalTimeType)))
        .WillOnce(testing::Return(true));
    ;
    EXPECT_CALL(*readerMock, Read(Matcher<ara::core::Span<const ara::core::Byte>&>(_))).WillOnce(testing::Return(true));
    EXPECT_CALL(*readerMock, unlock()).Times(1);

    stbp.GetUserData();
}

// TODO: implement this test alongside with the GetRateDeviation.
TEST_F(SynchronizedTimeBaseProviderFixture, GetRateDeviation_SuccessCase_ReturnsZero) {
    // Arrange
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("one"));

    // Act
    auto result = stbp.GetRateDeviation();

    // Assert
    ASSERT_EQ(result, 0.0);
}

// TODO: implement this test alongside with the SetRateCorrection.
TEST_F(SynchronizedTimeBaseProviderFixture, SetRateCorrectionSuccessCase_ReturnsResultVoidWithoutError) {
    // Arrange
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("one"));

    // Act
    auto result = stbp.SetRateCorrection(1);

    // Assert
    ASSERT_TRUE(result.HasValue());
}

}  // namespace lib_synchronizedtimebaseprovider_ut
}  // namespace testing
