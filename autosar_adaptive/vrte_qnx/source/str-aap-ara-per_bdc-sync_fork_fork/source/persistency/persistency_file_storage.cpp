/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "IVersionPersistency.h"
#include "persistency_file_storage.h"
#include "persistency_storage_info.h"

#include "file_storage/file_state_info.h"
#include "file_storage/file_storage_impl.h"
#include "resource_management/size_observer.h"
#include "update_and_install/updatestrategy_filestorage.h"
#include "utils/chrono_measurement.h"
#include "utils/global_constants.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"
#include "utils/pmr.h"

#include "ara/per/handle_factory.h"
#include <ara/per/file_storage.h>
#include <ara/per/per_error_domain.h>
#include <ara/per/persistency_callback.h>
#include <ara/per/shared_handle.h>

#include <ara/core/instance_specifier.h>
#include <ara/core/pmr/memory_resource.h>
#include <ara/core/result.h>

#include <cstdint>

namespace persistency
{

using namespace ara::per;

using ara::per::RecoveryReportKind;
using utils::FileSystemHelper;
using utils::PerElementHelper;

PersistencyFileStorage::PersistencyFileStorage(const config::FileStorage& fsConfig)
    : IPersistencyFileStorage {}
    , m_fileStorage { nullptr }
    , m_fsConfig(fsConfig)
    , m_error {}
    , m_isInstalled(false)
    , m_mutexGuard {}
    , m_storageLock(ELockType::unlocked)
{
    CHRONO_MEASUREMENT;

    // make SizeObserver
    m_sizeObserver = makeSizeObserver(fsConfig);
    if (!m_sizeObserver)
    {
        ARA_PER_LOG_ERROR() << "creation of SizeObserver failed";
        m_error.EmplaceError(PerErrc::kExtInternal);
        return;
    }

    m_fileStateInfo = std::make_shared<file_storage::FileStateInfo>(fsConfig.mainDeploymentUri().data(), m_sizeObserver);
    if (!m_fileStateInfo->isValid())
    {
        ARA_PER_LOG_ERROR() << "failed to initialise FileStateInfo";
        m_error.EmplaceError(ara::per::PerErrc::kExtInternal);
        return;
    }

    m_fileStorage = std::make_shared<file_storage::FileStorageImpl>(fsConfig, m_fileStateInfo, m_sizeObserver);
    if (!m_fileStorage || !m_fileStorage->valid().HasValue())
    {
        ARA_PER_LOG_ERROR() << "factory init failed";
        m_error.EmplaceError(m_fileStorage->valid().Error());
        return;
    }
}

// Interface IPersistencyStorage
ara::core::Result<void>
PersistencyFileStorage::recover()
{
    CHRONO_MEASUREMENT;
    // Try to acquire a lock
    if (!acquireLock())
    {
        ARA_PER_LOG_ERROR() << "FS open or another operation is already active";
        return ara::core::Result<void>::FromError(ara::per::PerErrc::kResourceBusy);
    }

    ara::core::Result<void> retVal { ara::core::Result<void>::FromValue() };

    // Before attempting to recover, check if the storage exists in the filesystem
    utils::pmr::String userDataDirPath { PerElementHelper::getStorageUserDataPath(
        utils::pmr::String(m_fsConfig.mainDeploymentUri().data(), m_alloc)) };
    if (FileSystemHelper::getFileType(userDataDirPath.c_str()) != FileSystemHelper::FileType::E_IS_DIRECTORY)
    {
        releaseLock();
        ARA_PER_LOG_ERROR() << "storage directory" << userDataDirPath << "does not exist in the filesystem";
        return ara::core::Result<void>::FromError(PerErrc::kExtRecoveryFailed);
    }

    ara::core::Vector<ara::core::String> recoveredFiles {};
    ara::core::Vector<ara::core::String> nonRecoveredFiles {};

    // Recover all files in the storage one by one
    size_t numberOfFiles { 0U };
    {
        utils::pmr::Vector<utils::pmr::String> fileList { m_fileStateInfo->getAllInstalledFileNames(), m_alloc };
        numberOfFiles = fileList.size();
        for (utils::pmr::String& file : fileList)
        {
            if (!m_fileStorage->RecoverFileImpl(file))
            {
                ARA_PER_LOG_ERROR() << "file recovery failed for" << file;
                nonRecoveredFiles.emplace_back(std::move(file));
            }
            else
            {
                recoveredFiles.emplace_back(std::move(file));
            }
        }
    }

    ara::core::Vector<std::uint8_t> reportedInstances {};
    ara::core::InstanceSpecifier specifier { m_fsConfig.specifier() };

    // Call the recovery report callback function for any successful and failed recoveries
    if (!recoveredFiles.empty())
    {
        ara::per::PersistencyCallback::CallRecoveryReportCallback(
            specifier, RecoveryReportKind::kFileRecovered, recoveredFiles, reportedInstances);
    }
    if (!nonRecoveredFiles.empty())
    {
        ara::per::PersistencyCallback::CallRecoveryReportCallback(
            specifier, RecoveryReportKind::kFileRecoveryFailed, nonRecoveredFiles, reportedInstances);
    }

    // If there were any files that were not successfully recovered, set the correct error code
    if (!nonRecoveredFiles.empty())
    {
        if (recoveredFiles.empty())
        {
            ARA_PER_LOG_ERROR() << "failed to recover all" << numberOfFiles << "files in storage" << specifier.ToString();
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtRecoveryFailed);
        }
        else
        {
            ARA_PER_LOG_ERROR() << "failed to recover" << nonRecoveredFiles.size() << "/" << numberOfFiles
                                << "files in storage" << specifier.ToString();
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtPartialRecovery);
        }
    }

    releaseLock();

    return retVal;
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: (2 * PATH_MAX) * files
ara::core::Result<void>
PersistencyFileStorage::reset()
{
    CHRONO_MEASUREMENT;
    ara::core::Result<void> retVal { ara::core::Result<void>::FromValue() };

    auto getAllFileNamesRes { m_fileStorage->GetAllFileNamesImpl() };
    if (!getAllFileNamesRes)
    {
        ARA_PER_LOG_ERROR() << "failed to get file names";
        return ara::core::Result<void>::FromError(getAllFileNamesRes.Error());
    }

    auto listOfFile { getAllFileNamesRes.Value() };

    // Try to acquire a lock
    if (!acquireLock())
    {
        ARA_PER_LOG_ERROR() << "FS open or another operation is already active";
        return ara::core::Result<void>::FromError(ara::per::PerErrc::kResourceBusy);
    }
    // remove all the files of storage
    for (uint64_t i { 0U }; (i < listOfFile.size()) && (retVal); i++)
    {
        if (!m_fileStorage->DeleteFileImpl(listOfFile[i], false))  // remove the file from filestorage
        {
            ARA_PER_LOG_ERROR() << "file delete failed";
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
            retVal = m_fileStorage->ResetFileImpl(fileConfig.name());
            if (!retVal.HasValue())
            {
                break;
            }
        }
    }

    releaseLock();
    return retVal;
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: 2 * VERSION_MAX
ara::core::Result<void>
PersistencyFileStorage::restoreBackupHelper() const
{
    // will throw bad_alloc if failed
    auto update { update_and_install::makeUpdateStrategy(m_fsConfig, m_fileStorage) };

    auto versionResult { ara::core::Result<void>::FromValue() };

    // restore the stored backup
    if (update->restoreBackup(m_fsConfig, *(m_sizeObserver.get())))
    {
        // update the Storage Info
        if (!updatePersistencyStorageInfo(m_fsConfig))
        {
            ARA_PER_LOG_ERROR() << "updatePersistencyStorageInfo failed";
            versionResult.EmplaceError(PerErrc::kExtInternal);
        }
    }
    else
    {
        ARA_PER_LOG_ERROR() << "restoreBackup failed";
        versionResult.EmplaceError(PerErrc::kExtInternal);
    }

    return versionResult;
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: 2 * VERSION_MAX
ara::core::Result<void>
PersistencyFileStorage::updatePersistentDataHelper() const
{
    // will throw bad_alloc if failed
    auto update { update_and_install::makeUpdateStrategy(m_fsConfig, m_fileStorage) };

    auto versionResult { ara::core::Result<void>::FromValue() };

    if (!update->updatePersistentData())
    {
        ARA_PER_LOG_ERROR() << "updatePersistentData failed";
        versionResult.EmplaceError(PerErrc::kExtInternal);
    }
    else
    {
        if (!updatePersistencyStorageInfo(m_fsConfig))
        {
            ARA_PER_LOG_ERROR() << "updatePersistencyStorageInfo failed";
            versionResult.EmplaceError(PerErrc::kExtInternal);
        }
    }

    return versionResult;
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: 2 * PATH_MAX
// RULECHECKER_comment(3, 2, check_max_number_of_called_functions, "Functionality can be separated into 2 logical units(2 functions).", true)
// RULECHECKER_comment(2, 2, check_max_cyclomatic_complexity, "Complexity is bordering on too much, may need refactoring to make understanding intention easier for reviewers.", true);
// RULECHECKER_comment(1, 2, check_max_instructions, "Functionality can be separated into 2 logical units(2 functions).", true)
ara::core::Result<void>
PersistencyFileStorage::update(CheckValidity checkValidity)
{
    CHRONO_MEASUREMENT;
    (void)checkValidity;

    // No locking needed - the lock was acquired already one level above
    // will throw bad_alloc if failed
    auto update { update_and_install::makeUpdateStrategy(m_fsConfig, m_fileStorage) };

    // check versions and figure out if update/install is needed
    auto version { comparePersistencyVersion(m_fsConfig) };
    if (!version)
    {
        ARA_PER_LOG_ERROR() << "error in comparePersistencyVersion";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }

    auto versionResult { ara::core::Result<void>::FromValue() };

    // Get the path to the user data directory where the files are located
    const utils::pmr::String userDataPath { PerElementHelper::getStorageUserDataPath(
        utils::pmr::String(m_fsConfig.mainDeploymentUri().data(), m_alloc)) };

    auto getAllFileNamesRes { m_fileStorage->GetAllFileNamesImpl() };
    if (!getAllFileNamesRes.HasValue())
    {
        ARA_PER_LOG_ERROR() << "failed to get file names";
        return ara::core::Result<void>::FromError(getAllFileNamesRes.Error());
    }

    utils::pmr::Vector<utils::pmr::String> listOfFilePaths { m_alloc };
    for (const auto& name : getAllFileNamesRes.Value())
    {
        utils::pmr::String str { userDataPath, m_alloc };
        str += PerElementHelper::fileSep;
        str += name;
        listOfFilePaths.push_back(str);
    }

    switch (version.Value())
    {
        case EUpdateStrategy::update:
            ARA_PER_LOG_DEBUG() << "update";

            // backing up
            versionResult = update->createBackup(m_fsConfig, *(m_sizeObserver.get()));
            if (!versionResult)
            {
                // backup failed - abort
                ARA_PER_LOG_ERROR() << "update - createBackup failed";
            }
            else
            {
                // get previous executable version
                ara::core::String storedExecVersion {};
                auto storageList { PersistencyStorageInfo::getStorageListHandle() };

                if (storageList)
                {
                    auto execVersionRes { storageList.Value()->getExecVersion(m_fsConfig.specifier()) };
                    if (execVersionRes)
                    {
                        try
                        {
                            storedExecVersion = execVersionRes.Value();
                        }
                        catch (std::bad_alloc&)
                        {
                            ARA_PER_LOG_ALLOC_FAILED(execVersionRes.Value().size(), "ara::core::String");
                            return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
                        }
                    }
                    else
                    {
                        ARA_PER_LOG_INFO() << "Persisted version not available - install";
                        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
                    }
                }
                else
                {
                    ARA_PER_LOG_ERROR() << "getStorageListHandle failed!";
                    return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
                }

                // install the data from manifest
                versionResult = updatePersistentDataHelper();
                m_fileStateInfo->matchFileStateInfoAndStorage(file_storage::FileStateInfoEvent::kUpdate, listOfFilePaths);

                if (versionResult)
                {
                    // call registered callback
                    PersistencyCallback::CallApplicationDataUpdateCallback(m_fsConfig.specifier(), storedExecVersion);
                }
            }
            break;
        case EUpdateStrategy::install:
            ARA_PER_LOG_DEBUG() << "install";
            // install the data from manifest
            versionResult = updatePersistentDataHelper();
            m_fileStateInfo->matchFileStateInfoAndStorage(file_storage::FileStateInfoEvent::kInstall);
            break;
        case EUpdateStrategy::restore:
            ARA_PER_LOG_DEBUG() << "restore";
            {
                // compare backup version and figure out if restore/install is needed
                auto backupVersionRes { compareBackupVersion(m_fsConfig) };
                if (!backupVersionRes)
                {
                    // compareBackupVersion failed - abort
                    versionResult.EmplaceError(backupVersionRes.Error());
                    ARA_PER_LOG_ERROR() << "restore - compareBackupVersion failed";
                }
                else if (backupVersionRes.Value() == EUpdateStrategy::restore)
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
        case EUpdateStrategy::invalid:
            ARA_PER_LOG_ERROR() << "invalid";
            versionResult.EmplaceError(PerErrc::kExtInternal);
            break;
        case EUpdateStrategy::remove_backup:
            ARA_PER_LOG_DEBUG() << "remove_backup";
            // remove backup if exists
            versionResult = update->removeBackup(m_fsConfig, *(m_sizeObserver.get()));
            break;
        default:
            ARA_PER_LOG_ERROR() << "invalid EUpdateStrategy case";
            versionResult.EmplaceError(PerErrc::kExtInternal);
            break;
    }

    // if we succeed here, then consider the storage installed
    if (versionResult.HasValue())
    {
        m_isInstalled = true;
    }

    return versionResult;
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX
ara::core::Result<void>
PersistencyFileStorage::remove()
{
    CHRONO_MEASUREMENT;
    auto result { ara::core::Result<void>::FromError(PerErrc::kExtInternal) };

    // remove all the files of storage

    // regardless of how successful this function is, the intention is to invalidate this instance
    // after being called, the user cannot rely on the storage being installed
    m_isInstalled = false;

    auto getAllFileNamesRes { m_fileStorage->GetAllFileNamesImpl() };
    if (!getAllFileNamesRes)
    {
        ARA_PER_LOG_ERROR() << "failed to get file names";
        return ara::core::Result<void>::FromError(getAllFileNamesRes.Error());
    }

    auto listOfFile { getAllFileNamesRes.Value() };
    for (uint64_t i { 0U }; (i < listOfFile.size()); i++)
    {
        if (!m_fileStorage->DeleteFileImpl(listOfFile[i], false))  // remove the file from filestorage
        {
            ARA_PER_LOG_ERROR() << "file delete failed";
            return result;
        }
    }

    // Reset the size observer
    m_sizeObserver->reset();

    const utils::pmr::String storageDirPath { m_fsConfig.mainDeploymentUri().data(), m_alloc };

    // Remove the whole storage directory
    if (!FileSystemHelper::removeRecursive(storageDirPath.c_str()))
    {
        ARA_PER_LOG_ERROR() << "removeRecursive failed for : " << storageDirPath;
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }

    // get the PersistencyStorageInfo handle
    auto storageList { PersistencyStorageInfo::getStorageListHandle() };
    if (storageList)
    {
        // remove Info from PersistencyStorageInfo List
        // and call sync
        if (!storageList.Value()->remove(m_fsConfig.specifier()))
        {
            ARA_PER_LOG_ERROR() << "PersistencyStorageInfo::remove failed!";
            return result;
        }
        if (!storageList.Value()->syncListToStorage())
        {
            ARA_PER_LOG_ERROR() << "PersistencyStorageInfo::syncListToStorage failed!";
            return result;
        }

        // Reset FileStateInfo's internal map. The file has already been removed above when the whole storage was removed
        m_fileStateInfo->reset();

        return ara::core::Result<void>::FromValue();
    }
    else
    {
        ARA_PER_LOG_ERROR() << "call to getStorageListHandle failed!";
        return result;
    }
}

void
PersistencyFileStorage::removeStorageCache()
{
    CHRONO_MEASUREMENT;
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX
// Interface IPersistencyFileStorage
ara::core::Result<ara::per::SharedHandle<ara::per::FileStorage>>
PersistencyFileStorage::Open()
{
    CHRONO_MEASUREMENT;
    auto result = ara::core::Result<SharedHandle<FileStorage>>::FromError(PerErrc::kExtInternal);

    // Try to acquire a lock of type "open"
    if (!acquireLock(ELockRequestType::open))
    {
        ARA_PER_LOG_ERROR() << "Another operation is already active";
        return ara::core::Result<ara::per::SharedHandle<ara::per::FileStorage>>::FromError(
            ara::per::PerErrc::kResourceBusy);
    }

    // Before opening the storage, check that the storage is intact if it has been installed before
    auto storageList { PersistencyStorageInfo::getStorageListHandle() };
    if (storageList)
    {
        // If the storage has been installed before this check, there should be an entry for it in PersistencyStorageInfo
        if (!storageList.Value()->hasStorageInfo(m_fsConfig.specifier()).Value())
        {
            // If there is no entry, the storage has not been installed before and therefore cannot be corrupted
            ARA_PER_LOG_DEBUG() << "opening new storage, no need to check integrity";
        }
        else
        {
            // The storage has been installed before, so check if the storage exists on the filesystem
            utils::pmr::String userDataDirPath { PerElementHelper::getStorageUserDataPath(
                utils::pmr::String(m_fsConfig.mainDeploymentUri().data(), m_alloc)) };
            if (FileSystemHelper::getFileType(userDataDirPath.c_str()) != FileSystemHelper::FileType::E_IS_DIRECTORY)
            {
                // The storage does not exist on the filesystem, so integrity is corrupted
                ARA_PER_LOG_ERROR() << "previously installed storage not found on the filesystem, integrity corrupted";
                result.EmplaceError(ara::per::PerErrc::kIntegrityCorrupted);
                releaseLock();
                return result;
            }
        }
    }
    else
    {
        ARA_PER_LOG_ERROR() << "call to getStorageListHandle failed";
        result.EmplaceError(ara::per::PerErrc::kExtInternal);
        releaseLock();
        return result;
    }

    auto resultVoid { valid() };
    if (!resultVoid)
    {
        // initialization was not successful
        ARA_PER_LOG_ERROR() << "failed";
        result.EmplaceError(resultVoid.Error());

        // Open failed -> release lock
        releaseLock();
    }
    else
    {
        ARA_PER_LOG_DEBUG() << "success";
        auto basePtr { std::static_pointer_cast<FileStorage>(m_fileStorage) };
        result.EmplaceValue(HandleFactory::CreateSharedHandle(basePtr));

        // Important: No releaseLock in good-case, as the FS is open now!
    }

    return result;
}

ara::core::Result<uint64_t>
PersistencyFileStorage::getSize() const
{
    CHRONO_MEASUREMENT;
    // TODO: Implementation missing
    auto result { ara::core::Result<uint64_t>::FromError(PerErrc::kExtNotImplemented) };

    return result;
}

ara::core::Result<uint64_t>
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
    const std::lock_guard<std::mutex> guard { m_mutexGuard };
    ELockType lock { m_storageLock.load() };
    bool retVal { false };

    ARA_PER_LOG_DEBUG() << "requested FS lock of type" << static_cast<uint8_t>(type)
                        << "- current lockstate:" << static_cast<uint8_t>(lock);
    // First check if an existing Open-Lock is still valid
    // unique() returns true, when only this class is holding a ref to it
    if ((lock == ELockType::lock_open) && m_fileStorage.unique())
    {  // Storage is no longer open -> release the lock
        lock = ELockType::unlocked;

        ARA_PER_LOG_DEBUG() << "automatically released 'open'-lock";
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
        ARA_PER_LOG_DEBUG() << "lock acquired (type:" << static_cast<uint8_t>(type) << ")";
    }
    else if (lock == ELockType::lock_open)
    {  // If an open-lock exists, check if open was requested

        // the lock-request is successful, otherwise it is not
        retVal = (type == ELockRequestType::open);
        ARA_PER_LOG_DEBUG() << "'open'-lock exists - returning " << (retVal ? "true" : "false") << "";
    }
    else
    {
        // Lock is already taken
        retVal = false;
        ARA_PER_LOG_DEBUG() << "lock failed (type:" << static_cast<uint8_t>(type) << ")";
    }

    return retVal;
}

void
PersistencyFileStorage::releaseLock()
{
    CHRONO_MEASUREMENT;
    const std::lock_guard<std::mutex> guard { m_mutexGuard };

    m_storageLock = ELockType::unlocked;
}

bool
PersistencyFileStorage::isInstalled() const noexcept
{
    return m_isInstalled;
}

// factory method will be implemented in the derived class/mocked class in case of testing
std::shared_ptr<IPersistencyFileStorage>
make_FileStorage(const config::FileStorage& fsConfig)
{
    CHRONO_MEASUREMENT;
    auto result { ara::core::Result<ara::per::SharedHandle<IPersistencyFileStorage>>::FromError(
        ara::per::PerErrc::kExtInternal) };

    std::shared_ptr<PersistencyFileStorage> fileStorage { std::make_shared<PersistencyFileStorage>(fsConfig) };

    if (fileStorage->valid())
    {
        ARA_PER_LOG_DEBUG() << "PersistencyFileStorage make_FileStorage success";
        return fileStorage;
    }
    else
    {
        ARA_PER_LOG_ERROR() << "PersistencyFileStorage make_FileStorage failed";
    }

    return nullptr;
}

}  // namespace persistency
