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

// logmocks_UT serves the purpose to detect public API changes
// of ara/log/logger.h and ara/log/log_stream.h.
// Stubs & mocks may be adapted accordingly.

#include "common/ExcludeCoverageAdapter.h"
EXCLUDE_COVERAGE_START("Excluded from this test")
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <memory>
#include "mocks/i_log_manager_mock.h"
#include "LoggingMock.h"
EXCLUDE_COVERAGE_END

using ::testing::_;
using ::testing::ElementsAre;

/// @brief Unit-Tests for the offered ara-log mock APIs
///
/// @defgroup AraLogMocks_21-11_UT AraLog Mock UTs
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: MockAraLog_UT
///     :id: TS_UT_MOCKARALOG_21-11
///     :status: accepted
///     :tests: SWS_LOG_00021, SWS_LOG_00201, PUB_ARA_LOG_LOGSTREAM, PUB_ARA_LOG_LOGGER, PUB_ARA_LOG_LOGGING
///     :satisfied_by: UT_TESTFILE_logmocks
///     :tags: test_interface, test_req_based
///
///     **Test Scope:**
///
///         Verify the behavior of the external mock interfaces offered to users of ara-log on unit-level.
///
///     **Test Design:**
///
///         GoogleTest Framework together with mock-interfaces created by extending the respective public API mock classes.
///
///     **Expected Result:**
///
///         All test-cases pass successfully, with no errors reported.
///
/// @endverbatim

/// @brief LogMocks class Unit-Tests
///
/// @page LogMocksUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: logmocks_UT
///    :id: TS_UT_logmocks
///    :status: accepted
///    :tests: SC_LOG_CORE
///    :satisfied_by: UT_TESTFILE_LOGMOCKS
///    :tags: test_interface, test_boundary, test_req_based, no_test_equi_class
///
///    Test Design
///    """""""""""
///    - Check for the mock APIs for all Logger class methods.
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

class MockAraLog_UT : public ::testing::Test {
   public:
    std::shared_ptr<ara::log::LoggingMock> ara_logging_mock{std::make_shared<ara::log::LoggingMock>()};
    std::shared_ptr<ara::log::LoggerMock> ara_logger_mock{std::make_shared<ara::log::LoggerMock>()};
    const char* testConstCar = "const char *";
    ara::core::StringView testStringView = "ara::core::StringView";
    MockAraLog_UT() {
        loggingMock_ptr = ara_logging_mock;
        loggerMock_ptr = ara_logger_mock;
    }
};

/// @addtogroup AraLogMocks_21-11_UT AraLog Mocks Test
/// @verbatim embed:rst:leading-slashes
///
///  **Test Case:** Validate the mock API calls for all Logger class methods.
///
///  **Expected Result:**
///
///      Verify that the mock APIs for all Logger class methods are created and invoked successfully via the test-fixture.
///
/// @endverbatim

/**
 * @traceid{SWS_LOG_00021}
 */
