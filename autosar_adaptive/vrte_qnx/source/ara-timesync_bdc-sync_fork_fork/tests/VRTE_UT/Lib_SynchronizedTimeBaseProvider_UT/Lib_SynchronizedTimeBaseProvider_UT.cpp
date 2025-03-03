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

#include <type_traits>

#include "ara/tsync/lib/SynchronizedTimeBaseCommon.h"
#include "ara/tsync/tsync_error_domain.h"
#include "tsync-utility-lib/TsyncIdMappingsHandler.h"
#include "matcher_operators.h"
#include "mocks/include/TimeBaseReaderFactoryMock.h"
#include "mocks/include/TimeBaseWriterFactoryMock.h"
#include "mocks/include/SharedMemTimeBaseReaderMock.h"
#include "mocks/include/SharedMemTimeBaseWriterMock.h"

#define private public
// class under test
#include "ara/tsync/synchronized_time_base_provider.h"
#undef private

using ara::core::Byte;
using namespace ::ara::tsync;
using ::testing::_;
using ::testing::An;
using ::testing::DoAll;
using ::testing::Return;
using ::testing::ReturnRef;
using ::testing::SetArgPointee;




namespace ara {
namespace tsync {
std::unique_ptr<TimeBaseReaderFactoryMock> reader_factory_mock;
std::unique_ptr<TimeBaseWriterFactoryMock> writer_factory_mock;
extern bool writer_factory_mock_return_real_writer;
extern bool reader_factory_mock_return_real_reader;
extern TsyncIdMappingsHandler mappings_handler;
} // namespace tsync
} // namespace ara

extern TSync_VirtualLocalTimeType tsync_ptp_lib_mock_vlt_to_inject;
extern bool tsync_ptp_lib_mock_return_invalid_handle;
extern TSync_ReturnType tsync_get_current_vlt_return_value;



class SynchronizedTimeBaseProviderFixture : public ::testing::Test {
   public:
    void SetUp() override {
        reader_factory_mock = std::make_unique<TimeBaseReaderFactoryMock>();
        writer_factory_mock = std::make_unique<TimeBaseWriterFactoryMock>();
        ASSERT_TRUE(mappings_handler_.AddDomainMapping(1U, "one"));
        ASSERT_TRUE(mappings_handler_.AddDomainMapping(2U, "two"));
        ASSERT_TRUE(mappings_handler_.AddProviderToDomain(1U, "provider1"));
        ASSERT_TRUE(mappings_handler_.AddProviderToDomain("two", "provider2"));
        reader_factory_mock_return_real_reader = true;
        writer_factory_mock_return_real_writer = true;
        ASSERT_TRUE(mappings_handler_.CommitMappingsToSharedMemory());
        mappings_handler.DoSharedMemoryRead();
        reader_factory_mock_return_real_reader = false;
        writer_factory_mock_return_real_writer = false;
        tsync_ptp_lib_mock_return_invalid_handle = false;
        tsync_get_current_vlt_return_value = E_OK;

        ::ara::core::SetAbortHandler(&AbortHandler);
        ::testing::Mock::AllowLeak(reader_factory_mock.get());
        ::testing::Mock::AllowLeak(writer_factory_mock.get());
    }

    void TearDown() override {
        CleanUp();
    }


    static void CleanUp() {
        reader_factory_mock.reset();
        writer_factory_mock.reset();
    }

    static void AbortHandler() noexcept {
        CleanUp();
        std::exit(EXIT_CODE);
    }


    static const int32_t EXIT_CODE;
    TsyncIdMappingsHandler mappings_handler_;
};

const int32_t SynchronizedTimeBaseProviderFixture::EXIT_CODE = 42;


