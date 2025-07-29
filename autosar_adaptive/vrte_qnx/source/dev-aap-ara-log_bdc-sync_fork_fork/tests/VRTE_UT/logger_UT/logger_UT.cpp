//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2020-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include "common/ExcludeCoverageAdapter.h"

EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include "interface/mocks/i_logger_mock.h"
#include "mocks/i_log_channel_mock.h"
#include "mocks/i_log_factory_mock.h"
#include "mocks/i_log_sink_mock.h"
#define private public
#include "core/matcher_operators.h"
#undef private
#include "LogStreamStub.h"
#include "core/log_message_data.h"
#include <ara/core/string.h>
EXCLUDE_COVERAGE_END

#define private public
#include <ara/log/logger.h>
#include "core/log_channel.h"
#undef private


using namespace ara::log;
using namespace bosch::vrte::log;

using testing::_;
using testing::ByMove;
using testing::Return;
using testing::ReturnRef;

/// @brief Logger class Unit-Tests
///
/// @page LoggerUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: Logger_UT
///    :id: TS_UT_LOGGER
///    :status: accepted
///    :tests: SC_LOG_ADAPTER_R21-11
///    :satisfied_by: UT_TESTFILE_LOGGER
///    :tags: test_interface, no_test_boundary, no_test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - The :cpp:class:`ara::log::Logger` class and its methods are validated for the logical correctness of their implementation.
///    - The generated console logs are then captured and validated for correctness according to the expected log message string
///
///    .. doxygenpage:: UnitComponentBinaryGenericTestSpec
///       :project: dev-aap-ara-log
///
///    Justification for unused test strategies
///    """"""""""""""""""""""""""""""""""""""""
///
///    1. There is no different group of inputs and all threads execute the same logic, so there is no need for equivalence class test strategy.
///    2. The test does not involve any specific boundary condition so we do not use boundary value test strategy.
///    3. The requirements-based tests are performed on SWE.6 i.e Binary test level, and hence excluded from this unit-test.
///
///@endverbatim

class Logger_UT : public ::testing::Test {
   public:
};

namespace logger_ut {

TEST(Logger_UT, IsEnabled_DefaultExpectations_Success) {
    LogChannelMock lc;
    Logger lgr{&lc};

    EXPECT_CALL(lc, IsEnabled(LogLevel::kOff)).Times(1).WillOnce(Return(true));
    lgr.IsEnabled(LogLevel::kOff);
    EXPECT_CALL(lc, IsEnabled(LogLevel::kFatal)).Times(1).WillOnce(Return(true));
    lgr.IsEnabled(LogLevel::kFatal);
    EXPECT_CALL(lc, IsEnabled(LogLevel::kError)).Times(1).WillOnce(Return(true));
    lgr.IsEnabled(LogLevel::kError);
    EXPECT_CALL(lc, IsEnabled(LogLevel::kWarn)).Times(1).WillOnce(Return(true));
    lgr.IsEnabled(LogLevel::kWarn);
    EXPECT_CALL(lc, IsEnabled(LogLevel::kInfo)).Times(1).WillOnce(Return(true));
    lgr.IsEnabled(LogLevel::kInfo);
    EXPECT_CALL(lc, IsEnabled(LogLevel::kDebug)).Times(1).WillOnce(Return(true));
    lgr.IsEnabled(LogLevel::kDebug);
    EXPECT_CALL(lc, IsEnabled(LogLevel::kVerbose)).Times(1).WillOnce(Return(true));
    lgr.IsEnabled(LogLevel::kVerbose);
}

TEST(LogChannel_UT, IsEnabled_InfoLevelSet_Success) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new (std::nothrow) LogChannel{lfs, "Ctid", "Cdesc", LogChannelLevel{LogLevel::kError}};

    EXPECT_EQ(lgr->IsEnabled(LogLevel::kOff), true);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kFatal), true);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kError), true);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kWarn), false);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kInfo), false);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kDebug), false);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kVerbose), false);

    delete lgr;
}

TEST(LogChannel_UT, IsEnabled_VerboseLevelSet_BoundaryValue) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new (std::nothrow) LogChannel{lfs, "Ctid", "Cdesc", LogChannelLevel{LogLevel::kVerbose}};

    EXPECT_EQ(lgr->IsEnabled(LogLevel::kOff), true);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kFatal), true);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kError), true);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kWarn), true);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kInfo), true);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kDebug), true);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kVerbose), true);

    delete lgr;
}

