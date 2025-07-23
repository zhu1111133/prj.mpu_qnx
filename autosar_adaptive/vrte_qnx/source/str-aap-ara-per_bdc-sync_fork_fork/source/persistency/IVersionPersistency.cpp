/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "IVersionPersistency.h"
#include "VersionNumber.h"
#include "ipersistency_file_storage.h"
#include "ipersistency_keyvalue_storage.h"
#include "persistency_container.h"
#include "persistency_storage_info.h"

#include "update_and_install/backup_file_info.h"
#include "utils/chrono_measurement.h"
#include "utils/environment.h"
#include "utils/file_system_helper.h"
#include "utils/global_constants.h"

#include <ara/core/pmr/memory_resource.h>

namespace persistency
{

using ara::core::Result;
using persistency::PersistencyContainer;
using persistency::PersistencyStorageInfo;

using utils::Environment;
using utils::FileSystemHelper;

using ara::per::PerErrc;

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: 3 * VERSION_MAX
// RULECHECKER_comment(1, 2, check_max_control_nesting_depth, "Nested conditionals formatted clearly, make understanding intention easier for reviewers.", true);
ara::core::Result<EUpdateStrategy>
comparePersistencyVersion(const config::Storage& storageConfig)
{
    CHRONO_MEASUREMENT;

    ara::core::pmr::polymorphic_allocator<void> alloc { GLOBAL_MEM::get().get_memory_resource() };

    // executable version
    utils::pmr::String currentExecVersion { Environment::executableVersion(), alloc };

    // Storage version
    utils::pmr::String currentStorageVersion { storageConfig.version(), alloc };
    if (currentStorageVersion.empty())
    {
        ARA_PER_LOG_ERROR() << "currentStorageVersion is empty!";
        return ara::core::Result<EUpdateStrategy>::FromError(PerErrc::kExtInternal);
    }

    ARA_PER_LOG_INFO() << "Current versions : Executable: " << currentExecVersion
                       << ", Storage : " << currentStorageVersion;

    auto storageList { PersistencyStorageInfo::getStorageListHandle() };

    if (storageList)
    {
        if (storageList.Value()->hasStorageInfo(storageConfig.specifier()).Value())
        {
            utils::pmr::String storedStorageVersion
            {
                storageList.Value()->getStorageVersion(storageConfig.specifier()).Value(), alloc
            };
            utils::pmr::String storedExecVersion { storageList.Value()->getExecVersion(storageConfig.specifier()).Value() };

            auto versionChecker { make_sharedVersionChecker() };

            if (!versionChecker)
            {
                ARA_PER_LOG_ERROR() << "version checker creation failed!";
                return ara::core::Result<EUpdateStrategy>::FromError(PerErrc::kExtInternal);
            }

            auto compareStorageResult { versionChecker->compareVersions(currentStorageVersion, storedStorageVersion) };
            auto compareExecResult { versionChecker->compareVersions(currentExecVersion, storedExecVersion) };

            ARA_PER_LOG_INFO() << "Persisted version available: (equal = 0, newer = 1, older = 2, invalid = 3)";
            ARA_PER_LOG_INFO()
                << "compare StorageVersion: "
                << static_cast<std::underlying_type<IVersionChecker::EComparisonResult>::type>(compareStorageResult);
            ARA_PER_LOG_INFO()
                << "compare ExecVersion = "
                << static_cast<std::underlying_type<IVersionChecker::EComparisonResult>::type>(compareExecResult);

            if ((IVersionChecker::EComparisonResult::invalid == compareStorageResult) ||
                (IVersionChecker::EComparisonResult::invalid == compareExecResult))
            {
                ARA_PER_LOG_INFO() << "Version(s) are invalid";
                return ara::core::Result<EUpdateStrategy>::FromValue(EUpdateStrategy::invalid);
            }
            else if ((IVersionChecker::EComparisonResult::newer == compareStorageResult) ||
                     (IVersionChecker::EComparisonResult::newer == compareExecResult))
            {
                ARA_PER_LOG_INFO() << "Version(s) are newer - update";
                return ara::core::Result<EUpdateStrategy>::FromValue(EUpdateStrategy::update);
            }
            else if (IVersionChecker::EComparisonResult::older == compareStorageResult)
            {
                ARA_PER_LOG_INFO() << "Version(s) are older - restore";
                return ara::core::Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore);
            }
            else if (IVersionChecker::EComparisonResult::equal == compareStorageResult)
            {
                ARA_PER_LOG_INFO() << "Version(s) are equal - remove_backup";
                return ara::core::Result<EUpdateStrategy>::FromValue(EUpdateStrategy::remove_backup);
            }
            else
            {
                ARA_PER_LOG_ERROR() << "Can't determine the Version(s) status";
                return ara::core::Result<EUpdateStrategy>::FromError(PerErrc::kExtInternal);
            }
        }
        else
        {
            ARA_PER_LOG_INFO() << "Persisted version not available - install";
            return ara::core::Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install);
        }
    }
    else
    {
        ARA_PER_LOG_ERROR() << "getStorageListHandle failed!";
        return ara::core::Result<EUpdateStrategy>::FromError(PerErrc::kExtInternal);
    }
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: 2 * VERSION_MAX
ara::core::Result<void>
updatePersistencyStorageInfo(const config::Storage& storageConfig)
{
    CHRONO_MEASUREMENT;
    ara::core::pmr::polymorphic_allocator<void> alloc { GLOBAL_MEM::get().get_memory_resource() };

    // executable version
    utils::pmr::String currentExecVersion { Environment::executableVersion(), alloc };

    // Storage version
    utils::pmr::String currentStorageVersion { storageConfig.version(), alloc };
    if (currentStorageVersion.empty())
    {
        ARA_PER_LOG_ERROR() << "currentStorageVersion is empty!";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }

    auto storageList { PersistencyStorageInfo::getStorageListHandle() };

    if (storageList)
    {
        storageList.Value()->setStorageInfo(storageConfig, currentExecVersion, currentStorageVersion);
        return ara::core::Result<void>::FromValue();
    }
    else
    {
        ARA_PER_LOG_ERROR() << "getStorageListHandle failed";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }
}

