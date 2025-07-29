/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PERSISTENCY_PERSISTENCY_H
#define PERSISTENCY_PERSISTENCY_H

#include "utils/common.h"

#include <ara/core/instance_specifier.h>
#include <ara/core/result.h>

#include <mutex>

namespace persistency
{

class Persistency
{
public:
    /// @brief  ara::initialize wrapper, load all port configuration from ECUCFG and store it
    /// @note   mutex protected, will set initialized true on success
    /// @return A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ///
    /// @verbatim embed:rst:leading-asterisk
    /// .. uml:: persistency_initialize_AD.puml
    /// .. uml:: persistency_initialize_SD.puml
    /// @endverbatim
    static ara::core::Result<void>
    initialize();

    /// @brief     Load the data from configuration in persistency.
    /// @return    A Result of type bool, or one of the errors defined for Persistency in PerErrc in case of error
    ///            Result is true if the configuration was loaded, or false if it was skipped because it had already
    ///            been loaded before.
    ///
    /// @verbatim embed:rst:leading-asterisk
    ///    .. uml:: persistency_loadconfig_SD.puml
    /// @endverbatim
    static ara::core::Result<bool>
    loadConfig();

    /// @brief   Install a single storage with initial content present in the configuration.
    /// @return  A Result of type void, or one of the errors defined for Peristency in PerErrc if the storage could not
    ///          be installed.
    /// @details An attempt to install an already installed storage will skip the installation (with no error).
    /// @pre     Configuration must have been loaded.
    static ara::core::Result<void>
    installStorage(const ara::core::InstanceSpecifier& instanceSpecifier, CheckValidity checkValidity) noexcept;

    /// @brief   Install all storages with initial content present in the configuration.
    /// @return  A Result of type void, or one of the errors defined for Persistency in PerErrc if any storage could not
    ///          be installed.
    /// @details An attempt to install an already installed storage will skip its installation (with no error).
    /// @pre     Configuration must have been loaded.
    static ara::core::Result<void>
    installAllStorages() noexcept;

    /// @brief Unload the configuration data
    static void
    unloadConfig();

    /// @brief  Unload the configuration data
    /// @return A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    static ara::core::Result<void>
    deinitialize();

    /// @brief  Check if the persistency is initialized
    /// @return true if persistency is initialized, false otherwise
    static bool
    isInitialized();

private:
    static bool initialized;
    static bool configLoaded;

    static std::mutex&
    getMutex() noexcept;

    /// @brief  Load config over IPC and store it in the ecucfg config container
    /// @return A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    static ara::core::Result<void>
    initConfig();

    /// @brief   Create & initialize KVS and FS persistency objects
    /// @details Loop over the configuration to get portname information
    /// @return  A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    static ara::core::Result<void>
    initPersistency();
};

}  // namespace persistency

#endif  // PERSISTENCY_PERSISTENCY_H
