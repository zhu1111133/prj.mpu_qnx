//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2022-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <ara/log/common.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "mocks/i_log_factory_mock.h"
#include "mocks/i_log_sink_mock.h"
#include "LogStreamStub.h"
#include "core/pool_allocator.h"
EXCLUDE_COVERAGE_END

#define private public
#include "core/log_channel.h"
#undef private

using namespace ara::log;
using namespace bosch::vrte::log;

using ::testing::_;
using ::testing::Return;
using testing::HasSubstr;
using testing::internal::CaptureStderr;
using testing::internal::GetCapturedStderr;

extern "C" void abort_handler(int signo) {
    (void)signo;
#ifdef __CTC__
    _Pragma("CTC APPEND");
#endif
}

/// @brief LogChannel class Unit-Tests
///
/// @page LogChannelUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: LogChannel_UT
///    :id: TS_UT_LOGCHANNEL
///    :status: accepted
///    :tests: SC_LOG_MSG_PARSER
///    :satisfied_by: UT_TESTFILE_LOG_CHANNEL_UT
///    :tags: test_req_based, test_interface, test_boundary, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:class:`bosch::vrte::log::LogChannel` functions implemented by the ara-log core library are tested for their logical correctness.
///
///    .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///       :project: dev-aap-ara-log
///
///    Justification for unused test strategies
///    """"""""""""""""""""""""""""""""""""""""
///
///    1. There is no different group of inputs and all threads execute the same logic, so there is no need for equivalence class test strategy.
///
///@endverbatim

class LogChannel_UT : public ::testing::Test {
    public:
        void SetUp() override {
            signal(SIGABRT, &abort_handler);
        }

        void TearDown() override {

        }

};

namespace log_channel_ut {

TEST_F(LogChannel_UT, Register_RegisterContextSuccessfully_ChannelIsAlreadyRegistered) {
    // Arrange
    ::testing::DefaultValue<ara::core::Result<int32_t>>::Set(ara::core::Result<int32_t>(-1));
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);
    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    LogChannel lc{lfs, "Ctid", "Cdesc", LogChannelLevel{LogLevel::kDebug}};
    auto sink_mock = new LogSinkMock();
    auto sink = std::shared_ptr<ILogSink>(sink_mock);

    lc.is_registered_ = true;
    EXPECT_CALL(*sink_mock, RegisterContext(_, _, _)).Times(0);

    // Act & Assert
    lc.Register(sink_mock);
}

TEST_F(LogChannel_UT, Register_RegisterContextSuccessfully_ChannelIsNotRegistered) {
    // Arrange
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);
    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    LogChannel lc{lfs, "Ctid", "Cdesc", LogChannelLevel{LogLevel::kDebug}};
    auto sink_mock = new LogSinkMock();
    auto sink = std::shared_ptr<ILogSink>(sink_mock);

    EXPECT_CALL(*sink_mock, RegisterContext(_, _, _)).Times(1);

    // Act & Assert
    lc.Register(sink_mock);
}

TEST_F(LogChannel_UT, Register_RegisterContextFailed_ChannelIsNotRegistered) {
    // Arrange
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);
    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    LogChannel lc{lfs, "Ctid", "Cdesc", LogChannelLevel{LogLevel::kDebug}};
    auto sink_mock = new LogSinkMock();
    auto sink = std::shared_ptr<ILogSink>(sink_mock);

    EXPECT_CALL(*sink_mock, RegisterContext(_, _, _)).Times(1).WillOnce(Return(ara::core::Result<int32_t>::FromError(fifo_errc::connect_ipc_failed)));;

    // Act & Assert
    lc.Register(sink_mock);
}

TEST_F(LogChannel_UT, Register_RegisterContextFailed_nullptrargs) {
    // Arrange
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);
    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    LogChannel lc{lfs, "Ctid", "Cdesc", LogChannelLevel{LogLevel::kDebug}};
    auto sink_mock = nullptr;
    CaptureStderr();

    // Act
    lc.Register(sink_mock);

    // Assert
    EXPECT_THAT(GetCapturedStderr(), HasSubstr("get argument failed since pointer is nullptr."));
}

TEST_F(LogChannel_UT, SetOffset) {
    // Arrange
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);
    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    LogChannel lc{lfs, "Ctid", "Cdesc", LogChannelLevel{LogLevel::kDebug}};
    std::int32_t offset = 2;

    // Act
    lc.SetOffset(offset);

    // Assert
    EXPECT_EQ(offset, lc.offset_);
}

TEST_F(LogChannel_UT, GetOffset) {
    // Arrange
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);
    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    LogChannel lc{lfs, "Ctid", "Cdesc", LogChannelLevel{LogLevel::kDebug}};
    lc.offset_ = 2;

    // Act
    auto offset = lc.GetOffset();

    // Assert
    EXPECT_EQ(offset, lc.offset_);
}

TEST_F(LogChannel_UT, GetLogger_Dies_LoggerIsNull) {
    // Arrange
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);
    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    LogChannel lc{lfs, "Ctid", "Cdesc", LogChannelLevel{LogLevel::kDebug}};
    lc.logger_ = nullptr;

    // Act & Assert
    EXPECT_DEATH({ lc.GetLogger(); }, "GetLogger failed since logger_ is nullptr!");
}

TEST_F(LogChannel_UT, SetFileLogLevel) {
    // Arrange
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);
    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    LogChannel lc{lfs, "Ctid", "Cdesc", LogChannelLevel{LogLevel::kDebug, LogLevel::kDebug, LogLevel::kDebug}};

    // Act
    lc.SetFileLogLevel(LogLevel::kError);

    // Assert
    EXPECT_EQ(lc.file_level_, LogLevel::kError);
}

TEST_F(LogChannel_UT, GetFileLogLevel) {
    // Arrange
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);
    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    LogChannel lc{lfs, "Ctid", "Cdesc", LogChannelLevel{LogLevel::kDebug, LogLevel::kDebug, LogLevel::kDebug}};

    // Act
    lc.file_level_ = LogLevel::kError;

    // Assert
    EXPECT_EQ(lc.GetFileLogLevel(), LogLevel::kError);
}

} // namespace log_channel_ut
int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);
    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().initialize(
        static_cast<std::size_t>(bosch::vrte::log::MP_CAP));

    auto x = RUN_ALL_TESTS();

    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().deinitialize();
    return x;
}
