/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#ifndef FLATCFG_H
#define FLATCFG_H

#include <flatcfg/flatcfg_error.h>
#include <flatcfg/_export.h>

#include "flatbuffers/vrte.h"

#include "ara/core/map.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"
#include "ara/core/vector.h"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <mutex>

namespace flatcfg
{

/////////////
/// @brief   FlatCfg provides access to the configuration data of an application
/// @details FlatCfg manages the access to the configuration of the using application (= where this lib is included)
///          FlatCfg ensures that the parts of configuration are only accessible by the application/libs that are
///          allowed to access it.
///          The configuration data itself is stored as Flatbuffers which have to be handled by the application/libs.
class VRTE_FLATCFG_EXPORT FlatCfg
{
public:
    /// @brief     Constructor
    /// @details   Default constructor is not allowed as the FC-name is needed
    FlatCfg() = delete;

    /// @brief     Constructor
    /// @details   Constructor for the FlatCfg class
    /// @param[in] fcInfo FC Information from FlatBuffers generated header
    template <typename T>
    FlatCfg(const flatbuffers::vrte::FcBase<T>& fcInfo) noexcept
        : m_functionClusterName(fcInfo.name()),
          m_functionClusterNameLowerCase(fcInfo.name()),
          m_functionClusterMajorVersion(fcInfo.versionMajor()),
          m_functionClusterMinorVersion(fcInfo.versionMinor()),
          m_SwClusterPathMap {},
          m_SwClusterPathMapLock {}
    {
        // fcName in the file path is expected to be lower-case
        // currently flatbuffers requires (and provides) upper-case fcName
        // we need both
        using std::begin;
        using std::end;
        std::transform(begin(m_functionClusterName), end(m_functionClusterName),
                       begin(m_functionClusterNameLowerCase), [](unsigned char c) {
            return std::tolower(static_cast<int>(c));
        });
    }

    /// @brief     Destructor
    virtual ~FlatCfg() = default;

    /// @brief     Copying of FlatCfg objects is not allowed
    FlatCfg(const FlatCfg& obj) = delete;
    FlatCfg& operator=(const FlatCfg&) = delete;

    /// @brief     Move semantics, deleted because we have a mutex as a member
    FlatCfg(FlatCfg&& obj) = delete;
    FlatCfg& operator=(FlatCfg&&) = delete;

    /// @brief     Returns the available SWClusters for the requested FC
    /// @details   getSwClusterList searches the configuration path for the application
    ///            and returns all SWClusters for the requested fc.
    /// @return    Names of the SWClusters that are available for the fc,
    ///            error if more than one process is configured in the configuration path.
    /// @error FlatCfgErrorCode::kConfigFiles Returned if globbing for the config file in the given path fails.
    /// @error FlatCfgErrorCode::kInvalidConfigPath Returned if the ENV-variable that points to the path is not defined or the given path does not exist.
    virtual ara::core::Result<ara::core::Vector<ara::core::String>> getSwClusterList(void) noexcept;

    /// @brief     Load
    /// @param[in] SwCluster to load
    /// @details   Allocate memory and load the config file for the requested SWCluster
    ///            Memory is allocated and client have to take care about releasing when not needed
    /// @return    Shared pointer to FlatBuffer, error when file can't be loaded
    /// @error FlatCfgErrorCode::kFileAccessError Returned if the file cannot be accessed.
    /// @error FlatCfgErrorCode::kFileEmpty Returned if the file is empty.
    /// @error FlatCfgErrorCode::kFileNotFound Returned if the file cannot be found.
    /// @error FlatCfgErrorCode::kInvalidSWCLName Returned if the given SwClusterName cannot be found.
    /// @error FlatCfgErrorCode::kMemoryAllocationFailed Returned if there is not enough memory to load the configurations.
    virtual ara::core::Result<std::shared_ptr<void>> load(const ara::core::String& SwClusterName) noexcept;

private:
    /// Function cluster information
    ara::core::String m_functionClusterName;
    ara::core::String m_functionClusterNameLowerCase;
    std::int32_t m_functionClusterMajorVersion;
    std::int32_t m_functionClusterMinorVersion;

    /// Shared map which holds metadata for all SW Clusters
    ara::core::Map<ara::core::String, ara::core::String> m_SwClusterPathMap;

    /// Mutex to protect map against concurrent access
    mutable std::mutex m_SwClusterPathMapLock;

    /// Name of the environment variable that holds the path to the configuration files
    // Type is a char* as it is only used with getenv which expects char*
    static const ara::core::StringView envVar_configPath;

    /// Wildcard pattern to match the configuration filenames (FC will be preponed later)
    static const ara::core::StringView configFileGlobPattern;

    /// @brief     Get the path to the configuration files
    /// @details   This function determines the path to the configuration files and checks if it exists.
    ///            The path is read from the ENV-variable defined in FlatCfg::envVar_configPath.
    /// @return    Path to the configuration files,
    ///            error if it cannot be determined or does not exist.
    /// @error FlatCfgErrorCode::kInvalidConfigPath Returned if the ENV-variable that points to the path is not defined or the given path does not exist.
    ara::core::Result<ara::core::String> getConfigPath(void) const noexcept;

    /// @brief     Get a list of all config filenames for the requested fc that are stored in the configPath
    /// @details   This functions reads all config filenames for the requested fc that are stored in the given path.
    /// @note      As the used glob only has limited filtering power, there still may be false positives which have
    ///            to be filtered out (files with incorrect names that are nonetheless matched by the wildcard pattern)
    /// @param[in] configPath Path in which the config files are searched.
    /// @return    Names of the configuration files that are available for the fc,
    ///            error if searching fails.
    /// @error FlatCfgErrorCode::kConfigFiles Returned if globbing for the config file in the given path fails.
    ara::core::Result<ara::core::Vector<ara::core::String>>
    getConfigFiles(const ara::core::String& configPath) const noexcept;

    /// @brief     Checks if all configurations in the list belong to one process and returns the SWCluster names
    /// @details   This function checks the given list of filenames as follows:
    ///            - Filenames are conform to the rules
    ///            - Only one process is configured with the given files
    ///            - SWCluster is not empty
    ///            If the checks are successful a list of all SWClusters that are configured in the list is returned.
    /// @param[in] fileList List of files to be checked.
    /// @return    List of SWClusters for which a configuration was found,
    ///            error if a check failed
    /// @error FlatCfgErrorCode::kInvalidFileName Returned if the config files name is invalid.
    /// @error FlatCfgErrorCode::kMultipleProcessesInPath Returned If the configuration folder contains configurations for more than one process.
    ara::core::Result<ara::core::Vector<ara::core::String>>
    checkFilesAndGetSwClusterList(const ara::core::Vector<ara::core::String>& fileList) noexcept;
};

} // namespace flatcfg

#endif /* FLATCFG_H */
