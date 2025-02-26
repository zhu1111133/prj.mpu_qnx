//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// [2019-2024] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

/*******************************************************************************
**                                                                            **
**  SRC-MODULE: aralog-smoketest.cpp                                          **
**                                                                            **
**  TARGET    : QNX/Linux                                                     **
**                                                                            **
**  PROJECT   : ARA-LOG                                                       **
**                                                                            **
**  AUTHORS    : Suprathik Narasimhaiah (RBEI/ECF3)                           **
**             : Vara Prasad Reddy (RBEI/ECF3)                                **
**                                                                            **
**  PURPOSE   : Smoketest file for testing ara-logging functionality in VRTE  **
**                                                                            **
**  REMARKS   :                                                               **
**                                                                            **
**  PLATFORM DEPENDANT yes/no: yes                                            **
**                                                                            **
**  TO BE CHANGED BY USER yes/no: no                                          **
**                                                                            **
*******************************************************************************/

#include "aralog-smoketest.h"

#include <ara/core/initialization.h>
#include <dlt/dlt.h>
#include <dlt/dlt_common.h>

#include <thread>

#include "core/log_manager.h"

#define TEST_CASES_COUNT 33
#define TOTAL_TEST_CASES (TEST_CASES_COUNT * 6) + 6
// global own application context
Logger& g_log_ctx_ctx1{CreateLogger("CTX1", "my default context 1", LogLevel::kInfo)};
int g_count = 0;

// Tests
void testFeatureFatal() {
    char buffer[20] = {'H', 'e', 'l', 'l', 'o', ' ', 'w', 'o', 'r', 'l', 'd'};
    MyCustomStruct my_data{1234, "myData", 3.333f};
    MyCustomStruct2 my_data2{255, "myData2", 685.5889};
    std::uint8_t num_u8{127};
    std::int8_t num_8{-127};
    std::uint16_t num_u16{32767};
    std::int16_t num_16{-32767};
    std::uint32_t num_u32{2147483647};
    std::int32_t num_32{-2147483647};
    std::uint64_t num_u64{9223372036854775807};
    std::int64_t num_64{-9223372036854775807};
    int count = 0;

    auto& log_m = bosch::vrte::log::GetLogManager();
    // auto logM = new bosch::vrte::log::LogManager();
    log_m.Initialize();

    g_log_ctx_ctx1.LogFatal()
        << "-------------- [SWS_LOG_00005, SWS_LOG_00021, SWS_LOG_00100] CREATELOGGER TESTCASES- BEGIN ----------------";
    g_log_ctx_ctx1.LogFatal() << "CreateLogger POSITIVE test case";
    Logger& log_ctx_fatal{CreateLogger("CTXT", "my default FATAL context")};
    count += 1;
    log_ctx_fatal.LogFatal() << "CreateLogger for FATAL completed successfully.";
    g_log_ctx_ctx1.LogFatal() << "CreateLogger NEGATIVE test case- CtxID exceeds 4 bytes";
    /*Logger& logCtx_Fatal_N1{*/ CreateLogger("CTXTEST123", "my default context_N1") /*}*/;
    count += 1;
    g_log_ctx_ctx1.LogFatal()
        << "------------- [SWS_LOG_00005, SWS_LOG_00021, SWS_LOG_00100] CREATELOGGER TESTCASES- PASSED ----------------";

    log_ctx_fatal.LogFatal()
        << "----------- [SWS_LOG_00049, SWS_LOG_00050] TESTCASES FOR LONG, FLOAT, CUSTOM TYPES- BEGIN ------------";
    log_ctx_fatal.LogFatal() << 1u << 2L << "bla" << 1.23f << buffer << false << true << my_data;
    count += 1;
    log_ctx_fatal.LogFatal() << "myData2 *ptr: " << &my_data2 << my_data2;
    count += 1;
    log_ctx_fatal.LogFatal()
        << "-------------- [SWS_LOG_00049, SWS_LOG_00050] TESTCASES FOR LONG, FLOAT, CUSTOM TYPES- PASSED --------------";

    log_ctx_fatal.LogFatal()
        << "----------------- [SWS_LOG_00040 to SWS_LOG_00048] TESTCASE FOR INT TYPES- BEGIN --------------------";
    log_ctx_fatal.LogFatal() << "data:" << num_u8 << num_8 << num_u16 << num_16 << num_u32 << num_32 << num_u64
                             << num_64;
    count += 1;
    log_ctx_fatal.LogFatal()
        << "------------------ [SWS_LOG_00040 to SWS_LOG_00048] TESTCASE FOR INT TYPES- PASSED ------------------";

    log_ctx_fatal.LogFatal() << "--------------- [SWS_LOG_00063] LOGLEVEL VALUE TESTCASE- BEGIN -----------------";
    log_ctx_fatal.LogFatal() << "log level value:" << LogLevel::kFatal;
    count += 1;
    log_ctx_fatal.LogFatal() << "--------------- [SWS_LOG_00063] LOGLEVEL VALUE TESTCASE- PASSED ----------------";

    log_ctx_fatal.LogFatal()
        << "--------------- [SWS_LOG_00007, SWS_LOG_00018] ISENABLED() TESTCASE- BEGIN -----------------";
    log_ctx_fatal.LogFatal() << "log enabled status:" << log_ctx_fatal.IsEnabled(LogLevel::kFatal);
    count += 1;
    log_ctx_fatal.LogFatal()
        << "--------------- [SWS_LOG_00007, SWS_LOG_00018] ISENABLED() TESTCASE- PASSED -----------------";

    log_ctx_fatal.LogFatal()
        << "--------------- [SWS_LOG_00022 to SWS_LOG_00029] HEXFORMAT() TESTCASES FOR INT TYPE- BEGIN ----------------";
    log_ctx_fatal.LogFatal() << "some std::uint8_t number in hex:" << HexFormat(num_u8);
    count += 1;
    log_ctx_fatal.LogFatal() << "some negative std::int8_t number in hex:" << HexFormat(num_8);
    count += 1;
    log_ctx_fatal.LogFatal() << "some std::uint16_t number in hex:" << HexFormat(num_u16);
    count += 1;
    log_ctx_fatal.LogFatal() << "some negative std::int16_t number in hex:" << HexFormat(num_16);
    count += 1;
    log_ctx_fatal.LogFatal() << "some std::uint32_t number in hex:" << HexFormat(num_u32);
    count += 1;
    log_ctx_fatal.LogFatal() << "some negative std::int32_t number in hex:" << HexFormat(num_32);
    count += 1;
    log_ctx_fatal.LogFatal() << "some std::uint64_t number in hex:" << HexFormat(num_u64);
    count += 1;
    log_ctx_fatal.LogFatal() << "some negative std::int64_t number in hex:" << HexFormat(num_64);
    count += 1;
    log_ctx_fatal.LogFatal()
        << "--------------- [SWS_LOG_00022 to SWS_LOG_00029] HEXFORMAT() TESTCASES FOR INT TYPE- PASSED ----------------";

    log_ctx_fatal.LogFatal()
        << "--------------- [SWS_LOG_00030 to SWS_LOG_00037] BINFORMAT() TESTCASES FOR INT TYPE- BEGIN -----------------";
    log_ctx_fatal.LogFatal() << "some std::uint8_t number in bin:" << BinFormat(num_u8);
    count += 1;
    log_ctx_fatal.LogFatal() << "some negative std::int8_t number in bin:" << BinFormat(num_8);
    count += 1;
    log_ctx_fatal.LogFatal() << "some std::uint16_t number in bin:" << BinFormat(num_u16);
    count += 1;
    log_ctx_fatal.LogFatal() << "some negative std::int16_t number in bin:" << BinFormat(num_16);
    count += 1;
    log_ctx_fatal.LogFatal() << "some std::uint32_t number in bin:" << BinFormat(num_u32);
    count += 1;
    log_ctx_fatal.LogFatal() << "some negative std::int32_t number in bin:" << BinFormat(num_32);
    count += 1;
    log_ctx_fatal.LogFatal() << "some std::uint64_t number in bin:" << BinFormat(num_u64);
    count += 1;
    log_ctx_fatal.LogFatal() << "some negative std::int64_t number in bin:" << BinFormat(num_64);
    count += 1;
    log_ctx_fatal.LogFatal()
        << "--------------- [SWS_LOG_00030 to SWS_LOG_00037] BINFORMAT() TESTCASES FOR INT TYPE- PASSED -----------------";

    log_ctx_fatal.LogFatal()
        << "--------------- [SWS_LOG_00040 to SWS_LOG_00048, SWS_LOG_00054 to SWS_LOG_00061] CUSTOM DATATYPE TESTCASES- BEGIN -----------------";
    log_ctx_fatal.LogFatal() << my_data << "<-- the content";
    count += 1;
    log_ctx_fatal.LogFatal() << &my_data << "<-- the mem. address";
    count += 1;
    log_ctx_fatal.LogFatal() << "the content -->" << my_data;
    count += 1;
    log_ctx_fatal.LogFatal() << "the mem. address -->" << &my_data;
    count += 1;
    log_ctx_fatal.LogFatal()
        << "--------------- [SWS_LOG_00040 to SWS_LOG_00048, SWS_LOG_00054 to SWS_LOG_00061] CUSTOM DATATYPE TESTCASES- PASSED -----------------";

    log_ctx_fatal.LogFatal()
        << "--------------- [SWS_LOG_00039, SWS_LOG_00103, SWS_LOG_00064] LOGSTREAM OBJ TESTCASES- BEGIN ----------------";
    LogStream log{log_ctx_fatal.LogFatal()};
    count += 1;
    log << "message builder...";
    count += 1;
    log << 123;
    count += 1;
    log << "one more part.";
    count += 1;
    log.Flush();  // send out what is in the buffer so far...
    count += 1;
    log_ctx_fatal.LogFatal()
        << "--------------- [SWS_LOG_00039, SWS_LOG_00103, SWS_LOG_00064] LOGSTREAM OBJ TESTCASES- PASSED ----------------";

    log_ctx_fatal.LogFatal() << "================== NO. OF TEST CASES PASSED FOR FATAL =" << count
                             << " ====================";
    log_ctx_fatal.LogFatal() << "================== NO. OF TEST CASES FAILED FOR FATAL =" << TEST_CASES_COUNT - count
                             << " ===================";
    g_count += count;
}