// This fixture is for testing the setting of user data of different lengths. It will be
// parametrized with values 0..4
class SynchronizedTimeBaseProviderSetUserDataFixture : public ::testing::TestWithParam<unsigned char> {
   public:
    void SetUp() override {
        reader_factory_mock = std::make_unique<TimeBaseReaderFactoryMock>();
        writer_factory_mock = std::make_unique<TimeBaseWriterFactoryMock>();
        ASSERT_TRUE(mappings_handler_.AddDomainMapping(1U, "one"));
        ASSERT_TRUE(mappings_handler_.AddDomainMapping(2U, "two"));
        ASSERT_TRUE(mappings_handler_.AddProviderToDomain(1U, "provider1"));
        ASSERT_TRUE(mappings_handler_.AddProviderToDomain("two", "provider2"));
        reader_factory_mock_return_real_reader = true;
        writer_factory_mock_return_real_writer = true;
        ASSERT_TRUE(mappings_handler_.CommitMappingsToSharedMemory());
        mappings_handler.DoSharedMemoryRead();
        reader_factory_mock_return_real_reader = false;
        writer_factory_mock_return_real_writer = false;
        tsync_ptp_lib_mock_return_invalid_handle = false;

    }

    void TearDown() override {
            reader_factory_mock.reset();
            writer_factory_mock.reset();
    }

    TsyncIdMappingsHandler mappings_handler_;

};

extern TSync_VirtualLocalTimeType tsync_ptp_lib_mock_vlt_to_inject;
extern bool tsync_ptp_lib_mock_return_invalid_handle;
extern TSync_ReturnType tsync_transmit_global_time_return_value;

namespace testing {
namespace lib_synchronizedtimebaseprovider_ut {

TEST_F(SynchronizedTimeBaseProviderFixture, Ctor_Succeeds) {
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("provider1"));
    ASSERT_NE(stbp.time_base_writer_.get(), nullptr);
}

TEST_F(SynchronizedTimeBaseProviderFixture, Ctor_OnInvalidProviderName_Aborts) {
    ASSERT_EXIT(
    {
        SynchronizedTimeBaseProvider stbp(::ara::core::InstanceSpecifier("invalid"));
    },
    ::testing::ExitedWithCode(EXIT_CODE),
    "couldn't find time domain for provider");
}

TEST_F(SynchronizedTimeBaseProviderFixture, MoveCtor_Succeeds) {
    SynchronizedTimeBaseProvider stbp1(::ara::core::InstanceSpecifier("provider1"));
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

TEST_F(SynchronizedTimeBaseProviderFixture, MoveAssignment_Succeeds) {
    SynchronizedTimeBaseProvider stbp1(ara::core::InstanceSpecifier("provider1"));
    auto writer = stbp1.time_base_writer_.get();
    auto reader = stbp1.time_base_reader_.get();
    ASSERT_NE(writer, nullptr);
    ASSERT_NE(reader, nullptr);
    SynchronizedTimeBaseProvider stbp2(ara::core::InstanceSpecifier("provider2"));
    ASSERT_NE(writer, stbp2.time_base_writer_.get());
    ASSERT_NE(reader, stbp2.time_base_reader_.get());
    stbp2 = std::move(stbp1);
    ASSERT_EQ(stbp1.time_base_writer_, nullptr);
    ASSERT_EQ(stbp1.time_base_reader_, nullptr);
    ASSERT_EQ(writer, stbp2.time_base_writer_.get());
    ASSERT_EQ(reader, stbp2.time_base_reader_.get());
}

TEST_F(SynchronizedTimeBaseProviderFixture, GetCurrentTime_Succeeds) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("provider1"));
    auto readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbp.time_base_reader_.get());
    TSync_TimeStampType ts = {};
    TSync_VirtualLocalTimeType lt = {};
    const uint32_t ns_diff { 100000 };
    tsync_ptp_lib_mock_return_invalid_handle = false;

    ts.seconds = 43;
    ts.nanoseconds = 0;
    lt.nanosecondsLo = ns_diff;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsHi = 0;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo = ns_diff;

    EXPECT_CALL(*readerMock, GetAccessor()).WillRepeatedly(ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, Open()).Times(1);
    EXPECT_CALL(*readerMock, lock()).Times(1);
    EXPECT_CALL(*readerMock, GetName()).WillOnce(Return(shmem_name));
    EXPECT_CALL(*readerMock, Read(An<TSync_TimeStampType&>())).WillOnce(DoAll(SetArgReferee<0>(ts), Return(true)));
    EXPECT_CALL(*readerMock, Read(An<TSync_VirtualLocalTimeType&>()))
        .WillOnce(DoAll(SetArgReferee<0>(lt), Return(true)));
    EXPECT_CALL(*readerMock, unlock()).Times(1);

    // return real reader for handling of timebase mappings
    reader_factory_mock_return_real_reader = true;
    auto ts1 = stbp.GetCurrentTime();
    reader_factory_mock_return_real_reader = false;;

    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo += ns_diff;

    EXPECT_CALL(*readerMock, Open()).Times(1);
    EXPECT_CALL(*readerMock, lock()).Times(1);
    EXPECT_CALL(*readerMock, Read(An<TSync_TimeStampType&>())).WillOnce(DoAll(SetArgReferee<0>(ts), Return(true)));
    EXPECT_CALL(*readerMock, Read(An<TSync_VirtualLocalTimeType&>()))
        .WillOnce(DoAll(SetArgReferee<0>(lt), Return(true)));
    EXPECT_CALL(*readerMock, unlock()).Times(1);

    auto ts2 = stbp.GetCurrentTime();

    std::chrono::nanoseconds nsHelper(ns_diff);

    auto d_cmp =
        std::chrono::duration_cast<Timestamp::duration>(ts1.time_since_epoch() + std::chrono::nanoseconds(ns_diff));

    ASSERT_EQ(d_cmp.count(), ts2.time_since_epoch().count());
}

