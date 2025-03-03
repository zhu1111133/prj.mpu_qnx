// --------------------------------------------------------------------------
// |              _    _ _______     .----.      _____         _____        |
// |         /\  | |  | |__   __|  .  ____ .    / ____|  /\   |  __ \       |
// |        /  \ | |  | |  | |    .  / __ \ .  | (___   /  \  | |__) |      |
// |       / /\ \| |  | |  | |   .  / / / / v   \___ \ / /\ \ |  _  /       |
// |      / /__\ \ |__| |  | |   . / /_/ /  .   ____) / /__\ \| | \ \       |
// |     /________\____/   |_|   ^ \____/  .   |_____/________\_|  \_\      |
// |                              . _ _  .                                  |
// --------------------------------------------------------------------------
//
// All Rights Reserved.
// Any use of this source code is subject to a license agreement with the
// AUTOSAR development cooperation.
// More information is available at www.autosar.org.
//
// Disclaimer
//
// This work (specification and/or software implementation) and the material
// contained in it, as released by AUTOSAR, is for the purpose of information
// only. AUTOSAR and the companies that have contributed to it shall not be
// liable for any use of the work.
//
// The material contained in this work is protected by copyright and other
// types of intellectual property rights. The commercial exploitation of the
// material contained in this work requires a license to such intellectual
// property rights.
//
// This work may be utilized or reproduced without any modification, in any
// form or by any means, for informational purposes only. For any other
// purpose, no part of the work may be utilized or reproduced, in any form
// or by any means, without permission in writing from the publisher.
//
// The work has been developed for automotive applications only. It has
// neither been developed, nor tested for non-automotive applications.
//
// The word AUTOSAR and the AUTOSAR logo are registered trademarks.
// --------------------------------------------------------------------------

#include "featuretest.h"

#include <ara/core/initialization.h>
#include <dlt/dlt.h>
#include <err.h>
#include <unistd.h>

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <thread>

using namespace std;

// global own application context
Logger& g_log_ctx_ctx1{CreateLogger("CTX1", "my default context 1")};

string uint8_vector_to_hex_string(const std::uint8_t v) {
    stringstream ss;
    ss << hex << setfill('0');
    ss << "0x" << setw(2) << static_cast<unsigned>(v);
    return ss.str();
}

std::string get_current_dir() {
    char buff[FILENAME_MAX];  // create string buffer to hold path
    auto rt = getcwd(buff, FILENAME_MAX);
    if (rt == nullptr) {
        throw std::runtime_error("getcwd() returned nullptr");
    }
    string current_working_dir(buff);
    return current_working_dir;
}

void write_LoggingFile(std::string ctxId, const string file_directory, std::uint8_t num, const char* write_msg1,
                       const char* write_msg2) {
    (void)file_directory;

    ara::core::Initialize();
    Logger& test_logger = CreateLogger(ctxId, "Filelogging gtest", LogLevel::kInfo);

    LogStream log_stream_test{test_logger.LogInfo()};
    log_stream_test << true << false;

    log_stream_test << num;
    log_stream_test << HexFormat(num);
    log_stream_test << BinFormat(num);
    log_stream_test.Flush();
    log_stream_test << write_msg1;

    log_stream_test.Flush();
    log_stream_test << write_msg2;

    ara::core::Deinitialize();
}

