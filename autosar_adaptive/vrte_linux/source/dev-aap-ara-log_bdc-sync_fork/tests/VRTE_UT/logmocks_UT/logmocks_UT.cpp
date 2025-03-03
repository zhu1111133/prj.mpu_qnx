//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2020-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

// logmocks_UT serves the purpose to detect public API changes
// of ara/log/logger.h and ara/log/log_stream.h.
// Stubs & mocks may be adapted accordingly.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <memory>

#include "LoggingMock.h"
#include "mocks/i_log_manager_mock.h"

using ::testing::_;
using ::testing::ElementsAre;

/// @brief MockAraLog Test
///
/// @defgroup MockAraLog_ar2011_Unit_Test AraLog Unit Test
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: MockAraLog Unit Test
///     :id: TS_UNIT_MockARALOG_AR2011
///     :status: accepted
///     :tests: SWS_LOG_00021
///     :satisfied_by: UT_TESTFILE_MockAraLog_ar2011
///
///     **Test Scope**
///
///     | Verify the behavior of Ara Log elements.
///
///     **Test Design**
///
///     | Google test with interfaces for Ara Log methods.
///
///     **Expected Result**
///
///     | Zero failed tests.
///
/// @endverbatim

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

/// @addtogroup MockAraLog_ar2011_Unit_Test AraLog Tests
/// @verbatim embed:rst:leading-slashes
///   .. test-case:: Result for CreateLogger
///      :file: data/MockAraLog_ar2011_UT.xml
///      :suite: MockAraLog_UT
///      :case: LogFatal
///      :id: MOCKARALOG_CREATELOGGER
///
///      **Expected Result:**
///
///      | Verify that ara::log::CreateLogger is invoked.
///
/// @endverbatim

/**
 * @traceid{SWS_LOG_00021}
 */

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

/// @addtogroup MockAraLog_ar2011_Unit_Test AraLog Tests
/// @verbatim embed:rst:leading-slashes
///   .. test-case:: Result for ArgumentWrapper_ArithmeticType
///      :file: data/MockAraLog_ar2011_UT.xml
///      :suite: MockAraLog_UT
///      :case: ArgumentWrapper_ArithmeticType
///      :id: MOCKARALOG_ARGUMENTWRAPPER_ARITHMETICTYPE
///
///      **Expected Result:**
///
///      | Create a wrapper Argument object for given Arithmetic Types.
///
/// @endverbatim

/**
 * @traceid{SWS_LOG_00201}
 */
TEST_F(MockAraLog_UT, ArgumentWrapper_ArithmeticType) {
    auto value = 24;
    auto name = "speed";
    auto unit = "km/h";

    auto int_arg1 = ara::log::Arg(value, name, unit);
    EXPECT_EQ(value, int_arg1.value);
    EXPECT_STREQ(name, int_arg1.name);
    EXPECT_STREQ(unit, int_arg1.unit);

    value = 17;
    name = "apples";
    auto int_arg2 = ara::log::Arg(value, name);
    EXPECT_EQ(value, int_arg2.value);
    EXPECT_STREQ(name, int_arg2.name);
    EXPECT_TRUE(int_arg2.unit == nullptr);

    value = -20;
    auto int_arg3 = ara::log::Arg(value);
    EXPECT_EQ(value, int_arg3.value);
    EXPECT_TRUE(int_arg3.name == nullptr);
    EXPECT_TRUE(int_arg3.unit == nullptr);
}

/// @addtogroup MockAraLog_ar2011_Unit_Test AraLog Tests
/// @verbatim embed:rst:leading-slashes
///   .. test-case:: Result for ArgumentWrapper_BoolType
///      :file: data/MockAraLog_ar2011_UT.xml
///      :suite: MockAraLog_UT
///      :case: ArgumentWrapper_BoolType
///      :id: MOCKARALOG_ARGUMENTWRAPPER_BOOLTYPE
///
///      **Expected Result:**
///
///      | Create a wrapper Argument object for given Boolean Types.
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

/// @addtogroup MockAraLog_ar2011_Unit_Test AraLog Tests
/// @verbatim embed:rst:leading-slashes
///   .. test-case:: Result for ArgumentWrapper_StringType
///      :file: data/MockAraLog_ar2011_UT.xml
///      :suite: MockAraLog_UT
///      :case: ArgumentWrapper_StringType
///      :id: MOCKARALOG_ARGUMENTWRAPPER_STRINGTYPE
///
///      **Expected Result:**
///
///      | Create a wrapper Argument object for given String Types.
///
/// @endverbatim

/**
 * @traceid{SWS_LOG_00201}
 */
TEST_F(MockAraLog_UT, ArgumentWrapper_StringType) {
    auto value = ara::core::StringView("StringView1");
    auto name = "stringview";
    auto stringview_arg1 = ara::log::Arg(value, name);
    EXPECT_EQ(value, stringview_arg1.value);
    EXPECT_STREQ(name, stringview_arg1.name);
    EXPECT_TRUE(stringview_arg1.unit == nullptr);

    value = ara::core::StringView("StringView2");
    auto stringview_arg2 = ara::log::Arg(value);
    EXPECT_EQ(value, stringview_arg2.value);
    EXPECT_TRUE(stringview_arg2.name == nullptr);
    EXPECT_TRUE(stringview_arg2.unit == nullptr);

    value = ara::core::String("String1");
    name = "string";
    auto string_arg1 = ara::log::Arg(value, name);
    EXPECT_EQ(value, string_arg1.value);
    EXPECT_STREQ(name, string_arg1.name);
    EXPECT_TRUE(string_arg1.unit == nullptr);

    value = ara::core::String("String2");
    auto string_arg2 = ara::log::Arg(value);
    EXPECT_EQ(value, string_arg2.value);
    EXPECT_TRUE(string_arg2.name == nullptr);
    EXPECT_TRUE(string_arg2.unit == nullptr);
}

/// @addtogroup MockAraLog_ar2011_Unit_Test AraLog Tests
/// @verbatim embed:rst:leading-slashes
///   .. test-case:: Result for ArgumentWrapper_Span_Byte_Type
///      :file: data/MockAraLog_ar2011_UT.xml
///      :suite: MockAraLog_UT
///      :case: ArgumentWrapper_Span_Byte_Type
///      :id: MOCKARALOG_ARGUMENTWRAPPER_SPAN_BYTE_TYPE
///
///      **Expected Result:**
///
///      | Create a wrapper Argument object for given Span<Byte> Type.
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