TEST_F(SynchronizedTimeBaseProviderFixture, GetCurrentTime_OnReaderFail_ReturnsZeroTime) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("provider1"));
    auto readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbp.time_base_reader_.get());
    TSync_TimeStampType ts = {};

    EXPECT_CALL(*readerMock, GetAccessor()).WillRepeatedly(ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, GetName()).WillRepeatedly(Return(shmem_name));
    EXPECT_CALL(*readerMock, Open()).Times(1);
    EXPECT_CALL(*readerMock, lock()).Times(1);
    EXPECT_CALL(*readerMock, Read(An<TSync_TimeStampType&>())).WillOnce(DoAll(SetArgReferee<0>(ts), Return(true)));
    EXPECT_CALL(*readerMock, Read(An<TSync_VirtualLocalTimeType&>())).WillOnce(Return(false));
    EXPECT_CALL(*readerMock, unlock()).Times(1);

    // return real reader for handling of timebase mappings
    reader_factory_mock_return_real_reader = true;
    auto ts1 = stbp.GetCurrentTime();
    reader_factory_mock_return_real_reader = false;;

    ASSERT_EQ(Timestamp::duration::zero(), ts1.time_since_epoch());
}

TEST_F(SynchronizedTimeBaseProviderFixture, GetCurrentTime_OnGetPtpTimebaseIdFail_ReturnsZeroTime) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("provider1"));
    auto readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbp.time_base_reader_.get());
    tsync_ptp_lib_mock_return_invalid_handle = true;

    EXPECT_CALL(*readerMock, GetAccessor()).WillOnce(ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, GetName()).WillRepeatedly(Return(shmem_name));

    auto ts1 = stbp.GetCurrentTime();

    ASSERT_EQ(Timestamp::duration::zero(), ts1.time_since_epoch());
}

TEST_F(SynchronizedTimeBaseProviderFixture, GetCurrentTime_OnTimeStampReadFailure_ReturnsZeroTime) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbc(ara::core::InstanceSpecifier("provider1"));
    auto readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbc.time_base_reader_.get());
    tsync_ptp_lib_mock_return_invalid_handle = false;

    EXPECT_CALL(*readerMock, GetAccessor()).WillRepeatedly(ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, Open()).Times(1);
    EXPECT_CALL(*readerMock, lock()).Times(1);
    EXPECT_CALL(*readerMock, GetName()).WillOnce(Return(shmem_name));
    EXPECT_CALL(*readerMock, Read(An<TSync_TimeStampType&>())).WillOnce(Return(false));
    auto ts1 = stbc.GetCurrentTime();
    ASSERT_EQ(Timestamp::duration::zero(), ts1.time_since_epoch());
}

