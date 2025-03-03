/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UPDATE_AND_INSTALL_IVERSION_PERSISTENCY_H
#define UPDATE_AND_INSTALL_IVERSION_PERSISTENCY_H

#include "VersionChecker.h"

#include "config/storage.h"
#include "utils/execution_client.h"
#include "utils/file_system_helper.h"
#include "utils/logging.h"

#include <ara/per/per_error_domain.h>

#include <ara/core/instance_specifier.h>
#include <ara/core/result.h>
#include <ara/core/string.h>

#include <cstdlib>

namespace update_and_install
{

static constexpr const char* pathToCfgFile { "/opt/vrte/persistent/str-aap-ara-per" };
static constexpr const char* versionFilePostfix { "_version.cfg" };

/// \brief Enum to the update strategy
enum class EUpdateStrategy : uint8_t
{
    install = 0,        ///< Data shall be installed
    update = 1,         ///< Data shall be updated
    restore = 2,        ///< Backup Data shall be restored
    remove_backup = 3,  ///< Backup Data shall be removed
    invalid = 4         ///< No changes to the data, something went wrong
};

/// @brief checks the UpdateStrategy required for given storage
/// @note  it uses storage info stored in  PersistencyStorageInfo to get UpdateStrategy
///        *given storageConfig not found in PersistencyStorageInfo
///           ---> install
///        *given storageConfig presents in PersistencyStorageInfo
///             *compare current executable Version and softwareClusterVersion to one which is stored in
///                PersistencyStorageInfo
///             *if current executableVersion > stored executableVersion || current SoftwareCluster.version > stored
///             SoftwareCluster.version
///                  --> update
///             * if current SoftwareCluster.version < stored SoftwareCluster.version
///                  --> restore
///             * if current SoftwareCluster.version == stored SoftwareCluster.version
///                  --> remove backup
ara::core::Result<EUpdateStrategy>
comparePersistencyVersion(const config::Storage& storageConfig);

/// @brief add the storage Info for corresponding storage
ara::core::Result<void>
updatePersistencyStorageInfo(const config::Storage& storageConfig);

/// @brief sync all the changes to PersistencyStorageInfo to the storages.csv file
ara::core::Result<void>
savePersistencyStorageInfo();

/// @brief cleanUp PersistencyStorageInfo after a new manifest is installed
/// @note  this function removes the uriPath of storages that does not exist in a new manifest
///        and remove its their corresponding storageInfo from PersistencyStorageInfo
ara::core::Result<void>
cleanUpPersistencyStorageInfo();

/// @brief compares the SoftwareCluster.version in manifest and backup for the given storageConfig
///        and returns update Strategy respectively
/// @note  Update Strategy in different scenarios is given below:
///        *given storageConfig not found in BackupInfo
///           ---> updateStrategy : install
///        *given storageConfig presents in BackupInfo
///             *compare current SoftwareCluster.version to one which is stored in
///                BackupInfo
///             *if current SoftwareCluster.version == stored SoftwareCluster.version
///                  --> restore
///             * in all other cases
///                  --> install
ara::core::Result<EUpdateStrategy>
compareBackupVersion(const config::Storage& storageConfig);

}  // namespace update_and_install

#endif  // UPDATE_AND_INSTALL_IVERSION_PERSISTENCY_H