void testLoggingFile() {
    std::string ctx_id = "FLX1";
    std::string file_name = "XXXX.dlt";
    const char* msg0 = "1 0 127 0x7f 0b0111 1111";
    const char* msg1 = "Hello test";
    const char* msg2 = "this last message will be written too";
    string file_dir = get_current_dir();
    string dlt_convert_exe{"./dlt-convert"};

    char* env_exe = getenv("DLT_CONVERT_PATH");
    if (env_exe != nullptr) {
        dlt_convert_exe = env_exe;
    }

    string dlt_convert_command =
        dlt_convert_exe + " -a " + file_dir + "/" + file_name + " > " + file_dir + "/XXXX_converted.txt";

    vector<string> list_msgs;
    list_msgs.push_back(msg0);
    list_msgs.push_back(msg1);
    list_msgs.push_back(msg2);
    size_t pos_start_data;
    size_t pos_end_data;
    std::uint8_t num{127};
    string line;
    int i = 0;
    string msg_data = "";

    write_LoggingFile(ctx_id, file_dir, num, msg1, msg2);

    int rt = system(dlt_convert_command.c_str());
    if (rt != 0) {
        errx(1, "ERROR: system(%s) returned=%d", dlt_convert_command.c_str(), rt);
    }
    ifstream log_file_read(file_dir + "/XXXX_converted.txt");

    if (!log_file_read) {
        std::cerr << "ERROR: Could not open the file!" << '\n';
    } else {
        std::cout << "reading the file" << '\n';
        while (getline(log_file_read, line)) {
            if (i == 3) {
                // List maximum
                break;
            }

            if (line.find(ctx_id.c_str()) != std::string::npos) {
                pos_start_data = line.find("[");
                pos_end_data = line.find("]");
                msg_data = line.substr(pos_start_data + 1, pos_end_data - pos_start_data - 1);
                if ((i < 2) && (msg_data.compare(list_msgs.at(i)) != 0)) {
                    // Should appear
                    std::stringstream ss{};
                    ss << "Data in the file is incorrect. Expected=[" << list_msgs.at(i) << "] at index=" << i;
                    throw std::runtime_error(ss.str());
                } else if ((i == 2) && (msg_data.compare(list_msgs.at(i)) == 0)) {
                    // Should not appear
                    std::stringstream ss{};
                    ss << "Data in the file should not be there. Unexpected=[" << list_msgs.at(i) << "] at index=" << i;
                    throw std::runtime_error(ss.str());
                }
                i++;
            }
        }
        std::cout << "all the data have been successfully written the file" << '\n';
    }
}

void testFeature() {
    char buffer[20] = {'H', 'e', 'l', 'l', 'o', ' ', 'w', 'o', 'r', 'l', 'd'};
    MyCustomStruct my_data{1234, "myData", 3.333f};
    MyCustomStruct2 my_data2{255, "myData2", 685.5889};
    std::uint8_t num{127};
    std::int8_t num2{-127};

    ara::core::Initialize();

    g_log_ctx_ctx1.LogWarn() << 1u << 2L << "bla" << 1.23f << buffer << false << true << my_data;
    g_log_ctx_ctx1.LogWarn() << "myData2 *ptr: " << &my_data2 << my_data2;

    g_log_ctx_ctx1.LogWarn() << "some number in hex:" << HexFormat(num);
    g_log_ctx_ctx1.LogWarn() << "some number in bin:" << BinFormat(num);

    g_log_ctx_ctx1.LogWarn() << "some negative number in hex:" << HexFormat(num2);
    g_log_ctx_ctx1.LogWarn() << "some negative number in bin:" << BinFormat(num2);

    g_log_ctx_ctx1.LogWarn() << "some big big number in hex:" << HexFormat(9223372036854775807);
    g_log_ctx_ctx1.LogWarn() << "some big big number in bin:" << BinFormat(9223372036854775807);

    g_log_ctx_ctx1.LogWarn() << my_data << "<-- the content";
    g_log_ctx_ctx1.LogWarn() << &my_data << "<-- the mem. address";

    g_log_ctx_ctx1.LogWarn() << "the content -->" << my_data;
    g_log_ctx_ctx1.LogWarn() << "the mem. address -->" << &my_data;

    LogStream log{g_log_ctx_ctx1.LogWarn()};
    log << "message builder...";
    log << 123;
    log << "one more part.";
    log.Flush();  // send out what is in the buffer so far...
    log << "this is a new message using last stream object";

    ara::core::Deinitialize();
}