TEST_F(SynchronizedTimeBaseProviderFixture, UpdateTime_Succeeds) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("provider1"));
    auto writerMock = static_cast<SharedMemTimeBaseWriterMock*>(stbp.time_base_writer_.get());

    // setup of ptp lib mock
    uint32_t ns_diff = 100000;
    tsync_ptp_lib_mock_return_invalid_handle = false;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsHi = 0;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo = ns_diff;

    std::chrono::nanoseconds ts_ns(56789);
    Timestamp ts{ts_ns};
    auto tst = SynchronizedTimeBaseCommon::GetTimestampFromNs(ts_ns);
    ara::core::Array<Byte, 4> span_data = {Byte(3), Byte(1), Byte(2), Byte(3)};
    ara::core::Span<const Byte> byte_span(span_data);

    EXPECT_CALL(*writerMock, GetAccessor()).WillRepeatedly(ReturnRef(*writerMock));
    EXPECT_CALL(*writerMock, GetName()).WillRepeatedly(Return(shmem_name));
    EXPECT_CALL(*writerMock, Open()).Times(1);
    EXPECT_CALL(*writerMock, lock()).Times(1);
    EXPECT_CALL(*writerMock, Write(Matcher<const TSync_TimeStampType&>(tst))).WillOnce(Return(true));
    EXPECT_CALL(*writerMock, Write(Matcher<const TSync_VirtualLocalTimeType&>(tsync_ptp_lib_mock_vlt_to_inject)))
        .WillOnce(Return(true));
    EXPECT_CALL(*writerMock, Write(Matcher<const ara::core::Span<const Byte>&>(_))).WillOnce(Return(true));
    EXPECT_CALL(*writerMock, unlock()).Times(1);

    auto res = stbp.UpdateTime(ts, byte_span);
    ASSERT_TRUE(res.HasValue());

    // a bit of a sanity check here to verify symmetry of UpdateTime and GetCurrentTime
    auto readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbp.time_base_reader_.get());

    EXPECT_CALL(*readerMock, GetAccessor()).WillRepeatedly(ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, Open()).Times(1);
    EXPECT_CALL(*readerMock, lock()).Times(1);
    EXPECT_CALL(*readerMock, Read(An<TSync_TimeStampType&>()))
        .WillOnce(DoAll(SetArgReferee<0>(tst), Return(true)));
    EXPECT_CALL(*readerMock, Read(An<TSync_VirtualLocalTimeType&>()))
        .WillOnce(DoAll(SetArgReferee<0>(tsync_ptp_lib_mock_vlt_to_inject), Return(true)));
    EXPECT_CALL(*readerMock, unlock()).Times(1);

    auto ts_read = stbp.GetCurrentTime();

    ASSERT_EQ(ts.time_since_epoch(), ts_read.time_since_epoch());
}


