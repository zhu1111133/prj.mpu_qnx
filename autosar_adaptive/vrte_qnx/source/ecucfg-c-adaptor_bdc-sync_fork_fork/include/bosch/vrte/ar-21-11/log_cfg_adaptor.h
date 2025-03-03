//========================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------
// [2022-2023] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//========================================================================================

#ifndef LOG_CFG_ADAPTOR_H_
#define LOG_CFG_ADAPTOR_H_

// Do NOT modify this to <cstdint> since this header will be used in a C-module
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// !!! Sync and Mode definitions below are mirrored in ecucfgdsl. PLEASE don't change !!!
/* Offline Logstorage sync strategies */
#define LOGCFG_LOGSTORAGE_SYNC_ON_ERROR -1                   /* error case */
#define LOGCFG_LOGSTORAGE_SYNC_UNSET 0                       /* strategy not set */
#define LOGCFG_LOGSTORAGE_SYNC_ON_MSG 1                      /* default, on message sync */
#define LOGCFG_LOGSTORAGE_SYNC_ON_DAEMON_EXIT (1 << 1)       /* sync on daemon exit */
#define LOGCFG_LOGSTORAGE_SYNC_ON_DEMAND (1 << 2)            /* sync on demand */
#define LOGCFG_LOGSTORAGE_SYNC_ON_DEVICE_DISCONNECT (1 << 3) /* sync on device disconnect*/
#define LOGCFG_LOGSTORAGE_SYNC_ON_SPECIFIC_SIZE (1 << 4)     /* sync on after specific size */
#define LOGCFG_LOGSTORAGE_SYNC_ON_FILE_SIZE (1 << 5)         /* sync on file size reached */

/* Supported DLT log output destinations */
#define LOGCFG_LOG_MODE_CONSOLE (1 << 0)
#define LOGCFG_LOG_MODE_FILE (1 << 1)
#define LOGCFG_LOG_MODE_DLT (1 << 2)
#define LOGCFG_LOG_MODE_REMOTE (1 << 3)

/**
 * @brief log level values
 * @note  !!! These values are also used in DLT - please adapt in case of any changes !!!
 */
// clang-format off
// RULECHECKER_comment(2, 1, check_unscoped_enum, "This enum needs to be used in a C-language module, which does not support scoped enums.", true)
// clang-format on
enum LogCfgLogLevel {
    LOGCFG_LOG_DEFAULT = -1,   /**@ Default log level */
    LOGCFG_LOG_OFF = 0x00,     /**@ Log level off */
    LOGCFG_LOG_FATAL = 0x01,   /**@ fatal system error */
    LOGCFG_LOG_ERROR = 0x02,   /**@ error with impact to correct functionality */
    LOGCFG_LOG_WARN = 0x03,    /**@ warning, correct behaviour could not be ensured */
    LOGCFG_LOG_INFO = 0x04,    /**@ informational */
    LOGCFG_LOG_DEBUG = 0x05,   /**@ debug  */
    LOGCFG_LOG_VERBOSE = 0x06, /**@ highest grade of information */
    LOGCFG_LOG_MAX             /**@ maximum value, used for range check */
};

/**
 * @brief API result values
 * @note  !!! These values are also used in DLT - please adapt in case of any changes !!!
 */
// clang-format off
// RULECHECKER_comment(2, 1, check_unscoped_enum, "This enum needs to be used in a C-language module, which does not support scoped enums.", true)
// clang-format on
enum LogCfgResult {
    LOGCFG_RESULT_OK,           /**@ Method completed successfully */
    LOGCFG_RESULT_ERR_PARAM,    /**@ An invalid parameter was passed to a method */
    LOGCFG_RESULT_ERR_DEFAULTS, /**@ Config could not be loaded, defaults are being returned */
    LOGCFG_RESULT_ERR_INIT,     /**@ Config initialization with flatcfg ran into an error */
    LOGCFG_RESULT_ERR_LOAD      /**@ Config load with flatcfg ran into an error */
};

/**
 * @brief LogCfgLogSink structure
 */
// clang-format off
// RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "WI 45913 - This struct is POD, which doesn't have a user-declared constructor. The rule doesn't apply.", false)
// clang-format on
struct LogCfgLogSink {
    int32_t vrte_specific_size;
    int32_t vrte_max_no_files;
    int32_t vrte_sync_behavior; /* see DLTCFG_LOGSTORAGE_SYNC_* defines */
    int32_t vrte_max_file_size;
    const char* vrte_overwrite_strategy;

    enum LogCfgLogLevel dls_default_log_threshold;
    bool dls_non_verbose_mode;
    const char* dls_path;  // uri string
    const char* dls_context_id;
    const char* dls_context_description;
    const char* dls_application_id;
    const char* dls_application_description;
    int32_t log_category;
};

/**
 * @brief DltCfgLogAndTraceInstantiation structure
 */
// clang-format off
// RULECHECKER_comment(2, 1, check_incomplete_data_member_construction, "WI 45913 - This struct is POD, which doesn't have a user-declared constructor. The rule doesn't apply.", false)
// clang-format on
struct LogCfgLogAndTraceInstantiation {
    int32_t vrte_offline_storage_cache_size;
    const char* vrte_offline_log_storage_delimiter;
    int32_t vrte_offline_log_storage_timestamp;
    const char* ecu_id;
    uint32_t num_log_sinks;
    struct LogCfgLogSink* log_sinks;
};

/**
 * @brief Obtains a shared pointer to the flatcfg binary file, denoting the entry point of
 *        process specific log and trace configuration values.
 *
 * @param none
 *
 * @return LogCfgResult value
 */
enum LogCfgResult log_cfg_load();

/**
 * @brief Obtains a set of log and trace configuration values (daemon use case)
 *        Please call log_cfg_unload_daemon() when you are done using configuration values.
 *
 * @param daemonCfg - config struct to be filled
 *
 * @return LogCfgResult value
 */
enum LogCfgResult log_cfg_load_daemon(struct LogCfgLogAndTraceInstantiation* daemonCfg);

/**
 * @brief Free a set of log and trace configuration values (daemon use case)
 *
 * @param daemonCfg - config struct to be freed
 *
 */
void log_cfg_unload_daemon(struct LogCfgLogAndTraceInstantiation* daemonCfg);

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif  // LOG_CFG_ADAPTOR_H_
