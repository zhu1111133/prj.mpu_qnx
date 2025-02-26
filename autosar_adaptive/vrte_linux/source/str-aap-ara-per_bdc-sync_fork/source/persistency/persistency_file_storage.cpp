/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "persistency_file_storage.h"
#include "persistency_storage_info.h"

#include "file_storage/file_state_info.h"
#include "file_storage/file_storage_impl.h"
#include "persistency/persistency_storage_info.h"
#include "resource_management/size_observer.h"
#include "update_and_install/IVersionPersistency.h"
#include "update_and_install/updatestrategy_filestorage.h"
#include "utils/chrono_measurement.h"
#include "utils/file_system_helper.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"

#include <ara/per/file_storage.h>
#include <ara/per/per_error_domain.h>
#include <ara/per/persistency_callback.h>
#include <ara/per/shared_handle.h>

#include <ara/core/instance_specifier.h>
#include <ara/core/result.h>

#include <cstdint>

namespace persistency
{

using namespace ara::per;
using namespace ara::core;

using utils::FileSystemHelper;
using utils::Log;
using utils::PerElementHelper;

PersistencyFileStorage::PersistencyFileStorage(const config::FileStorage& fsConfig)
    : m_fileStorage { nullptr }
    , m_fsConfig(fsConfig)
    , m_error {}
    , m_mutexGuard {}
    , m_storageLock(ELockType::unlocked)
{
    CHRONO_MEASUREMENT;

    // make SizeObserver
    m_sizeObserver = makeSizeObserver(fsConfig);
    if (!m_sizeObserver)
    {
        Log.LogError() << "PersistencyFileStorage::" << __func__ << "creation of SizeObserver failed";
        m_error.EmplaceError(PerErrc::kExtInternal);
        return;
    }

    m_fileStateInfo = std::make_shared<file_storage::FileStateInfo>(fsConfig.mainDeploymentUri().data(), m_sizeObserver);
    if (!m_fileStateInfo->isValid())
    {
        Log.LogError() << "PersistencyFileStorage::" << __func__ << "failed to initialise FileStateInfo";
        m_error.EmplaceError(ara::per::PerErrc::kNotInitialized);
        return;
    }

    m_fileStorage = std::make_shared<file_storage::FileStorageImpl>(fsConfig, m_fileStateInfo, m_sizeObserver);
    // after overloading malloc in a test and returning a null pointer, an exception was thrown
    // after overloading the new operator in a test and returning a null pointer, the "make_shared" itself crashes
    // So this check seems to be unreachable
    if (!m_fileStorage)
    {
        Log.LogError() << "PersistencyFileStorage ctor - factory creation failed";
        m_error.EmplaceError(PerErrc::kExtInternal);
        return;
    }
    else if (!m_fileStorage->valid().HasValue())
    {
        Log.LogError() << ARA_PER_PRETTY_FUNCTION << " factory init failed";
        m_error.EmplaceError(m_fileStorage->valid().Error());
        return;
    }
    else  // required by MISRA 6-4-2
    { }
}

// Interface IPersistencyStorage
ara::core::Result<void>
PersistencyFileStorage::recover()
{
    CHRONO_MEASUREMENT;
    // Try to acquire a lock
    if (!acquireLock())
    {
        Log.LogError() << "PersistencyFileStorage::recover - FS open or another operation is already active";
        return ara::core::Result<void>::FromError(ara::per::PerErrc::kResourceBusy);
    }

    ara::core::Result<void> retVal = ara::core::Result<void>::FromValue();

    // Before attempting to recover, check if the storage exists in the filesystem
    auto userDataDirPath = PerElementHelper::getStorageUserDataPath(m_fsConfig.mainDeploymentUri().data());
    if (FileSystemHelper::getFileType(userDataDirPath.c_str()) != FileSystemHelper::FileType::E_IS_DIRECTORY)
    {
        releaseLock();
        Log.LogError() << "PersistencyFileStorage::" << __func__ << "storage directory does not exist in the filesystem";
        return ara::core::Result<void>::FromError(PerErrc::kExtRecoveryFailed);
    }

    auto getAllFileNamesRes = m_fileStorage->GetAllFileNames();
    if (!getAllFileNamesRes)
    {
        releaseLock();
        Log.LogError() << "PersistencyFileStorage::" << __func__ << "failed to get file names";
        return ara::core::Result<void>::FromError(getAllFileNamesRes.Error());
    }

    auto listOfFile = getAllFileNamesRes.Value();

    // remove all the files of storage
    for (auto i = 0U; (i < listOfFile.size()) && (retVal); i++)
    {
        if (!m_fileStorage->RecoverFile(listOfFile[i]))  // remove the file from filestorage
        {
            Log.LogError() << "PersistencyFileStorage::recover - file recover failed";
            retVal.EmplaceError(PerErrc::kExtInternal);
        }
    }

    releaseLock();

    return retVal;
}

ara::core::Result<void>
PersistencyFileStorage::reset()
{
    CHRONO_MEASUREMENT;
    ara::core::Result<void> retVal = ara::core::Result<void>::FromValue();

    auto getAllFileNamesRes = m_fileStorage->GetAllFileNames();
    if (!getAllFileNamesRes)
    {
        Log.LogError() << "PersistencyFileStorage::" << __func__ << "failed to get file names";
        return ara::core::Result<void>::FromError(getAllFileNamesRes.Error());
    }

    auto listOfFile = getAllFileNamesRes.Value();

    // Try to acquire a lock
    if (!acquireLock())
    {
        Log.LogError() << "PersistencyFileStorage::reset - FS open or another operation is already active";
        return ara::core::Result<void>::FromError(ara::per::PerErrc::kResourceBusy);
    }
    // remove all the files of storage
    for (auto i = 0U; (i < listOfFile.size()) && (retVal); i++)
    {
        if (!m_fileStorage->DeleteFile(listOfFile[i]))  // remove the file from filestorage
        {
            Log.LogError() << "PersistencyFileStorage::reset - file delete failed";
            retVal.EmplaceError(PerErrc::kExtInternal);
        }
    }

    if (!retVal)
    {
        releaseLock();
        return retVal;
    }

    // reset the  file storage with files from manifest with their initial content
    for (auto&& fileConfig : m_fsConfig.fileElements())
    {
        if (fileConfig.contentUri().has_value())
        {
            retVal = m_fileStorage->ResetFile(fileConfig.name());
            if (!retVal.HasValue())
            {
                break;
            }
        }
    }

    releaseLock();
    return retVal;
}

ara::core::Result<void>
PersistencyFileStorage::restoreBackupHelper() const
{
    // will throw bad_alloc if failed
    auto update = update_and_install::makeUpdateStrategy(m_fsConfig, m_fileStorage);

    auto versionResult = Result<void>::FromValue();

    // restore the stored backup
    if (update->restoreBackup(m_fsConfig, m_sizeObserver))
    {
        // update the Storage Info
        if (!update_and_install::updatePersistencyStorageInfo(m_fsConfig))
        {
            Log.LogError() << "PersistencyFileStorage::restoreBackupHelper - updatePersistencyStorageInfo failed";
            versionResult.EmplaceError(PerErrc::kExtInternal);
        }
    }
    else
    {
        Log.LogError() << "PersistencyFileStorage::restoreBackupHelper- restoreBackup failed";
        versionResult.EmplaceError(PerErrc::kExtInternal);
    }

    return versionResult;
}

ara::core::Result<void>
PersistencyFileStorage::updatePersistentDataHelper() const
{
    // will throw bad_alloc if failed
    auto update = update_and_install::makeUpdateStrategy(m_fsConfig, m_fileStorage);

    auto versionResult = Result<void>::FromValue();

    if (!update->updatePersistentData())
    {
        Log.LogError() << "PersistencyFileStorage::updatePersistentDataHelper: updatePersistentData failed - roll "
                          "back";
        versionResult.EmplaceError(PerErrc::kExtInternal);
    }
    else
    {
        if (!update_and_install::updatePersistencyStorageInfo(m_fsConfig))
        {
            Log.LogError() << "PersistencyFileStorage::updatePersistentDataHelper:  - updatePersistencyStorageInfo "
                              "failed";
            versionResult.EmplaceError(PerErrc::kExtInternal);
        }
    }

    return versionResult;
}

ara::core::Result<void>
PersistencyFileStorage::update(bool appInitiatedRecoveryInProgress)
{
    CHRONO_MEASUREMENT;
    (void)appInitiatedRecoveryInProgress;
    // No locking needed - the lock was acquired already one level above
    // will throw bad_alloc if failed
    auto update = update_and_install::makeUpdateStrategy(m_fsConfig, m_fileStorage);

    // check versions and figure out if update/install is needed
    auto version = update_and_install::comparePersistencyVersion(m_fsConfig);
    if (!version)
    {
        Log.LogError() << "PersistencyFileStorage::update error in comparePersistencyVersion";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }

    auto versionResult = ara::core::Result<void>::FromValue();

    // Get the path to the user data directory where the files are located
    const ara::core::String userDataPath =
        PerElementHelper::getStorageUserDataPath(m_fsConfig.mainDeploymentUri().data());

    auto getAllFileNamesRes = m_fileStorage->GetAllFileNames();
    if (!getAllFileNamesRes.HasValue())
    {
        Log.LogError() << "PersistencyFileStorage::" << __func__ << "failed to get file names";
        return ara::core::Result<void>::FromError(getAllFileNamesRes.Error());
    }

    ara::core::Vector<String> listOfFilePaths;
    for (const auto& name : getAllFileNamesRes.Value())
    {
        String str { userDataPath };
        str += PerElementHelper::fileSep;
        str += name;
        listOfFilePaths.push_back(str);
    }

    switch (version.Value())
    {
        case update_and_install::EUpdateStrategy::update:
            Log.LogDebug() << "PersistencyFileStorage::update - update";

            // backing up
            versionResult = update->createBackup(m_fsConfig, m_sizeObserver);
            if (!versionResult)
            {
                // backup failed - abort
                Log.LogError() << "PersistencyFileStorage::update ,update - createBackup failed";
            }
            else
            {
                // install the data from manifest
                versionResult = updatePersistentDataHelper();
                m_fileStateInfo->matchFileStateInfoAndStorage(file_storage::FileStateInfoEvent::kUpdate, listOfFilePaths);

                if (versionResult)
                {
                    // call registered callback
                    PersistencyCallback::CallApplicationDataUpdateCallback(m_fsConfig.specifier());
                }
            }
            break;
        case update_and_install::EUpdateStrategy::install:
            Log.LogDebug() << "PersistencyFileStorage::update - install";
            // install the data from manifest
            versionResult = updatePersistentDataHelper();
            m_fileStateInfo->matchFileStateInfoAndStorage(file_storage::FileStateInfoEvent::kInstall);
            break;
        case update_and_install::EUpdateStrategy::restore:
            Log.LogDebug() << "PersistencyFileStorage::update - restore";
            {
                // compare backup version and figure out if restore/install is needed
                auto backupVersionRes = update_and_install::compareBackupVersion(m_fsConfig);
                if (!backupVersionRes)
                {
                    // compareBackupVersion failed - abort
                    versionResult.EmplaceError(backupVersionRes.Error());
                    Log.LogError() << "PersistencyFileStorage::update , restore - compareBackupVersion failed";
                }
                else if (backupVersionRes.Value() == update_and_install::EUpdateStrategy::restore)
                {
                    // restore backup
                    versionResult = restoreBackupHelper();
                    m_fileStateInfo->matchFileStateInfoAndStorage(file_storage::FileStateInfoEvent::kRecover);
                }
                else
                {
                    // install the data from manifest
                    versionResult = updatePersistentDataHelper();
                    m_fileStateInfo->matchFileStateInfoAndStorage(file_storage::FileStateInfoEvent::kRecover);
                }
            }
            break;
        case update_and_install::EUpdateStrategy::invalid:
            Log.LogError() << "PersistencyFileStorage::update - invalid";
            versionResult.EmplaceError(PerErrc::kExtInternal);
            break;
        case update_and_install::EUpdateStrategy::remove_backup:
            Log.LogDebug() << "PersistencyFileStorage::update - remove_backup";
            // remove backup if exists
            versionResult = update->removeBackup(m_fsConfig, m_sizeObserver);
            break;
        default:
            Log.LogError() << "PersistencyFileStorage::update invalid EUpdateStrategy case";
            versionResult.EmplaceError(PerErrc::kExtInternal);
            break;
    }

    return versionResult;
}

ara::core::Result<void>
PersistencyFileStorage::remove()
{
    CHRONO_MEASUREMENT;
    auto result = Result<void>::FromError(PerErrc::kExtInternal);

    // remove all the files of storage

    auto getAllFileNamesRes = m_fileStorage->GetAllFileNames();
    if (!getAllFileNamesRes)
    {
        Log.LogError() << "PersistencyFileStorage::" << __func__ << "failed to get file names";
        return ara::core::Result<void>::FromError(getAllFileNamesRes.Error());
    }

    auto listOfFile = getAllFileNamesRes.Value();
    for (auto i = 0U; (i < listOfFile.size()); i++)
    {
        if (!m_fileStorage->DeleteFile(listOfFile[i]))  // remove the file from filestorage
        {
            Log.LogError() << "PersistencyFileStorage::remove - file delete failed";
            return result;
        }
    }

    // Reset the size observer
    m_sizeObserver->reset();

    const ara::core::String storageDirPath = m_fsConfig.mainDeploymentUri().data();

    // Remove the whole storage directory
    if (!FileSystemHelper::removeRecursive(storageDirPath.c_str()))
    {
        Log.LogError() << "PersistencyFileStorage::remove - removeRecursive failed for : " << storageDirPath;
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    // get the PersistencyStorageInfo handle
    auto storageList = PersistencyStorageInfo::getStorageListHandle();
    if (storageList)
    {
        // remove Info from PersistencyStorageInfo List
        // and call sync
        if (!storageList.Value()->remove(m_fsConfig.specifier()))
        {
            Log.LogError() << "PersistencyFileStorage::remove - PersistencyStorageInfo::remove failed!";
            return result;
        }
        if (!storageList.Value()->syncListToStorage())
        {
            Log.LogError() << "PersistencyFileStorage::remove - PersistencyStorageInfo::syncListToStorage failed!";
            return result;
        }

        // Reset FileStateInfo's internal map. The file has already been removed above when the whole storage was removed
        m_fileStateInfo->reset();

        return ara::core::Result<void>::FromValue();
    }
    else
    {
        Log.LogError() << "PersistencyFileStorage::remove - call to getStorageListHandle failed!";
        return result;
    }
}

// Interface IPersistencyFileStorage
ara::core::Result<ara::per::SharedHandle<ara::per::FileStorage>>
PersistencyFileStorage::Open()
{
    CHRONO_MEASUREMENT;
    auto result = Result<SharedHandle<FileStorage>>::FromError(PerErrc::kExtInternal);

    // Try to acquire a lock of type "open"
    if (!acquireLock(ELockRequestType::open))
    {
        Log.LogError() << "PersistencyFileStorage::Open - Another operation is already active";
        return ara::core::Result<ara::per::SharedHandle<ara::per::FileStorage>>::FromError(
            ara::per::PerErrc::kResourceBusy);
    }

    // Before opening the storage, check that the storage is intact if it has been installed before
    auto storageList = PersistencyStorageInfo::getStorageListHandle();
    if (storageList)
    {
        // If the storage has been installed before this check, there should be an entry for it in PersistencyStorageInfo
        if (!storageList.Value()->hasStorageInfo(m_fsConfig.specifier()).Value())
        {
            // If there is no entry, the storage has not been installed before and therefore cannot be corrupted
            Log.LogDebug() << "PersistencyFileStorage::" << __func__ << "new storage, no need to check integrity";
        }
        else
        {
            // The storage is configured and has initial content, so check if the storage exists on the filesystem
            auto userDataDirPath = PerElementHelper::getStorageUserDataPath(m_fsConfig.mainDeploymentUri().data());
            if (FileSystemHelper::getFileType(userDataDirPath.c_str()) != FileSystemHelper::FileType::E_IS_DIRECTORY)
            {
                // The storage does not exist on the filesystem, so integrity is corrupted
                Log.LogError() << "PersistencyFileStorage::" << __func__
                               << "storage not found on the filesystem, integrity corrupted";
                result.EmplaceError(ara::per::PerErrc::kIntegrityCorrupted);
                releaseLock();
                return result;
            }
        }
    }
    else
    {
        Log.LogError() << "PersistencyFileStorage::" << __func__ << "call to getStorageListHandle failed";
        result.EmplaceError(ara::per::PerErrc::kExtInternal);
        releaseLock();
        return result;
    }

    auto resultVoid = valid();
    if (!resultVoid)
    {
        // initialization was not successfull
        Log.LogError() << "PersistencyFileStorage::Open failed";
        result.EmplaceError(resultVoid.Error());

        // Open failed -> release lock
        releaseLock();
    }
    else
    {
        Log.LogDebug() << "PersistencyFileStorage::Open success";
        result.EmplaceValue(SharedHandle<FileStorage>(m_fileStorage));

        // Important: No releaseLock in good-case, as the FS is open now!
    }

    return result;
}

ara::core::Result<uint64_t>
PersistencyFileStorage::getSize() const
{
    CHRONO_MEASUREMENT;
    // TODO: Implementation missing
    auto result = ara::core::Result<uint64_t>::FromError(PerErrc::kExtNotImplemented);

    return result;
}

Result<uint64_t>
PersistencyFileStorage::getCurrentStorageSize() const
{
    CHRONO_MEASUREMENT;
    return m_fileStorage->GetCurrentFileStorageSize();
}

ara::core::Result<void>
PersistencyFileStorage::valid() const
{
    CHRONO_MEASUREMENT;
    return m_error;
}

bool
PersistencyFileStorage::acquireLock(ELockRequestType type)
{
    CHRONO_MEASUREMENT;
    const std::lock_guard<std::mutex> guard(m_mutexGuard);
    ELockType lock = m_storageLock.load();
    bool retVal = false;

    Log.LogDebug() << "requested FS lock of type" << static_cast<uint8_t>(type)
                   << "- current lockstate:" << static_cast<uint8_t>(lock);
    // First check if an exising Open-Lock is still valid
    // unique() returns true, when only this class is holding a ref to it
    if ((lock == ELockType::lock_open) && m_fileStorage.unique())
    {  // Storage is no longer open -> release the lock
        lock = ELockType::unlocked;

        Log.LogDebug() << "automamtically released 'open'-lock";
    }

    if (lock == ELockType::unlocked)
    {  // Lock is not taken
        // Lock according to request
        if (type == ELockRequestType::open)
        {
            lock = ELockType::lock_open;
        }
        else
        {
            lock = ELockType::lock_normal;
        }

        m_storageLock = lock;
        retVal = true;
        Log.LogDebug() << "lock acquired (type:" << static_cast<uint8_t>(type) << ")";
    }
    else if (lock == ELockType::lock_open)
    {  // If an open-lock exists, check if open was requested

        // the lock-request is successful, otherwise it is not
        retVal = (type == ELockRequestType::open);
        Log.LogDebug() << "'open'-lock exists - returning " << (retVal ? "true" : "false") << "";
    }
    else
    {
        // Lock is already taken
        retVal = false;
        Log.LogDebug() << "lock failed (type:" << static_cast<uint8_t>(type) << ")";
    }

    return retVal;
}

void
PersistencyFileStorage::releaseLock()
{
    CHRONO_MEASUREMENT;
    const std::lock_guard<std::mutex> guard(m_mutexGuard);

    m_storageLock = ELockType::unlocked;
}

// factory method will be implemented in the derived class/mocked class in case of testing
std::shared_ptr<IPersistencyFileStorage>
make_FileStorage(const config::FileStorage& fsConfig)
{
    CHRONO_MEASUREMENT;
    auto result = ara::core::Result<ara::per::SharedHandle<IPersistencyFileStorage>>::FromError(
        ara::per::PerErrc::kNotInitialized);

    std::shared_ptr<PersistencyFileStorage> fileStorage = std::make_shared<PersistencyFileStorage>(fsConfig);

    if (fileStorage->valid())
    {
        Log.LogDebug() << "PersistencyFileStorage make_FileStorage success";
        return fileStorage;
    }
    else
    {
        Log.LogError() << "PersistencyFileStorage make_FileStorage failed";
    }

    return nullptr;
}

}  // namespace persistency