TEST_F(SynchronizedTimeBaseProviderFixture, UpdateTime_WhenCalledTwice_Succeeds) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("provider1"));
    auto writerMock = static_cast<SharedMemTimeBaseWriterMock*>(stbp.time_base_writer_.get());

    // setup of ptp lib mock
    uint32_t ns_diff = 100000;
    tsync_ptp_lib_mock_return_invalid_handle = false;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsHi = 0;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo = ns_diff;

    std::chrono::nanoseconds ts_ns(56789);
    Timestamp ts{ts_ns};
    auto tst = SynchronizedTimeBaseCommon::GetTimestampFromNs(ts_ns);
    ara::core::Array<Byte, 4> span_data = {Byte(3), Byte(1), Byte(2), Byte(3)};
    ara::core::Span<const Byte> byte_span(span_data);

    EXPECT_CALL(*writerMock, GetAccessor()).WillRepeatedly(ReturnRef(*writerMock));
    EXPECT_CALL(*writerMock, GetName()).WillRepeatedly(Return(shmem_name));
    EXPECT_CALL(*writerMock, Open()).Times(2);
    EXPECT_CALL(*writerMock, lock()).Times(2);
    EXPECT_CALL(*writerMock, Write(Matcher<const TSync_TimeStampType&>(tst))).WillRepeatedly(Return(true));
    EXPECT_CALL(*writerMock, Write(Matcher<const TSync_VirtualLocalTimeType&>(tsync_ptp_lib_mock_vlt_to_inject)))
        .WillRepeatedly(Return(true));
    EXPECT_CALL(*writerMock, Write(Matcher<const ara::core::Span<const Byte>&>(_))).WillRepeatedly(Return(true));
    EXPECT_CALL(*writerMock, unlock()).Times(2);

    auto res = stbp.UpdateTime(ts, byte_span);
    ASSERT_TRUE(res.HasValue());

    res = stbp.UpdateTime(ts, byte_span);
    ASSERT_TRUE(res.HasValue());

    // a bit of a sanity check here to verify symmetry of UpdateTime and GetCurrentTime
    auto readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbp.time_base_reader_.get());

    EXPECT_CALL(*readerMock, GetAccessor()).WillRepeatedly(ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, Open()).Times(1);
    EXPECT_CALL(*readerMock, lock()).Times(1);
    EXPECT_CALL(*readerMock, Read(An<TSync_TimeStampType&>()))
        .WillOnce(DoAll(SetArgReferee<0>(tst), Return(true)));
    EXPECT_CALL(*readerMock, Read(An<TSync_VirtualLocalTimeType&>()))
        .WillOnce(DoAll(SetArgReferee<0>(tsync_ptp_lib_mock_vlt_to_inject), Return(true)));
    EXPECT_CALL(*readerMock, unlock()).Times(1);

    auto ts_read = stbp.GetCurrentTime();

    ASSERT_EQ(ts.time_since_epoch(), ts_read.time_since_epoch());
}


TEST_F(SynchronizedTimeBaseProviderFixture, UpdateTime_OnGetVltError_ReturnsError) {
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("provider1"));
    auto writerMock = static_cast<SharedMemTimeBaseWriterMock*>(stbp.time_base_writer_.get());

    EXPECT_CALL(*writerMock, GetAccessor()).WillRepeatedly(ReturnRef(*writerMock));
    EXPECT_CALL(*writerMock, GetName()).WillOnce(Return("/one"));

    Timestamp ts{std::chrono::nanoseconds(56789)};
    tsync_get_current_vlt_return_value = E_NOT_OK;
    auto res = stbp.UpdateTime(ts);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), TsyncErrc::kDaemonConnectionLost);
}

TEST_F(SynchronizedTimeBaseProviderFixture, UpdateTime_OnVltReadError_ReturnsError) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("provider1"));
    auto writerMock = static_cast<SharedMemTimeBaseWriterMock*>(stbp.time_base_writer_.get());

    TSync_TimeStampType tst = {};
    tsync_ptp_lib_mock_return_invalid_handle = false;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsHi = 0;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo = 0;

    EXPECT_CALL(*writerMock, GetAccessor()).WillRepeatedly(ReturnRef(*writerMock));
    EXPECT_CALL(*writerMock, GetName()).WillRepeatedly(Return(shmem_name));
    EXPECT_CALL(*writerMock, Open()).Times(1);
    EXPECT_CALL(*writerMock, lock()).Times(1);
    EXPECT_CALL(*writerMock, Write(Matcher<const TSync_TimeStampType&>(tst))).WillOnce(Return(true));
    EXPECT_CALL(*writerMock, Write(Matcher<const TSync_VirtualLocalTimeType&>(tsync_ptp_lib_mock_vlt_to_inject)))
        .WillOnce(Return(false));
    EXPECT_CALL(*writerMock, unlock()).Times(1);

    Timestamp ts{std::chrono::nanoseconds(0)};

    auto res = stbp.UpdateTime(ts);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), TsyncErrc::kDaemonConnectionLost);
}

