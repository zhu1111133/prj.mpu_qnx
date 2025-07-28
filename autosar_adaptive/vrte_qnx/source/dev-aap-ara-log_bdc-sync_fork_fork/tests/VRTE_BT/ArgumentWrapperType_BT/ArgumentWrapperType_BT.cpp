//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// @copyright (c) 2021-2024 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

/// @file  ArgumentWrapperType_BT.cpp
/// @brief binary tests - ArgumentWrapperType API
//==============================================================================

#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <ara/log/sync.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <tracer.hpp>
#include <chrono>
#include <thread>

using namespace std::chrono_literals;
using namespace ara::log;
using namespace std;

const char* types[] = {"boolean", "ui8", "ui16",  "ui32",   "ui64",       "i8",          "i16",
                       "i32",     "i64", "float", "double", "stringview", "const char*", "span<byte>"};

class BT_ArgumentWrapperType : public ::testing::Test {

   public:
    const char* unit = "units";
};

TEST_F(BT_ArgumentWrapperType, Ctor_ArithmeticType) {
    try {
        Arg(24.3, "speed", "km/h");
        Arg(17, "jokers");
        Arg(-20);
    } catch (...) {
        std::cerr << "should never be reached" << std::endl;
        FAIL();
    }
}

TEST_F(BT_ArgumentWrapperType, Ctor_BoolType) {
    try {
        Arg(true, "boolean");
        Arg(false);
    } catch (...) {
        std::cerr << "should never be reached" << std::endl;
        FAIL();
    }
}

TEST_F(BT_ArgumentWrapperType, Ctor_StringType) {
    try {
        Arg(ara::core::StringView("StringView1"), "stringview");
        Arg(ara::core::StringView("StringView2"));
        Arg(ara::core::String("String1"), "string");
        Arg(ara::core::String("String2"));
    } catch (...) {
        std::cerr << "should never be reached" << std::endl;
        FAIL();
    }
}

TEST_F(BT_ArgumentWrapperType, Ctor_Span_Byte_Type) {
    try {
        ara::core::Byte byteArr[] = {ara::core::Byte{42}, ara::core::Byte{43}, ara::core::Byte{44},
                                     ara::core::Byte{45}};
        ara::core::Byte oneEleByteArr[] = {ara::core::Byte{42}};

        Arg<ara::core::Span<const ara::core::Byte>>(ara::core::Span<const ara::core::Byte>(byteArr), "span");
        Arg<ara::core::Span<const ara::core::Byte>>(ara::core::Span<const ara::core::Byte>(oneEleByteArr));
    } catch (...) {
        std::cerr << "should never be reached" << std::endl;
        FAIL();
    }
}

TEST_F(BT_ArgumentWrapperType, Logging_ArgumentWrapper_Bool_Type) {
    Logger& ctx = CreateLogger("CTX0", "test context");

    // Support logging for ara::log::Argument objects
    // bool type
    const bool bool_value1 = false;
    auto bool_arg1 = Arg(bool_value1, types[0]);
    ctx.LogWarn() << bool_arg1;

    const bool bool_value2 = true;
    auto bool_arg2 = Arg(bool_value2);
    ctx.LogWarn() << bool_arg2;
}

TEST_F(BT_ArgumentWrapperType, Logging_ArgumentWrapper_StringView_Type) {
    Logger& ctx = CreateLogger("CTX0", "test context");

    // Support logging for ara::log::Argument objects
    // stringview type
    const ara::core::StringView stringView("StringView");
    auto stringview_arg1 = ara::log::Arg(stringView, types[11]);
    ctx.LogWarn() << stringview_arg1;

    auto stringview_arg2 = ara::log::Arg(stringView);
    ctx.LogWarn() << stringview_arg2;

    // const char* type
    const char* char_string = "This data is used for testing";
    auto char_arg1 = ara::log::Arg(char_string, types[12]);
    ctx.LogWarn() << char_arg1;
}

TEST_F(BT_ArgumentWrapperType, Logging_ArgumentWrapper_Span_Byte_Type) {
    Logger& ctx = CreateLogger("CTX0", "test context");

    // Support logging for ara::log::Argument objects
    // Span<Byte> type
    ara::core::Byte byteArr[] = {ara::core::Byte{42}, ara::core::Byte{43}, ara::core::Byte{44}, ara::core::Byte{45}};
    const ara::core::Span<const ara::core::Byte> spanByte(byteArr);
    auto span_byte_arg1 = ara::log::Arg(spanByte, types[13]);
    ctx.LogWarn() << span_byte_arg1;

    auto span_byte_arg2 = ara::log::Arg(spanByte);
    ctx.LogWarn() << span_byte_arg2;
}