void testFeatureError() {
    char buffer[20] = {'H', 'e', 'l', 'l', 'o', ' ', 'w', 'o', 'r', 'l', 'd'};
    MyCustomStruct my_data{1234, "myData", 3.333f};
    MyCustomStruct2 my_data2{255, "myData2", 685.5889};
    std::uint8_t num_u8{127};
    std::int8_t num_8{-127};
    std::uint16_t num_u16{32767};
    std::int16_t num_16{-32767};
    std::uint32_t num_u32{2147483647};
    std::int32_t num_32{-2147483647};
    std::uint64_t num_u64{9223372036854775807};
    std::int64_t num_64{-9223372036854775807};
    int count = 0;

    auto& log_m = bosch::vrte::log::GetLogManager();
    log_m.Initialize();

    g_log_ctx_ctx1.LogError()
        << "-------------- [SWS_LOG_00005, SWS_LOG_00021, SWS_LOG_00100] CREATELOGGER TESTCASES- BEGIN ----------------";
    g_log_ctx_ctx1.LogError() << "CreateLogger POSITIVE test case";
    Logger& log_ctx_error{CreateLogger("CTXT", "my default ERROR context")};
    count += 1;
    log_ctx_error.LogError() << "Createlogger for ERROR completed successfully.";
    g_log_ctx_ctx1.LogError() << "CreateLogger NEGATIVE test case- CtxID exceeds 4 bytes";
    /*Logger& logCtx_Error_N1{*/ CreateLogger("CTXTEST123", "my default context_N1") /*}*/;
    count += 1;
    g_log_ctx_ctx1.LogError()
        << "------------- [SWS_LOG_00005, SWS_LOG_00021, SWS_LOG_00100] CREATELOGGER TESTCASES- PASSED ----------------";

    log_ctx_error.LogError()
        << "----------- [SWS_LOG_00049, SWS_LOG_00050] TESTCASES FOR LONG, FLOAT, CUSTOM TYPES- BEGIN --------------";
    log_ctx_error.LogError() << 1u << 2L << "bla" << 1.23f << buffer << false << true << my_data;
    count += 1;
    log_ctx_error.LogError() << "myData2 *ptr: " << &my_data2 << my_data2;
    count += 1;
    log_ctx_error.LogError()
        << "------------- [SWS_LOG_00049, SWS_LOG_00050] TESTCASES FOR LONG, FLOAT, CUSTOM TYPES- PASSED -----------";

    log_ctx_error.LogError()
        << "----------------- [SWS_LOG_00040 to SWS_LOG_00048] TESTCASE FOR INT TYPES- BEGIN --------------------";
    log_ctx_error.LogError() << "data:" << num_u8 << num_8 << num_u16 << num_16 << num_u32 << num_32 << num_u64
                             << num_64;
    count += 1;
    log_ctx_error.LogError()
        << "------------------ [SWS_LOG_00040 to SWS_LOG_00048] TESTCASE FOR INT TYPES- PASSED ------------------";

    log_ctx_error.LogError() << "--------------- [SWS_LOG_00063] LOGLEVEL VALUE TESTCASE- BEGIN -----------------";
    log_ctx_error.LogError() << "log level value:" << LogLevel::kError;
    count += 1;
    log_ctx_error.LogError() << "--------------- [SWS_LOG_00063] LOGLEVEL VALUE TESTCASE- PASSED ----------------";

    log_ctx_error.LogError()
        << "--------------- [SWS_LOG_00007, SWS_LOG_00018] ISENABLED() TESTCASE- BEGIN -----------------";
    log_ctx_error.LogError() << "log enabled status:" << log_ctx_error.IsEnabled(LogLevel::kError);
    count += 1;
    log_ctx_error.LogError()
        << "--------------- [SWS_LOG_00007, SWS_LOG_00018] ISENABLED() TESTCASE- PASSED -----------------";

    log_ctx_error.LogError()
        << "--------------- [SWS_LOG_00022 to SWS_LOG_00029] HEXFORMAT() TESTCASES FOR INT TYPE- BEGIN ----------------";
    log_ctx_error.LogError() << "some std::uint8_t number in hex:" << HexFormat(num_u8);
    count += 1;
    log_ctx_error.LogError() << "some negative std::int8_t number in hex:" << HexFormat(num_8);
    count += 1;
    log_ctx_error.LogError() << "some std::uint16_t number in hex:" << HexFormat(num_u16);
    count += 1;
    log_ctx_error.LogError() << "some negative std::int16_t number in hex:" << HexFormat(num_16);
    count += 1;
    log_ctx_error.LogError() << "some std::uint32_t number in hex:" << HexFormat(num_u32);
    count += 1;
    log_ctx_error.LogError() << "some negative std::int32_t number in hex:" << HexFormat(num_32);
    count += 1;
    log_ctx_error.LogError() << "some std::uint64_t number in hex:" << HexFormat(num_u64);
    count += 1;
    log_ctx_error.LogError() << "some negative std::int64_t number in hex:" << HexFormat(num_64);
    count += 1;
    log_ctx_error.LogError()
        << "--------------- [SWS_LOG_00022 to SWS_LOG_00029] HEXFORMAT() TESTCASES FOR INT TYPE- PASSED ----------------";

    log_ctx_error.LogError()
        << "--------------- [SWS_LOG_00030 to SWS_LOG_00037] BINFORMAT() TESTCASES FOR INT TYPE- BEGIN -----------------";
    log_ctx_error.LogError() << "some std::uint8_t number in bin:" << BinFormat(num_u8);
    count += 1;
    log_ctx_error.LogError() << "some negative std::int8_t number in bin:" << BinFormat(num_8);
    count += 1;
    log_ctx_error.LogError() << "some std::uint16_t number in bin:" << BinFormat(num_u16);
    count += 1;
    log_ctx_error.LogError() << "some negative std::int16_t number in bin:" << BinFormat(num_16);
    count += 1;
    log_ctx_error.LogError() << "some std::uint32_t number in bin:" << BinFormat(num_u32);
    count += 1;
    log_ctx_error.LogError() << "some negative std::int32_t number in bin:" << BinFormat(num_32);
    count += 1;
    log_ctx_error.LogError() << "some std::uint64_t number in bin:" << BinFormat(num_u64);
    count += 1;
    log_ctx_error.LogError() << "some negative std::int64_t number in bin:" << BinFormat(num_64);
    count += 1;
    log_ctx_error.LogError()
        << "--------------- [SWS_LOG_00030 to SWS_LOG_00037] BINFORMAT() TESTCASES FOR INT TYPE- PASSED -----------------";

    log_ctx_error.LogError()
        << "--------------- [SWS_LOG_00040 to SWS_LOG_00048, SWS_LOG_00054 to SWS_LOG_00061] CUSTOM DATATYPE TESTCASES- BEGIN -----------------";
    log_ctx_error.LogError() << my_data << "<-- the content";
    count += 1;
    log_ctx_error.LogError() << &my_data << "<-- the mem. address";
    count += 1;
    log_ctx_error.LogError() << "the content -->" << my_data;
    count += 1;
    log_ctx_error.LogError() << "the mem. address -->" << &my_data;
    count += 1;
    log_ctx_error.LogError()
        << "--------------- [SWS_LOG_00040 to SWS_LOG_00048, SWS_LOG_00054 to SWS_LOG_00061] CUSTOM DATATYPE TESTCASES- PASSED -----------------";

    log_ctx_error.LogError()
        << "--------------- [SWS_LOG_00039, SWS_LOG_00103, SWS_LOG_00064] LOGSTREAM OBJ TESTCASES- BEGIN ----------------";
    LogStream log{log_ctx_error.LogError()};
    count += 1;
    log << "message builder...";
    count += 1;
    log << 123;
    count += 1;
    log << "one more part.";
    count += 1;
    log.Flush();  // send out what is in the buffer so far...
    count += 1;
    log_ctx_error.LogError()
        << "--------------- [SWS_LOG_00039, SWS_LOG_00103, SWS_LOG_00064] LOGSTREAM OBJ TESTCASES- PASSED ----------------";

    log_ctx_error.LogError() << "================== NO. OF TEST CASES PASSED FOR ERROR =" << count
                             << " ====================";
    log_ctx_error.LogError() << "================== NO. OF TEST CASES FAILED FOR ERROR =" << TEST_CASES_COUNT - count
                             << " ===================";
    g_count += count;
}