TEST_F(SynchronizedTimeBaseProviderFixture, UpdateTime_OnGetPtpTimebaseIdFailure_ReturnsError) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("provider1"));
    auto writerMock = static_cast<SharedMemTimeBaseWriterMock*>(stbp.time_base_writer_.get());
    tsync_ptp_lib_mock_return_invalid_handle = true;

    EXPECT_CALL(*writerMock, GetAccessor()).WillOnce(ReturnRef(*writerMock));
    EXPECT_CALL(*writerMock, GetName()).WillRepeatedly(Return(shmem_name));

    Timestamp ts{std::chrono::nanoseconds(0)};
    auto res = stbp.UpdateTime(ts);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), TsyncErrc::kDaemonConnectionLost);
}

TEST_F(SynchronizedTimeBaseProviderFixture, SetTime_Succeeds) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("provider1"));
    auto writerMock = static_cast<SharedMemTimeBaseWriterMock*>(stbp.time_base_writer_.get());

    // setup of ptp lib mock
    uint32_t ns_diff = 100000;
    tsync_ptp_lib_mock_return_invalid_handle = false;
    tsync_transmit_global_time_return_value = E_OK;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsHi = 0;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo = ns_diff;

    std::chrono::nanoseconds ts_ns(56789);
    Timestamp ts{ts_ns};
    auto tst = SynchronizedTimeBaseCommon::GetTimestampFromNs(ts_ns);

    ara::core::Array<Byte, 4> span_data = {Byte(3), Byte(1), Byte(2), Byte(3)};
    ara::core::Span<const Byte> byte_span(span_data);

    // expected calls from successful UpdateTime call
    EXPECT_CALL(*writerMock, GetAccessor()).WillRepeatedly(ReturnRef(*writerMock));
    EXPECT_CALL(*writerMock, GetName()).WillRepeatedly(Return(shmem_name));
    EXPECT_CALL(*writerMock, Open()).Times(1);
    EXPECT_CALL(*writerMock, lock()).Times(1);
    EXPECT_CALL(*writerMock, Write(Matcher<const TSync_TimeStampType&>(tst))).WillOnce(Return(true));
    EXPECT_CALL(*writerMock, Write(Matcher<const TSync_VirtualLocalTimeType&>(tsync_ptp_lib_mock_vlt_to_inject)))
        .WillOnce(Return(true));
    EXPECT_CALL(*writerMock, Write(Matcher<const ara::core::Span<const Byte>&>(_))).WillOnce(Return(true));

    EXPECT_CALL(*writerMock, unlock()).Times(1);

    auto res = stbp.SetTime(ts, byte_span);
    ASSERT_TRUE(res.HasValue());
}

TEST_F(SynchronizedTimeBaseProviderFixture, SetUserData_OnWriterSetPositionFailure_ReturnsError) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("provider1"));
    auto writerMock = static_cast<SharedMemTimeBaseWriterMock*>(stbp.time_base_writer_.get());

    EXPECT_CALL(*writerMock, GetAccessor()).WillOnce(ReturnRef(*writerMock));
    EXPECT_CALL(*writerMock, GetName()).WillRepeatedly(Return(shmem_name));
    EXPECT_CALL(*writerMock, SetPosition(_)).WillOnce(::Return(false));

    ara::core::Span<const ara::core::Byte> user_data;
    auto res = stbp.SetUserData(user_data);

    ASSERT_EQ(res.Error(), TsyncErrc::kDaemonConnectionLost);
}


class ProviderTimeBaseValidationNotificationImpl final : public ProviderTimeBaseValidationNotification {
   public:
    void SetPdelayResponderData(const PdelayResponderMeasurementType&) override {
    }

    void SetMasterTimingData(const TimeMasterMeasurementType&) override {
    }
};

TEST_F(SynchronizedTimeBaseProviderFixture, RegisterTimeValidationNotification_Succeeds) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("provider1"));
    ProviderTimeBaseValidationNotificationImpl notification;
    stbp.RegisterTimeValidationNotification(notification);
    stbp.UnregisterTimeValidationNotification();
    SUCCEED();
}

