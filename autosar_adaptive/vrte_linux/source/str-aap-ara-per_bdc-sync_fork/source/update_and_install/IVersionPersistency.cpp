/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "IVersionPersistency.h"
#include "VersionNumber.h"
#include "backup_file_info.h"

#include "persistency/ipersistency_file_storage.h"
#include "persistency/ipersistency_keyvalue_storage.h"
#include "persistency/persistency_container.h"
#include "persistency/persistency_storage_info.h"
#include "utils/chrono_measurement.h"
#include "utils/file_system_helper.h"

namespace update_and_install
{

using ara::core::Result;
using ara::core::String;
using persistency::PersistencyContainer;
using persistency::PersistencyStorageInfo;

using utils::FileSystemHelper;
using utils::Log;
using utils::make_ExecutionClientExt;

using ara::per::PerErrc;

ara::core::Result<EUpdateStrategy>
comparePersistencyVersion(const config::Storage& storageConfig)
{
    CHRONO_MEASUREMENT;

    // executable version
    String currentExecVersion = make_ExecutionClientExt()->GetExecutableVersion();

    // SW Cluster version
    String currentSWCVersion { storageConfig.version() };

    if (currentSWCVersion.empty())
    {
        Log.LogError() << "comparePersistencyVersion - getCurrentSWCVersions failed!";
        return ara::core::Result<EUpdateStrategy>::FromError(PerErrc::kExtInternal);
    }

    Log.LogInfo() << "Current versions : Executable: " << currentExecVersion << ", SW Cluster : " << currentSWCVersion;

    auto storageList = PersistencyStorageInfo::getStorageListHandle();

    if (storageList)
    {
        if (storageList.Value()->hasStorageInfo(storageConfig.specifier()).Value())
        {
            auto storedSWCVersion = storageList.Value()->getSwcVersion(storageConfig.specifier()).Value();
            auto storedExecVersion = storageList.Value()->getExecVersion(storageConfig.specifier()).Value();

            auto versionChecker = make_sharedVersionChecker();

            if (!versionChecker)
            {
                Log.LogError() << "comparePersistencyVersion - version checker creation failed!";
                return ara::core::Result<EUpdateStrategy>::FromError(PerErrc::kExtInternal);
            }

            auto compareSWCResult = versionChecker->compareVersions(currentSWCVersion, storedSWCVersion);
            auto compareExecResult = versionChecker->compareVersions(currentExecVersion, storedExecVersion);

            Log.LogInfo() << "Persisted version available: (equal = 0, newer = 1, older = 2, invalid = 3)";
            Log.LogInfo()
                << "compare SwCVersion: "
                << static_cast<std::underlying_type<IVersionChecker::EComparisonResult>::type>(compareSWCResult);
            Log.LogInfo()
                << "compare ExecVersion = "
                << static_cast<std::underlying_type<IVersionChecker::EComparisonResult>::type>(compareExecResult);

            if ((IVersionChecker::EComparisonResult::invalid == compareSWCResult) ||
                (IVersionChecker::EComparisonResult::invalid == compareExecResult))
            {
                Log.LogInfo() << "comparePersistencyVersion - Version(s) are invalid";
                return ara::core::Result<EUpdateStrategy>::FromValue(EUpdateStrategy::invalid);
            }
            else if ((IVersionChecker::EComparisonResult::newer == compareSWCResult) ||
                     (IVersionChecker::EComparisonResult::newer == compareExecResult))
            {
                Log.LogInfo() << "comparePersistencyVersion - Version(s) are newer - update";
                return ara::core::Result<EUpdateStrategy>::FromValue(EUpdateStrategy::update);
            }
            else if (IVersionChecker::EComparisonResult::older == compareSWCResult)
            {
                Log.LogInfo() << "comparePersistencyVersion - Version(s) are older - restore";
                return ara::core::Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore);
            }
            else if (IVersionChecker::EComparisonResult::equal == compareSWCResult)
            {
                Log.LogInfo() << "comparePersistencyVersion - Version(s) are equal - remove_backup";
                return ara::core::Result<EUpdateStrategy>::FromValue(EUpdateStrategy::remove_backup);
            }
            else
            {
                Log.LogError() << "comparePersistencyVersion - Can't determine the Version(s) status";
                return ara::core::Result<EUpdateStrategy>::FromError(PerErrc::kExtInternal);
            }
        }
        else
        {
            Log.LogInfo() << "comparePersistencyVersion - Persisted version not available - install";
            return ara::core::Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install);
        }
    }
    else
    {
        Log.LogError() << "comparePersistencyVersion - getStorageListHandle failed!";
        return ara::core::Result<EUpdateStrategy>::FromError(PerErrc::kExtInternal);
    }
}

ara::core::Result<void>
updatePersistencyStorageInfo(const config::Storage& storageConfig)
{
    CHRONO_MEASUREMENT;

    // executable version
    String currentExecVersion = make_ExecutionClientExt()->GetExecutableVersion();

    // SW Cluster version
    String currentSWCVersion { storageConfig.version() };

    if (currentSWCVersion.empty())
    {
        Log.LogError() << "updatePersistencyStorageInfo - getCurrentSWCVersions failed!";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }

    auto storageList = PersistencyStorageInfo::getStorageListHandle();

    if (storageList)
    {
        storageList.Value()->setStorageInfo(storageConfig, currentExecVersion, currentSWCVersion);
        return ara::core::Result<void>::FromValue();
    }
    else
    {
        Log.LogError() << "updatePersistencyStorageInfo - getStorageListHandle failed";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }
}