TEST_F(BT_ArgumentWrapperType, Logging_ArgumentWrapper_UInt_Type) {
    Logger& ctx = CreateLogger("CTX0", "test context");

    // Support logging for ara::log::Argument object
    // unsigned integer types
    const std::uint8_t ui8 = 127;
    auto uint_arg1 = Arg(ui8, types[1], unit);
    ctx.LogWarn() << uint_arg1;

    const std::uint16_t ui16 = 32767;
    auto uint_arg2 = ara::log::Arg(ui16, types[2], unit);
    ctx.LogWarn() << uint_arg2;
    const std::uint32_t ui32 = 2147483647;
    auto uint_arg3 = ara::log::Arg(ui32, types[3], unit);
    ctx.LogWarn() << uint_arg3;

    const std::uint64_t ui64 = 9223372036854775807;
    auto uint_arg4 = ara::log::Arg(ui64, types[4], unit);
    ctx.LogWarn() << uint_arg4;
}

TEST_F(BT_ArgumentWrapperType, Logging_ArgumentWrapper_SInt_Type) {
    Logger& ctx = CreateLogger("CTX0", "test context");

    // Support logging for ara::log::Argument object
    // signed integer types
    const std::int8_t i8 = -127;
    auto int_arg1 = Arg(i8, types[5], unit);
    ctx.LogWarn() << int_arg1;

    const std::int16_t i16 = -32767;
    auto int_arg2 = ara::log::Arg(i16, types[6], unit);
    ctx.LogWarn() << int_arg2;

    const std::int32_t i32 = -2147483647;
    auto int_arg3 = ara::log::Arg(i32, types[7], unit);
    ctx.LogWarn() << int_arg3;

    const std::int64_t i64 = -9223372036854775807;
    auto int_arg4 = ara::log::Arg(i64, types[8], unit);
    ctx.LogWarn() << int_arg4;
}

TEST_F(BT_ArgumentWrapperType, Logging_ArgumentWrapper_Float_Type) {
    Logger& ctx = CreateLogger("CTX0", "test context");

    // Support logging for ara::log::Argument object
    // float types
    const float f = 12.712389f;
    auto float_arg = ara::log::Arg(f, types[9], unit);
    ctx.LogWarn() << float_arg;

    const double d = 12789106.712389;
    auto double_arg = ara::log::Arg(d, types[10], unit);
    ctx.LogWarn() << double_arg;

}

TEST_F(BT_ArgumentWrapperType, Logging_ArgumentWrapper_Without_Name_Unit) {
    Logger& ctx = CreateLogger("CTX0", "test context");

    // Support logging for unsigned interegs without unit
    const std::uint8_t ui8 = 127;
    auto uint_arg1 = Arg(ui8, types[1]);
    ctx.LogWarn() << uint_arg1;

    // Support logging for unsigned interegs without name & unit
    auto uint_arg2 = Arg(ui8);
    ctx.LogWarn() << uint_arg2;

    // Support logging for signed interegs without unit
    const std::int8_t i8 = -127;
    auto int_arg1 = Arg(i8, types[5]);
    ctx.LogWarn() << int_arg1;

    // Support logging for signed interegs without name & unit
    auto int_arg2 = Arg(i8);
    ctx.LogWarn() << int_arg2;

    // Support logging for float type without unit
    const float f = 12.712389f;
    auto float_arg1 = ara::log::Arg(f, types[9]);
    ctx.LogWarn() << float_arg1;


    // Support logging for float type without name & unit
    auto float_arg2 = ara::log::Arg(f);
    ctx.LogWarn() << float_arg2;

    // Support logging for float type without unit
    const double d = 12789106.712389;
    auto double_arg1 = ara::log::Arg(d, types[10]);
    ctx.LogWarn() << double_arg1;

    // Support logging for float type without name & unit
    auto double_arg2 = ara::log::Arg(d, types[10]);
    ctx.LogWarn() << double_arg2;
}

TEST_F(BT_ArgumentWrapperType, Logging_ArgumentWrapper_Temporary_Attributes) {
    Logger& ctx = CreateLogger("CTX0", "test context");

    auto temp_arg1 = ara::log::Arg(17, "Area", "m/s");
    ctx.LogWarn() << temp_arg1;

    auto temp_arg2 = ara::log::Arg(17091, "Amount");
    ctx.LogWarn() << temp_arg2;

    auto temp_arg3 = ara::log::Arg(19);
    ctx.LogWarn() << temp_arg3;

    ctx.LogWarn() << ara::log::Arg(17, "Area", "m/s");

}

/* main */
int main(int argc, char** argv) {
    ::testing::InitGoogleTest(&argc, argv);

    ara::core::Initialize();

    bosch::vrte::log::heap::Tracer::Enable();

    int result = RUN_ALL_TESTS();

    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();

    return result;
}