void testFeatureWarn() {
    char buffer[20] = {'H', 'e', 'l', 'l', 'o', ' ', 'w', 'o', 'r', 'l', 'd'};
    MyCustomStruct my_data{1234, "myData", 3.333f};
    MyCustomStruct2 my_data2{255, "myData2", 685.5889};
    std::uint8_t num_u8{127};
    std::int8_t num_8{-127};
    std::uint16_t num_u16{32767};
    std::int16_t num_16{-32767};
    std::uint32_t num_u32{2147483647};
    std::int32_t num_32{-2147483647};
    std::uint64_t num_u64{9223372036854775807};
    std::int64_t num_64{-9223372036854775807};
    int count = 0;

    auto& log_m = bosch::vrte::log::GetLogManager();
    log_m.Initialize();

    g_log_ctx_ctx1.LogWarn()
        << "-------------- [SWS_LOG_00005, SWS_LOG_00021, SWS_LOG_00100] CREATELOGGER TESTCASES- BEGIN ----------------";
    g_log_ctx_ctx1.LogWarn() << "CreateLogger PSOITIVE test case";
    Logger& log_ctx_warn{CreateLogger("CTXT", "my default WARN context")};
    count += 1;
    log_ctx_warn.LogWarn() << "CreateLogger for WARN completed successfully.";
    g_log_ctx_ctx1.LogWarn() << "CreateLogger NEGATIVE test case- CtxID exceeds 4 bytes";
    /*Logger& logCtx_Warn_N1{*/ CreateLogger("CTXTEST123", "my default context_N1") /*}*/;
    count += 1;
    g_log_ctx_ctx1.LogWarn()
        << "------------- [SWS_LOG_00005, SWS_LOG_00021, SWS_LOG_00100] CREATELOGGER TESTCASES- PASSED ----------------";

    log_ctx_warn.LogWarn()
        << "------------- [SWS_LOG_00049, SWS_LOG_00050] TESTCASES FOR LONG, FLOAT, CUSTOM TYPES- BEGIN --------------";
    log_ctx_warn.LogWarn() << 1u << 2L << "bla" << 1.23f << buffer << false << true << my_data;
    count += 1;
    log_ctx_warn.LogWarn() << "myData2 *ptr: " << &my_data2 << my_data2;
    count += 1;
    log_ctx_warn.LogWarn()
        << "------------- [SWS_LOG_00049, SWS_LOG_00050] TESTCASES FOR LONG, FLOAT, CUSTOM TYPES- PASSED -------------";

    log_ctx_warn.LogWarn()
        << "----------------- [SWS_LOG_00040 to SWS_LOG_00048] TESTCASE FOR INT TYPES- BEGIN --------------------";
    log_ctx_warn.LogWarn() << "data:" << num_u8 << num_8 << num_u16 << num_16 << num_u32 << num_32 << num_u64 << num_64;
    count += 1;
    log_ctx_warn.LogWarn()
        << "------------------ [SWS_LOG_00040 to SWS_LOG_00048] TESTCASE FOR INT TYPES- PASSED ------------------";

    log_ctx_warn.LogWarn() << "--------------- [SWS_LOG_00063] LOGLEVEL VALUE TESTCASE- BEGIN -----------------";
    log_ctx_warn.LogWarn() << "log level value:" << LogLevel::kWarn;
    count += 1;
    log_ctx_warn.LogWarn() << "--------------- [SWS_LOG_00063] LOGLEVEL VALUE TESTCASE- PASSED ----------------";

    log_ctx_warn.LogWarn()
        << "--------------- [SWS_LOG_00007, SWS_LOG_00018] ISENABLED() TESTCASE- BEGIN -----------------";
    log_ctx_warn.LogWarn() << "log enabled status:" << log_ctx_warn.IsEnabled(LogLevel::kWarn);
    count += 1;
    log_ctx_warn.LogWarn()
        << "--------------- [SWS_LOG_00007, SWS_LOG_00018] ISENABLED() TESTCASE- PASSED -----------------";

    log_ctx_warn.LogWarn()
        << "--------------- [SWS_LOG_00022 to SWS_LOG_00029] HEXFORMAT() TESTCASES FOR INT TYPE- BEGIN ----------------";
    log_ctx_warn.LogWarn() << "some std::uint8_t number in hex:" << HexFormat(num_u8);
    count += 1;
    log_ctx_warn.LogWarn() << "some negative std::int8_t number in hex:" << HexFormat(num_8);
    count += 1;
    log_ctx_warn.LogWarn() << "some std::uint16_t number in hex:" << HexFormat(num_u16);
    count += 1;
    log_ctx_warn.LogWarn() << "some negative std::int16_t number in hex:" << HexFormat(num_16);
    count += 1;
    log_ctx_warn.LogWarn() << "some std::uint32_t number in hex:" << HexFormat(num_u32);
    count += 1;
    log_ctx_warn.LogWarn() << "some negative std::int32_t number in hex:" << HexFormat(num_32);
    count += 1;
    log_ctx_warn.LogWarn() << "some std::uint64_t number in hex:" << HexFormat(num_u64);
    count += 1;
    log_ctx_warn.LogWarn() << "some negative std::int64_t number in hex:" << HexFormat(num_64);
    count += 1;
    log_ctx_warn.LogWarn()
        << "--------------- [SWS_LOG_00022 to SWS_LOG_00029] HEXFORMAT() TESTCASES FOR INT TYPE- PASSED ----------------";

    log_ctx_warn.LogWarn()
        << "--------------- [SWS_LOG_00030 to SWS_LOG_00037] BINFORMAT() TESTCASES FOR INT TYPE- BEGIN -----------------";
    log_ctx_warn.LogWarn() << "some std::uint8_t number in bin:" << BinFormat(num_u8);
    count += 1;
    log_ctx_warn.LogWarn() << "some negative std::int8_t number in bin:" << BinFormat(num_8);
    count += 1;
    log_ctx_warn.LogWarn() << "some std::uint16_t number in bin:" << BinFormat(num_u16);
    count += 1;
    log_ctx_warn.LogWarn() << "some negative std::int16_t number in bin:" << BinFormat(num_16);
    count += 1;
    log_ctx_warn.LogWarn() << "some std::uint32_t number in bin:" << BinFormat(num_u32);
    count += 1;
    log_ctx_warn.LogWarn() << "some negative std::int32_t number in bin:" << BinFormat(num_32);
    count += 1;
    log_ctx_warn.LogWarn() << "some std::uint64_t number in bin:" << BinFormat(num_u64);
    count += 1;
    log_ctx_warn.LogWarn() << "some negative std::int64_t number in bin:" << BinFormat(num_64);
    count += 1;
    log_ctx_warn.LogWarn()
        << "--------------- [SWS_LOG_00030 to SWS_LOG_00037] BINFORMAT() TESTCASES FOR INT TYPE- PASSED -----------------";

    log_ctx_warn.LogWarn()
        << "--------------- [SWS_LOG_00040 to SWS_LOG_00048, SWS_LOG_00054 to SWS_LOG_00061] CUSTOM DATATYPE TESTCASES- BEGIN -----------------";
    log_ctx_warn.LogWarn() << my_data << "<-- the content";
    count += 1;
    log_ctx_warn.LogWarn() << &my_data << "<-- the mem. address";
    count += 1;
    log_ctx_warn.LogWarn() << "the content -->" << my_data;
    count += 1;
    log_ctx_warn.LogWarn() << "the mem. address -->" << &my_data;
    count += 1;
    log_ctx_warn.LogWarn()
        << "--------------- [SWS_LOG_00040 to SWS_LOG_00048, SWS_LOG_00054 to SWS_LOG_00061] CUSTOM DATATYPE TESTCASES- PASSED -----------------";

    log_ctx_warn.LogWarn()
        << "--------------- [SWS_LOG_00039, SWS_LOG_00103, SWS_LOG_00064] LOGSTREAM OBJ TESTCASES- BEGIN ----------------";
    LogStream log{log_ctx_warn.LogWarn()};
    count += 1;
    log << "message builder...";
    count += 1;
    log << 123;
    count += 1;
    log << "one more part.";
    count += 1;
    log.Flush();  // send out what is in the buffer so far...
    count += 1;
    log_ctx_warn.LogWarn()
        << "--------------- [SWS_LOG_00039, SWS_LOG_00103, SWS_LOG_00064] LOGSTREAM OBJ TESTCASES- PASSED ----------------";

    log_ctx_warn.LogWarn() << "================== NO. OF TEST CASES PASSED FOR WARN =" << count
                           << " ====================";
    log_ctx_warn.LogWarn() << "================== NO. OF TEST CASES FAILED FOR WARN =" << TEST_CASES_COUNT - count
                           << " ===================";
    g_count += count;
}

