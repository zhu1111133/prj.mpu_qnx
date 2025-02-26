//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2020 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#ifndef DLTMOCK_H
#define DLTMOCK_H

#include <dlt/dlt.h>
#include <dlt/dlt_version.h>
#include <gmock/gmock.h>

namespace ara {
namespace log {

class DltMock;

class DltMockWrapper {
   public:
    DltMockWrapper();
    virtual ~DltMockWrapper();

    DltMock& get();

   private:
};

class DltMock {
   public:
    DltMock();
    virtual ~DltMock();

    MOCK_METHOD2(dlt_check_library_version,
                 DltReturnValue(const char* user_major_version, const char* user_minor_version));

    MOCK_METHOD2(dlt_register_app, DltReturnValue(const char* appid, const char* description));
    MOCK_METHOD0(dlt_unregister_app, DltReturnValue());

    MOCK_METHOD0(dlt_enable_local_print, DltReturnValue());

    MOCK_METHOD5(dlt_register_context_ll_ts, DltReturnValue(DltContext* handle, const char* contextid,
                                                            const char* description, int loglevel, int tracestatus));
    MOCK_METHOD1(dlt_unregister_context, DltReturnValue(DltContext* handle));

    MOCK_METHOD2(dlt_set_application_ll_ts_limit,
                 DltReturnValue(DltLogLevelType loglevel, DltTraceStatusType tracestatus));

    MOCK_METHOD3(dlt_register_injection_callback,
                 DltReturnValue(DltContext* handle, std::uint32_t service_id,
                                int (*dlt_injection_callback)(std::uint32_t service_id, void* data, std::uint32_t length)));

    MOCK_METHOD1(dlt_user_free_unused_buffer, void(DltContextData* log));

    MOCK_METHOD3(dlt_user_log_write_start,
                 DltReturnValue(DltContext* handle, DltContextData* log, DltLogLevelType loglevel));

    MOCK_METHOD1(dlt_user_log_write_finish, DltReturnValue(DltContextData* log));

    MOCK_METHOD2(dlt_user_log_write_bool, DltReturnValue(DltContextData* log, std::uint8_t data));

    MOCK_METHOD2(dlt_user_log_write_uint8, DltReturnValue(DltContextData* log, std::uint8_t data));
    MOCK_METHOD2(dlt_user_log_write_uint16, DltReturnValue(DltContextData* log, std::uint16_t data));
    MOCK_METHOD2(dlt_user_log_write_uint32, DltReturnValue(DltContextData* log, std::uint32_t data));
    MOCK_METHOD2(dlt_user_log_write_uint64, DltReturnValue(DltContextData* log, std::uint64_t data));

    MOCK_METHOD2(dlt_user_log_write_int8, DltReturnValue(DltContextData* log, std::int8_t data));
    MOCK_METHOD2(dlt_user_log_write_int16, DltReturnValue(DltContextData* log, std::int16_t data));
    MOCK_METHOD2(dlt_user_log_write_int32, DltReturnValue(DltContextData* log, std::int32_t data));
    MOCK_METHOD2(dlt_user_log_write_int64, DltReturnValue(DltContextData* log, std::int64_t data));

    MOCK_METHOD2(dlt_user_log_write_float32, DltReturnValue(DltContextData* log, float32_t data));
    MOCK_METHOD2(dlt_user_log_write_float64, DltReturnValue(DltContextData* log, double data));

    MOCK_METHOD2(dlt_user_log_write_utf8_string, DltReturnValue(DltContextData* log, const char* text));
    MOCK_METHOD4(dlt_user_log_write_raw_formatted,
                 DltReturnValue(DltContextData* log, void* data, std::uint16_t length, DltFormatType type));

    MOCK_METHOD3(dlt_user_log_write_uint8_formatted,
                 DltReturnValue(DltContextData* log, std::uint8_t data, DltFormatType type));
    MOCK_METHOD3(dlt_user_log_write_uint16_formatted,
                 DltReturnValue(DltContextData* log, std::uint16_t data, DltFormatType type));
    MOCK_METHOD3(dlt_user_log_write_uint32_formatted,
                 DltReturnValue(DltContextData* log, std::uint32_t data, DltFormatType type));
    MOCK_METHOD3(dlt_user_log_write_uint64_formatted,
                 DltReturnValue(DltContextData* log, std::uint64_t data, DltFormatType type));

    MOCK_METHOD0(dlt_get_log_state, int());
    MOCK_METHOD1(dlt_init_file, DltReturnValue(const char* name));
    MOCK_METHOD1(dlt_set_filesize_max, DltReturnValue(std::uint32_t));
};

}  // namespace log
}  // namespace ara

#endif  // DLTMOCK_H