ara::core::Result<void>
savePersistencyStorageInfo()
{
    CHRONO_MEASUREMENT;
    auto storageList = PersistencyStorageInfo::getStorageListHandle();

    if (storageList)
    {
        auto syncres = storageList.Value()->syncListToStorage();
        if (!syncres)
        {
            Log.LogError() << "updateandinstall::savePersistencyStorageInfo - syncListToStorage failed";
            return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
        return ara::core::Result<void>::FromValue();
    }
    else
    {
        Log.LogError() << "updateandinstall::savePersistencyStorageInfo - getStorageListHandle failed";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }
}

ara::core::Result<void>
cleanUpPersistencyStorageInfo()
{
    CHRONO_MEASUREMENT;

    Result<void> retValue = Result<void>::FromValue();

    auto storageListRes = PersistencyStorageInfo::getStorageListHandle();

    if (!storageListRes)
    {
        Log.LogError() << "updateandinstall::cleanUpPersistencyStorageInfo - getStorageListHandle failed";
        retValue.EmplaceError(storageListRes.Error());
        return retValue;
    }

    auto storageList = storageListRes.Value();

    auto keyList = storageList->getAllListKeys();

    if (!keyList)
    {
        Log.LogError() << "updateandinstall::cleanUpPersistencyStorageInfo - getAllListKeys failed";
        retValue.EmplaceError(PerErrc::kExtInternal);
        return retValue;
    }

    for (auto i = 0U; (retValue) && (i < keyList.Value().size()); i++)
    {
        // convert string Value instanceKey to ara::core::InstanceSpecifier instance
        ara::core::InstanceSpecifier instance(keyList.Value()[i]);

        // check if instance from PersistencyStorageListInfo exist in persistencyFsMap or persistencyKvsMap
        // if doesn't exist in both delete the storage and remove its storage info from PersistencyStorageListInfo
        if (!PersistencyContainer::getFs(instance).has_value() && !PersistencyContainer::getKvs(instance).has_value())
        {

            auto uriPath = storageList->getUri(instance);

            if (!uriPath)
            {
                Log.LogError() << "updateandinstall::cleanUpPersistencyStorageInfo - getUri failed for : "
                               << instance.ToString();
                retValue.EmplaceError(uriPath.Error());
            }
            else
            {
                // remove the uriPath of storage
                if (!FileSystemHelper::removeRecursive(uriPath.Value().c_str()))
                {
                    Log.LogError() << "updateandinstall::cleanUpPersistencyStorageInfo - removeRecursive failed for : "
                                   << uriPath.Value();
                    retValue.EmplaceError(PerErrc::kExtInternal);
                }
                else
                {
                    // remove the storage info from PersistencyStorageListInfo
                    if (!storageList->remove(instance))
                    {
                        Log.LogError() << "updateandinstall::cleanUpPersistencyStorageInfo - "
                                          "PersistencyStorageInfo::remove failed!";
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

    // SW Cluster version
    String currentSWCVersion { storageConfig.version() };

    if (currentSWCVersion.empty())
    {
        Log.LogError() << "updateandinstall::compareBackupVersion - getCurrentSWCVersions failed!";
        return ara::core::Result<EUpdateStrategy>::FromError(PerErrc::kExtInternal);
    }

    // get BackupInfo handle Result
    auto backUpHandleRes = BackupInfo::getBackupHandle();
    if (!backUpHandleRes)
    {
        Log.LogError() << "updateandinstall::compareBackupVersion - getBackupHandle failed";
        return ara::core::Result<EUpdateStrategy>::FromError(PerErrc::kExtInternal);
    }

    // get the backupHandle
    auto backUpHandle = backUpHandleRes.Value();

    // check if stored info is present in backup
    if (backUpHandle->hasBackupInfo(storageConfig.specifier()))
    {
        auto storedSWCVersion = backUpHandle->getSwcVersion(storageConfig.specifier()).Value();

        if (storedSWCVersion.empty())
        {
            Log.LogError() << "updateandinstall::compareBackupVersion - storedSWCVersion is empty";
            return ara::core::Result<EUpdateStrategy>::FromError(PerErrc::kExtInternal);
        }

        auto versionChecker = make_sharedVersionChecker();
        if (!versionChecker)
        {
            Log.LogError() << "updateandinstall::compareBackupVersion - version checker creation failed!";
            return ara::core::Result<EUpdateStrategy>::FromError(PerErrc::kExtInternal);
        }

        if (IVersionChecker::EComparisonResult::equal ==
            versionChecker->compareVersions(currentSWCVersion, storedSWCVersion))
        {
            Log.LogInfo() << "updateandinstall::compareBackupVersion - SoftwareCluster.Version is equal - restore";
            return ara::core::Result<EUpdateStrategy>::FromValue(EUpdateStrategy::restore);
        }
        else
        {
            Log.LogInfo() << "updateandinstall::compareBackupVersion - SoftwareCluster.Version is not equal - install";
            return ara::core::Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install);
        }
    }
    else
    {
        Log.LogError() << "updateandinstall::compareBackupVersion - no backup found for SoftwareClusterVersion : "
                       << currentSWCVersion;
        return ara::core::Result<EUpdateStrategy>::FromValue(EUpdateStrategy::install);
    }
}

}  // namespace update_and_install
