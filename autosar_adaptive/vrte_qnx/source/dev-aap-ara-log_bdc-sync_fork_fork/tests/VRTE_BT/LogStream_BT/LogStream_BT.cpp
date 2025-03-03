//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// [2022-2024] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "CustomTypes.h"

#include <ara/core/initialization.h>
#include <ara/core/error_code.h>
#include <ara/log/log_stream.h>
#include <ara/log/logger.h>
#include <dlt/dlt.h>
#include <dlt/dlt_common.h>
#include <err.h>
#include <unistd.h>
#include <sstream>
#include <vector>
#include <tracer.hpp>
#include <chrono>
#include <thread>

using namespace std::chrono_literals;

void testTypeRepresentation() {
    std::uint8_t num_u8{127};
    std::int8_t num_8{-127};
    std::uint16_t num_u16{32767};
    std::int16_t num_16{-32767};
    std::uint32_t num_u32{2147483647};
    std::int32_t num_32{-2147483647};
    std::uint64_t num_u64{9223372036854775807};
    std::int64_t num_64{-9223372036854775807};

    // tests SWS_LOG_00041 to SWS_LOG_00048
    Logger& log_native_types{CreateLogger("CTXT", "Logging Native Types and LogLevel")};
    log_native_types.LogWarn() << "data:" << num_u8 << num_8 << num_u16 << num_16 << num_u32 << num_32 << num_u64 << num_64;

    // tests SWS_LOG_00053 to SWS_LOG_00056
    Logger& log_type_representation{CreateLogger("CTXT", "Logging native types as hexadecimal or binary types")};

    log_type_representation.LogWarn() << "some std::uint8_t number in hex:" << HexFormat(num_u8);

    log_type_representation.LogWarn() << "some negative std::int8_t number in hex:" << HexFormat(num_8);

    log_type_representation.LogWarn() << "some std::uint16_t number in hex:" << HexFormat(num_u16);

    log_type_representation.LogWarn() << "some negative std::int16_t number in hex:" << HexFormat(num_16);

    log_type_representation.LogWarn() << "some std::uint32_t number in hex:" << HexFormat(num_u32);

    log_type_representation.LogWarn() << "some negative std::int32_t number in hex:" << HexFormat(num_32);

    log_type_representation.LogWarn() << "some std::uint64_t number in hex:" << HexFormat(num_u64);

    log_type_representation.LogWarn() << "some negative std::int64_t number in hex:" << HexFormat(num_64);

    // tests SWS_LOG_00057 to SWS_LOG_00060
    log_type_representation.LogWarn() << "some std::uint8_t number in bin:" << BinFormat(num_u8);

    log_type_representation.LogWarn() << "some negative std::int8_t number in bin:" << BinFormat(num_8);

    log_type_representation.LogWarn() << "some std::uint16_t number in bin:" << BinFormat(num_u16);

    log_type_representation.LogWarn() << "some negative std::int16_t number in bin:" << BinFormat(num_16);

    log_type_representation.LogWarn() << "some std::uint32_t number in bin:" << BinFormat(num_u32);

    log_type_representation.LogWarn() << "some negative std::int32_t number in bin:" << BinFormat(num_32);

    log_type_representation.LogWarn() << "some std::uint64_t number in bin:" << BinFormat(num_u64);

    log_type_representation.LogWarn() << "some negative std::int64_t number in bin:" << BinFormat(num_64);
}

void testCustomTypes() {
    Logger& log_custom_datatype{CreateLogger("CTX1", "Logging a custom datatype")};

    char buffer[20] = {'H', 'e', 'l', 'l', 'o', ' ', 'w', 'o', 'r', 'l', 'd'};
    MyCustomStruct my_data{1234, "myData", 3.333f};
    MyCustomStruct2 my_data2{255, "myData2", 685.5889};

    // test SWS_LOG_00049, SWS_LOG_00050, SWS_LOG_00051
    log_custom_datatype.LogWarn() << 1u << 2L << "bla" << 1.23f << buffer << false << true << my_data;
    log_custom_datatype.LogWarn() << "myData2: " << my_data2;

    LogStream log{log_custom_datatype.LogWarn()};
    log << "message builder...";
    log << 123;
    log << "one more part.";

    log.Flush();  // send out what is in the buffer so far...
    log << "this is a new message using last stream object";
}

