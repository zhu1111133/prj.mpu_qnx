//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=============================================================================
//
/// @file     dlt_daemon_flatcfg.c
/// @brief    dlt-daemon flatcfg configuration
//=============================================================================

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bosch/vrte/log_cfg_adaptor.h"
#include "dlt-daemon.h"
#include "dlt_daemon_offline_logstorage.h"

static int load_default_values(struct LogCfgLogAndTraceInstantiation *flatcfg_lti) {
    char *delimiter = "_";
    char *ecuid = "ECU1";
    size_t delimiter_length = 1;
    size_t ecuid_length = 4;
    flatcfg_lti->vrte_offline_storage_cache_size = 30000;
    flatcfg_lti->vrte_offline_log_storage_timestamp = 0;
    flatcfg_lti->num_log_sinks = 0;
    flatcfg_lti->log_sinks = NULL;

    flatcfg_lti->vrte_offline_log_storage_delimiter = (char *)calloc(delimiter_length + 1, sizeof(char));
    if (flatcfg_lti->vrte_offline_log_storage_delimiter == NULL) {
        fprintf(stderr, "WARN: Memory not allocated for vrte_offline_log_storage_delimiter\n");
        return -1;
    }
    strncpy(flatcfg_lti->vrte_offline_log_storage_delimiter, delimiter, delimiter_length + 1);

    flatcfg_lti->ecu_id = (char *)calloc(ecuid_length + 1, sizeof(char));
    if (flatcfg_lti->ecu_id == NULL) {
        fprintf(stderr, "WARN: Memory not allocated for ecu_id\n");
        return -1;
    }
    strncpy(flatcfg_lti->ecu_id, ecuid, ecuid_length + 1);

    return 0;
}

static FILE *open_temp_log_fd(DltDaemonLocal *daemon_local) {
    int mode = daemon_local->flags.loggingMode;
    switch (mode) {
        case 0:  // stdout
            return stdout;
        case 2:  // file
            return fopen(daemon_local->flags.loggingFilename, "a+");
        case 3:  // stderr
            return stderr;
        case 1:  // syslog - not supported
        default:
            fprintf(stderr, "warn: early logging not supported for mode=%d\n", mode);
            return fopen("/dev/null", "a");
    }
}

static void close_temp_log_fd(DltDaemonLocal *daemon_local, FILE *f) {
    int mode = daemon_local->flags.loggingMode;
    switch (mode) {
        case 0:  // stdout
            return;
        case 2:  // file
            fclose(f);
            return;
        case 3:  // stderr
            return;
        case 1:  // syslog - not supported
        default:
            fclose(f);
            return;
    }
}

static void print_log_sink(FILE *f, int num, struct LogCfgLogSink *ls) {
    fprintf(f, "FLAT-CFG: \tls[%d].vrte_specific_size=%d\n", num, ls->vrte_specific_size);
    fprintf(f, "FLAT-CFG: \tls[%d].vrte_max_no_files=%d\n", num, ls->vrte_max_no_files);
    fprintf(f, "FLAT-CFG: \tls[%d].vrte_sync_behavior=%d\n", num, ls->vrte_sync_behavior);
    fprintf(f, "FLAT-CFG: \tls[%d].vrte_max_file_size=%d\n", num, ls->vrte_max_file_size);
    fprintf(f, "FLAT-CFG: \tls[%d].vrte_overwrite_strategy=%s\n", num, ls->vrte_overwrite_strategy);
    fprintf(f, "FLAT-CFG: \tls[%d].dls_default_log_threshold=%d\n", num, ls->dls_default_log_threshold);
    fprintf(f, "FLAT-CFG: \tls[%d].dls_non_verbose_mode=%d\n", num, ls->dls_non_verbose_mode);
    fprintf(f, "FLAT-CFG: \tls[%d].dls_path=%s\n", num, ls->dls_path);
    fprintf(f, "FLAT-CFG: \tls[%d].dls_context_id=%s\n", num, ls->dls_context_id);
    fprintf(f, "FLAT-CFG: \tls[%d].dls_context_description=%s\n", num, ls->dls_context_description);
    fprintf(f, "FLAT-CFG: \tls[%d].dls_application_id=%s\n", num, ls->dls_application_id);
    fprintf(f, "FLAT-CFG: \tls[%d].dls_application_description=%s\n", num, ls->dls_application_description);
    fprintf(f, "FLAT-CFG: \tls[%d].log_category=%d\n", num, ls->log_category);
}