namespace log_mock_ut {

TEST_F(MockAraLog_UT, LogFatal) {
    ara::log::LogLevel log_level = ara::log::LogLevel::kFatal;
    ara::log::Logger ctxt("ctxId", "ctxDescription", log_level);
    EXPECT_CALL(*ara_logging_mock, CreateLogger(testing::_, testing::_, testing::_)).WillOnce(testing::ReturnRef(ctxt));
    ara::log::Logger& ctx = ara::log::CreateLogger("ctxId", "ctxDescription");

    EXPECT_CALL(*ara_logger_mock, LogFatal())
        .WillRepeatedly(testing::Return(testing::ByMove(ara::log::LogStream(log_level, ctx))));

    ctx.LogFatal() << true << static_cast<std::uint8_t>(8) << static_cast<std::uint16_t>(16)
                   << static_cast<std::uint32_t>(32) << static_cast<std::uint64_t>(64) << static_cast<std::int8_t>(-8)
                   << static_cast<std::int16_t>(-16) << static_cast<std::int64_t>(-64) << static_cast<float>(-3.14)
                   << -3.14 << ara::log::HexFormat(static_cast<std::uint8_t>(0xAB))
                   << ara::log::BinFormat(static_cast<std::uint8_t>(0xCD))
                   << ara::log::HexFormat(static_cast<std::uint16_t>(0xAB))
                   << ara::log::BinFormat(static_cast<std::uint16_t>(0xCD))
                   << ara::log::HexFormat(static_cast<std::uint32_t>(0xAB))
                   << ara::log::BinFormat(static_cast<std::uint32_t>(0xCD))
                   << ara::log::HexFormat(static_cast<std::uint64_t>(0xAB))
                   << ara::log::BinFormat(static_cast<std::uint64_t>(0xCD)) << testConstCar << testStringView;
}

TEST_F(MockAraLog_UT, LogError) {
    ara::log::LogLevel log_level = ara::log::LogLevel::kError;
    ara::log::Logger ctxt("ctxId", "ctxDescription", log_level);
    EXPECT_CALL(*ara_logging_mock, CreateLogger(testing::_, testing::_, testing::_)).WillOnce(testing::ReturnRef(ctxt));
    ara::log::Logger& ctx = ara::log::CreateLogger("ctxId", "ctxDescription", log_level);

    EXPECT_CALL(*ara_logger_mock, LogError())
        .WillRepeatedly(testing::Return(testing::ByMove(ara::log::LogStream(log_level, ctx))));

    ctx.LogError() << true << static_cast<std::uint8_t>(8) << static_cast<std::uint16_t>(16)
                   << static_cast<std::uint32_t>(32) << static_cast<std::uint64_t>(64) << static_cast<std::int8_t>(-8)
                   << static_cast<std::int16_t>(-16) << static_cast<std::int64_t>(-64) << static_cast<float>(-3.14)
                   << -3.14 << ara::log::HexFormat(static_cast<std::uint8_t>(0xAB))
                   << ara::log::BinFormat(static_cast<std::uint8_t>(0xCD))
                   << ara::log::HexFormat(static_cast<std::uint16_t>(0xAB))
                   << ara::log::BinFormat(static_cast<std::uint16_t>(0xCD))
                   << ara::log::HexFormat(static_cast<std::uint32_t>(0xAB))
                   << ara::log::BinFormat(static_cast<std::uint32_t>(0xCD))
                   << ara::log::HexFormat(static_cast<std::uint64_t>(0xAB))
                   << ara::log::BinFormat(static_cast<std::uint64_t>(0xCD)) << testConstCar << testStringView;
}

TEST_F(MockAraLog_UT, LogWarn) {
    ara::log::LogLevel log_level = ara::log::LogLevel::kWarn;
    ara::log::Logger ctxt("ctxId", "ctxDescription", log_level);
    EXPECT_CALL(*ara_logging_mock, CreateLogger(testing::_, testing::_, testing::_)).WillOnce(testing::ReturnRef(ctxt));
    ara::log::Logger& ctx = ara::log::CreateLogger("ctxId", "ctxDescription");

    EXPECT_CALL(*ara_logger_mock, LogWarn())
        .WillRepeatedly(testing::Return(testing::ByMove(ara::log::LogStream(log_level, ctx))));

    ctx.LogWarn() << true << static_cast<std::uint8_t>(8) << static_cast<std::uint16_t>(16)
                  << static_cast<std::uint32_t>(32) << static_cast<std::uint64_t>(64) << static_cast<std::int8_t>(-8)
                  << static_cast<std::int16_t>(-16) << static_cast<std::int64_t>(-64) << static_cast<float>(-3.14)
                  << -3.14 << ara::log::HexFormat(static_cast<std::uint8_t>(0xAB))
                  << ara::log::BinFormat(static_cast<std::uint8_t>(0xCD))
                  << ara::log::HexFormat(static_cast<std::uint16_t>(0xAB))
                  << ara::log::BinFormat(static_cast<std::uint16_t>(0xCD))
                  << ara::log::HexFormat(static_cast<std::uint32_t>(0xAB))
                  << ara::log::BinFormat(static_cast<std::uint32_t>(0xCD))
                  << ara::log::HexFormat(static_cast<std::uint64_t>(0xAB))
                  << ara::log::BinFormat(static_cast<std::uint64_t>(0xCD)) << testConstCar << testStringView;
}

TEST_F(MockAraLog_UT, LogInfo) {
    ara::log::LogLevel log_level = ara::log::LogLevel::kInfo;
    ara::log::Logger ctxt("ctxId", "ctxDescription", log_level);
    EXPECT_CALL(*ara_logging_mock, CreateLogger(testing::_, testing::_, testing::_)).WillOnce(testing::ReturnRef(ctxt));
    ara::log::Logger& ctx = ara::log::CreateLogger("ctxId", "ctxDescription");

    EXPECT_CALL(*ara_logger_mock, LogInfo())
        .WillRepeatedly(testing::Return(testing::ByMove(ara::log::LogStream(log_level, ctx))));

    ctx.LogInfo() << true << static_cast<std::uint8_t>(8) << static_cast<std::uint16_t>(16)
                  << static_cast<std::uint32_t>(32) << static_cast<std::uint64_t>(64) << static_cast<std::int8_t>(-8)
                  << static_cast<std::int16_t>(-16) << static_cast<std::int64_t>(-64) << static_cast<float>(-3.14)
                  << -3.14 << ara::log::HexFormat(static_cast<std::uint8_t>(0xAB))
                  << ara::log::BinFormat(static_cast<std::uint8_t>(0xCD))
                  << ara::log::HexFormat(static_cast<std::uint16_t>(0xAB))
                  << ara::log::BinFormat(static_cast<std::uint16_t>(0xCD))
                  << ara::log::HexFormat(static_cast<std::uint32_t>(0xAB))
                  << ara::log::BinFormat(static_cast<std::uint32_t>(0xCD))
                  << ara::log::HexFormat(static_cast<std::uint64_t>(0xAB))
                  << ara::log::BinFormat(static_cast<std::uint64_t>(0xCD)) << testConstCar << testStringView;
}

TEST_F(MockAraLog_UT, LogDebug) {
    ara::log::LogLevel log_level = ara::log::LogLevel::kDebug;
    ara::log::Logger ctxt("ctxId", "ctxDescription", log_level);
    EXPECT_CALL(*ara_logging_mock, CreateLogger(testing::_, testing::_, testing::_)).WillOnce(testing::ReturnRef(ctxt));
    ara::log::Logger& ctx = ara::log::CreateLogger("ctxId", "ctxDescription");

    EXPECT_CALL(*ara_logger_mock, LogDebug())
        .WillRepeatedly(testing::Return(testing::ByMove(ara::log::LogStream(log_level, ctx))));

    ctx.LogDebug() << true << static_cast<std::uint8_t>(8) << static_cast<std::uint16_t>(16)
                   << static_cast<std::uint32_t>(32) << static_cast<std::uint64_t>(64) << static_cast<std::int8_t>(-8)
                   << static_cast<std::int16_t>(-16) << static_cast<std::int64_t>(-64) << static_cast<float>(-3.14)
                   << -3.14 << ara::log::HexFormat(static_cast<std::uint8_t>(0xAB))
                   << ara::log::BinFormat(static_cast<std::uint8_t>(0xCD))
                   << ara::log::HexFormat(static_cast<std::uint16_t>(0xAB))
                   << ara::log::BinFormat(static_cast<std::uint16_t>(0xCD))
                   << ara::log::HexFormat(static_cast<std::uint32_t>(0xAB))
                   << ara::log::BinFormat(static_cast<std::uint32_t>(0xCD))
                   << ara::log::HexFormat(static_cast<std::uint64_t>(0xAB))
                   << ara::log::BinFormat(static_cast<std::uint64_t>(0xCD)) << testConstCar << testStringView;
}

TEST_F(MockAraLog_UT, LogVerbose) {
    ara::log::LogLevel log_level = ara::log::LogLevel::kVerbose;
    ara::log::Logger ctxt("ctxId", "ctxDescription", log_level);
    EXPECT_CALL(*ara_logging_mock, CreateLogger(testing::_, testing::_, testing::_)).WillOnce(testing::ReturnRef(ctxt));
    ara::log::Logger& ctx = ara::log::CreateLogger("ctxId", "ctxDescription");

    EXPECT_CALL(*ara_logger_mock, LogVerbose())
        .WillRepeatedly(testing::Return(testing::ByMove(ara::log::LogStream(log_level, ctx))));

    ctx.LogVerbose() << true << static_cast<std::uint8_t>(8) << static_cast<std::uint16_t>(16)
                     << static_cast<std::uint32_t>(32) << static_cast<std::uint64_t>(64) << static_cast<std::int8_t>(-8)
                     << static_cast<std::int16_t>(-16) << static_cast<std::int64_t>(-64) << static_cast<float>(-3.14)
                     << -3.14 << ara::log::HexFormat(static_cast<std::uint8_t>(0xAB))
                     << ara::log::BinFormat(static_cast<std::uint8_t>(0xCD))
                     << ara::log::HexFormat(static_cast<std::uint16_t>(0xAB))
                     << ara::log::BinFormat(static_cast<std::uint16_t>(0xCD))
                     << ara::log::HexFormat(static_cast<std::uint32_t>(0xAB))
                     << ara::log::BinFormat(static_cast<std::uint32_t>(0xCD))
                     << ara::log::HexFormat(static_cast<std::uint64_t>(0xAB))
                     << ara::log::BinFormat(static_cast<std::uint64_t>(0xCD)) << testConstCar << testStringView;
}

TEST_F(MockAraLog_UT, IsEnabled) {
    ara::log::LogLevel log_level = ara::log::LogLevel::kVerbose;
    ara::log::Logger ctxt("ctxId", "ctxDescription", log_level);
    EXPECT_CALL(*ara_logging_mock, CreateLogger(testing::_, testing::_, testing::_)).WillOnce(testing::ReturnRef(ctxt));
    ara::log::Logger& ctx = ara::log::CreateLogger("ctxId", "ctxDescription");

    EXPECT_CALL(*ara_logger_mock, IsEnabled(testing::_)).WillOnce(::testing::Return(true));
    EXPECT_EQ(ctx.IsEnabled(ara::log::LogLevel::kVerbose), true);
}

TEST_F(MockAraLog_UT, GetContext) {
    ara::log::LogLevel log_level = ara::log::LogLevel::kVerbose;
    ara::log::Logger ctxt("ctxId", "ctxDescription", log_level);
    EXPECT_CALL(*ara_logging_mock, CreateLogger(testing::_, testing::_, testing::_)).WillOnce(testing::ReturnRef(ctxt));
    ara::log::Logger& ctx = ara::log::CreateLogger("ctxId", "ctxDescription");

    EXPECT_CALL(*ara_logger_mock, GetContext());
    ctx.GetContext();
}

TEST_F(MockAraLog_UT, GetId) {
    ara::log::LogLevel log_level = ara::log::LogLevel::kVerbose;
    ara::log::Logger ctxt("ctxId", "ctxDescription", log_level);
    EXPECT_CALL(*ara_logging_mock, CreateLogger(testing::_, testing::_, testing::_)).WillOnce(testing::ReturnRef(ctxt));
    ara::log::Logger& ctx = ara::log::CreateLogger("ctxId", "ctxDescription");

    EXPECT_CALL(*ara_logger_mock, GetId()).WillOnce(::testing::Return(std::string("Hi")));
    EXPECT_EQ(ctx.GetId(), "Hi");
}

/// @addtogroup AraLogMocks_21-11_UT AraLog Mocks Test
/// @verbatim embed:rst:leading-slashes
///
///  **Test Case:** Result for ArgumentWrapper_ArithmeticType
///
///  **Expected Result:**
///
///      Create a wrapper Argument object for given Arithmetic Types successfully.
///
/// @endverbatim

/**
 * @traceid{SWS_LOG_00201}
 */
TEST_F(MockAraLog_UT, ArgumentWrapper_ArithmeticType) {
    int value1 = 24;
    const char* name1 = "speed";
    const char* unit = "km/h";

    auto int_arg1 = ara::log::Arg(value1, name1, unit);
    EXPECT_EQ(value1, int_arg1.value);
    EXPECT_STREQ(name1, int_arg1.name);
    EXPECT_STREQ(unit, int_arg1.unit);

    int value2 = 17;
    const char* name2 = "apples";
    auto int_arg2 = ara::log::Arg(value2, name2);
    EXPECT_EQ(value2, int_arg2.value);
    EXPECT_STREQ(name2, int_arg2.name);
    EXPECT_TRUE(int_arg2.unit == nullptr);

    int value3 = -20;
    auto int_arg3 = ara::log::Arg(value3);
    EXPECT_EQ(value3, int_arg3.value);
    EXPECT_TRUE(int_arg3.name == nullptr);
    EXPECT_TRUE(int_arg3.unit == nullptr);
}

/// @addtogroup AraLogMocks_21-11_UT AraLog Mocks Test
/// @verbatim embed:rst:leading-slashes
///
///  **Test Case:** Result for ArgumentWrapper_BoolType
///
///  **Expected Result:**
///
///     Create a wrapper Argument object for given Boolean Types successfully.
///
/// @endverbatim

/**
 * @traceid{SWS_LOG_00201}
 */
TEST_F(MockAraLog_UT, ArgumentWrapper_BoolType) {
    auto value = true;
    auto name = "boolean";
    auto bool_arg1 = ara::log::Arg(value, name);
    EXPECT_EQ(value, bool_arg1.value);
    EXPECT_STREQ(name, bool_arg1.name);
    EXPECT_TRUE(bool_arg1.unit == nullptr);

    value = false;
    auto bool_arg2 = ara::log::Arg(value);
    EXPECT_EQ(value, bool_arg2.value);
    EXPECT_TRUE(bool_arg2.name == nullptr);
    EXPECT_TRUE(bool_arg2.unit == nullptr);
}

/// @addtogroup AraLogMocks_21-11_UT AraLog Mocks Test
/// @verbatim embed:rst:leading-slashes
///
///  **Test Case:** Result for ArgumentWrapper_StringType
///
///  **Expected Result:**
///
///     Create a wrapper Argument object for given String Types successfully.
///
/// @endverbatim

/**
 * @traceid{SWS_LOG_00201}
 */
TEST_F(MockAraLog_UT, ArgumentWrapper_StringType) {
    ara::core::String value1 = "StringView1";
    ara::core::StringView value1_sv(value1);
    auto name1 = "stringview";
    auto stringview_arg1 = ara::log::Arg(value1_sv, name1);
    EXPECT_EQ(value1_sv, stringview_arg1.value);
    EXPECT_STREQ(name1, stringview_arg1.name);
    EXPECT_TRUE(stringview_arg1.unit == nullptr);

    ara::core::String value2 = "StringView2";
    ara::core::StringView value2_sv(value2);
    auto stringview_arg2 = ara::log::Arg(value2_sv);
    EXPECT_EQ(value2_sv, stringview_arg2.value);
    EXPECT_TRUE(stringview_arg2.name == nullptr);
    EXPECT_TRUE(stringview_arg2.unit == nullptr);

    ara::core::String value3 = "String1";
    auto name3 = "string";
    auto string_arg1 = ara::log::Arg(value3, name3);
    EXPECT_EQ(value3, string_arg1.value);
    EXPECT_STREQ(name3, string_arg1.name);
    EXPECT_TRUE(string_arg1.unit == nullptr);

    ara::core::String value4 = "String2";
    auto string_arg2 = ara::log::Arg(value4);
    EXPECT_EQ(value4, string_arg2.value);
    EXPECT_TRUE(string_arg2.name == nullptr);
    EXPECT_TRUE(string_arg2.unit == nullptr);
}

/// @addtogroup AraLogMocks_21-11_UT AraLog Mocks Tes
/// @verbatim embed:rst:leading-slashes
///
///  **Test Case:** Result for ArgumentWrapper_Span_Byte_Type
///
///  **Expected Result:**
///
///    Create a wrapper Argument object for given Span<Byte> Type successfully.
///
/// @endverbatim

/**
 * @traceid{SWS_LOG_00201}
 */
TEST_F(MockAraLog_UT, ArgumentWrapper_Span_Byte_Type) {
    ara::core::Byte byteArr[] = {ara::core::Byte{42}, ara::core::Byte{43}, ara::core::Byte{44}, ara::core::Byte{45}};
    ara::core::Byte oneEleByteArr[] = {ara::core::Byte{42}};

    auto value = ara::core::Span<const ara::core::Byte>(byteArr);
    auto name = "span";
    auto span_arg1 = ara::log::Arg(value, name);
    EXPECT_THAT(span_arg1.value,
                ElementsAre(ara::core::Byte{42}, ara::core::Byte{43}, ara::core::Byte{44}, ara::core::Byte{45}));
    EXPECT_STREQ(name, span_arg1.name);
    EXPECT_TRUE(span_arg1.unit == nullptr);

    value = ara::core::Span<const ara::core::Byte>(oneEleByteArr);
    auto span_arg2 = ara::log::Arg(value);
    EXPECT_THAT(span_arg2.value, ElementsAre(ara::core::Byte{42}));
    EXPECT_TRUE(span_arg2.name == nullptr);
    EXPECT_TRUE(span_arg2.unit == nullptr);
}

/**
 * @traceid{SWS_LOG_00205}
 */
TEST_F(MockAraLog_UT, RegisterConnectionStateHandler) {
    bosch::vrte::log::LogManagerMock lm{};
    ara::log::ClientState client_state = ara::log::ClientState::kUnknown;

    ara::log::ConnectionStateHandler callback = [&client_state](ara::log::ClientState cs) {
        client_state = cs;
    };

    EXPECT_CALL(*ara_logging_mock, RegisterConnectionStateHandler(_));
    ara::log::RegisterConnectionStateHandler(callback);
}

} //namespace log_mock_ut
