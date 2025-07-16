// **************************************************************************************************
// COPYRIGHT RESERVED, Robert Bosch GmbH, 2022. All rights reserved.
// The reproduction, distribution and utilization of this document as well as the communication of
// its contents to others without explicit authorization is prohibited. Offenders will be held liable
// for the payment of damages.
// All rights reserved in the event of the grant of a patent, utility model or design.
// **************************************************************************************************

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#include "log_cfg_adaptor.h"

/*
 * In order to success BT, generated bin file should be copied to ECUCFG_ENV_VAR_ROOTFOLDER path before testing BT.
 * ECUCFG_ENV_VAR_ROOTFOLDER is a environment variable to set path for generated bin.
 * If ECUCFG_ENV_VAR_ROOTFOLDER is not set, /tmp path is used.
 */

void get_log_and_trace_instantiation() {
    LogCfgResult ret = log_cfg_load();

    if (LogCfgResult::LOGCFG_RESULT_OK == ret) {
        LogCfgLogAndTraceInstantiation outcfg;
        ret = log_cfg_load_daemon(&outcfg);

        if (LogCfgResult::LOGCFG_RESULT_OK == ret) {
            // Configuration values for the whole daemon
            printf("vrte_offline_storage_cache_size: %d\n", outcfg.vrte_offline_storage_cache_size);
            printf("vrte_offline_log_storage_delimiter: %s\n", outcfg.vrte_offline_log_storage_delimiter);
            printf("vrte_offline_log_storage_timestamp: %d\n", outcfg.vrte_offline_log_storage_timestamp);
            printf("ecu_id: %s\n", outcfg.ecu_id);
            printf("num_log_sinks: %u\n", outcfg.num_log_sinks);

            if (outcfg.num_log_sinks > 0U) {
                // Values for specific Sinks
                LogCfgLogSink *sink;

                for (uint32_t i = 0U; i < outcfg.num_log_sinks; i++) {
                    sink = &outcfg.log_sinks[i];
                    printf("sinks[%d]->vrte_specific_size: %d\n", i, sink->vrte_specific_size);
                    printf("sinks[%d]->vrte_max_no_files: %d\n", i, sink->vrte_max_no_files);
                    printf("sinks[%d]->vrte_sync_behavior: %d\n", i, sink->vrte_sync_behavior);
                    printf("sinks[%d]->vrte_max_file_size: %d\n", i, sink->vrte_max_file_size);
                    printf("sinks[%d]->vrte_overwrite_strategy: %s\n", i, sink->vrte_overwrite_strategy);
                    printf("sinks[%d]->dls_default_log_threshold: %d\n", i,
                           static_cast<int>(sink->dls_default_log_threshold));
                    printf("sinks[%d]->dls_non_verbose_mode: %s", i, (sink->dls_non_verbose_mode ? "true" : "false"));
                    printf("sinks[%d]->log_category: %d\n", i, sink->log_category);
                    printf("sinks[%d]->dls_path: %s\n", i, sink->dls_path);
                    printf("sinks[%d]->dls_context_id: %s\n", i, sink->dls_context_id);
                    printf("sinks[%d]->dls_context_description: %s\n", i, sink->dls_context_description);
                    printf("sinks[%d]->dls_application_id: %s\n", i, sink->dls_application_id);
                    printf("sinks[%d]->dls_application_description: %s\n", i, sink->dls_application_description);
                }
            }

            log_cfg_unload_daemon(&outcfg);
        } else if (LogCfgResult::LOGCFG_RESULT_ERR_PARAM == ret) {
            printf("ERROR in log_cfg_load_daemon(): An invalid parameter was passed to a method\n");
        } else if (LogCfgResult::LOGCFG_RESULT_ERR_LOAD == ret) {
            printf("ERROR in log_cfg_load_daemon(): Loading the configuration failed with error\n");
        } else {
            printf("ERROR: Unexpected return value\n");
        }
    } else if (LogCfgResult::LOGCFG_RESULT_ERR_INIT == ret) {
        printf("ERROR in log_cfg_load(): No SW Cluster found or Getting the list of SW Clusters failed with error\n");
    } else if (LogCfgResult::LOGCFG_RESULT_ERR_LOAD == ret) {
        printf("ERROR in log_cfg_load(): Loading the configuration failed with error\n");
    } else {
        printf("ERROR: Unexpected return value\n");
    }
}
