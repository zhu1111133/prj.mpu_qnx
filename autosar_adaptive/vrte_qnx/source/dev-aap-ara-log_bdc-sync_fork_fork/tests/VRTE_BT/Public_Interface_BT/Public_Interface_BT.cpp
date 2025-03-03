//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

// Execute ctest --verbose -R Public_Interface_BT in the build folder to visually inspect the log traces.

#include <ara/core/initialization.h>
#include <ara/core/instance_specifier.h>
#include <ara/log/logger.h>
#include <chrono>
#include <thread>
#include <tracer.hpp>
#include <chrono>
#include <thread>

using namespace std::chrono_literals;

void Test_StringType(ara::log::Logger& test_logger) {
    const ara::core::String testStr("String");
    const ara::core::StringView testStrView("StringView");

    test_logger.LogInfo() << "Hello World!";
    test_logger.LogInfo() << testStr;
    test_logger.LogInfo() << testStrView;
}

void Test_InstanceSpecifierType(ara::log::Logger& test_logger) {
    ara::core::InstanceSpecifier test_inst_spec(ara::core::StringView("Test_InstanceSpecifier"));
    test_logger.LogInfo() << test_inst_spec;
}

// tests SWS_LOG_00129
void Test_WithLocationAPI(ara::log::Logger& test_logger) {
    // Positive Case: No payload logged before WithLocation() is called, success
    test_logger.LogInfo().WithLocation("Public_Interface_BT.cpp", 10) << "payload";
    
    // Negative Case: Some payload has been logged before WithLocation() is called - API should have no effect
    auto stream{test_logger.LogInfo()};
    stream << "Before calling WithLocation().";
    stream.WithLocation("Public_Interface_BT.cpp", 20);
    stream << "After calling WithLocation().";
    stream.Flush();
}

// tests SWS_LOG_00125
void Test_chronoType(ara::log::Logger& test_logger) {
    test_logger.LogInfo() << std::chrono::nanoseconds(1);                                // ns
    test_logger.LogInfo() << std::chrono::microseconds(2);                               // us
    test_logger.LogInfo() << std::chrono::milliseconds(3);                               // ms
    test_logger.LogInfo() << std::chrono::duration<int, std::centi>(4);                  // cs
    test_logger.LogInfo() << std::chrono::duration<int, std::deci>(4);                   // ds
    test_logger.LogInfo() << std::chrono::duration<int, std::ratio<1>>(4);               // s
    test_logger.LogInfo() << std::chrono::duration<int, std::ratio<60>>(4);              // min
    test_logger.LogInfo() << std::chrono::duration<std::uint64_t, std::ratio<3600>>(5);  // h
    test_logger.LogInfo() << std::chrono::duration<float, std::ratio<86400>>(6.2);       // d
    test_logger.LogInfo() << std::chrono::duration<double, std::ratio<604800>>(7.8);     // weeks
    test_logger.LogInfo() << std::chrono::duration<double, std::ratio<2629746>>(-3.14);  // mo
    test_logger.LogInfo() << std::chrono::duration<long int, std::ratio<31556952>>(
        static_cast<long int>(13.81 * 10e+9));                                           // a
}

void Test_SpanByteType(ara::log::Logger& test_logger) {
    ara::core::Byte byteArr[] = {ara::core::Byte{42}, ara::core::Byte{43}, ara::core::Byte{44}, ara::core::Byte{45}};
    ara::core::Byte oneEleByteArr[] = {ara::core::Byte{42}};
    const ara::core::Span<const ara::core::Byte> spanByte(byteArr);
    const ara::core::Span<const ara::core::Byte> emptySpanByte;
    const ara::core::Span<const ara::core::Byte> oneEleSpanByte(oneEleByteArr);

    test_logger.LogInfo() << spanByte;
    test_logger.LogInfo() << emptySpanByte;
    test_logger.LogInfo() << oneEleSpanByte;
}

void Test_PtrType(ara::log::Logger& test_logger) {
    const void* const ptrAddr = new int(5);
    test_logger.LogInfo() << ptrAddr;
    delete static_cast<const int*>(ptrAddr);
}

int main() {
    ara::core::Initialize();
    
    bosch::vrte::log::heap::Tracer::Enable();

    ara::log::Logger& main_ctx = ara::log::CreateLogger("MAIN", "Main thread context", ara::log::LogLevel::kInfo);

    // Invoke all the test cases for individual Types/APIs
    Test_StringType(main_ctx);
    Test_InstanceSpecifierType(main_ctx);
    Test_WithLocationAPI(main_ctx);
    Test_chronoType(main_ctx);
    Test_SpanByteType(main_ctx);
    Test_PtrType(main_ctx);

    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();
    return 0;
}