static void print_log_instantiation(FILE *f, struct LogCfgLogAndTraceInstantiation *lti) {
    fprintf(f, "FLAT-CFG: lti->vrte_offline_storage_cache_size=%d\n", lti->vrte_offline_storage_cache_size);
    fprintf(f, "FLAT-CFG: lti->vrte_offline_log_storage_delimiter=%s\n", lti->vrte_offline_log_storage_delimiter);
    fprintf(f, "FLAT-CFG: lti->vrte_offline_log_storage_timestamp=%d\n", lti->vrte_offline_log_storage_timestamp);
    fprintf(f, "FLAT-CFG: lti->ecu_id=%s\n", lti->ecu_id);
    fprintf(f, "FLAT-CFG: lti->num_log_sinks=%d\n", lti->num_log_sinks);

    for (int i = 0; i < lti->num_log_sinks; i++) {
        fprintf(f, "FLAT-CFG: lti->log_sinks:\n");

        print_log_sink(f, i, &lti->log_sinks[i]);
    }
}

int option_flatcfg(DltDaemonLocal *daemon_local) {
    enum LogCfgResult flatcfg_rt;
    int default_config_rt = -1;

    flatcfg_rt = log_cfg_load();
    if (flatcfg_rt != LOGCFG_RESULT_OK) {
        fprintf(stderr, "WARN: log_cfg_load() failed: ");
        switch (flatcfg_rt) {  // log_cfg_load only returns 2 types of error messages:
                              // LOGCFG_RESULT_ERR_INIT and LOGCFG_RESULT_ERR_LOAD
            case LOGCFG_RESULT_ERR_INIT:
                fprintf(stderr, "Config initialization with flatcfg ran into an error\n");
                break;
            case LOGCFG_RESULT_ERR_LOAD:
                fprintf(stderr, "Config load with flatcfg ran into an error\n");
                break;
            default:
                fprintf(stderr, "this error message should never happen!!!\n");
                break;
        }
        return -5;
    }

    /* valid from dlt_cfg_get_log_and_trace_instantiation to dlt_cfg_close */
    struct LogCfgLogAndTraceInstantiation flatcfg_lti;

    memset(&flatcfg_lti, 0, sizeof(flatcfg_lti));
    flatcfg_rt = log_cfg_load_daemon(&flatcfg_lti);
    if (flatcfg_rt != LOGCFG_RESULT_OK) {
        fprintf(stderr, "WARN: log_cfg_load_daemon() failed: ");
        switch (flatcfg_rt) {
            case LOGCFG_RESULT_ERR_INIT:
                fprintf(stderr,
                        "Config initialization with flatcfg ran into an error. "
                        "Loading default configuration for rb-dltd...\n");
                break;
            case LOGCFG_RESULT_ERR_LOAD:
                fprintf(stderr,
                        "Config load with flatcfg ran into an error. Loading "
                        "default configuration for rb-dltd...\n");
                break;
            default:
                fprintf(stderr, "this error message should never happen!!!\n");
                break;
        }
        default_config_rt = load_default_values(&flatcfg_lti);
        if (default_config_rt != 0) {
            fprintf(stderr, "ERROR: Loading default configuration for rb-dltd is failed.\n");
            return -5;
        }
    }

    /* only log if internal level >= Info */
    if (daemon_local->flags.loggingLevel >= 6) {
        FILE *early_log = open_temp_log_fd(daemon_local);
        if (early_log == NULL) {
            fprintf(stderr, "WARN: Could not initialize DLT-Daemon internal early logging!\n");
        } else {
            print_log_instantiation(early_log, &flatcfg_lti);
            close_temp_log_fd(daemon_local, early_log);
        }
    }

    /* push the config values of interest to daemon_local structure */
    daemon_local->flags.offlineLogstorageDelimiter = flatcfg_lti.vrte_offline_log_storage_delimiter[0];
    daemon_local->flags.offlineTraceFilenameTimestampBased = flatcfg_lti.vrte_offline_log_storage_timestamp ? 1 : 0;
    daemon_local->flags.offlineLogstorageCacheSize = (unsigned int)flatcfg_lti.vrte_offline_storage_cache_size;

    dlt_daemon_logstorage_set_logstorage_cache_size(daemon_local->flags.offlineLogstorageCacheSize);

    log_cfg_unload_daemon(&flatcfg_lti);

    return 0;
}
