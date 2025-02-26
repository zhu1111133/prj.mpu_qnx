/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "backup_file_info.h"
#include "updatestrategy_storage.h"

#include "persistency/persistency_storage_info.h"
#include "resource_management/size_observer.h"
#include "utils/chrono_measurement.h"
#include "utils/file_system_helper.h"
#include "utils/global_constants.h"
#include "utils/logging.h"
#include "utils/pmr.h"
#include "utils/persistency_elmnt_helper.h"

#include <ara/per/per_error_domain.h>

#include <ara/core/pmr/memory_resource.h>
#include <ara/core/string.h>

namespace update_and_install
{

using ara::per::PerErrc;

using ara::core::Result;

using persistency::PersistencyStorageInfo;
using utils::FileSystemHelper;
using utils::GlobalConstants;

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: (3 * PATH_MAX) + VERSION_MAX
ara::core::Result<void>
UpdateStrategyStorage::createBackup(const config::Storage& storageConfig, resource_management::SizeObserver& sizeObserver)
{
    CHRONO_MEASUREMENT;

    ara::core::pmr::polymorphic_allocator<void> alloc { GLOBAL_MEM::get().get_memory_resource() };

    auto retVal { ara::core::Result<void>::FromValue() };

    // get the handle of PersitencyStorageInfo List
    auto storageListRes { PersistencyStorageInfo::getStorageListHandle() };
    if (!storageListRes.HasValue())
    {
        ARA_PER_LOG_ERROR() << "getStorageListHandle failed";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }
    const std::shared_ptr<PersistencyStorageInfo>& storageList { storageListRes.Value() };

    // check if PersistencyStorageInfo contains info for instance
    // for which backup has to be created
    if (!storageList->hasStorageInfo(storageConfig.specifier()).Value())
    {
        ARA_PER_LOG_ERROR() << "StorageInfo file has no info to backup for given instance: " << storageConfig.specifier();
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }

    // get BackupInfo handle
    auto backupHandleRes { BackupInfo::getBackupHandle() };
    if (!backupHandleRes.HasValue())
    {
        ARA_PER_LOG_ERROR() << "getBackupHandle failed";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }
    auto backupHandle { backupHandleRes.Value() };

    // get the stored uri path from PersistencyStorageInfo List
    auto getUriPathRes { storageList->getUri(storageConfig.specifier()) };
    if (!getUriPathRes.HasValue())
    {
        ARA_PER_LOG_ERROR() << "getUri failed for " << storageConfig.specifier();
        return ara::core::Result<void>::FromError(getUriPathRes.Error());
    }
    // The value has an allocator, but its the PersistencyStorageInfo one which we don't want
    utils::pmr::String storedUriPath { getUriPathRes.Value() , alloc};

    // get the stored Storage version from PersistencyStorageInfo List
    auto getStorageVersionRes { storageList->getStorageVersion(storageConfig.specifier()) };
    if (!getStorageVersionRes)
    {
        ARA_PER_LOG_ERROR() << "getStorageVersion failed for " << storageConfig.specifier();
        return ara::core::Result<void>::FromError(getStorageVersionRes.Error());
    }
    // The value has an allocator, but its the PersistencyStorageInfo one which we don't want
    utils::pmr::String storedStorageVersion { getStorageVersionRes.Value(), alloc };

    // check if stored uriPath and StorageVersion are not empty strings
    if ((storedUriPath.length() == 0U) || (storedStorageVersion.length() == 0U))
    {
        ARA_PER_LOG_ERROR() << "stored uri or Storage.version is an empty string, storedUriPath:" << storedUriPath
                            << ", storedStorageVersion:" << storedStorageVersion;
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }

    // add the stored info of instance into Backup
    backupHandle->addBackupInfo(storageConfig.specifier(), storedUriPath, storedStorageVersion);

    // ensure if stored info is added in backup successfully
    if (!backupHandle->hasBackupInfo(storageConfig.specifier()))
    {
        ARA_PER_LOG_ERROR() << "adding stored info to backup failed";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }

    // Copy the user data content to the backup path
    utils::pmr::String userDataPath { utils::PerElementHelper::getStorageUserDataPath(storedUriPath) };
    utils::pmr::String backupPath { utils::PerElementHelper::getStorageBackupDirPath(storedUriPath) };
    auto reserveResult { reserveCreateBackupStorage(userDataPath, backupPath, sizeObserver) };
    if (reserveResult)
    {
        if (!FileSystemHelper::copyRecursive(userDataPath.c_str(), backupPath.c_str()))
        {
            ARA_PER_LOG_ERROR() << "copyRecursive failed";
            retVal.EmplaceError(PerErrc::kExtInternal);

            // Cancel the reserved storage we failed to use
            auto cancelResult { sizeObserver.cancelStorage(reserveResult.Value()) };
            if (!cancelResult)
            {
                ARA_PER_LOG_ERROR() << "failed to cancel storage";
                retVal.EmplaceError(cancelResult.Error());
            }
        }
        else
        {
            // if copying of content is successfull
            // sync the backupInfo data to backupInfo file(backupInfo.csv)
            retVal = backupHandle->sync();

            // Confirm the successfully written storage
            auto confirmResult { sizeObserver.confirmStorage(reserveResult.Value()) };
            if (!confirmResult)
            {
                ARA_PER_LOG_ERROR() << "failed to confirm storage";
                retVal.EmplaceError(confirmResult.Error());
            }
        }
    }
    else
    {
        ARA_PER_LOG_ERROR() << "failed to reserve storage";
        retVal.EmplaceError(reserveResult.Error());
    }

    if (!retVal)
    {
        // Some part of the backup creation process failed, we need to remove the backup info
        backupHandle->removeBackupInfo(storageConfig.specifier());
    }

    return retVal;
}

ara::core::Result<uint16_t>
UpdateStrategyStorage::reserveCreateBackupStorage(const utils::pmr::String& userDataPath,
                                                  const utils::pmr::String& backupDirPath,
                                                  resource_management::SizeObserver& sizeObserver)
{
    CHRONO_MEASUREMENT;

    // Get the size occupied by the user data content that we want to back up
    auto userDataSize { FileSystemHelper::getOccupiedSize(userDataPath.c_str(), FileSystemHelper::SizeKind::E_REAL_SIZE) };
    if (!userDataSize)
    {
        ARA_PER_LOG_ERROR() << "getOccupiedSize for user data failed";
        return ara::core::Result<uint16_t>::FromError(PerErrc::kExtInternal);
    }

    // The user data is copied with copyRecursive, which copies the contents of the source directory to the destination
    // directory. This means that we should not reserve the full occupied size including the user data directory itself.
    // In POSIX, directory size is equal to block size, so we can reduce the occupied size of the user data files to be
    // copied by that amount.
    int64_t reserveSize { static_cast<int64_t>(userDataSize.Value()) -
                          static_cast<int64_t>(GlobalConstants::DIR_METADATA_SIZE) };

    // If the backup directory doesn't exist yet, it will be created in copyRecursive. We need to reserve storage size for it as well.
    if (FileSystemHelper::getFileType(backupDirPath.c_str()) == FileSystemHelper::FileType::E_NO_EXISTS)
    {
        // To get the size of the backup directory, use the block size
        reserveSize += static_cast<int64_t>(GlobalConstants::DIR_METADATA_SIZE);
    }

    // Reserve storage space for backing up the user data
    return sizeObserver.reserveStorage(reserveSize);
}

ara::core::Result<void>
UpdateStrategyStorage::restoreBackup(const config::Storage& storageConfig, resource_management::SizeObserver& sizeObserver)
{
    CHRONO_MEASUREMENT;

    auto retVal { ara::core::Result<void>::FromValue() };

    auto backupHandleRes { BackupInfo::getBackupHandle() };
    if (!backupHandleRes)
    {
        ARA_PER_LOG_ERROR() << "getBackupHandle failed";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }

    auto backupHandle { backupHandleRes.Value() };

    // Ensure that the stored info is added in backup successfully
    if (!backupHandle->hasBackupInfo(storageConfig.specifier()))
    {
        ARA_PER_LOG_ERROR() << "no backup for instance : " << storageConfig.specifier();
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }

    auto storagePathRes { backupHandle->getStoragePath(storageConfig.specifier()) };
    if (!storagePathRes)
    {
        ARA_PER_LOG_ERROR() << "failed to get storagePath";
        return ara::core::Result<void>::FromError(storagePathRes.Error());
    }

    auto userDataDirPath { utils::PerElementHelper::getStorageUserDataPath(storagePathRes.Value()) };
    auto backupDirPath { utils::PerElementHelper::getStorageBackupDirPath(storagePathRes.Value()) };

    auto reserveResult { reserveRestoreBackupStorage(userDataDirPath, backupDirPath, sizeObserver) };
    if (reserveResult)
    {
        // Overwrite the current user data contents with the backup contents
        if (!FileSystemHelper::copyRecursive(backupDirPath.c_str(), userDataDirPath.c_str()))
        {
            ARA_PER_LOG_ERROR() << "copyRecursive failed";
            retVal.EmplaceError(PerErrc::kExtInternal);

            // Copy failed - we need to cancel the reserved storage
            auto cancelResult { sizeObserver.cancelStorage(reserveResult.Value()) };
            if (!cancelResult)
            {
                ARA_PER_LOG_ERROR() << "failed to cancel storage";
                return ara::core::Result<void>::FromError(cancelResult.Error());
            }
        }
        else
        {
            // Copy succeeded - confirm the reserved storage
            auto confirmResult { sizeObserver.confirmStorage(reserveResult.Value()) };
            if (!confirmResult)
            {
                ARA_PER_LOG_ERROR() << "failed to confirm storage";
                return ara::core::Result<void>::FromError(confirmResult.Error());
            }
        }
    }
    else
    {
        ARA_PER_LOG_ERROR() << "failed to reserve storage";
        return ara::core::Result<void>::FromError(reserveResult.Error());
    }

    return retVal;
}

ara::core::Result<uint16_t>
UpdateStrategyStorage::reserveRestoreBackupStorage(const utils::pmr::String& userDataDirPath,
                                                   const utils::pmr::String& backupDirPath,
                                                   resource_management::SizeObserver& sizeObserver)
{
    CHRONO_MEASUREMENT;

    // Get the size of the user data to be overwritten
    auto userDataDirSizeRes { FileSystemHelper::getOccupiedSizeSingleObject(userDataDirPath.c_str()) };
    if (!userDataDirSizeRes)
    {
        ARA_PER_LOG_ERROR() << "failed to get size of" << userDataDirPath;
        return ara::core::Result<uint16_t>::FromError(userDataDirSizeRes.Error());
    }

    // Get the size of the backup data that will overwrite the user data
    auto backupDirSizeRes { FileSystemHelper::getOccupiedSizeSingleObject(backupDirPath.c_str()) };
    if (!backupDirSizeRes)
    {
        ARA_PER_LOG_ERROR() << "failed to get size of" << backupDirPath;
        return ara::core::Result<uint16_t>::FromError(backupDirSizeRes.Error());
    }

    // Reserve storage for the difference in size
    int64_t sizeDiff { static_cast<int64_t>(userDataDirSizeRes.Value()) - static_cast<int64_t>(backupDirSizeRes.Value()) };
    return sizeObserver.reserveStorage(static_cast<int64_t>(sizeDiff));
}

ara::core::Result<void>
UpdateStrategyStorage::removeBackup(const config::Storage& storageConfig, resource_management::SizeObserver& sizeObserver)
{
    CHRONO_MEASUREMENT;

    auto retVal { ara::core::Result<void>::FromValue() };

    auto backupHandleRes { BackupInfo::getBackupHandle() };
    if (!backupHandleRes)
    {
        ARA_PER_LOG_ERROR() << "getBackupHandle failed";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }

    // check if backup contains info for the given instance
    auto backupHandle { backupHandleRes.Value() };
    if (!backupHandle->hasBackupInfo(storageConfig.specifier()))
    {
        // There's no backup info to remove - return successfully
        return ara::core::Result<void>::FromValue();
    }

    auto storagePathRes { backupHandle->getStoragePath(storageConfig.specifier()) };
    if (!storagePathRes)
    {
        ARA_PER_LOG_ERROR() << "failed to get storagePath";
        return ara::core::Result<void>::FromError(storagePathRes.Error());
    }
    auto backupDirPath { utils::PerElementHelper::getStorageBackupDirPath(storagePathRes.Value()) };

    auto reserveResult { reserveRemoveBackupStorage(backupDirPath, sizeObserver) };
    if (reserveResult)
    {
        // Remove the backup for the given instance
        if (!FileSystemHelper::removeRecursive(backupDirPath.c_str()))
        {
            // Cancel the reserved storage we failed to use
            auto cancelResult { sizeObserver.cancelStorage(reserveResult.Value()) };
            if (!cancelResult)
            {
                ARA_PER_LOG_ERROR() << "failed to cancel storage";
                return ara::core::Result<void>::FromError(cancelResult.Error());
            }

            ARA_PER_LOG_ERROR() << "removeRecursive failed";
            return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
        else
        {
            // Confirm the successfully removed backup storage
            auto confirmResult { sizeObserver.confirmStorage(reserveResult.Value()) };
            if (!confirmResult)
            {
                ARA_PER_LOG_ERROR() << "failed to confirm storage";
                return ara::core::Result<void>::FromError(confirmResult.Error());
            }

            // remove the backup info from backupInfo map
            backupHandle->removeBackupInfo(storageConfig.specifier());

            // sync the updated backupInfo map to backups.csv
            if (!backupHandle->sync())
            {
                ARA_PER_LOG_ERROR() << "backup sync failed";
                return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
            }
        }
    }
    else
    {
        ARA_PER_LOG_ERROR() << "failed to reserve storage";
        return ara::core::Result<void>::FromError(reserveResult.Error());
    }

    return retVal;
}

ara::core::Result<uint16_t>
UpdateStrategyStorage::reserveRemoveBackupStorage(const utils::pmr::String& backupDirPath,
                                                  resource_management::SizeObserver& sizeObserver)
{
    CHRONO_MEASUREMENT;

    // Get the size occupied by the backup that we want to remove
    auto backupSize { FileSystemHelper::getOccupiedSize(backupDirPath.c_str(), FileSystemHelper::SizeKind::E_REAL_SIZE) };
    if (!backupSize)
    {
        if (backupSize.Error() != PerErrc::kFileNotFound)
        {
            ARA_PER_LOG_ERROR() << "getOccupiedSize for backup failed";
            return ara::core::Result<uint16_t>::FromError(PerErrc::kExtInternal);
        }

        backupSize = ara::core::Result<uint64_t>::FromValue(0ULL);
    }

    // Reserve storage space for removing the backup
    return sizeObserver.reserveStorage(-static_cast<int64_t>(backupSize.Value()));
}

ara::core::Result<void>
UpdateStrategyStorage::updatePersistentData()
{
    CHRONO_MEASUREMENT;
    return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
}

}  // namespace update_and_install