void testFeatureInfo() {
    char buffer[20] = {'H', 'e', 'l', 'l', 'o', ' ', 'w', 'o', 'r', 'l', 'd'};
    MyCustomStruct my_data{1234, "myData", 3.333f};
    MyCustomStruct2 my_data2{255, "myData2", 685.5889};
    std::uint8_t num_u8{127};
    std::int8_t num_8{-127};
    std::uint16_t num_u16{32767};
    std::int16_t num_16{-32767};
    std::uint32_t num_u32{2147483647};
    std::int32_t num_32{-2147483647};
    std::uint64_t num_u64{9223372036854775807};
    std::int64_t num_64{-9223372036854775807};
    int count = 0;

    auto& log_m = bosch::vrte::log::GetLogManager();
    log_m.Initialize();

    g_log_ctx_ctx1.LogInfo()
        << "-------------- [SWS_LOG_00005, SWS_LOG_00021, SWS_LOG_00100] CREATELOGGER TESTCASES- BEGIN ----------------";
    g_log_ctx_ctx1.LogInfo() << "CreateLogger POSITIVE test case";
    Logger& log_ctx_info{CreateLogger("CTXT", "my default INFO context")};
    count += 1;
    log_ctx_info.LogInfo() << "Createlogger for INFO completed successfully.";
    g_log_ctx_ctx1.LogInfo() << "CreateLogger NEGATIVE test case- CtxID exceeds 4 bytes";
    /*Logger& logCtx_Info_N1{*/ CreateLogger("CTXTEST123", "my default context_N1") /*}*/;
    count += 1;
    g_log_ctx_ctx1.LogInfo()
        << "------------- [SWS_LOG_00005, SWS_LOG_00021, SWS_LOG_00100] CREATELOGGER TESTCASES- PASSED ----------------";

    log_ctx_info.LogInfo()
        << "------------- [SWS_LOG_00049, SWS_LOG_00050] TESTCASES FOR LONG, FLOAT, CUSTOM TYPES- BEGIN --------------";
    log_ctx_info.LogInfo() << 1u << 2L << "bla" << 1.23f << buffer << false << true << my_data;
    count += 1;
    log_ctx_info.LogInfo() << "myData2 *ptr: " << &my_data2 << my_data2;
    count += 1;
    log_ctx_info.LogInfo()
        << "------------- [SWS_LOG_00049, SWS_LOG_00050] TESTCASES FOR LONG, FLOAT, CUSTOM TYPES- PASSED -------------";

    log_ctx_info.LogInfo()
        << "----------------- [SWS_LOG_00040 to SWS_LOG_00048] TESTCASE FOR INT TYPES- BEGIN --------------------";
    log_ctx_info.LogInfo() << "data:" << num_u8 << num_8 << num_u16 << num_16 << num_u32 << num_32 << num_u64 << num_64;
    count += 1;
    log_ctx_info.LogInfo()
        << "------------------ [SWS_LOG_00040 to SWS_LOG_00048] TESTCASE FOR INT TYPES- PASSED ------------------";

    log_ctx_info.LogInfo() << "--------------- [SWS_LOG_00063] LOGLEVEL VALUE TESTCASE- BEGIN -----------------";
    log_ctx_info.LogInfo() << "log level value:" << LogLevel::kInfo;
    count += 1;
    log_ctx_info.LogInfo() << "--------------- [SWS_LOG_00063] LOGLEVEL VALUE TESTCASE- PASSED ----------------";

    log_ctx_info.LogInfo()
        << "--------------- [SWS_LOG_00007, SWS_LOG_00018] ISENABLED() TESTCASE- BEGIN -----------------";
    log_ctx_info.LogInfo() << "log enabled status:" << log_ctx_info.IsEnabled(LogLevel::kInfo);
    count += 1;
    log_ctx_info.LogInfo()
        << "--------------- [SWS_LOG_00007, SWS_LOG_00018] ISENABLED() TESTCASE- PASSED -----------------";

    log_ctx_info.LogInfo()
        << "--------------- [SWS_LOG_00022 to SWS_LOG_00029] HEXFORMAT() TESTCASES FOR INT TYPE- BEGIN ----------------";
    log_ctx_info.LogInfo() << "some std::uint8_t number in hex:" << HexFormat(num_u8);
    count += 1;
    log_ctx_info.LogInfo() << "some negative std::int8_t number in hex:" << HexFormat(num_8);
    count += 1;
    log_ctx_info.LogInfo() << "some std::uint16_t number in hex:" << HexFormat(num_u16);
    count += 1;
    log_ctx_info.LogInfo() << "some negative std::int16_t number in hex:" << HexFormat(num_16);
    count += 1;
    log_ctx_info.LogInfo() << "some std::uint32_t number in hex:" << HexFormat(num_u32);
    count += 1;
    log_ctx_info.LogInfo() << "some negative std::int32_t number in hex:" << HexFormat(num_32);
    count += 1;
    log_ctx_info.LogInfo() << "some std::uint64_t number in hex:" << HexFormat(num_u64);
    count += 1;
    log_ctx_info.LogInfo() << "some negative std::int64_t number in hex:" << HexFormat(num_64);
    count += 1;
    log_ctx_info.LogInfo()
        << "--------------- [SWS_LOG_00022 to SWS_LOG_00029] HEXFORMAT() TESTCASES FOR INT TYPE- PASSED ----------------";

    log_ctx_info.LogInfo()
        << "--------------- [SWS_LOG_00030 to SWS_LOG_00037] BINFORMAT() TESTCASES FOR INT TYPE- BEGIN -----------------";
    log_ctx_info.LogInfo() << "some std::uint8_t number in bin:" << BinFormat(num_u8);
    count += 1;
    log_ctx_info.LogInfo() << "some negative std::int8_t number in bin:" << BinFormat(num_8);
    count += 1;
    log_ctx_info.LogInfo() << "some std::uint16_t number in bin:" << BinFormat(num_u16);
    count += 1;
    log_ctx_info.LogInfo() << "some negative std::int16_t number in bin:" << BinFormat(num_16);
    count += 1;
    log_ctx_info.LogInfo() << "some std::uint32_t number in bin:" << BinFormat(num_u32);
    count += 1;
    log_ctx_info.LogInfo() << "some negative std::int32_t number in bin:" << BinFormat(num_32);
    count += 1;
    log_ctx_info.LogInfo() << "some std::uint64_t number in bin:" << BinFormat(num_u64);
    count += 1;
    log_ctx_info.LogInfo() << "some negative std::int64_t number in bin:" << BinFormat(num_64);
    count += 1;
    log_ctx_info.LogInfo()
        << "--------------- [SWS_LOG_00030 to SWS_LOG_00037] BINFORMAT() TESTCASES FOR INT TYPE- PASSED -----------------";

    log_ctx_info.LogInfo()
        << "--------------- [SWS_LOG_00040 to SWS_LOG_00048, SWS_LOG_00054 to SWS_LOG_00061] CUSTOM DATATYPE TESTCASES- BEGIN -----------------";
    log_ctx_info.LogInfo() << my_data << "<-- the content";
    count += 1;
    log_ctx_info.LogInfo() << &my_data << "<-- the mem. address";
    count += 1;
    log_ctx_info.LogInfo() << "the content -->" << my_data;
    count += 1;
    log_ctx_info.LogInfo() << "the mem. address -->" << &my_data;
    count += 1;
    log_ctx_info.LogInfo()
        << "--------------- [SWS_LOG_00040 to SWS_LOG_00048, SWS_LOG_00054 to SWS_LOG_00061] CUSTOM DATATYPE TESTCASES- PASSED -----------------";

    log_ctx_info.LogInfo()
        << "--------------- [SWS_LOG_00039, SWS_LOG_00103, SWS_LOG_00064] LOGSTREAM OBJ TESTCASES- BEGIN ----------------";
    LogStream log{log_ctx_info.LogInfo()};
    count += 1;
    log << "message builder...";
    count += 1;
    log << 123;
    count += 1;
    log << "one more part.";
    count += 1;
    log.Flush();  // send out what is in the buffer so far...
    count += 1;
    log_ctx_info.LogInfo()
        << "--------------- [SWS_LOG_00039, SWS_LOG_00103, SWS_LOG_00064] LOGSTREAM OBJ TESTCASES- PASSED ----------------";

    log_ctx_info.LogInfo() << "================== NO. OF TEST CASES PASSED FOR INFO =" << count
                           << " ====================";
    log_ctx_info.LogInfo() << "================== NO. OF TEST CASES FAILED FOR INFO =" << TEST_CASES_COUNT - count
                           << " ===================";
    g_count += count;
}