/* This test has been developed to reproduce the scenario in which the segmentation fault previously occurred,
 * by dereferencing the DltContextData->buffer pointer in dlt_user_log_write_finish()/dlt_user_log_buffer_free()
 * calls via the LogStream destructor. This has now been fixed by checking the logRet_ variable which holds the
 * return value of the dlt_user_log_write_start() call in the LogStream constructor, and the finish/free calls
 * are now only done when logRet_ > DLT_RETURN_OK (confirming that DltContextData->buffer has been calloc'ed in
 * the dlt library, inside dlt_user_log_write_start).
 */
void testDefaultLogLevelChange() {
    Logger& ctx1{CreateLogger("TCTX", "Test context set to loglevel Verbose")};

    // default log level is Warn, only second log message should appear
    ctx1.LogVerbose() << "Logger created before initialize. Verbose log is dropped";
    ctx1.LogWarn() << "Logger created before initialize. Warn log should be logged";

    // the default loglevel is set to Debug as per ecucfg parameter, after the initlogging call
    // the dlt_set_application_limit_ll_ts() call inside the LogManager constructor will now change ctx1's loglevel to
    // Info too
    ara::core::Initialize();

    // we expect this log message to be dropped, since Logger object was created before ara::core::Initialize()
    ctx1.LogInfo() << "Logger created before initialize. Info log is dropped";

    // the next 2 log messages will be dropped, because they are of level Verbose and the loglevel is now set to Info
    // the segmentation fault previously occurred here, with the fix in the LogStream destructor - the application
    // should not terminate now
    ctx1.LogVerbose() << "Trying to log Verbose after InitLogging with kInfo call was executed!";
    ctx1.LogVerbose() << "This message, together with the previous one is expected to be dropped";

    // Finally, we expect this log to be generated and received in the client as well, since it is of type Warn
    ctx1.LogWarn()
        << "Not to worry! The previous 2 msgs of loglevel Verbose were dropped cause a new loglevel INFO was set!";

    ara::core::Deinitialize();
}

/* This test invokes the overloaded CreateLogger API (which now accepts a context default LogLevel),
 * together with the original API. The g_defaultLogLevel value is now set to LogLevel::kWarn, in
 * accordance with the R20-11 spec. When the original API is invoked, the context must have itself
 * initial LogLevel set to kWarn, and the Logger context with the LogLevel specified must have itself
 * initial/default LogLevel configured to the parameter value passed.
 */
void testCreateLoggerOverload() {
    Logger& ctx1{CreateLogger("TES1", "Test context 1 set to default loglevel")};
    Logger& ctx2{CreateLogger("TES2", "Test context 2 set to specified loglevel", LogLevel::kDebug)};

    // The 2 messages below are expected to be logged, because the default loglevel for ctx1 is Warning
    ctx1.LogWarn() << "This is a test message for context TES1, using the default loglevel value Warn";
    ctx2.LogInfo() << "This is a test message for context TES2, using the developer specified loglevel Debug";

    // The following message would be discarded, since ctx1 still has its default loglevel set to Warn
    ctx1.LogInfo() << "This message is expected to be discarded, since TES1 still has the default loglevel Warn";

    /* The default loglevel now changes to Debug as per ecucfg parameter, after the Initlogging call
     * The dlt_set_application_limit_ll_ts() call inside the LogManager constructor will now change ctx2's loglevel to
     * Info too
     */
    ara::core::Initialize();

    // We expect the following message to be dropped, since the default loglevel for ctx1 is warning
    ctx1.LogInfo() << "A new loglevel INFO was set by InitLogging, TES1's default loglevel is still Warning";

    // We expect the following message to be generated, since the default loglevel for ctx2 is info
    ctx2.LogInfo() << "A new loglevel INFO was set by InitLogging, TES2's default loglevel is still Info";

    // The next 2 logs will be dropped, because they are of level Verbose and the loglevel for TES1 and TES2 is now set
    // to Info
    ctx1.LogVerbose() << "Trying to log Verbose after InitLogging with kInfo call was executed!";
    ctx2.LogVerbose() << "Trying to log Verbose after InitLogging with kInfo call was executed!";

    Logger& ctx3{CreateLogger("TES3", "Test context 3 set to specified loglevel", LogLevel::kError)};
    Logger& ctx4{CreateLogger("TES4", "Test context 4 set to specified loglevel")};

    // we expect the next log to be generated but the one after to be dropped, since TES3 has default loglevel set to
    // Error
    ctx3.LogError() << "This is a test message for context TES3, using the developer specified loglevel Error";
    ctx3.LogWarn() << "This log will be dropped. If received, it means TES3's default loglevel has changed from Error!";

    // Finally, we expect the next log to be generated but the one after to be dropped, since TES4 has default loglevel
    // set to Debug
    ctx4.LogDebug() << "This is a test message for context TES4, using the developer specified loglevel Debug";
    ctx4.LogVerbose()
        << "This log will be dropped. If received, it means TES4's default loglevel has changed from Debug!";

    ara::core::Deinitialize();
}

