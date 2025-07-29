/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PERSISTENCY_PERSISTENCY_H
#define PERSISTENCY_PERSISTENCY_H

#include <ara/core/result.h>

#include <mutex>

namespace persistency
{

class Persistency
{
public:
    /**
     * \brief ara::initialize wrapper
     * load all port configuration from ECUCFG and store it
     * mutex protected, will set initialized true on success
     * \return Error code or Result
     * @verbatim embed:rst:leading-asterisk
     * .. uml:: persistency_initialize_AD.puml
     * .. uml:: persistency_initialize_SD.puml
     * @endverbatim
     */
    static ara::core::Result<void>
    initialize();
    /**
     * \brief load the data from configuration in persistency, initialises persistency
     * with initial content present in the configuration if the install flag is enabled.
     * \param[in] installStorages   flag to choose whether to install storages or not
     * \return Error code or Result, which is true if the configuration was loaded, or false if it was skipped
     * because it had already been loaded before
     * @verbatim embed:rst:leading-asterisk
     *    .. uml:: persistency_loadconfig_SD.puml
     * @endverbatim
     */
    static ara::core::Result<bool>
    loadConfig(const bool installStorages = true, bool appInitiatedRecoveryInProgress = false);

    /**
     * \brief unload the configuration data
     *
     * \return ara::core::Result<void>
     */
    static void
    unloadConfig();

    static ara::core::Result<void>
    deinitialize();

    static bool
    isInitialized();

private:
    static bool initialized;
    static bool configLoaded;
    static bool storagesInstalled;
    static std::mutex lock;

    /**
     * \brief load the config and store it
     * load config over IPC and store it in the ecucfg config container
     * \result Result or Error
     */
    static ara::core::Result<void>
    initConfig();

    /**
     * \brief create & initialize KVS and FS persistency objects
     * loop over the configuration to get portname information
     * \result Result or Error
     */
    static ara::core::Result<void>
    initPersistency();

    /**
     * \brief installs storages initialised by initPersistency into the filesystem
     * \result Result or Error
     */
    static ara::core::Result<void>
    installPersistency(bool appInitiatedRecoveryInProgress = false);
};

}  // namespace persistency

#endif  // PERSISTENCY_PERSISTENCY_H