void testFeatureDebug() {
    char buffer[20] = {'H', 'e', 'l', 'l', 'o', ' ', 'w', 'o', 'r', 'l', 'd'};
    MyCustomStruct my_data{1234, "myData", 3.333f};
    MyCustomStruct2 my_data2{255, "myData2", 685.5889};
    std::uint8_t num_u8{127};
    std::int8_t num_8{-127};
    std::uint16_t num_u16{32767};
    std::int16_t num_16{-32767};
    std::uint32_t num_u32{2147483647};
    std::int32_t num_32{-2147483647};
    std::uint64_t num_u64{9223372036854775807};
    std::int64_t num_64{-9223372036854775807};
    int count = 0;

    auto& log_m = bosch::vrte::log::GetLogManager();
    log_m.Initialize();

    g_log_ctx_ctx1.LogDebug()
        << "-------------- [SWS_LOG_00005, SWS_LOG_00021, SWS_LOG_00100] CREATELOGGER TESTCASES- BEGIN ----------------";
    g_log_ctx_ctx1.LogDebug() << "CreateLogger POSITIVE test case";
    Logger& log_ctx_debug{CreateLogger("CTXT", "my default Debug context")};
    count += 1;
    log_ctx_debug.LogDebug() << "CreateLogger for DEBUG completed successfully.";
    g_log_ctx_ctx1.LogDebug() << "CreateLogger NEGATIVE test case- CtxID exceeds 4 bytes";
    /*Logger& logCtx_Debug_N1{*/ CreateLogger("CTXTEST123", "my default context_N1") /*}*/;
    count += 1;
    g_log_ctx_ctx1.LogDebug()
        << "------------- [SWS_LOG_00005, SWS_LOG_00021, SWS_LOG_00100] CREATELOGGER TESTCASES- PASSED ----------------";

    log_ctx_debug.LogDebug()
        << "-------------- [SWS_LOG_00049, SWS_LOG_00050] TESTCASES FOR LONG, FLOAT, CUSTOM TYPES- BEGIN ---------------";
    log_ctx_debug.LogDebug() << 1u << 2L << "bla" << 1.23f << buffer << false << true << my_data;
    count += 1;
    log_ctx_debug.LogDebug() << "myData2 *ptr: " << &my_data2 << my_data2;
    count += 1;
    log_ctx_debug.LogDebug()
        << "------------- [SWS_LOG_00049, SWS_LOG_00050] TESTCASES FOR LONG, FLOAT, CUSTOM TYPES- PASSED -----------";

    log_ctx_debug.LogDebug()
        << "----------------- [SWS_LOG_00040 to SWS_LOG_00048] TESTCASE FOR INT TYPES- BEGIN --------------------";
    log_ctx_debug.LogDebug() << "data:" << num_u8 << num_8 << num_u16 << num_16 << num_u32 << num_32 << num_u64
                             << num_64;
    count += 1;
    log_ctx_debug.LogDebug()
        << "------------------ [SWS_LOG_00040 to SWS_LOG_00048] TESTCASE FOR INT TYPES- PASSED ------------------";

    log_ctx_debug.LogDebug() << "--------------- [SWS_LOG_00063] LOGLEVEL VALUE TESTCASE- BEGIN -----------------";
    log_ctx_debug.LogDebug() << "log level value:" << LogLevel::kDebug;
    count += 1;
    log_ctx_debug.LogDebug() << "--------------- [SWS_LOG_00063] LOGLEVEL VALUE TESTCASE- PASSED ----------------";

    log_ctx_debug.LogDebug()
        << "--------------- [SWS_LOG_00007, SWS_LOG_00018] ISENABLED() TESTCASE- BEGIN -----------------";
    log_ctx_debug.LogDebug() << "log enabled status:" << log_ctx_debug.IsEnabled(LogLevel::kDebug);
    count += 1;
    log_ctx_debug.LogDebug()
        << "--------------- [SWS_LOG_00007, SWS_LOG_00018] ISENABLED() TESTCASE- PASSED -----------------";

    log_ctx_debug.LogDebug()
        << "--------------- [SWS_LOG_00022 to SWS_LOG_00029] HEXFORMAT() TESTCASES FOR INT TYPE- BEGIN ----------------";
    log_ctx_debug.LogDebug() << "some std::uint8_t number in hex:" << HexFormat(num_u8);
    count += 1;
    log_ctx_debug.LogDebug() << "some negative std::int8_t number in hex:" << HexFormat(num_8);
    count += 1;
    log_ctx_debug.LogDebug() << "some std::uint16_t number in hex:" << HexFormat(num_u16);
    count += 1;
    log_ctx_debug.LogDebug() << "some negative std::int16_t number in hex:" << HexFormat(num_16);
    count += 1;
    log_ctx_debug.LogDebug() << "some std::uint32_t number in hex:" << HexFormat(num_u32);
    count += 1;
    log_ctx_debug.LogDebug() << "some negative std::int32_t number in hex:" << HexFormat(num_32);
    count += 1;
    log_ctx_debug.LogDebug() << "some std::uint64_t number in hex:" << HexFormat(num_u64);
    count += 1;
    log_ctx_debug.LogDebug() << "some negative std::int64_t number in hex:" << HexFormat(num_64);
    count += 1;
    log_ctx_debug.LogDebug()
        << "--------------- [SWS_LOG_00022 to SWS_LOG_00029] HEXFORMAT() TESTCASES FOR INT TYPE- PASSED ----------------";

    log_ctx_debug.LogDebug()
        << "--------------- [SWS_LOG_00030 to SWS_LOG_00037] BINFORMAT() TESTCASES FOR INT TYPE- BEGIN -----------------";
    log_ctx_debug.LogDebug() << "some std::uint8_t number in bin:" << BinFormat(num_u8);
    count += 1;
    log_ctx_debug.LogDebug() << "some negative std::int8_t number in bin:" << BinFormat(num_8);
    count += 1;
    log_ctx_debug.LogDebug() << "some std::uint16_t number in bin:" << BinFormat(num_u16);
    count += 1;
    log_ctx_debug.LogDebug() << "some negative std::int16_t number in bin:" << BinFormat(num_16);
    count += 1;
    log_ctx_debug.LogDebug() << "some std::uint32_t number in bin:" << BinFormat(num_u32);
    count += 1;
    log_ctx_debug.LogDebug() << "some negative std::int32_t number in bin:" << BinFormat(num_32);
    count += 1;
    log_ctx_debug.LogDebug() << "some std::uint64_t number in bin:" << BinFormat(num_u64);
    count += 1;
    log_ctx_debug.LogDebug() << "some negative std::int64_t number in bin:" << BinFormat(num_64);
    count += 1;
    log_ctx_debug.LogDebug()
        << "--------------- [SWS_LOG_00030 to SWS_LOG_00037] BINFORMAT() TESTCASES FOR INT TYPE- PASSED -----------------";

    log_ctx_debug.LogDebug()
        << "--------------- [SWS_LOG_00040 to SWS_LOG_00048, SWS_LOG_00054 to SWS_LOG_00061] CUSTOM DATATYPE TESTCASES- BEGIN -----------------";
    log_ctx_debug.LogDebug() << my_data << "<-- the content";
    count += 1;
    log_ctx_debug.LogDebug() << &my_data << "<-- the mem. address";
    count += 1;
    log_ctx_debug.LogDebug() << "the content -->" << my_data;
    count += 1;
    log_ctx_debug.LogDebug() << "the mem. address -->" << &my_data;
    count += 1;
    log_ctx_debug.LogDebug()
        << "--------------- [SWS_LOG_00040 to SWS_LOG_00048, SWS_LOG_00054 to SWS_LOG_00061] CUSTOM DATATYPE TESTCASES- PASSED -----------------";

    log_ctx_debug.LogDebug()
        << "--------------- [SWS_LOG_00039, SWS_LOG_00103, SWS_LOG_00064] LOGSTREAM OBJ TESTCASES- BEGIN ----------------";
    LogStream log{log_ctx_debug.LogDebug()};
    count += 1;
    log << "message builder...";
    count += 1;
    log << 123;
    count += 1;
    log << "one more part.";
    count += 1;
    log.Flush();  // send out what is in the buffer so far...
    count += 1;
    log_ctx_debug.LogDebug()
        << "--------------- [SWS_LOG_00039, SWS_LOG_00103, SWS_LOG_00064] LOGSTREAM OBJ TESTCASES- PASSED ----------------";

    log_ctx_debug.LogDebug() << "================== NO. OF TEST CASES PASSED FOR DEBUG =" << count
                             << " ====================";
    log_ctx_debug.LogDebug() << "================== NO. OF TEST CASES FAILED FOR DEBUG =" << TEST_CASES_COUNT - count
                             << " ===================";
    g_count += count;
}

