//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

#include <ara/core/initialization.h>
#include <ara/log/logger.h>
#include <dlt/dlt.h>
#include <err.h>

#include <thread>
#include <vector>

DltContext g_ctx_print;
using namespace ara::log;

template <typename T>
struct FormattedUint {
    T value;
    DltFormatType format;
};

void send_log_common(DltContextData *log, bool out) {
    dlt_user_log_write_bool(log, out);
}

void send_log_common(DltContextData *log, std::uint8_t out) {
    dlt_user_log_write_uint8(log, out);
}

void send_log_common(DltContextData *log, std::uint16_t out) {
    dlt_user_log_write_uint16(log, out);
}

void send_log_common(DltContextData *log, std::uint32_t out) {
    dlt_user_log_write_uint32(log, out);
}

void send_log_common(DltContextData *log, std::uint64_t out) {
    dlt_user_log_write_uint64(log, out);
}

void send_log_common(DltContextData *log, std::int8_t out) {
    dlt_user_log_write_int8(log, out);
}

void send_log_common(DltContextData *log, std::int16_t out) {
    dlt_user_log_write_int16(log, out);
}

void send_log_common(DltContextData *log, std::int32_t out) {
    dlt_user_log_write_int32(log, out);
}

void send_log_common(DltContextData *log, std::int64_t out) {
    dlt_user_log_write_int64(log, out);
}

void send_log_common(DltContextData *log, float out) {
    dlt_user_log_write_float32(log, out);
}

void send_log_common(DltContextData *log, double out) {
    dlt_user_log_write_float64(log, out);
}

void send_log_common(DltContextData *log, std::vector<bool> out) {
    for (std::uint32_t i = 0; i < out.size(); i++) {
        dlt_user_log_write_bool(log, out[i]);
    }
}

void send_log_common(DltContextData *log, std::vector<std::uint8_t> out) {
    for (std::uint32_t i = 0; i < out.size(); i++) {
        dlt_user_log_write_uint8(log, out[i]);
    }
}

void send_log_common(DltContextData *log, std::string out) {
    dlt_user_log_write_utf8_string(log, out.c_str());
}

void send_log_common(DltContextData *log, FormattedUint<std::uint8_t> out) {
    dlt_user_log_write_uint8_formatted(log, out.value, out.format);
}

void send_log_common(DltContextData *log, FormattedUint<std::uint16_t> out) {
    dlt_user_log_write_uint16_formatted(log, out.value, out.format);
}

void send_log_common(DltContextData *log, FormattedUint<std::uint32_t> out) {
    dlt_user_log_write_uint32_formatted(log, out.value, out.format);
}

void send_log_common(DltContextData *log, FormattedUint<std::uint64_t> out) {
    dlt_user_log_write_uint64_formatted(log, out.value, out.format);
}