TEST(LogChannel_UT, IsEnabled_OffLevelSet_BoundaryValue) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new (std::nothrow) LogChannel{lfs, "Ctid", "Cdesc", LogChannelLevel{LogLevel::kOff}};

    EXPECT_EQ(lgr->IsEnabled(LogLevel::kOff), true);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kFatal), false);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kError), false);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kWarn), false);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kInfo), false);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kDebug), false);
    EXPECT_EQ(lgr->IsEnabled(LogLevel::kVerbose), false);

    delete lgr;
}

TEST(Logger_UT, CreateLogStream_AllLogLevels_Success) {
    LogChannelMock lc;
    Logger lgr{&lc};

    EXPECT_CALL(lc, Log(LogLevel::kFatal)).Times(1).WillOnce(Return(ByMove(LogStream{LogLevel::kVerbose, nullptr})));
    lgr.LogFatal();

    EXPECT_CALL(lc, Log(LogLevel::kError)).Times(1).WillOnce(Return(ByMove(LogStream{LogLevel::kVerbose, nullptr})));
    lgr.LogError();

    EXPECT_CALL(lc, Log(LogLevel::kWarn)).Times(1).WillOnce(Return(ByMove(LogStream{LogLevel::kVerbose, nullptr})));
    lgr.LogWarn();

    EXPECT_CALL(lc, Log(LogLevel::kInfo)).Times(1).WillOnce(Return(ByMove(LogStream{LogLevel::kVerbose, nullptr})));
    lgr.LogInfo();

    EXPECT_CALL(lc, Log(LogLevel::kDebug)).Times(1).WillOnce(Return(ByMove(LogStream{LogLevel::kVerbose, nullptr})));
    lgr.LogDebug();

    EXPECT_CALL(lc, Log(LogLevel::kVerbose)).Times(1).WillOnce(Return(ByMove(LogStream{LogLevel::kVerbose, nullptr})));
    lgr.LogVerbose();
}

TEST(Common_UT, StringStream_ValidLogLevels_Success) {
    std::stringstream ssObj_Off{}, ssObj_fatal{}, ssObj_error{}, ssObj_warn{}, ssObj_info{}, ssObj_debug{}, ssObj_verbose{};
    ssObj_Off << LogLevel::kOff;
    EXPECT_EQ(ssObj_Off.str(), "Off");

    ssObj_fatal << LogLevel::kFatal;
    EXPECT_EQ(ssObj_fatal.str(), "Fatal");

    ssObj_error << LogLevel::kError;
    EXPECT_EQ(ssObj_error.str(), "Error");

    ssObj_warn << LogLevel::kWarn;
    EXPECT_EQ(ssObj_warn.str(), "Warn");

    ssObj_info << LogLevel::kInfo;
    EXPECT_EQ(ssObj_info.str(), "Info");

    ssObj_debug << LogLevel::kDebug;
    EXPECT_EQ(ssObj_debug.str(), "Debug");

    ssObj_verbose << LogLevel::kVerbose;
    EXPECT_EQ(ssObj_verbose.str(), "Verbose");
}

TEST(Common_UT, StringStream_InvalidLogLevel_DefaultSwitchCase_BoundaryValue) {
    std::stringstream ss{};
    ss << static_cast<LogLevel>(80);
    EXPECT_EQ(ss.str(), "Invalid Log Level!");
}

TEST(LogChannel_UT, GetId_ReturnsConfiguredId_Success) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new (std::nothrow) LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};

    EXPECT_EQ(lgr->GetId(), "LOG1");

    delete lgr;
}

TEST(Logger_UT, GetId_ReturnsNullString_BoundaryValue) {
    LogChannelMock lc;
    Logger lgr{&lc};

    EXPECT_CALL(lc, GetId).WillOnce(Return(""));
    lgr.GetId();
}

TEST(Logger_UT, GetContext_UsingLogChannelMock_Success) {
    LogChannelMock lc;
    Logger lgr{&lc};

    EXPECT_CALL(lc, GetContext).Times(1);
    lgr.GetContext();
}

TEST(LogChannel_UT, GetContext_UsingLogFactoryMock_Success) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new (std::nothrow) LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};

    EXPECT_NE(lgr->GetContext(), nullptr);

    delete lgr;
}

TEST(LogChannel_UT, SetConsoleLogLevel_MultipleLogLevels_Success) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new (std::nothrow) LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};

    EXPECT_EQ(lgr->GetConsoleLogLevel(), LogLevel::kInfo);
    lgr->SetConsoleLogLevel(LogLevel::kWarn);
    EXPECT_EQ(lgr->GetConsoleLogLevel(), LogLevel::kWarn);
    lgr->SetConsoleLogLevel(LogLevel::kDebug);
    EXPECT_EQ(lgr->GetConsoleLogLevel(), LogLevel::kDebug);

    delete lgr;
}