void testFeatureVerbose() {
    char buffer[20] = {'H', 'e', 'l', 'l', 'o', ' ', 'w', 'o', 'r', 'l', 'd'};
    MyCustomStruct my_data{1234, "myData", 3.333f};
    MyCustomStruct2 my_data2{255, "myData2", 685.5889};
    std::uint8_t num_u8{127};
    std::int8_t num_8{-127};
    std::uint16_t num_u16{32767};
    std::int16_t num_16{-32767};
    std::uint32_t num_u32{2147483647};
    std::int32_t num_32{-2147483647};
    std::uint64_t num_u64{9223372036854775807};
    std::int64_t num_64{-9223372036854775807};
    int count = 0;

    auto& log_m = bosch::vrte::log::GetLogManager();
    log_m.Initialize();

    g_log_ctx_ctx1.LogVerbose()
        << "-------------- [SWS_LOG_00005, SWS_LOG_00021, SWS_LOG_00100] CREATELOGGER TESTCASES- BEGIN ----------------";
    g_log_ctx_ctx1.LogVerbose() << "CreateLogger POSITIVE test case";
    Logger& log_ctx_verbose{CreateLogger("CTXT", "my default VERBOSE context")};
    count += 1;
    log_ctx_verbose.LogVerbose() << "CreateLogger for VERBOSE completed successfully.";
    g_log_ctx_ctx1.LogVerbose() << "CreateLogger NEGATIVE test case- CtxID exceeds 4 bytes";
    /*Logger& logCtx_Verbose_N1{*/ CreateLogger("CTXTEST123", "my default context_N1") /*}*/;
    count += 1;
    g_log_ctx_ctx1.LogVerbose()
        << "------------- [SWS_LOG_00005, SWS_LOG_00021, SWS_LOG_00100] CREATELOGGER TESTCASES- PASSED ----------------";

    log_ctx_verbose.LogVerbose()
        << "------------- [SWS_LOG_00049, SWS_LOG_00050] TESTCASES FOR LONG, FLOAT, CUSTOM TYPES- BEGIN --------------";
    log_ctx_verbose.LogVerbose() << 1u << 2L << "bla" << 1.23f << buffer << false << true << my_data;
    count += 1;
    log_ctx_verbose.LogVerbose() << "myData2 *ptr: " << &my_data2 << my_data2;
    count += 1;
    log_ctx_verbose.LogVerbose()
        << "-------------- [SWS_LOG_00049, SWS_LOG_00050] TESTCASES FOR LONG, FLOAT, CUSTOM TYPES- PASSED --------------";

    log_ctx_verbose.LogVerbose()
        << "----------------- [SWS_LOG_00040 to SWS_LOG_00048] TESTCASE FOR INT TYPES- BEGIN --------------------";
    log_ctx_verbose.LogVerbose() << "data:" << num_u8 << num_8 << num_u16 << num_16 << num_u32 << num_32 << num_u64
                                 << num_64;
    count += 1;
    log_ctx_verbose.LogVerbose()
        << "------------------ [SWS_LOG_00040 to SWS_LOG_00048] TESTCASE FOR INT TYPES- PASSED ------------------";

    log_ctx_verbose.LogVerbose() << "--------------- [SWS_LOG_00063] LOGLEVEL VALUE TESTCASE- BEGIN -----------------";
    log_ctx_verbose.LogVerbose() << "log level value:" << LogLevel::kVerbose;
    count += 1;
    log_ctx_verbose.LogVerbose() << "--------------- [SWS_LOG_00063] LOGLEVEL VALUE TESTCASE- PASSED ----------------";

    log_ctx_verbose.LogVerbose()
        << "--------------- [SWS_LOG_00007, SWS_LOG_00018] ISENABLED() TESTCASE- BEGIN -----------------";
    log_ctx_verbose.LogVerbose() << "log enabled status:" << log_ctx_verbose.IsEnabled(LogLevel::kVerbose);
    count += 1;
    log_ctx_verbose.LogVerbose()
        << "--------------- [SWS_LOG_00007, SWS_LOG_00018] ISENABLED() TESTCASE- PASSED -----------------";

    log_ctx_verbose.LogVerbose()
        << "--------------- [SWS_LOG_00022 to SWS_LOG_00029] HEXFORMAT() TESTCASES FOR INT TYPE- BEGIN ----------------";
    log_ctx_verbose.LogVerbose() << "some std::uint8_t number in hex:" << HexFormat(num_u8);
    count += 1;
    log_ctx_verbose.LogVerbose() << "some negative std::int8_t number in hex:" << HexFormat(num_8);
    count += 1;
    log_ctx_verbose.LogVerbose() << "some std::uint16_t number in hex:" << HexFormat(num_u16);
    count += 1;
    log_ctx_verbose.LogVerbose() << "some negative std::int16_t number in hex:" << HexFormat(num_16);
    count += 1;
    log_ctx_verbose.LogVerbose() << "some std::uint32_t number in hex:" << HexFormat(num_u32);
    count += 1;
    log_ctx_verbose.LogVerbose() << "some negative std::int32_t number in hex:" << HexFormat(num_32);
    count += 1;
    log_ctx_verbose.LogVerbose() << "some std::uint64_t number in hex:" << HexFormat(num_u64);
    count += 1;
    log_ctx_verbose.LogVerbose() << "some negative std::int64_t number in hex:" << HexFormat(num_64);
    count += 1;
    log_ctx_verbose.LogVerbose()
        << "--------------- [SWS_LOG_00022 to SWS_LOG_00029] HEXFORMAT() TESTCASES FOR INT TYPE- PASSED ----------------";

    log_ctx_verbose.LogVerbose()
        << "--------------- [SWS_LOG_00030 to SWS_LOG_00037] BINFORMAT() TESTCASES FOR INT TYPE- BEGIN -----------------";
    log_ctx_verbose.LogVerbose() << "some std::uint8_t number in bin:" << BinFormat(num_u8);
    count += 1;
    log_ctx_verbose.LogVerbose() << "some negative std::int8_t number in bin:" << BinFormat(num_8);
    count += 1;
    log_ctx_verbose.LogVerbose() << "some std::uint16_t number in bin:" << BinFormat(num_u16);
    count += 1;
    log_ctx_verbose.LogVerbose() << "some negative std::int16_t number in bin:" << BinFormat(num_16);
    count += 1;
    log_ctx_verbose.LogVerbose() << "some std::uint32_t number in bin:" << BinFormat(num_u32);
    count += 1;
    log_ctx_verbose.LogVerbose() << "some negative std::int32_t number in bin:" << BinFormat(num_32);
    count += 1;
    log_ctx_verbose.LogVerbose() << "some std::uint64_t number in bin:" << BinFormat(num_u64);
    count += 1;
    log_ctx_verbose.LogVerbose() << "some negative std::int64_t number in bin:" << BinFormat(num_64);
    count += 1;
    log_ctx_verbose.LogVerbose()
        << "--------------- [SWS_LOG_00030 to SWS_LOG_00037] BINFORMAT() TESTCASES FOR INT TYPE- PASSED -----------------";

    log_ctx_verbose.LogVerbose()
        << "--------------- [SWS_LOG_00040 to SWS_LOG_00048, SWS_LOG_00054 to SWS_LOG_00061] CUSTOM DATATYPE TESTCASES- BEGIN -----------------";
    log_ctx_verbose.LogVerbose() << my_data << "<-- the content";
    count += 1;
    log_ctx_verbose.LogVerbose() << &my_data << "<-- the mem. address";
    count += 1;
    log_ctx_verbose.LogVerbose() << "the content -->" << my_data;
    count += 1;
    log_ctx_verbose.LogVerbose() << "the mem. address -->" << &my_data;
    count += 1;
    log_ctx_verbose.LogVerbose()
        << "--------------- [SWS_LOG_00040 to SWS_LOG_00048, SWS_LOG_00054 to SWS_LOG_00061] CUSTOM DATATYPE TESTCASES- PASSED -----------------";

    log_ctx_verbose.LogVerbose()
        << "--------------- [SWS_LOG_00039, SWS_LOG_00103, SWS_LOG_00064] LOGSTREAM OBJ TESTCASES- BEGIN ----------------";
    LogStream log{log_ctx_verbose.LogVerbose()};
    count += 1;
    log << "message builder...";
    count += 1;
    log << 123;
    count += 1;
    log << "one more part.";
    count += 1;
    log.Flush();  // send out what is in the buffer so far...
    count += 1;
    log_ctx_verbose.LogVerbose()
        << "--------------- [SWS_LOG_00039, SWS_LOG_00103, SWS_LOG_00064] LOGSTREAM OBJ TESTCASES- PASSED ----------------";

    log_ctx_verbose.LogVerbose() << "================== NO. OF TEST CASES PASSED FOR VERBOSE =" << count
                                 << " ====================";
    log_ctx_verbose.LogVerbose() << "================== NO. OF TEST CASES FAILED FOR VERBOSE ="
                                 << TEST_CASES_COUNT - count << " ===================";
    g_count += count;
}