TEST_F(SynchronizedTimeBaseProviderFixture, SetTime_OnInvalidTimeBaseHandle_ReturnsError) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("provider1"));
    auto writerMock = static_cast<SharedMemTimeBaseWriterMock*>(stbp.time_base_writer_.get());
    tsync_ptp_lib_mock_return_invalid_handle = true;

    // expected calls from unsuccessful UpdateTime due to invalid_handle
    EXPECT_CALL(*writerMock, GetAccessor()).WillOnce(ReturnRef(*writerMock));
    EXPECT_CALL(*writerMock, GetName()).WillRepeatedly(Return(shmem_name));

    Timestamp ts{std::chrono::nanoseconds(0)};
    auto res = stbp.SetTime(ts);
    ASSERT_FALSE(res.HasValue());
    ASSERT_EQ(res.Error(), TsyncErrc::kDaemonConnectionLost);
}

TEST_F(SynchronizedTimeBaseProviderFixture, SetTime_OnTransmitGlobalTimeFailure_ReturnsError) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("provider1"));
    auto writerMock = static_cast<SharedMemTimeBaseWriterMock*>(stbp.time_base_writer_.get());

    // setup of ptp lib mock
    uint32_t ns_diff = 100000;
    tsync_transmit_global_time_return_value = E_NOT_OK;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsHi = 0;
    tsync_ptp_lib_mock_vlt_to_inject.nanosecondsLo = ns_diff;

    std::chrono::nanoseconds ts_ns(56789);
    Timestamp ts{ts_ns};
    auto tst = SynchronizedTimeBaseCommon::GetTimestampFromNs(ts_ns);
    ara::core::Array<Byte, 4> span_data = {Byte(3), Byte(1), Byte(2), Byte(3)};
    ara::core::Span<const Byte> byte_span(span_data);

    // expected calls from successful UpdateTime call
    EXPECT_CALL(*writerMock, GetAccessor()).WillRepeatedly(ReturnRef(*writerMock));
    EXPECT_CALL(*writerMock, GetName()).WillRepeatedly(Return(shmem_name));
    EXPECT_CALL(*writerMock, Open()).Times(1);
    EXPECT_CALL(*writerMock, lock()).Times(1);
    EXPECT_CALL(*writerMock, Write(Matcher<const TSync_TimeStampType&>(tst))).WillOnce(Return(true));
    EXPECT_CALL(*writerMock, Write(Matcher<const TSync_VirtualLocalTimeType&>(tsync_ptp_lib_mock_vlt_to_inject)))
        .WillOnce(Return(true));
    EXPECT_CALL(*writerMock, Write(Matcher<const ara::core::Span<const Byte>&>(_))).WillOnce(Return(true));
    EXPECT_CALL(*writerMock, unlock()).Times(1);

    auto res = stbp.SetTime(ts, byte_span);
    ASSERT_EQ(res.Error(), TsyncErrc::kDaemonConnectionLost);
}

TEST_P(SynchronizedTimeBaseProviderSetUserDataFixture, SetGetUserData_Succeeds) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("provider1"));
    auto writerMock = static_cast<SharedMemTimeBaseWriterMock*>(stbp.time_base_writer_.get());

    auto ud_len = GetParam();
    auto span_data = new Byte[ud_len];

    for (int i = 0; i < ud_len; ++i) {
        span_data[i] = Byte(static_cast<unsigned char>(i + 1));
    }

    ara::core::Span<const Byte> byte_span(span_data, ud_len);

    EXPECT_CALL(*writerMock, GetAccessor()).WillRepeatedly(ReturnRef(*writerMock));
    EXPECT_CALL(*writerMock, GetName()).WillRepeatedly(Return(shmem_name));
    EXPECT_CALL(*writerMock, Open()).Times(1);
    EXPECT_CALL(*writerMock, lock()).Times(1);
    EXPECT_CALL(*writerMock, SetPosition(_)).WillRepeatedly(Return(true));
    EXPECT_CALL(*writerMock, Write(An<const ara::core::Span<const Byte>&>())).WillOnce(Return(true));
    EXPECT_CALL(*writerMock, unlock()).Times(1);

    auto res = stbp.SetUserData(byte_span);
    ASSERT_TRUE(res.HasValue());

    auto readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbp.time_base_reader_.get());

    EXPECT_CALL(*readerMock, GetAccessor()).WillRepeatedly(ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, Open()).Times(1);
    EXPECT_CALL(*readerMock, lock()).Times(1);
    EXPECT_CALL(*readerMock, SetPosition(_)).WillRepeatedly(Return(true));
    EXPECT_CALL(*readerMock, Read(An<ara::core::Span<const Byte>&>())).WillOnce(Return(true));
    EXPECT_CALL(*readerMock, unlock()).Times(1);

    stbp.GetUserData();

    delete[] span_data;
}