TEST(LogChannel_UT, SetRemoteLogLevel_MultipleLogLevels_Success) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new (std::nothrow) LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo, LogLevel::kInfo}};

    EXPECT_EQ(lgr->GetRemoteLogLevel(), LogLevel::kInfo);
    lgr->SetRemoteLogLevel(LogLevel::kWarn);
    EXPECT_EQ(lgr->GetRemoteLogLevel(), LogLevel::kWarn);
    lgr->SetRemoteLogLevel(LogLevel::kDebug);
    EXPECT_EQ(lgr->GetRemoteLogLevel(), LogLevel::kDebug);

    delete lgr;
}

TEST(LogChannel_UT, GetConsoleLogLevel_MultipleLogLevels_Success) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new (std::nothrow) LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};
    EXPECT_EQ(lgr->GetConsoleLogLevel(), LogLevel::kInfo);

    lgr->console_level_ = LogLevel::kWarn;
    EXPECT_EQ(lgr->GetConsoleLogLevel(), LogLevel::kWarn);

    lgr->console_level_ = LogLevel::kDebug;
    EXPECT_EQ(lgr->GetConsoleLogLevel(), LogLevel::kDebug);

    delete lgr;
}

TEST(LogChannel_UT, GetRemoteLogLevel_MultipleLogLevels_Success) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new (std::nothrow) LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo, LogLevel::kInfo}};
    EXPECT_EQ(lgr->GetRemoteLogLevel(), LogLevel::kInfo);

    lgr->remote_level_ = LogLevel::kWarn;
    EXPECT_EQ(lgr->GetRemoteLogLevel(), LogLevel::kWarn);

    lgr->remote_level_ = LogLevel::kDebug;
    EXPECT_EQ(lgr->GetRemoteLogLevel(), LogLevel::kDebug);

    delete lgr;
}

TEST(LogChannel_UT, ReserveMsgCount_WithCountValue300_BoundaryValue) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new (std::nothrow) LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};

    for (int i = 0; i < 300; i++) {
        auto mcnt = lgr->ReserveMcnt();
        EXPECT_EQ(mcnt, i % 256);
    }

    delete lgr;
}

TEST(LogChannel_UT, GetSink_ReturnsConfiguredSink_Success) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new (std::nothrow) LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};
    auto sink = std::make_shared<LogSinkMock>();
    lgr->setSink(sink);

    auto sink_chain = lgr->GetSink();
    EXPECT_EQ(sink_chain, sink);

    delete lgr;
}

TEST(LogChannel_UT, GetIsRegistered_PositiveAndNegativeCases_Success) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new (std::nothrow) LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};

    lgr->is_registered_ = true;
    ASSERT_TRUE(lgr->IsRegistered());

    lgr->is_registered_ = false;
    ASSERT_FALSE(lgr->IsRegistered());

    delete lgr;
}

TEST(LogChannel_UT, SetIsRegistered_PositiveAndNegativeCases_Success) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new (std::nothrow) LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};

    lgr->SetRegistered(true);
    ASSERT_TRUE(lgr->is_registered_);

    lgr->SetRegistered(false);
    ASSERT_FALSE(lgr->is_registered_);

    delete lgr;
}

TEST(LogChannel_UT, GetIsRegistered_DirectlyModifyClassVariable_Success) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new (std::nothrow) LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};

    lgr->is_registered_ = false;
    ASSERT_FALSE(lgr->IsRegistered());

    delete lgr;
}

TEST(LogChannel_UT, GetLogger_UsingLoggerMock_SameInstance_Success) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    auto lgr_m = new (std::nothrow) LoggerMock{};

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1).WillOnce(Return(ByMove(std::unique_ptr<ILogger>(lgr_m))));
    auto lgr = new (std::nothrow) LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};

    EXPECT_EQ(&lgr->GetLogger(), lgr_m);

    delete lgr;
}

TEST(LogChannel_UT, IsRegistered_UsingLoggerMock_Success) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    auto lgr_m = new (std::nothrow) LoggerMock{};

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1).WillOnce(Return(ByMove(std::unique_ptr<ILogger>(lgr_m))));
    auto lgr = new (std::nothrow) LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};

    EXPECT_FALSE(lgr->IsRegistered());
    lgr->SetRegistered(true);
    EXPECT_TRUE(lgr->IsRegistered());
    lgr->SetRegistered(false);
    EXPECT_FALSE(lgr->IsRegistered());

    delete lgr;
}

