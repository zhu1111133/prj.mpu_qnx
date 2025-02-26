/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PERSISTENCY_IVERSION_PERSISTENCY_H
#define PERSISTENCY_IVERSION_PERSISTENCY_H

#include "VersionChecker.h"

#include "config/storage.h"
#include "utils/file_system_helper.h"
#include "utils/logging.h"

#include <ara/per/per_error_domain.h>

#include <ara/core/instance_specifier.h>
#include <ara/core/result.h>

#include <cstdlib>

namespace persistency
{

/// @brief Enum to the update strategy
enum class EUpdateStrategy : uint8_t
{
    install = 0,        ///< Data shall be installed
    update = 1,         ///< Data shall be updated
    restore = 2,        ///< Backup Data shall be restored
    remove_backup = 3,  ///< Backup Data shall be removed
    invalid = 4         ///< No changes to the data, something went wrong
};

/// @brief     Checks the update strategy required for given storage
/// @details   It uses storage info stored in  PersistencyStorageInfo to get update strategy
///            * Given storageConfig not found in PersistencyStorageInfo
///                ---> install
///            * Given storageConfig found in PersistencyStorageInfo
///                * Compare current Executable Version and Storage Version to one which is stored in
///                  PersistencyStorageInfo
///                * If current Executable Version > stored Executable Version || current Storage.version > stored
///                  Storage.version
///                    --> update
///                * If current Storage.version < stored Storage.version
///                    --> restore
///                * If current Storage.version == stored Storage.version
///                    --> remove backup
/// @param[in] storageConfig (configuration of a storage)
/// @return    A Result containing the update strategy, or one of the errors defined for Persistency in PerErrc in case
///            of error
ara::core::Result<EUpdateStrategy>
comparePersistencyVersion(const config::Storage& storageConfig);

/// @brief     Add the storage Info for corresponding storage
/// @param[in] storageConfig (configuration of a storage)
/// @return    A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
ara::core::Result<void>
updatePersistencyStorageInfo(const config::Storage& storageConfig);

/// @brief  Sync all the changes to PersistencyStorageInfo to the storages.csv file
/// @return A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
ara::core::Result<void>
savePersistencyStorageInfo();

/// @brief   CleanUp PersistencyStorageInfo after a new manifest is installed
/// @details This function removes the uriPath of storages that does not exist in a new manifest
///          and remove their corresponding storageInfo from PersistencyStorageInfo
/// @return  A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
ara::core::Result<void>
cleanUpPersistencyStorageInfo();

/// @brief     Compares the Storage.version in manifest and backup for the given storage config and returns update
///            strategy respectively
/// @details   Update strategy in different scenarios is given below:
///            * Given storageConfig not found in BackupInfo
///                ---> updateStrategy : install
///            * Given storageConfig found in BackupInfo
///                * Compare current Storage.version to the one which is stored in BackupInfo
///                * If current Storage.version == stored Storage.version
///                    --> restore
///                * In all other cases
///                    --> install
/// @param[in] storageConfig (configuration of a storage)
/// @return    A Result containing the update strategy, or one of the errors defined for Persistency in PerErrc in case
///            of error
ara::core::Result<EUpdateStrategy>
compareBackupVersion(const config::Storage& storageConfig);

}  // namespace persistency

#endif  // PERSISTENCY_IVERSION_PERSISTENCY_H
