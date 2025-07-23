//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "dltmock.h"

namespace {
ara::log::DltMock* g_mock_dlt = nullptr;
}

namespace ara {
namespace log {

DltMockWrapper::DltMockWrapper() {
    g_mock_dlt = new ara::log::DltMock();
}

DltMockWrapper::~DltMockWrapper() {
    ::testing::Mock::VerifyAndClearExpectations(g_mock_dlt);
    delete g_mock_dlt;
    g_mock_dlt = nullptr;
}

DltMock& DltMockWrapper::get() {
    return *g_mock_dlt;
}

DltMock::DltMock() {
}
DltMock::~DltMock() {
}
}  // namespace log
}  // namespace ara

DltReturnValue dlt_check_library_version(const char* user_major_version, const char* user_minor_version) {
    return g_mock_dlt->dlt_check_library_version(user_major_version, user_minor_version);
}

DltReturnValue dlt_register_app(const char* appid, const char* description) {
    return g_mock_dlt->dlt_register_app(appid, description);
}

DltReturnValue dlt_unregister_app() {
    return g_mock_dlt->dlt_unregister_app();
}

DltReturnValue dlt_enable_local_print() {
    return g_mock_dlt->dlt_enable_local_print();
}

DltReturnValue dlt_register_context_ll_ts(DltContext* handle, const char* contextid, const char* description,
                                          int loglevel, int tracestatus) {
    if (contextid[0] != 0) {
        handle->contextID[0] = contextid[0];
    } else {
        return DLT_RETURN_WRONG_PARAMETER;
    }
    if (contextid[1] != 0) {
        handle->contextID[1] = contextid[1];
    } else {
        handle->contextID[1] = 0;
    }
    if (contextid[2] != 0) {
        handle->contextID[2] = contextid[2];
    } else {
        handle->contextID[2] = 0;
    }
    if (contextid[3] != 0) {
        handle->contextID[3] = contextid[3];
    } else {
        handle->contextID[3] = 0;
    }

    handle->log_level_ptr = new std::int8_t(static_cast<DltLogLevelType>(loglevel));
    return g_mock_dlt->dlt_register_context_ll_ts(handle, contextid, description, loglevel, tracestatus);
}

DltReturnValue dlt_unregister_context(DltContext* handle) {
    delete handle->log_level_ptr;
    handle->log_level_ptr = nullptr;
    return g_mock_dlt->dlt_unregister_context(handle);
}

DltReturnValue dlt_set_application_ll_ts_limit(DltLogLevelType loglevel, DltTraceStatusType tracestatus) {
    return g_mock_dlt->dlt_set_application_ll_ts_limit(loglevel, tracestatus);
}

DltReturnValue dlt_register_injection_callback(DltContext* handle, std::uint32_t service_id,
                                               int (*dlt_injection_callback)(std::uint32_t service_id, void* data,
                                                                             std::uint32_t length)) {
    return g_mock_dlt->dlt_register_injection_callback(handle, service_id, dlt_injection_callback);
}

void dlt_user_free_unused_buffer(DltContextData* log) {
    return g_mock_dlt->dlt_user_free_unused_buffer(log);
}

DltReturnValue dlt_user_log_write_start(DltContext* handle, DltContextData* log, DltLogLevelType loglevel) {
    return g_mock_dlt->dlt_user_log_write_start(handle, log, loglevel);
}

DltReturnValue dlt_user_log_write_finish(DltContextData* log) {
    log->size = 0;  // reset buffer size
    return g_mock_dlt->dlt_user_log_write_finish(log);
}

DltReturnValue dlt_user_log_write_bool(DltContextData* log, std::uint8_t data) {
    ++log->size;  // fake some size >0
    return g_mock_dlt->dlt_user_log_write_bool(log, data);
}

DltReturnValue dlt_user_log_write_uint8(DltContextData* log, std::uint8_t data) {
    ++log->size;  // fake some size >0
    return g_mock_dlt->dlt_user_log_write_uint8(log, data);
}

DltReturnValue dlt_user_log_write_uint16(DltContextData* log, std::uint16_t data) {
    ++log->size;  // fake some size >0
    return g_mock_dlt->dlt_user_log_write_uint16(log, data);
}

DltReturnValue dlt_user_log_write_uint32(DltContextData* log, std::uint32_t data) {
    ++log->size;  // fake some size >0
    return g_mock_dlt->dlt_user_log_write_uint32(log, data);
}

DltReturnValue dlt_user_log_write_uint64(DltContextData* log, std::uint64_t data) {
    ++log->size;  // fake some size >0
    return g_mock_dlt->dlt_user_log_write_uint64(log, data);
}

DltReturnValue dlt_user_log_write_int8(DltContextData* log, std::int8_t data) {
    ++log->size;  // fake some size >0
    return g_mock_dlt->dlt_user_log_write_int8(log, data);
}

DltReturnValue dlt_user_log_write_int16(DltContextData* log, std::int16_t data) {
    ++log->size;  // fake some size >0
    return g_mock_dlt->dlt_user_log_write_int16(log, data);
}

DltReturnValue dlt_user_log_write_int32(DltContextData* log, std::int32_t data) {
    ++log->size;  // fake some size >0
    return g_mock_dlt->dlt_user_log_write_int32(log, data);
}

DltReturnValue dlt_user_log_write_int64(DltContextData* log, std::int64_t data) {
    ++log->size;  // fake some size >0
    return g_mock_dlt->dlt_user_log_write_int64(log, data);
}

DltReturnValue dlt_user_log_write_float32(DltContextData* log, float32_t data) {
    ++log->size;  // fake some size >0
    return g_mock_dlt->dlt_user_log_write_float32(log, data);
}

DltReturnValue dlt_user_log_write_float64(DltContextData* log, double data) {
    ++log->size;  // fake some size >0
    return g_mock_dlt->dlt_user_log_write_float64(log, data);
}

DltReturnValue dlt_user_log_write_utf8_string(DltContextData* log, const char* text) {
    ++log->size;  // fake some size >0
    return g_mock_dlt->dlt_user_log_write_utf8_string(log, text);
}

DltReturnValue dlt_user_log_write_raw_formatted(DltContextData* log, void* data, std::uint16_t length, DltFormatType type) {
    ++log->size;  // fake some size >0
    return g_mock_dlt->dlt_user_log_write_raw_formatted(log, data, length, type);
}

DltReturnValue dlt_user_log_write_uint8_formatted(DltContextData* log, std::uint8_t data, DltFormatType type) {
    ++log->size;  // fake some size >0
    return g_mock_dlt->dlt_user_log_write_uint8_formatted(log, data, type);
}

DltReturnValue dlt_user_log_write_uint16_formatted(DltContextData* log, std::uint16_t data, DltFormatType type) {
    ++log->size;  // fake some size >0
    return g_mock_dlt->dlt_user_log_write_uint16_formatted(log, data, type);
}

DltReturnValue dlt_user_log_write_uint32_formatted(DltContextData* log, std::uint32_t data, DltFormatType type) {
    ++log->size;  // fake some size >0
    return g_mock_dlt->dlt_user_log_write_uint32_formatted(log, data, type);
}

DltReturnValue dlt_user_log_write_uint64_formatted(DltContextData* log, std::uint64_t data, DltFormatType type) {
    ++log->size;  // fake some size >0
    return g_mock_dlt->dlt_user_log_write_uint64_formatted(log, data, type);
}

int dlt_get_log_state() {
    return g_mock_dlt->dlt_get_log_state();
}