TEST(LogChannel_UT, GetContextDescription_Success) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new (std::nothrow) LogChannel{lfs, "LOG1", "desc", LogChannelLevel{LogLevel::kInfo}};

    EXPECT_EQ(lgr->GetDesc(), "desc");

    delete lgr;
}

TEST(LogChannel_UT, GetContextDescription_EmptyDescription_BoundaryValue) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    auto lgr = new (std::nothrow) LogChannel{lfs, "LOG1", "", LogChannelLevel{LogLevel::kInfo}};

    EXPECT_EQ(lgr->GetDesc(), "");

    delete lgr;
}

TEST(LogChannel_UT, LogAPI_CallsCreateLogStream_Success) {
    auto lf = new LogFactoryMock{};
    auto lfs = std::shared_ptr<ILogFactory>(lf);

    EXPECT_CALL(*lf, CreateLogger(_)).Times(1);
    EXPECT_CALL(*lf, CreateLogStream(_, LogLevel::kInfo))
        .Times(1)
        .WillOnce(Return(ByMove(LogStream{LogLevel::kVerbose, nullptr})));
    auto lgr = new (std::nothrow) LogChannel{lfs, "LOG1", "desc", LogChannelLevel{LogLevel::kInfo}};
    lgr->Log(LogLevel::kInfo);

    delete lgr;
}

TEST(PoolAllocator_UT, PoolAllocator_Equality) {
    ara::log::internal::PoolAllocator<int, ara::log::internal::MP_TAG> alloc1{};
    ara::log::internal::PoolAllocator<int, ara::log::internal::MP_TAG> alloc2{};

    EXPECT_TRUE(alloc1 == alloc2);
    EXPECT_FALSE(alloc1 != alloc2);
}

TEST(PoolAllocator_UT, Allocate_InvalidSize_BoundaryValue) {
    ara::log::internal::PoolAllocator<int, ara::log::internal::MP_TAG> alloc1{};
    EXPECT_DEATH(alloc1.allocate(std::size_t(-1)), "allocate: integer overflow when allocating memory");
}

template <typename T>
class SafeQueue_UT : public ::testing::Test {};
using Types = testing::Types<bool, char, ara::core::String, std::uint8_t, int, long, long long, unsigned long, unsigned long long, float,
                             double, long double>;

ara::core::String setSampleValue(ara::core::String input){
    return input.append(ara::core::String("Fox "));
}

template <typename T, typename = typename std::enable_if<std::is_arithmetic<T>::value>::type>
T setSampleValue(T input){
    return  static_cast<T>(1 + input);
}

TYPED_TEST_CASE(SafeQueue_UT, Types);

TYPED_TEST(SafeQueue_UT, push_type_success) {
    using T = TypeParam;
    ara::log::internal::SafeQueue<T> queue;
    T val = setSampleValue(T());
    queue.push(val);
    EXPECT_TRUE(queue.front() == val);
}

TYPED_TEST(SafeQueue_UT, pop_type_success) {
    using T = TypeParam;
    ara::log::internal::SafeQueue<T> queue;
    T val = setSampleValue(T());
    T val2 = setSampleValue(val);
    queue.push(val);
    queue.push(val2);
    queue.pop();
    EXPECT_TRUE(queue.front() == val2);
}

TYPED_TEST(SafeQueue_UT, empty_type_success) {
    using T = TypeParam;
    ara::log::internal::SafeQueue<T> queue;
    EXPECT_TRUE(queue.empty());
    T val = setSampleValue(T());
    queue.push(val);
    EXPECT_FALSE(queue.empty());
}

TYPED_TEST(SafeQueue_UT, front_type_success) {
    using T = TypeParam;
    ara::log::internal::SafeQueue<T> queue;
    T val = setSampleValue(T());
    queue.push(val);
    EXPECT_EQ(queue.queue_.front(), queue.front());
}

TYPED_TEST(SafeQueue_UT, front_constType_success) {
    using T = TypeParam;
    T val = setSampleValue(T());
    ara::log::internal::SafeQueue<T> queue;
    queue.push(val);
    ara::log::internal::SafeQueue<T> const& queue_const = queue;
    T const expect = val;
    T const result2  = queue_const.front();
    EXPECT_EQ(expect, result2);
}

} //namespace logger_ut

int main(int argc, char** argv) {
    testing::InitGoogleTest(&argc, argv);
    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().initialize(
        static_cast<std::size_t>(bosch::vrte::log::MP_CAP));

    auto x = RUN_ALL_TESTS();

    ara::core::pmr::GlobalSafeMemoryPool<ara::log::internal::MP_TAG>::get().deinitialize();
    return x;
}