#define CONTEXTS 50u
#define LOOP_CNT 20u
#define CYCLE_PERIOD_MS 0u
#define PAUSE_TIME_MS 0u
#define MSG_CNT 100u

void testPerformance() {
    g_log_ctx_ctx1.LogInfo()
        << "========================************ LIBARALOGGING PERFORMANCE TESTS- BEGIN ************=============================";

    g_log_ctx_ctx1.LogInfo()
        << "------------------------ TESTCASE1- CREATING 50 LOG CONTEXTS- BEGIN ----------------------------";
    // --- context creation tests ---
    auto t_start = std::chrono::steady_clock::now();
    Logger& ctx_perf0 = CreateLogger("PF0", "performance context 0");
    Logger& ctx_perf1 = CreateLogger("PF1", "performance context 1");
    for (std::uint8_t cnt{2u}; cnt < CONTEXTS; ++cnt) {
        CreateLogger("PF" + std::to_string(cnt), "temporary perf. context");
    }
    auto t_stop = std::chrono::steady_clock::now();

    auto t_diff = std::chrono::duration_cast<std::chrono::microseconds>(t_stop - t_start);
    printTimeReport("1.0) creating 50 logging contexts", t_diff);
    g_log_ctx_ctx1.LogInfo()
        << "------------------------ TESTCASE1- CREATING 50 LOG CONTEXTS- PASSED ----------------------------";

    // give DLT server some time to relax before next test
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    g_log_ctx_ctx1.LogInfo()
        << "------------------------ TESTCASE2- CREATING 50 CONFLICTING LOG CONTEXTS- BEGIN ----------------------------";
    t_start = std::chrono::steady_clock::now();
    CreateLogger("PF0", "conflicting context 0");
    CreateLogger("PF1", "conflicting context 1");
    for (std::uint8_t cnt{2u}; cnt < CONTEXTS; ++cnt) {
        CreateLogger("PF" + std::to_string(cnt), "temporary confl. context");
    }
    t_stop = std::chrono::steady_clock::now();

    t_diff = std::chrono::duration_cast<std::chrono::microseconds>(t_stop - t_start);
    printTimeReport("1.1) creating 50 conflicting contexts", t_diff);
    g_log_ctx_ctx1.LogInfo()
        << "------------------------ TESTCASE2- CREATING 50 CONFLICTING LOG CONTEXTS- PASSED ----------------------------";

    BigTestStruct0 big_data0{-12345,
                             4568748963.465468f,
                             987654146u,
                             4155644612548789644,
                             "some repeating string some repeating string some repeating string",
                             "HellowWorld Hello",
                             5466897654.4548998945556689,
                             true,
                             2465879645646458464u,
                             {1234, "myData", 3.333f}};

    BigTestStruct1 big_data1{-12345,
                             4568748963.465468f,
                             987654146u,
                             4155644612548789644,
                             "some repeating string some repeating string some repeating string",
                             "HellowWorld Hello",
                             5466897654.4548998945556689,
                             true,
                             2465879645646458464u,
                             {1234, "myData", 3.333f}};

    // --- <<operator usage tests ---

    // give DLT server some time to relax before next test
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    g_log_ctx_ctx1.LogInfo()
        << "------------------------ TESTCASE3- LOGGING COMPLEX DATA STRUCT AS ONE DATA ARGUMENT- BEGIN ----------------------------";
    t_start = std::chrono::steady_clock::now();
    for (std::uint8_t cnt{0u}; cnt < LOOP_CNT; ++cnt) {
        ctx_perf0.LogVerbose() << big_data0;
        std::this_thread::sleep_for(std::chrono::milliseconds(PAUSE_TIME_MS));

        ctx_perf0.LogVerbose() << big_data0;
        std::this_thread::sleep_for(std::chrono::milliseconds(PAUSE_TIME_MS));

        ctx_perf0.LogVerbose() << big_data0;
        std::this_thread::sleep_for(std::chrono::milliseconds(PAUSE_TIME_MS));

        ctx_perf0.LogVerbose() << big_data0;
        std::this_thread::sleep_for(std::chrono::milliseconds(CYCLE_PERIOD_MS));
    }
    t_stop = std::chrono::steady_clock::now();

    t_diff = std::chrono::duration_cast<std::chrono::microseconds>(t_stop - t_start);
    printTimeReport("2.0) logging complex type as one merged argument", t_diff);
    g_log_ctx_ctx1.LogInfo()
        << "------------------------ TESTCASE3- LOGGING COMPLEX DATA STRUCT AS ONE DATA ARGUMENT- PASSED ----------------------------";

    // give DLT server some time to relax before next test
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    g_log_ctx_ctx1.LogInfo()
        << "------------------------ TESTCASE4- LOGGING COMPLEX DATA STRUCT AS SEPARATED DATA ARGUMENTS- BEGIN ----------------------------";
    t_start = std::chrono::steady_clock::now();
    for (std::uint8_t cnt{0u}; cnt < LOOP_CNT; ++cnt) {
        ctx_perf1.LogVerbose() << big_data1;
        std::this_thread::sleep_for(std::chrono::milliseconds(PAUSE_TIME_MS));

        ctx_perf1.LogVerbose() << big_data1;
        std::this_thread::sleep_for(std::chrono::milliseconds(PAUSE_TIME_MS));

        ctx_perf1.LogVerbose() << big_data1;
        std::this_thread::sleep_for(std::chrono::milliseconds(PAUSE_TIME_MS));

        ctx_perf1.LogVerbose() << big_data1;
        std::this_thread::sleep_for(std::chrono::milliseconds(CYCLE_PERIOD_MS));
    }
    t_stop = std::chrono::steady_clock::now();

    t_diff = std::chrono::duration_cast<std::chrono::microseconds>(t_stop - t_start);
    printTimeReport("2.1) logging complex type as separated arguments", t_diff);
    g_log_ctx_ctx1.LogInfo()
        << "------------------------ TESTCASE4- LOGGING COMPLEX DATA STRUCT AS SEPARATED DATA ARGUMENTS- PASSED ----------------------------";

    // --- LogStream usage tests ---

    // give DLT server some time to relax before next test
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    g_log_ctx_ctx1.LogInfo()
        << "------------------------ TESTCASE5- LOGGING LARGE NUMBER OF MESSAGES- BEGIN ----------------------------";
    t_start = std::chrono::steady_clock::now();
    for (std::uint8_t cnt{0u}; cnt < LOOP_CNT; ++cnt) {
        ctx_perf0.LogInfo() << "loopCnt:" << cnt;

        for (std::uint32_t msg_cnt{4u}; msg_cnt < MSG_CNT; msg_cnt += 4u) {
            ctx_perf0.LogVerbose() << "msgCnt:" << msg_cnt;
            std::this_thread::sleep_for(std::chrono::milliseconds(PAUSE_TIME_MS));
            ctx_perf1.LogVerbose() << "msgCnt:" << (msg_cnt - 1);
            std::this_thread::sleep_for(std::chrono::milliseconds(PAUSE_TIME_MS));
            ctx_perf0.LogVerbose() << "msgCnt:" << (msg_cnt - 2);
            std::this_thread::sleep_for(std::chrono::milliseconds(PAUSE_TIME_MS));
            ctx_perf1.LogVerbose() << "msgCnt:" << (msg_cnt - 3);
            std::this_thread::sleep_for(std::chrono::milliseconds(PAUSE_TIME_MS));
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(CYCLE_PERIOD_MS));
    }
    t_stop = std::chrono::steady_clock::now();

    t_diff = std::chrono::duration_cast<std::chrono::microseconds>(t_stop - t_start);
    printTimeReport("3.0) logging huge amount of single messages", t_diff);
    g_log_ctx_ctx1.LogInfo()
        << "------------------------ TESTCASE5- LOGGING LARGE NUMBER OF MESSAGES- PASSED ----------------------------";

    // give DLT server some time to relax before next test
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    g_log_ctx_ctx1.LogInfo()
        << "------------------------ TESTCASE6- LOGGING LARGE NUMBER OF MESSAGES USING LOGSTREAM OBJECTS- BEGIN ----------------------------";
    LogStream log_verb_ctx_perf0{ctx_perf0.LogVerbose()};
    LogStream log_verb_ctx_perf1{ctx_perf1.LogVerbose()};

    t_start = std::chrono::steady_clock::now();
    for (std::uint8_t cnt{0u}; cnt < LOOP_CNT; ++cnt) {
        ctx_perf0.LogInfo() << "loopCnt:" << cnt;

        for (std::uint32_t msg_cnt{4u}; msg_cnt < MSG_CNT; msg_cnt += 4u) {
            log_verb_ctx_perf0 << "msgCnt:" << msg_cnt;
            log_verb_ctx_perf0.Flush();
            std::this_thread::sleep_for(std::chrono::milliseconds(PAUSE_TIME_MS));

            log_verb_ctx_perf1 << "msgCnt:" << (msg_cnt - 1);
            log_verb_ctx_perf1.Flush();
            std::this_thread::sleep_for(std::chrono::milliseconds(PAUSE_TIME_MS));

            log_verb_ctx_perf0 << "msgCnt:" << (msg_cnt - 2);
            log_verb_ctx_perf0.Flush();
            std::this_thread::sleep_for(std::chrono::milliseconds(PAUSE_TIME_MS));

            log_verb_ctx_perf1 << "msgCnt:" << (msg_cnt - 3);
            log_verb_ctx_perf1.Flush();
            std::this_thread::sleep_for(std::chrono::milliseconds(PAUSE_TIME_MS));
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(CYCLE_PERIOD_MS));
    }
    log_verb_ctx_perf0.Flush();
    log_verb_ctx_perf1.Flush();

    t_stop = std::chrono::steady_clock::now();
    t_diff = std::chrono::duration_cast<std::chrono::microseconds>(t_stop - t_start);
    printTimeReport("3.1) logging huge amount of single messages re-using LogStream objects", t_diff);
    g_log_ctx_ctx1.LogInfo()
        << "------------------------ TESTCASE6- LOGGING LARGE NUMBER OF MESSAGES USING LOGSTREAM OBJECTS- PASSED ----------------------------";
    g_log_ctx_ctx1.LogInfo()
        << "========================************ LIBARALOGGING PERFORMANCE TESTS- PASSED ************=============================";
    g_count += 6;
}