#define CONTEXTS 50u
#define LOOP_CNT 20u
#define CYCLE_PERIOD_MS 5u
#define PAUSE_TIME_MS 0u
#define MSG_CNT 100u

void testPerformance() {
    ara::core::Initialize();

    std::cout << "\nPerformance tests (libLogging):\n\n";

    // --- context creation tests ---
    auto t_start = std::chrono::steady_clock::now();
    Logger& ctx_perf0 = CreateLogger("PF0", "performance context 0");
    Logger& ctx_perf1 = CreateLogger("PF1", "performance context 1");
    for (std::uint8_t cnt{2u}; cnt < CONTEXTS; ++cnt) {
        CreateLogger("PF" + std::to_string(cnt), "temporary perf. context");
    }
    auto t_stop = std::chrono::steady_clock::now();

    auto t_diff = std::chrono::duration_cast<std::chrono::microseconds>(t_stop - t_start).count();
    printTimeReport("1.0) creating 50 logging contexts", t_diff);

    // give DLT server some time to relax before next test
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    t_start = std::chrono::steady_clock::now();
    CreateLogger("PF0", "conflicting context 0");
    CreateLogger("PF1", "conflicting context 1");
    for (std::uint8_t cnt{2u}; cnt < CONTEXTS; ++cnt) {
        CreateLogger("PF" + std::to_string(cnt), "temporary confl. context");
    }
    t_stop = std::chrono::steady_clock::now();

    t_diff = std::chrono::duration_cast<std::chrono::microseconds>(t_stop - t_start).count();
    printTimeReport("1.1) creating 50 conflicting contexts", t_diff);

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

    t_diff = std::chrono::duration_cast<std::chrono::microseconds>(t_stop - t_start).count();
    printTimeReport("2.0) logging complex type as one merged argument", t_diff);

    // give DLT server some time to relax before next test
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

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

    t_diff = std::chrono::duration_cast<std::chrono::microseconds>(t_stop - t_start).count();
    printTimeReport("2.1) logging complex type as separated arguments", t_diff);

    // --- LogStream usage tests ---

    // give DLT server some time to relax before next test
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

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

    t_diff = std::chrono::duration_cast<std::chrono::microseconds>(t_stop - t_start).count();
    printTimeReport("3.0) logging huge amount of single messages", t_diff);

    // give DLT server some time to relax before next test
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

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

    t_diff = std::chrono::duration_cast<std::chrono::microseconds>(t_stop - t_start).count();
    printTimeReport("3.1) logging huge amount of single messages re-using LogStream objects", t_diff);

    ara::core::Deinitialize();
}