// tests SWS_LOG_00124
void testErrorCodeType() {
    Logger& log_errorcode_type{CreateLogger("CTX2", "Logging a ErrorCode type")};
    log_errorcode_type.LogWarn() << "ErrorCode Type:" << ara::core::ErrorCode(137, ara::core::GetCoreErrorDomain(), 42);
}

// tests SWS_LOG_00063
void testLogLevel() {
    Logger& log_loglevel{CreateLogger("CTX3", "Appends LogLevel enum parameter as text into message")};
    log_loglevel.LogFatal() << "log level value:" << LogLevel::kFatal;
    log_loglevel.LogFatal() << "log level value:" << LogLevel::kError;
    log_loglevel.LogFatal() << "log level value:" << LogLevel::kWarn;
    log_loglevel.LogFatal() << "log level value:" << LogLevel::kInfo;
    log_loglevel.LogFatal() << "log level value:" << LogLevel::kDebug;
    log_loglevel.LogFatal() << "log level value:" << LogLevel::kVerbose;
}

// tests SWS_LOG_00062
void testLogStringView() {
    Logger& logger_exmp{CreateLogger("CTX4", "Check String View")};
    ara::core::StringView aaaah = "a-a-a-ah";
    logger_exmp.LogError() << aaaah.substr(0U, 3U) << "LogStringView";
}

void test_CreateLogger_specified_loglevel() {
    std::string ctxname[6] = {"CTX5", "CTX6", "CTX7", "CTX8", "CTX9", "CTXA"};
    LogLevel lev[6] = {LogLevel::kFatal, LogLevel::kError, LogLevel::kWarn, LogLevel::kInfo, LogLevel::kDebug, LogLevel::kVerbose};
    for (int i = 0; i < 6; i++) {
        auto lgr = CreateLogger(ctxname[i], "CreateLogger with Loglevel Specified", lev[i]);
        lgr.LogFatal() << "Fatal Message. Specified LogLevel: " << lev[i];
        lgr.LogError() << "Error Message. Specified LogLevel: " << lev[i];
        lgr.LogWarn() << "Warn Message. Specified LogLevel: " << lev[i];
        lgr.LogInfo() << "Info Message. Specified LogLevel: " << lev[i];
        lgr.LogDebug() << "Debug Message. Specified LogLevel: " << lev[i];
        lgr.LogVerbose() << "Verbose Message. Specified LogLevel: " << lev[i];
    }
}

void testLogStreamIntoVariable() {
    Logger& lgr{CreateLogger("CTXB", "Check String View", LogLevel::kVerbose)};
    auto stream_fatal = lgr.LogFatal();
    stream_fatal << "Fatal Message using LogStream in Variable stream_fatal.";
    stream_fatal.Flush();
    auto stream_error = lgr.LogError();
    stream_error << "Error Message using LogStream in Variable stream_error.";
    stream_error.Flush();
    auto stream_warn = lgr.LogWarn();
    stream_warn << "Warn Message using LogStream in Variable stream_warn.";
    stream_warn.Flush();
    auto stream_info = lgr.LogInfo();
    stream_info << "Info Message using LogStream in Variable stream_info.";
    stream_info.Flush();
    auto stream_debug = lgr.LogDebug();
    stream_debug << "Debug Message using LogStream in Variable stream_debug.";
    stream_debug.Flush();
    auto stream_verbose = lgr.LogVerbose();
    stream_verbose << "Verbose Message using LogStream in Variable stream_verbose.";
    stream_verbose.Flush();
}

int main() {
    ara::core::Initialize();
    
    bosch::vrte::log::heap::Tracer::Enable();

    testTypeRepresentation();
    testCustomTypes();
    testErrorCodeType();
    testLogLevel();
    testLogStringView();
    test_CreateLogger_specified_loglevel();
    testLogStreamIntoVariable();

    bosch::vrte::log::heap::Tracer::Disable();
    ara::core::Deinitialize();
    return 0;
}