void testResult() {
    g_log_ctx_ctx1.LogInfo()
        << "=====================***************** $$$$$$$$$$$$$$$$$$$$$$$$$$$$$$ *****************====================================";
    g_log_ctx_ctx1.LogInfo() << "==================***************** TOTAL NO. OF TEST CASES PASSED IN SMOKETEST ="
                             << g_count << " *****************====================";
    g_log_ctx_ctx1.LogInfo() << "==================***************** TOTAL NO. OF TEST CASES FAILED IN SMOKETEST ="
                             << TOTAL_TEST_CASES - g_count << "   *****************====================";
    g_log_ctx_ctx1.LogInfo()
        << "=====================***************** $$$$$$$$$$$$$$$$$$$$$$$$$$$$$$ *****************====================================";
}

void smokeTest() {
    printf(
        "\t\t----------------------------------[Executing TEST CASES FOR LogLevel FATAL]------------------------------------\n");
    testFeatureFatal();
    printf(
        "\t\t----------------------------------[LOGLEVEL FATAL TEST CASES COMPLETED]----------------------------------------\n");
    printf(
        "\t\t----------------------------------[Executing TEST CASES FOR LogLevel ERROR]------------------------------------\n");
    testFeatureError();
    printf(
        "\t\t----------------------------------[LOGLEVEL ERROR TEST CASES COMPLETED]----------------------------------------\n");
    printf(
        "\t\t----------------------------------[Executing TEST CASES FOR LogLevel WARN]-------------------------------------\n");
    testFeatureWarn();
    printf(
        "\t\t----------------------------------[LOGLEVEL WARN TEST CASES COMPLETED]-----------------------------------------\n");
    printf(
        "\t\t----------------------------------[Executing TEST CASES FOR LogLevel INFO]-------------------------------------\n");
    testFeatureInfo();
    printf(
        "\t\t----------------------------------[LOGLEVEL INFO TEST CASES COMPLETED]-----------------------------------------\n");
    printf(
        "\t\t----------------------------------[Executing TEST CASES FOR LogLevel DEBUG]------------------------------------\n");
    testFeatureDebug();
    printf(
        "\t\t----------------------------------[LOGLEVEL DEBUG TEST CASES COMPLETED]----------------------------------------\n");
    printf(
        "\t\t----------------------------------[Executing TEST CASES FOR LogLevel VERBOSE]----------------------------------\n");
    testFeatureVerbose();
    printf(
        "\t\t----------------------------------[LOGLEVEL VERBOSE TEST CASES COMPLETED]--------------------------------------\n");
    printf(
        "\t\t----------------------------------[Executing TEST CASES FOR PERFORMANCE]---------------------------------------\n");
    testPerformance();
    printf("TEST RESULT:\n");
    testResult();
}

int main(int argc, char* argv[]) {
    setbuf(stdout, nullptr);  // unbuffer for print and log console
    auto rt_i = ara::core::Initialize();

    assert(rt_i.HasValue());

    if (cmdOptionExists(argc, argv, "--smokeTest")) {
        smokeTest();
    }
    if (cmdOptionExists(argc, argv, "--testFeatureFatal")) {
        testFeatureFatal();
    }
    if (cmdOptionExists(argc, argv, "--testFeatureError")) {
        testFeatureError();
    }
    if (cmdOptionExists(argc, argv, "--testFeatureWarn")) {
        testFeatureWarn();
    }
    if (cmdOptionExists(argc, argv, "--testFeatureInfo")) {
        testFeatureInfo();
    }
    if (cmdOptionExists(argc, argv, "--testFeatureDebug")) {
        testFeatureDebug();
    }
    if (cmdOptionExists(argc, argv, "--testFeatureVerbose")) {
        testFeatureVerbose();
    }
    if (cmdOptionExists(argc, argv, "--testPerformance")) {
        testPerformance();
    }

    // give the DLT daemon some time to process buffered messages before quitting the process
    std::this_thread::sleep_for(std::chrono::milliseconds(200));

    auto rt_d = ara::core::Deinitialize();
    assert(rt_d.HasValue());

    return 0;
}