ara::core::Result<void>
savePersistencyStorageInfo()
{
    CHRONO_MEASUREMENT;
    auto storageList { PersistencyStorageInfo::getStorageListHandle() };

    if (storageList)
    {
        auto syncres { storageList.Value()->syncListToStorage() };
        if (!syncres)
        {
            ARA_PER_LOG_ERROR() << "syncListToStorage failed";
            return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
        return ara::core::Result<void>::FromValue();
    }
    else
    {
        ARA_PER_LOG_ERROR() << "getStorageListHandle failed";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }
}

// RULECHECKER_comment(1, 2, check_max_control_nesting_depth, "Nested conditionals formatted clearly, make understanding intention easier for reviewers.", true)
ara::core::Result<void>
cleanUpPersistencyStorageInfo()
{
    CHRONO_MEASUREMENT;

    Result<void> retValue { Result<void>::FromValue() };

    auto storageListRes { PersistencyStorageInfo::getStorageListHandle() };

    if (!storageListRes)
    {
        ARA_PER_LOG_ERROR() << "getStorageListHandle failed";
        retValue.EmplaceError(storageListRes.Error());
        return retValue;
    }

    auto storageList { storageListRes.Value() };

    auto keyList { storageList->getAllListKeys() };

    if (!keyList)
    {
        ARA_PER_LOG_ERROR() << "getAllListKeys failed";
        retValue.EmplaceError(PerErrc::kExtInternal);
        return retValue;
    }

    for (uint64_t i { 0U }; (retValue) && (i < keyList.Value().size()); i++)
    {
        // convert string Value instanceKey to ara::core::InstanceSpecifier instance
        ara::core::InstanceSpecifier instance { keyList.Value()[i] };

        // check if instance from PersistencyStorageListInfo exist in persistencyFsMap or persistencyKvsMap
        // if doesn't exist in both delete the storage and remove its storage info from PersistencyStorageListInfo
        if (!PersistencyContainer::containsFs(instance) && !PersistencyContainer::containsKvs(instance))
        {
            auto uriPath { storageList->getUri(instance) };

            if (!uriPath)
            {
                ARA_PER_LOG_ERROR() << "getUri failed for : " << instance.ToString();
                retValue.EmplaceError(uriPath.Error());
            }
            else
            {
                // remove the uriPath of storage
                if (!FileSystemHelper::removeRecursive(uriPath.Value().c_str()))
                {
                    ARA_PER_LOG_ERROR() << "removeRecursive failed for : " << uriPath.Value();
                    retValue.EmplaceError(PerErrc::kExtInternal);
                }
                else
                {
                    // remove the storage info from PersistencyStorageListInfo
                    if (!storageList->remove(instance))
                    {
                        ARA_PER_LOG_ERROR() << "PersistencyStorageInfo::remove failed!";
                        retValue.EmplaceError(PerErrc::kExtInternal);
                    }
                }
            }
        }
    }
    return retValue;
}

ara::core::Result<EUpdateStrategy>
compareBackupVersion(const config::Storage& storageConfig)
{
    CHRONO_MEASUREMENT;

    // Storage version
    ara::core::StringView currentStorageVersion { storageConfig.version() };
    if (currentStorageVersion.empty())
    {
        ARA_PER_LOG_ERROR() << "currentStorageVersion is empty!";
        return ara::core::Result<EUpdateStrategy>::FromError(PerErrc::kExtInternal);
    }

    // get BackupInfo handle Result
    auto backUpHandleRes { update_and_install::BackupInfo::getBackupHandle() };
    if (!backUpHandleRes)
    {
        ARA_PER_LOG_ERROR() << "getBackupHandle failed";
        return ara::core::Result<EUpdateStrategy>::FromError(PerErrc::kExtInternal);
    }

    // get the backupHandle
    auto backUpHandle { backUpHandleRes.Value() };

    // check if stored info is present in backup
    if (backUpHandle->hasBackupInfo(storageConfig.specifier()))
    {
        auto storedStorageVersion { backUpHandle->getStorageVersion(storageConfig.specifier()).Value() };

        if (storedStorageVersion.empty())
        {
            ARA_PER_LOG_ERROR() << "storedStorageVersion is empty";
            return ara::core::Result<EUpdateStrategy>::FromError(PerErrc::kExtInternal);
        }

        auto versionChecker { make_sharedVersionChecker() };
        if (!versionChecker)
        {
            ARA_PER_LOG_ERROR() << "version checker creation failed!";
            return ara::core::Result<EUpdateStrategy>::FromError(PerErrc::kExtInternal);
        }

        if (IVersionChecker::EComparisonResult::equal ==
            versionChecker->compareVersions(currentStorageVersion, storedStorageVersion))
        {
            ARA_PER_LOG_INFO() << "Storage.Version is equal - restore";
            return ara::core::Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore);
        }
        else
        {
            ARA_PER_LOG_INFO() << "Storage.Version is not equal - install";
            return ara::core::Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install);
        }
    }
    else
    {
        ARA_PER_LOG_ERROR() << "no backup found for StorageVersion : " << currentStorageVersion;
        return ara::core::Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install);
    }
}

}  // namespace persistency