void testPerformanceDLTdirect() {
    ara::core::Initialize();
    std::cout << "\nPerformance tests (DLT direct):\n\n";

    // --- context creation tests ---
    auto t_start = std::chrono::steady_clock::now();

    DltContext ctx_perf0, ctx_perf1, ctx_perf_tmp;
    (void)dlt_register_context_ll_ts(&ctx_perf0, "PF0", "performance context 0", DLT_LOG_VERBOSE, DLT_TRACE_STATUS_OFF);
    (void)dlt_register_context_ll_ts(&ctx_perf1, "PF1", "performance context 1", DLT_LOG_VERBOSE, DLT_TRACE_STATUS_OFF);
    for (std::uint8_t cnt{3}; cnt < 50; ++cnt) {
        (void)dlt_register_context_ll_ts(&ctx_perf_tmp, ("PF" + std::to_string(cnt)).c_str(), "temporary perf. context",
                                         DLT_LOG_VERBOSE, DLT_TRACE_STATUS_OFF);
    }
    auto t_stop = std::chrono::steady_clock::now();

    auto t_diff = std::chrono::duration_cast<std::chrono::microseconds>(t_stop - t_start).count();
    printTimeReport("1.0) creating 50 logging contexts", t_diff);

    BigTestStruct0 big_data0{-12345,
                             4568748963.465468f,
                             987654146u,
                             4155644612548789644,
                             "some repeating string some repeating string some repeating string",
                             "HelloWorld Hello",
                             5466897654.4548998945556689,
                             true,
                             2465879645646458464u,
                             {1234, "myData", 3.333f}};

    // --- <<operator usage tests ---

    // give DLT server some time to relax before next test
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    t_start = std::chrono::steady_clock::now();

    DltContextData* log_local_data;
    DltReturnValue ret = DLT_RETURN_ERROR;
    for (std::uint8_t cnt{0u}; cnt < LOOP_CNT; ++cnt) {
        log_local_data = new DltContextData;
        ret = dlt_user_log_write_start(&ctx_perf0, log_local_data, DLT_LOG_VERBOSE);
        if (ret == DLT_RETURN_TRUE) {
            dlt_user_log_write_string(log_local_data, "BigTestStruct0{");
            dlt_user_log_write_int16(log_local_data, big_data0.int16Val);
            ;
            dlt_user_log_write_float32(log_local_data, big_data0.floatVal);
            dlt_user_log_write_uint32(log_local_data, big_data0.uint32Val);
            dlt_user_log_write_int64(log_local_data, big_data0.int64Val);
            dlt_user_log_write_string(log_local_data, big_data0.strVal.c_str());
            dlt_user_log_write_string(log_local_data, big_data0.charVal);
            dlt_user_log_write_float64(log_local_data, big_data0.doubleVal);
            dlt_user_log_write_bool(log_local_data, big_data0.boolVal);
            dlt_user_log_write_uint64(log_local_data, big_data0.uint64Val);
            dlt_user_log_write_int32(log_local_data, big_data0.anotherTypeVal.someInt);
            dlt_user_log_write_string(log_local_data, big_data0.anotherTypeVal.someText.c_str());
            dlt_user_log_write_float32(log_local_data, big_data0.anotherTypeVal.someFloat);
            dlt_user_log_write_string(log_local_data, "}");
            dlt_user_log_write_finish(log_local_data);
            delete log_local_data;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(PAUSE_TIME_MS));

        log_local_data = new DltContextData;
        ret = dlt_user_log_write_start(&ctx_perf0, log_local_data, DLT_LOG_VERBOSE);
        if (ret == DLT_RETURN_TRUE) {
            dlt_user_log_write_string(log_local_data, "BigTestStruct0{");
            dlt_user_log_write_int16(log_local_data, big_data0.int16Val);
            ;
            dlt_user_log_write_float32(log_local_data, big_data0.floatVal);
            dlt_user_log_write_uint32(log_local_data, big_data0.uint32Val);
            dlt_user_log_write_int64(log_local_data, big_data0.int64Val);
            dlt_user_log_write_string(log_local_data, big_data0.strVal.c_str());
            dlt_user_log_write_string(log_local_data, big_data0.charVal);
            dlt_user_log_write_float64(log_local_data, big_data0.doubleVal);
            dlt_user_log_write_bool(log_local_data, big_data0.boolVal);
            dlt_user_log_write_uint64(log_local_data, big_data0.uint64Val);
            dlt_user_log_write_int32(log_local_data, big_data0.anotherTypeVal.someInt);
            dlt_user_log_write_string(log_local_data, big_data0.anotherTypeVal.someText.c_str());
            dlt_user_log_write_float32(log_local_data, big_data0.anotherTypeVal.someFloat);
            dlt_user_log_write_string(log_local_data, "}");
            dlt_user_log_write_finish(log_local_data);
            delete log_local_data;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(PAUSE_TIME_MS));

        log_local_data = new DltContextData;
        ret = dlt_user_log_write_start(&ctx_perf0, log_local_data, DLT_LOG_VERBOSE);
        if (ret == DLT_RETURN_TRUE) {
            dlt_user_log_write_string(log_local_data, "BigTestStruct0{");
            dlt_user_log_write_int16(log_local_data, big_data0.int16Val);
            ;
            dlt_user_log_write_float32(log_local_data, big_data0.floatVal);
            dlt_user_log_write_uint32(log_local_data, big_data0.uint32Val);
            dlt_user_log_write_int64(log_local_data, big_data0.int64Val);
            dlt_user_log_write_string(log_local_data, big_data0.strVal.c_str());
            dlt_user_log_write_string(log_local_data, big_data0.charVal);
            dlt_user_log_write_float64(log_local_data, big_data0.doubleVal);
            dlt_user_log_write_bool(log_local_data, big_data0.boolVal);
            dlt_user_log_write_uint64(log_local_data, big_data0.uint64Val);
            dlt_user_log_write_int32(log_local_data, big_data0.anotherTypeVal.someInt);
            dlt_user_log_write_string(log_local_data, big_data0.anotherTypeVal.someText.c_str());
            dlt_user_log_write_float32(log_local_data, big_data0.anotherTypeVal.someFloat);
            dlt_user_log_write_string(log_local_data, "}");
            dlt_user_log_write_finish(log_local_data);
            delete log_local_data;
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(CYCLE_PERIOD_MS));
    }
    t_stop = std::chrono::steady_clock::now();

    t_diff = std::chrono::duration_cast<std::chrono::microseconds>(t_stop - t_start).count();
    printTimeReport("2.1) logging complex type as seperated arguments", t_diff);

    // --- LogStream usage tests ---

    // give DLT server some time to relax before next test
    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    t_start = std::chrono::steady_clock::now();
    for (std::uint8_t cnt{0u}; cnt < LOOP_CNT; ++cnt) {
        log_local_data = new DltContextData;
        ret = dlt_user_log_write_start(&ctx_perf0, log_local_data, DLT_LOG_INFO);
        if (ret == DLT_RETURN_TRUE) {
            dlt_user_log_write_string(log_local_data, "loopCnt:");
            dlt_user_log_write_int32(log_local_data, cnt);
            dlt_user_log_write_finish(log_local_data);
            delete log_local_data;
        }

        for (std::uint32_t msg_cnt{0u}; msg_cnt < MSG_CNT; msg_cnt += 4u) {
            log_local_data = new DltContextData;
            ret = dlt_user_log_write_start(&ctx_perf0, log_local_data, DLT_LOG_VERBOSE);
            if (ret == DLT_RETURN_TRUE) {
                dlt_user_log_write_string(log_local_data, "msgCnt:");
                dlt_user_log_write_int32(log_local_data, msg_cnt);
                dlt_user_log_write_finish(log_local_data);
                delete log_local_data;
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(PAUSE_TIME_MS));

            log_local_data = new DltContextData;
            ret = dlt_user_log_write_start(&ctx_perf0, log_local_data, DLT_LOG_VERBOSE);
            if (ret == DLT_RETURN_TRUE) {
                dlt_user_log_write_string(log_local_data, "msgCnt:");
                dlt_user_log_write_int32(log_local_data, msg_cnt - 1);
                dlt_user_log_write_finish(log_local_data);
                delete log_local_data;
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(PAUSE_TIME_MS));

            log_local_data = new DltContextData;
            ret = dlt_user_log_write_start(&ctx_perf0, log_local_data, DLT_LOG_VERBOSE);
            if (ret == DLT_RETURN_TRUE) {
                dlt_user_log_write_string(log_local_data, "msgCnt:");
                dlt_user_log_write_int32(log_local_data, msg_cnt - 2);
                dlt_user_log_write_finish(log_local_data);
                delete log_local_data;
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(PAUSE_TIME_MS));

            log_local_data = new DltContextData;
            ret = dlt_user_log_write_start(&ctx_perf0, log_local_data, DLT_LOG_VERBOSE);
            if (ret == DLT_RETURN_TRUE) {
                dlt_user_log_write_string(log_local_data, "msgCnt:");
                dlt_user_log_write_int32(log_local_data, msg_cnt - 3);
                dlt_user_log_write_finish(log_local_data);
                delete log_local_data;
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(PAUSE_TIME_MS));
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(CYCLE_PERIOD_MS));
    }
    t_stop = std::chrono::steady_clock::now();

    t_diff = std::chrono::duration_cast<std::chrono::microseconds>(t_stop - t_start).count();
    printTimeReport("3.0) logging huge amount of single messages", t_diff);

    ara::core::Deinitialize();
}