template <typename T>
void send_log(DltContext *context, DltLogLevelType level, T out) {
    DltContextData log_local;
    DltReturnValue dlt_local;
    dlt_local = dlt_user_log_write_start(context, &log_local, level);
    if (dlt_local == DLT_RETURN_TRUE) {
        send_log_common(&log_local, out);
        dlt_user_log_write_finish(&log_local);
    }
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    ara::log::Logger &main_ctx = ara::log::CreateLogger("CHNG", "ConsoleEquivalence_CT", ara::log::LogLevel::kInfo);

    dlt_register_app("DFID", getenv("LOGTRACEPROCESSDESC"));
    dlt_enable_local_print();
    dlt_register_context(&g_ctx_print, "TPRI", "Print messages with libdlt");

    send_log<bool>(&g_ctx_print, DLT_LOG_WARN, true);
    main_ctx.LogWarn() << true;

    send_log<bool>(&g_ctx_print, DLT_LOG_WARN, false);
    main_ctx.LogWarn() << false;

    std::vector<bool> bool_array = {false, true, false, false};
    send_log<std::vector<bool>>(&g_ctx_print, DLT_LOG_WARN, bool_array);
    main_ctx.LogWarn() << false << true << false << false;

    send_log<std::uint8_t>(&g_ctx_print, DLT_LOG_WARN, 39);
    main_ctx.LogWarn() << static_cast<std::uint8_t>(39);

    send_log<std::uint16_t>(&g_ctx_print, DLT_LOG_WARN, 1439);
    main_ctx.LogWarn() << static_cast<std::uint16_t>(1439);

    send_log<std::uint32_t>(&g_ctx_print, DLT_LOG_WARN, 71439);
    main_ctx.LogWarn() << static_cast<std::uint32_t>(71439);

    send_log<std::uint64_t>(&g_ctx_print, DLT_LOG_WARN, 471439);
    main_ctx.LogWarn() << static_cast<std::uint64_t>(471439);

    send_log<std::int8_t>(&g_ctx_print, DLT_LOG_WARN, -39);
    main_ctx.LogWarn() << static_cast<std::int8_t>(-39);

    send_log<std::int16_t>(&g_ctx_print, DLT_LOG_WARN, -1439);
    main_ctx.LogWarn() << static_cast<std::int16_t>(-1439);

    send_log<std::int32_t>(&g_ctx_print, DLT_LOG_WARN, -71439);
    main_ctx.LogWarn() << -71439;  // warning happens, when static_cast is used for std::int32_t.

    send_log<std::int64_t>(&g_ctx_print, DLT_LOG_WARN, -471439);
    main_ctx.LogWarn() << static_cast<std::int64_t>(-471439);

    send_log<float>(&g_ctx_print, DLT_LOG_WARN, 12.34f);
    main_ctx.LogWarn() << 12.34f;  // warning happens, when static_cast is used for float.

    send_log<double>(&g_ctx_print, DLT_LOG_WARN, -56.78);
    main_ctx.LogWarn() << -56.78;  // warning happens, when static_cast is used for double.

    send_log<std::string>(&g_ctx_print, DLT_LOG_WARN,
                          std::string("\u00b8\u03d5\u213FHello World UTF8\u213f\u03d5\u00b8"));
    main_ctx.LogWarn() << "\u00b8\u03d5\u213FHello World UTF8\u213f\u03d5\u00b8";

    std::vector<std::uint8_t> uint8_array = {0x12, 0x23, 0x45, 0x56, 0x78, 0x90};
    send_log<std::vector<std::uint8_t>>(&g_ctx_print, DLT_LOG_WARN, uint8_array);
    main_ctx.LogWarn() << 0x12 << 0x23 << 0x45 << 0x56 << 0x78 << 0x90;

    FormattedUint<std::uint8_t> uint8hex = {39, DLT_FORMAT_HEX8};
    send_log<FormattedUint<std::uint8_t>>(&g_ctx_print, DLT_LOG_WARN, uint8hex);
    main_ctx.LogWarn() << HexFormat(static_cast<std::uint8_t>(39));

    FormattedUint<std::uint16_t> uint16hex = {1439, DLT_FORMAT_HEX16};
    send_log<FormattedUint<std::uint16_t>>(&g_ctx_print, DLT_LOG_WARN, uint16hex);
    main_ctx.LogWarn() << HexFormat(static_cast<std::uint16_t>(1439));

    FormattedUint<std::uint32_t> uint32hex = {71439, DLT_FORMAT_HEX32};
    send_log<FormattedUint<std::uint32_t>>(&g_ctx_print, DLT_LOG_WARN, uint32hex);
    main_ctx.LogWarn() << HexFormat(static_cast<std::uint32_t>(71439));

    FormattedUint<std::uint64_t> uint64hex = {471439, DLT_FORMAT_HEX32};
    send_log<FormattedUint<std::uint64_t>>(&g_ctx_print, DLT_LOG_WARN, uint64hex);
    main_ctx.LogWarn() << HexFormat(static_cast<std::uint64_t>(471439));

    FormattedUint<std::uint8_t> uint8bin = {39, DLT_FORMAT_BIN8};
    send_log<FormattedUint<std::uint8_t>>(&g_ctx_print, DLT_LOG_WARN, uint8bin);
    main_ctx.LogWarn() << BinFormat(static_cast<std::uint8_t>(39));

    FormattedUint<std::uint16_t> uint16bin = {1439, DLT_FORMAT_BIN16};
    send_log<FormattedUint<std::uint16_t>>(&g_ctx_print, DLT_LOG_WARN, uint16bin);
    main_ctx.LogWarn() << BinFormat(static_cast<std::uint16_t>(1439));

    dlt_disable_local_print();
    fflush(stdout);

    /* We perform the call to Initialize() here, because the DLT library prints the header and payload
     * onto the console as 2 separate chunks. In the case where both ara-log and libDLT are writing to
     * stdout, a message from ara-log could appear in between the header and payload of 1 single DLT
     * message - causing the regex test validation to fail. Hence, we first allow the libDLT to send
     * its messages to stdout and flush, then call Initialize() to spawn the consumer thread and begin
     * the dequeueing of the ara-log ringbuffer. This does not cause the mix-up between the libDLT and
     * ara-log messages and the sporadic test failures are no longer reproducible. (Ref: AZB #19958)
     */
    ara::core::Initialize();

    dlt_unregister_context(&g_ctx_print);

    std::this_thread::sleep_for(std::chrono::milliseconds(10));
    ara::core::Deinitialize();
    return 0;
}
