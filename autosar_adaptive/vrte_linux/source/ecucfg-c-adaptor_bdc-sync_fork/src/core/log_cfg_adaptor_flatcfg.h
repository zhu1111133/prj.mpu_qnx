//==============================================================================
//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// © [2022-2023] Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

/// @file log_cfg_adaptor_flatcfg.h
/// @brief Defination for LogCfgAdaptorFlatcfg class
//==============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_LOG_CFG_ADAPTOR_FLATCFG_H_
#define BOSCH_VRTE_LOG_CORE_LOG_CFG_ADAPTOR_FLATCFG_H_

#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>
#include <flatcfg/flatcfg.h>

#include <memory>
#include <sstream>

#include "dltd_flatcfg_generated.h"
#include "internal_log.h"
#include "log_cfg_adaptor.h"
#include "log_flatcfg_generated.h"

namespace bosch {
namespace vrte {
namespace log {
namespace core {

/// @class LogCfgAdaptorFlatcfg
/// @brief Configuration interface to the flatcfg component
/// @details
///
/// This class is used to interpret, store and make the manifest configuration
/// values available to the DLT Daemon component.
/// It uses the flatcfg component which exposes the relevant
/// parts of the LOG model configuration.
class LogCfgAdaptorFlatcfg {
   public:
    LogCfgAdaptorFlatcfg();
    virtual ~LogCfgAdaptorFlatcfg();

    /// @brief load flatbuffer for Machine and all SW Clusters
    ///
    /// @return Result<void> with value on success, error on failure
    ara::core::Result<void> LoadFlatBuffer();

    /// @brief Allocate memory and set DaemonConfig with the loaded Machine and Cluster flatbuffers
    /// @param[in] log_daemon_config a pointer to LogCfgLogAndTraceInstantiation structure
    ///
    /// @return Result<void> with value on success, error on failure
    ara::core::Result<void> LoadDaemonConfig(LogCfgLogAndTraceInstantiation* log_daemon_config);
    
    template <typename T>
    static ara::core::String LoadLogContext(const T* test, const char** log_context_id, const char** log_context_description);

    /// @brief Deallocate memory for the loaded DaemonConfig
    /// @param[in] log_daemon_config a pointer to LogCfgLogAndTraceInstantiation structure
    ///
    /// @return Result<void> with value on success, error on failure
    ara::core::Result<void> UnloadDaemonConfig(LogCfgLogAndTraceInstantiation* log_daemon_config) const;

   private:
    /// @brief select the first machine and load its configuration
    ///
    /// @return Result<void> with value on success, error on failure
    ara::core::Result<void> LoadMachine();

    /// @brief load flatbuffer for machine configuration
    ///
    /// @return Result<void> with value on success, error on failure
    ara::core::Result<void> LoadFlatBufferMachine();

    /// @brief select all the available SW Clusers and load their configuration
    ///
    /// @return Result<void> with value on success, error on failure
    ara::core::Result<void> LoadSWClusters();

    /// @brief load flatbuffer for specified SW Cluster
    /// @param[in] index SW Cluster index to load
    ///
    /// @return Result<void> with value on success, error on failure
    ara::core::Result<void> LoadFlatBufferSWClusters(const size_t index);

    /// @brief Allocate memory and set Machine configuration
    /// @param[in] log_daemon_config a pointer to LogCfgLogAndTraceInstantiation structure
    ///
    /// @return Result<void> with value on success, error on failure
    ara::core::Result<void> LoadMachineConfig(LogCfgLogAndTraceInstantiation* log_daemon_config) const;

    /// @brief Allocate memory and set SW Clusters configuration
    /// @param[in] log_daemon_config a pointer to LogCfgLogAndTraceInstantiation structure
    ///
    /// @return Result<void> with value on success, error on failure
    ara::core::Result<void> LoadSWClustersConfig(LogCfgLogAndTraceInstantiation* log_daemon_config);

    /// @brief Load Sink configuration for a given DaemonSink flatbuffer
    /// @param[in] log_daemon_config a pointer to LogCfgLogAndTraceInstantiation structure
    /// @param[in] dlt_log_sink a pointer to flatbuffer's DaemonSink
    /// @param[in] sink_index DaemonSink index to Set
    ///
    /// @return next usable sink index value
    static uint32_t LoadLogSink(LogCfgLogAndTraceInstantiation* log_daemon_config, const LOGFlatBuffer::DltSinkDaemon* dlt_log_sink, uint32_t sink_index);

    /// @brief get the total number of LogSinks defined in all SW Clusters
    ///
    /// @return total log sinks defined
    uint32_t GetTotalLogSinks();

    /// @brief converts a flatbuffers::String to ara::core::String
    /// @param[in] fb_str a flatbuffers::String
    ///
    /// @return converts and returns ara::core::String
    static ara::core::String OutputString(const flatbuffers::String* fb_str);

    /// @brief Allocate memory from an ara::core:String for a const char*
    /// @param[in] value ara::core::String
    /// @param[in] pptr constant pointer to a char*
    ///
    /// @return true on success, false on failure
    static bool AssignCharPtr(const ara::core::String& value, const char** pptr);

    /// @brief Allocate memory for a const char* from another const char*
    ///        If config value from flatcfg is nullptr or empty then
    ///        default value will be used for allocation
    ///
    /// @param[in] pptr constant pointer to a char*
    /// @param[in] config_value config value read from flatcfg
    /// @param[in] default_value default value
    ///
    /// @return true on success, false on failure
    static bool AssignCharPtr(const char** pptr, const char* config_value, const char* default_value);

    /// @brief Deallocate memory for a C-type String
    /// @param[in] c_str a C-type string
    static void FreeCStr(const char* c_str);

    /// Total number of logsinks available in all the defined SW Clusters
    uint32_t total_log_sinks = 0U;

    /// Is set after flatbuffer for Machine and all SW Clusteres is available
    bool is_load_success_ = false;

    /// Is set after setting configuration for all DaemonSinks
    bool is_memory_allocation_success_ = false;

    /// Entry point into the Machine config
    const DLTDFlatBuffer::DLTDEcuCfg* machine_config_;
    ara::core::Result<std::shared_ptr<void>> machine_config_result_{nullptr};
    std::unique_ptr<flatcfg::FlatCfg> flatcfg_machine_;
    ara::core::Vector<ara::core::String> machines_;

    /// Entry point into the SW Clusters config
    ara::core::Vector<const LOGFlatBuffer::LOGEcuCfg*> clusters_config_;
    ara::core::Vector<ara::core::Result<std::shared_ptr<void>>> clusters_config_result_;
    std::unique_ptr<flatcfg::FlatCfg> flatcfg_cluster_;
    ara::core::Vector<ara::core::String> sw_clusters_;

    const ara::core::String function_cluster_name_swcl = "LOG";
    const ara::core::String function_cluster_name_machine = "DLTD";
};

}  // namespace core
}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_LOG_CFG_ADAPTOR_FLATCFG_H_