INSTANTIATE_TEST_SUITE_P(SynchronizedTimeBaseProviderUserDataTests, SynchronizedTimeBaseProviderSetUserDataFixture,
                         testing::Values(0, 1, 2, 3, 4));

TEST_F(SynchronizedTimeBaseProviderFixture, SetGetUserData_Succeeds) {
    ara::core::StringView shmem_name("/one");
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("provider1"));
    auto writerMock = static_cast<SharedMemTimeBaseWriterMock*>(stbp.time_base_writer_.get());

    ara::core::Array<Byte, 4> span_data = {Byte(3), Byte(1), Byte(2), Byte(3)};
    ara::core::Span<const Byte> byte_span(span_data);

    EXPECT_CALL(*writerMock, GetAccessor()).WillRepeatedly(ReturnRef(*writerMock));
    EXPECT_CALL(*writerMock, GetName()).WillRepeatedly(Return(shmem_name));
    EXPECT_CALL(*writerMock, Open()).Times(1);
    EXPECT_CALL(*writerMock, lock()).Times(1);
    EXPECT_CALL(*writerMock, SetPosition(_)).WillRepeatedly(Return(true));
    EXPECT_CALL(*writerMock, Write(An<const ara::core::Span<const ara::core::Byte>&>())).WillOnce(Return(true));
    EXPECT_CALL(*writerMock, unlock()).Times(1);

    auto res = stbp.SetUserData(byte_span);
    ASSERT_TRUE(res.HasValue());

    auto readerMock = static_cast<SharedMemTimeBaseReaderMock*>(stbp.time_base_reader_.get());

    EXPECT_CALL(*readerMock, GetAccessor()).WillRepeatedly(ReturnRef(*readerMock));
    EXPECT_CALL(*readerMock, Open()).Times(1);
    EXPECT_CALL(*readerMock, lock()).Times(1);
    EXPECT_CALL(*readerMock, SetPosition(_)).WillRepeatedly(Return(true));
    EXPECT_CALL(*readerMock, Read(An<ara::core::Span<const Byte>&>())).WillOnce(DoAll(SetArgReferee<0>(byte_span), Return(true)));
    EXPECT_CALL(*readerMock, unlock()).Times(1);

    auto read_ud = stbp.GetUserData();

    ASSERT_EQ(byte_span, read_ud);
}

// TODO: implement this test alongside with the GetRateDeviation.
TEST_F(SynchronizedTimeBaseProviderFixture, GetRateDeviation_Succeeds) {
    // Arrange
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("provider1"));

    // Act
    auto result = stbp.GetRateDeviation();

    // Assert
    ASSERT_EQ(result, 0.0);
}

// TODO: implement this test alongside with the SetRateCorrection.
TEST_F(SynchronizedTimeBaseProviderFixture, SetRateCorrection_Succeeds) {
    // Arrange
    SynchronizedTimeBaseProvider stbp(ara::core::InstanceSpecifier("provider1"));

    // Act
    auto result = stbp.SetRateCorrection(1);

    // Assert
    ASSERT_TRUE(result.HasValue());
}

}  // namespace lib_synchronizedtimebaseprovider_ut
}  // namespace testing