/// @todo Implement performance/throughput test once NFRs/KPIs are defined
void testThroughput() {
    // expected traffic for tracing-mode (by TP-F UFM):
    // ~ 25Mb/sec per 40ms interval ==> ~ 1Mb/40ms
    // measure also CPU & mem load
}

// test will spawn multiple threads accessing the logging APIs concurrently
// NOTE: The LogStream object is not thread-safe, so it should not be shared between threads without proper locking!
void testConcurrency() {
    auto w_func = [](std::uint8_t thId) {
        // context resource handling is a locked operation in LogManager, let's test it
        Logger& ctx2{CreateLogger("CTX2", "another context")};
        ctx2.LogInfo() << "I'm thread:" << thId << ", doing early logging...";

        // c++11 static object instantiation is thread-safe by itself, let's test it
        ara::core::Initialize();

        // COVESA DLT supports multi-threaded message sent, let's test it
        ctx2.LogInfo() << "Hello, I'm thread:" << thId;

        if (g_log_ctx_ctx1.IsEnabled(LogLevel::kVerbose)) {
            g_log_ctx_ctx1.LogVerbose() << "IsEnabled from thread:" << thId;
        }

        Logger& ctx3{CreateLogger("CTX3", "another context")};
        Logger& ctx4{CreateLogger("CTX4", "another context")};
        Logger& ctx5{CreateLogger("CTX5", "another context")};

        ctx3.LogInfo() << "I'm thread:" << thId;
        ctx4.LogInfo() << "I'm thread:" << thId;

        std::uint8_t cnt = 10;
        while (cnt--) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            ctx5.LogInfo() << "I'm thread:" << thId << ", cnt: " << cnt;
        }
    };

    constexpr std::uint8_t kNumThreads = 20;
    std::thread t[kNumThreads];

    for (std::uint8_t i = 0; i < kNumThreads; ++i) {
        t[i] = std::thread(w_func, i);
    }
    for (std::uint8_t i = 0; i < kNumThreads; ++i) {
        t[i].join();
    }

    ara::core::Deinitialize();
}

int main(int argc, char* argv[]) {
    if (cmdOptionExists(argc, argv, "--testLoggingFile")) {
        testLoggingFile();
    }
    if (cmdOptionExists(argc, argv, "--testFeature")) {
        testFeature();
    }
    if (cmdOptionExists(argc, argv, "--testLoglevel")) {
        testDefaultLogLevelChange();
    }
    if (cmdOptionExists(argc, argv, "--testLogger")) {
        testCreateLoggerOverload();
    }
    if (cmdOptionExists(argc, argv, "--testPerformance")) {
        testPerformance();
    }
    if (cmdOptionExists(argc, argv, "--testPerformanceDLTdirect")) {
        testPerformanceDLTdirect();
    }
    if (cmdOptionExists(argc, argv, "--testThroughput")) {
        testThroughput();
    }
    if (cmdOptionExists(argc, argv, "--testConcurrency")) {
        testConcurrency();
    }

    // give the DLT daemon some time to process buffered messages before quitting the process
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    return 0;
}
