//==============================================================================
//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

/// @file log_cfg_adaptor_flatcfg.cpp
/// @brief Implementtaion for LogCfgAdaptorFlatcfg class
//==============================================================================

#include "log_cfg_adaptor_flatcfg.h"
#include "log_cfg_adaptor_error.h"

namespace bosch {
namespace vrte {
namespace log {
namespace core {

void LogCfgAdaptorFlatcfg::FreeCStr(const char* c_str) {
    if (c_str != nullptr) {
        delete[] c_str;
    }
}

ara::core::Result<void> LogCfgAdaptorFlatcfg::UnloadDaemonConfig(LogCfgLogAndTraceInstantiation* log_daemon_config) const{
    if (log_daemon_config == nullptr) {
        return ara::core::Result<void>::FromValue();
    }

    if (!is_load_success_ && !is_memory_allocation_success_) {
        DEBUG_LOG("No memory is allocated or config is not loaded");
        return ara::core::Result<void>::FromValue();
    }

    FreeCStr(log_daemon_config->vrte_offline_log_storage_delimiter);
    FreeCStr(log_daemon_config->ecu_id);

    if (log_daemon_config->log_sinks!=nullptr) {
        for (uint32_t i = 0U; i < log_daemon_config->num_log_sinks; i++) {
            FreeCStr(log_daemon_config->log_sinks[i].dls_path);
            FreeCStr(log_daemon_config->log_sinks[i].dls_context_id);
            FreeCStr(log_daemon_config->log_sinks[i].dls_context_description);
            FreeCStr(log_daemon_config->log_sinks[i].dls_application_id);
            FreeCStr(log_daemon_config->log_sinks[i].dls_application_description);
        }
        delete[] log_daemon_config->log_sinks;
    }

    DEBUG_LOG("Memory deallocation is completed successfully");
    return ara::core::Result<void>::FromValue();
}

ara::core::String LogCfgAdaptorFlatcfg::OutputString(const flatbuffers::String* fb_str){
    if (nullptr == fb_str) {
        return ara::core::String("<NULL>");
    } else {
        return ara::core::String(fb_str->c_str());
    }
}

bool LogCfgAdaptorFlatcfg::AssignCharPtr(const ara::core::String& value, const char** pptr) {
    // allocate enough of char space. "+ 1" is for "\0"
    char* ptr = new (std::nothrow) char [value.size() + 1U]();
    if (ptr == nullptr) {
        ERROR_LOG("Could not allocate memory for character string");
        return false;
    }
    *pptr = strncpy(ptr, value.c_str(), value.size());
    return true;
}

bool LogCfgAdaptorFlatcfg::AssignCharPtr(const char** pptr, const char* config_value, const char* default_value) {
    ara::core::String value;
    if ((config_value == nullptr) || (config_value[0] == '\0')) {
        value = default_value;
    } else {
        value = config_value;
    }
    // allocate enough of char space. "+ 1" is for "\0"
    char* ptr = new (std::nothrow) char [value.size() + 1U]();
    if (ptr == nullptr) {
        ERROR_LOG("Could not allocate memory for character string");
        return false;
    }
    *pptr = strncpy(ptr, value.c_str(), value.size());
    return true;
}

uint32_t LogCfgAdaptorFlatcfg::GetTotalLogSinks() {
    uint32_t num_sinks = 0U;
    int cluster_index = 0;
    for (auto current_cluser_config : clusters_config_) {
        if (current_cluser_config == nullptr) {
            ERROR_LOG("Wrong parameters, cluster config flatbuffer is empty");
            std::stringstream ss;
            ss << "Wrong parameters, flatbuffer is empty for SWCluster[" << cluster_index << "]. Skip loading...";
            WARN_LOG(ss.str().c_str());
            continue;
        }

        auto list_dlt_log_sinks = current_cluser_config->dltSinksDaemon();
        if (list_dlt_log_sinks != nullptr) {
            num_sinks += list_dlt_log_sinks->size();
        } else {
            std::stringstream ss;
            ss << "No DaemonSinks are defined for SWCluster[" << cluster_index << "]. Skip loading...";
            WARN_LOG(ss.str().c_str());
        }
        cluster_index++;
    } 

    return num_sinks;
}

template <typename T>
  ara::core::String LogCfgAdaptorFlatcfg::LoadLogContext(const T* logContext, const char** log_context_id, const char** log_context_description){
  ara::core::String result = "Succeeded";
  if (logContext != nullptr) {
        if (AssignCharPtr(OutputString(logContext->id()), log_context_id) == false) {
            result = "id";
            return result;
        }
        if (AssignCharPtr(OutputString(logContext->description()),log_context_description) == false) {
            result = "description";
            return result;
        }
    } else {
        if (AssignCharPtr(OutputString(nullptr), log_context_id) == false) {
            result = "id";
            return result;
        }
        if (AssignCharPtr(OutputString(nullptr), log_context_description) == false) {
            result = "description";
            return result;
        }
    }
    return result;
}

uint32_t LogCfgAdaptorFlatcfg::LoadLogSink(LogCfgLogAndTraceInstantiation* log_daemon_config,
                                          const LOGFlatBuffer::DltSinkDaemon* dlt_log_sink, uint32_t sink_index) {
    std::stringstream ss;
    ss << "Setting configuration for DaemonSink[" << sink_index << "]...";
    DEBUG_LOG(ss.str());
    ss.str(std::string());

    log_daemon_config->log_sinks[sink_index].vrte_specific_size = dlt_log_sink->logStorageSpecificSizeB();
    log_daemon_config->log_sinks[sink_index].vrte_max_no_files = dlt_log_sink->logStorageMaxNoFiles();
    log_daemon_config->log_sinks[sink_index].vrte_sync_behavior = dlt_log_sink->logStorageSyncBehavior();
    log_daemon_config->log_sinks[sink_index].vrte_max_file_size = dlt_log_sink->logStorageMaxFileSizeB();
    log_daemon_config->log_sinks[sink_index].dls_default_log_threshold =
        static_cast<LogCfgLogLevel>(dlt_log_sink->defaultLogLevel());
    log_daemon_config->log_sinks[sink_index].dls_non_verbose_mode = dlt_log_sink->nonVerboseMode();

    const char* default_over_write_strategy = "DISCARD_NEW";
    bool result =
        AssignCharPtr(&(log_daemon_config->log_sinks[sink_index].vrte_overwrite_strategy),
                      LOGFlatBuffer::EnumNameLogStorageOverwriteStrategy(dlt_log_sink->logStorageOverwriteStrategy()),
                      default_over_write_strategy);
    if (!result) {
        ERROR_LOG("Failed to load vrte_overwrite_strategy config value. Skip loading current DaemonSink");
        return sink_index;
    }

    result = AssignCharPtr(OutputString(dlt_log_sink->logStoragePath()),
                           &(log_daemon_config->log_sinks[sink_index].dls_path));
    if (!result) {
        ERROR_LOG("Failed to load dls_path config value. Skip loading current DaemonSink");
        return sink_index;
    }

    auto dltContext = dlt_log_sink->context();
    ara::core::String result_log_context = LoadLogContext(dltContext,&(log_daemon_config->log_sinks[sink_index].dls_context_id),&(log_daemon_config->log_sinks[sink_index].dls_context_description));
    if(strncmp(result_log_context.c_str(),"Succeeded",9U)!=0){
       ss << "Failed to load context " << result_log_context << " config value. Skip loading current DaemonSink";
       ERROR_LOG(ss.str().c_str());
       return sink_index;
    }

    auto appContext = dlt_log_sink->application();
    result_log_context = LoadLogContext(appContext,&(log_daemon_config->log_sinks[sink_index].dls_application_id),&(log_daemon_config->log_sinks[sink_index].dls_application_description)); 
    if(strncmp(result_log_context.c_str(),"Succeeded",9U)!=0) {
       ss << "Failed to load application " << result_log_context << " config value. Skip loading current DaemonSink";
       ERROR_LOG(ss.str().c_str());
       return sink_index;
    }
    
    log_daemon_config->log_sinks[sink_index].log_category = dlt_log_sink->category();

    ss << "Setting configuration for DaemonSink[" << sink_index << "] is completed successfully";
    DEBUG_LOG(ss.str());
    ss.str(std::string());

    sink_index += 1U;

    return sink_index;
}

ara::core::Result<void> LogCfgAdaptorFlatcfg::LoadSWClustersConfig(LogCfgLogAndTraceInstantiation* log_daemon_config) {
    DEBUG_LOG("Setting configuration for SW Clusters...");

    // verify each Cluser Configuration and return total number of logsinks defined
    total_log_sinks = GetTotalLogSinks();

    std::stringstream ss;
    ss << "Total LogSinks defined: " << total_log_sinks;
    DEBUG_LOG(ss.str());
    ss.str(std::string());

    if (total_log_sinks > 0U) {
        log_daemon_config->num_log_sinks = total_log_sinks;
        log_daemon_config->log_sinks = new (std::nothrow) LogCfgLogSink [total_log_sinks]();

        if (log_daemon_config->log_sinks == nullptr) {
            log_daemon_config->num_log_sinks = 0U;
            FreeCStr(log_daemon_config->vrte_offline_log_storage_delimiter);
            FreeCStr(log_daemon_config->ecu_id);
            ERROR_LOG("Could not allocate memory by new for DaemonSinks");
            return ara::core::Result<void>::FromError(log_cfg_adaptor_errc::kMemoryAllocationFailed);
        }

        uint32_t sink_index = 0U;
        int cluster_index = 0;
        for (auto current_cluser_config : clusters_config_) {
            auto list_dlt_log_sinks = current_cluser_config->dltSinksDaemon();
            if (list_dlt_log_sinks != nullptr) {
                std::stringstream ss;
                ss << "Setting configuration for Cluster[" << cluster_index << "]...";
                DEBUG_LOG(ss.str());
                for (auto dlt_log_sink : *list_dlt_log_sinks) {
                    sink_index = LoadLogSink(log_daemon_config, dlt_log_sink, sink_index);
                }

                ss << "Setting configuration for Cluster[" << cluster_index << "] is completed successfully";
                DEBUG_LOG(ss.str());
                ss.str(std::string());

            } else {
                std::stringstream ss;
                ss << "Cluster configuration could not be loaded for Cluster[" << cluster_index << "]";
                WARN_LOG(ss.str().c_str());
            }
            cluster_index++;
        }
        log_daemon_config->num_log_sinks = sink_index;
        is_memory_allocation_success_ = true;
    } else {
        log_daemon_config->num_log_sinks = 0U;
    }

    if (log_daemon_config->num_log_sinks != total_log_sinks) {
        std::stringstream ss;
        ss << "Total DaemonSinks defined: " << total_log_sinks << ". Successfully load "
           << log_daemon_config->num_log_sinks << " DaemonSinks.";
        WARN_LOG(ss.str().c_str());
    }

    DEBUG_LOG("Setting configuration for SW Clusters is completed successfully");
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> LogCfgAdaptorFlatcfg::LoadMachineConfig(LogCfgLogAndTraceInstantiation* log_daemon_config) const{
    DEBUG_LOG("Setting configuration for Machine...");

    if (machine_config_ == nullptr) {
        ERROR_LOG("Wrong parameters, machine config flatbuffer is empty");
        return ara::core::Result<void>::FromError(log_cfg_adaptor_errc::kInvalidParam);
    }

    log_daemon_config->num_log_sinks = 0U;
    auto list_daemon_config = machine_config_->daemonConfig();
    if (list_daemon_config!=nullptr) {
        log_daemon_config->vrte_offline_storage_cache_size = list_daemon_config->Get(0U)->logStorageCacheSizeKB();

        bool result = AssignCharPtr(OutputString(list_daemon_config->Get(0U)->logStorageDelimiter()),
                                    &(log_daemon_config->vrte_offline_log_storage_delimiter));
        if (!result) {
            ERROR_LOG("Failed to load vrte_offline_log_storage_delimiter config value");
            return ara::core::Result<void>::FromError(log_cfg_adaptor_errc::kLoadConfigError);
        }
        log_daemon_config->vrte_offline_log_storage_timestamp = list_daemon_config->Get(0U)->logStorageTimestamp();

        result = AssignCharPtr(OutputString(list_daemon_config->Get(0U)->ecuId()), &(log_daemon_config->ecu_id));
        if (!result) {
            ERROR_LOG("Failed to load ecu_id config value");
            return ara::core::Result<void>::FromError(log_cfg_adaptor_errc::kLoadConfigError);
        }
    } else {
        ERROR_LOG("Machine configuration could not be loaded");
        return ara::core::Result<void>::FromError(log_cfg_adaptor_errc::kLoadConfigError);
    }

    DEBUG_LOG("Setting configuration for Machine is completed successfully");
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> LogCfgAdaptorFlatcfg::LoadDaemonConfig(LogCfgLogAndTraceInstantiation* log_daemon_config) {
    DEBUG_LOG("Setting configuration for Daemon...");

    if ((log_daemon_config == nullptr) || !is_load_success_) {
        ERROR_LOG("Wrong parameters");
        return ara::core::Result<void>::FromError(log_cfg_adaptor_errc::kInvalidParam);
    }

    auto machine_result = LoadMachineConfig(log_daemon_config);
    if (!machine_result.HasValue()) {
        ERROR_LOG("LoadMachineConfig() failed");
        return machine_result;
    }

    auto clusters_result = LoadSWClustersConfig(log_daemon_config);
    if (!clusters_result.HasValue()) {
        ERROR_LOG("LoadSWClustersConfig() failed");
        return clusters_result;
    }

    DEBUG_LOG("Setting configuration for Daemon is completed successfully");
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> LogCfgAdaptorFlatcfg::LoadFlatBufferSWClusters(const size_t index) {
    std::stringstream ss;
    ss << "Loading flatbuffer for cluster[" << index << "] configuration...";
    DEBUG_LOG(ss.str());
    ss.str(std::string());

    if (!flatcfg_cluster_) {
        std::stringstream ss;
        ss << "FlatCfg for SW Cluster is empty for index: " << index;
        ERROR_LOG(ss.str().c_str());
        return ara::core::Result<void>::FromError(log_cfg_adaptor_errc::kInvalidParam);
    }

    // Load the configuration for the selected SWCluster
    clusters_config_result_.push_back(flatcfg_cluster_->load(sw_clusters_[index]));

    // Check that the loading was successful
    if (!clusters_config_result_[index].HasValue()) {
        std::stringstream ss;
        ss << "FlatCfg::load failed, cannot load swcl"
           << "[" << index << "] config. Error: " << clusters_config_result_[index].Error().Message();
        ERROR_LOG(ss.str().c_str());
        return ara::core::Result<void>::FromError(log_cfg_adaptor_errc::kLoadConfigError);
    }

    clusters_config_.push_back(LOGFlatBuffer::GetLOGEcuCfg(clusters_config_result_[index].Value().get()));

    if (clusters_config_[index] == nullptr) {
        std::stringstream ss;
        ss << "LOGFlatBuffer::GetLOGEcuCfg failed, cannot load swcl"
           << "[" << index << "] config";
        ERROR_LOG(ss.str().c_str());
        return ara::core::Result<void>::FromError(log_cfg_adaptor_errc::kLoadConfigError);
    }

    ss << "Flatbuffer for cluster[" << index << "] configuration is loaded successfully";
    DEBUG_LOG(ss.str());
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> LogCfgAdaptorFlatcfg::LoadSWClusters() {
    DEBUG_LOG("Loading clusters configuration...");

    if (!flatcfg_cluster_) {
        ERROR_LOG("FlatCfg Ptr for cluster is empty");
        return ara::core::Result<void>::FromError(log_cfg_adaptor_errc::kInvalidParam);
    }

    // Get the list of SWClusters that are available for the function cluster
    ara::core::Result<ara::core::Vector<ara::core::String>> result_clusters = flatcfg_cluster_->getSwClusterList();

    // Check that the operation was successful
    if (!result_clusters.HasValue()) {
        std::stringstream ss;
        ss << "FlatCfg::getSwClusterList failed, cannot load clusters config. Error: "
           << result_clusters.Error().Message();
        ERROR_LOG(ss.str().c_str());
        return ara::core::Result<void>::FromError(log_cfg_adaptor_errc::kInitializationError);
    }

    // Check that there is at least one SWCluster available
    if (result_clusters.Value().empty()) {
        ERROR_LOG("No SW Cluster found");
        return ara::core::Result<void>::FromError(log_cfg_adaptor_errc::kInitializationError);
    }

    sw_clusters_ = result_clusters.Value();
    std::size_t length_clusters = sw_clusters_.size();

    std::stringstream ss;
    ss << "Software clusters list is loaded successfully, Size: " << length_clusters;
    DEBUG_LOG(ss.str());
    ss.str(std::string());

    ara::core::Result<void> clusters_config_result;
    for (size_t index = 0U; index < length_clusters; index++) {
        clusters_config_result = LoadFlatBufferSWClusters(index);
        if (!clusters_config_result.HasValue()) {
            std::stringstream ss;
            ss << "LoadFlatBufferSWClusters() failed for swcl:" << index
               << ", Error: " << clusters_config_result.Error().Message()
               << ". Continuing with loading other clusters...";
            ERROR_LOG(ss.str().c_str());
        }
    }

    if (clusters_config_.empty()) {
        return ara::core::Result<void>::FromError(log_cfg_adaptor_errc::kLoadConfigError);
    }

    DEBUG_LOG("Loading clusters configuration is completed successfully");
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> LogCfgAdaptorFlatcfg::LoadFlatBufferMachine() {
    DEBUG_LOG("Loading flatbuffer for machine configuration...");

    if (!flatcfg_machine_) {
        ERROR_LOG("FlatCfg for machine is empty");
        return ara::core::Result<void>::FromError(log_cfg_adaptor_errc::kInvalidParam);
    }

    ara::core::String machine_to_load = machines_[0U];

    // Load the configuration for the first defined Machine
    machine_config_result_ = flatcfg_machine_->load(machine_to_load);

    // Check that the loading was successful
    if (!machine_config_result_.HasValue()) {
        std::stringstream ss;
        ss << "FlatCfg::load failed, cannot load machine config. Error: " << machine_config_result_.Error().Message();
        ERROR_LOG(ss.str().c_str());
        return ara::core::Result<void>::FromError(log_cfg_adaptor_errc::kLoadConfigError);
    }

    machine_config_ = DLTDFlatBuffer::GetDLTDEcuCfg(machine_config_result_.Value().get());

    if (machine_config_ == nullptr) {
        ERROR_LOG("DLTDFlatBuffer::GetDLTDEcuCfg failed, cannot load machine config");
        return ara::core::Result<void>::FromError(log_cfg_adaptor_errc::kLoadConfigError);
    }

    DEBUG_LOG("Flatbuffer for machine configuration is loaded successfully");
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> LogCfgAdaptorFlatcfg::LoadMachine() {
    DEBUG_LOG("Loading machine configuration...");

    if (!flatcfg_machine_) {
        ERROR_LOG("FlatCfg for machine is empty");
        return ara::core::Result<void>::FromError(log_cfg_adaptor_errc::kInvalidParam);
    }

    // Get the list of Machines that are available for the log
    // NOTE: list of machines shoud always be one
    ara::core::Result<ara::core::Vector<ara::core::String>> result_machines = flatcfg_machine_->getSwClusterList();

    // Check that the operation was successful
    if (!result_machines.HasValue()) {
        std::stringstream ss;
        ss << "FlatCfg::getSwClusterList failed, cannot load machine config. Error: "
           << result_machines.Error().Message();
        ERROR_LOG(ss.str().c_str());
        return ara::core::Result<void>::FromError(log_cfg_adaptor_errc::kInitializationError);
    }

    // Check that there is at least one Machine available
    if (result_machines.Value().empty()) {
        ERROR_LOG("No Machine found");
        return ara::core::Result<void>::FromError(log_cfg_adaptor_errc::kInitializationError);
    }

    machines_ = result_machines.Value();
    std::size_t machines_length = machines_.size();

    std::stringstream ss;
    ss << "Machines list is loaded successfully, Size: " << machines_length;
    DEBUG_LOG(ss.str());
    ss.str(std::string());

    if (machines_length > 1U) {
        std::stringstream ss;
        ss << "The number of machines configured is more than one, Size: " << machines_length
           << ". Reading configuration from first machine only...";
        WARN_LOG(ss.str().c_str());
    }

    auto load_machine_config_result = LoadFlatBufferMachine();
    if (!load_machine_config_result.HasValue()) {
        ERROR_LOG("LoadFlatBufferMachine() failed");
        return load_machine_config_result;
    }

    DEBUG_LOG("Loading machine configuration is completed successfully");
    return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> LogCfgAdaptorFlatcfg::LoadFlatBuffer() {
    DEBUG_LOG("Loading flatbuffer for Machine and SW Clusters...");

    if (getenv("ECUCFG_ENV_VAR_ROOTFOLDER") == nullptr) {
        WARN_LOG("ECUCFG_ENV_VAR_ROOTFOLDER value is not set.");
    }

    // Create a flatcfg ptr to read machine configuration
    flatcfg_machine_ = std::make_unique<flatcfg::FlatCfg>(flatbuffers::vrte::DLTD{});
    auto load_machine_result = LoadMachine();
    if (!load_machine_result.HasValue()) {
        ERROR_LOG("Loading machine configuration failed");
        return load_machine_result;
    }

    // Create a flatcfg ptr to read cluster configuration
    flatcfg_cluster_ = std::make_unique<flatcfg::FlatCfg>(flatbuffers::vrte::LOG{});
    auto load_clusters_result = LoadSWClusters();
    if (!load_clusters_result.HasValue()) {
        ERROR_LOG("Loading software clusters failed");
        return load_clusters_result;
    }
    is_load_success_ = true;

    DEBUG_LOG("Loading flatbuffer for Machine and SW Clusters is completed successfully");
    return ara::core::Result<void>::FromValue();
}

LogCfgAdaptorFlatcfg::LogCfgAdaptorFlatcfg() {
}

LogCfgAdaptorFlatcfg::~LogCfgAdaptorFlatcfg() {
}

}  // namespace core
}  // namespace log
}  // namespace vrte
}  // namespace bosch
