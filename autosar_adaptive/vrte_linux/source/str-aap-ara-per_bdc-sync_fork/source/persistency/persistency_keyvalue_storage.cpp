/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "persistency_keyvalue_storage.h"
#include "persistency_storage_info.h"

#include "key_value_storage/kvs_impl.h"
#include "pipeline/blk2io.h"
#include "pipeline/blockdriver.h"
#include "pipeline/pipe_factory.h"
#include "pipeline/redundancy.h"
#include "resource_management/size_observer.h"
#include "update_and_install/IVersionPersistency.h"
#include "update_and_install/updatestrategy_kvs.h"
#include "utils/chrono_measurement.h"
#include "utils/execution_client.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"

#include <ara/per/key_value_storage.h>
#include <ara/per/per_error_domain.h>
#include <ara/per/persistency_callback.h>
#include <ara/per/shared_handle.h>

#include <ara/core/instance_specifier.h>
#include <ara/core/result.h>

#include <cstdint>

namespace persistency
{

using ara::core::InstanceSpecifier;
using ara::core::Result;
using ara::core::String;
using ara::core::StringView;

using ara::per::KeyValueStorage;
using ara::per::PerErrc;
using ara::per::PersistencyCallback;
using ara::per::SharedHandle;

using config::RedundancyHandling;

using utils::FileSystemHelper;
using utils::Log;
using utils::PerElementHelper;

using pipeline::ExtnOpenMode;

PersistencyKvsStorage::PersistencyKvsStorage(const config::KeyValueStorage& kvsConfig)
    : m_kvsImpl(nullptr)
    , m_kvsConfig(kvsConfig)
    , m_error {}
    , m_mutexGuard {}
    , m_storageLock(ELockType::unlocked)
{
    CHRONO_MEASUREMENT;
    auto blockStream = pipeline::PipeFactory::createKvsPipe(kvsConfig);
    if (!blockStream)
    {
        Log.LogError() << "PersistencyKvsStorage - pipe creation failed";
        m_error.EmplaceError(PerErrc::kNotInitialized);
        return;
    }

    // make SizeObserver
    m_sizeObserver = resource_management::makeSizeObserver(kvsConfig);
    if (!m_sizeObserver)
    {
        Log.LogError() << "PersistencyKvsStorage - Creation of SizeObserver failed";
        m_error.EmplaceError(PerErrc::kExtInternal);
        return;
    }

    m_kvsImpl = std::make_shared<key_value_storage::KvsImpl>(kvsConfig, m_sizeObserver);

    // after overloading malloc in a test and returning a null pointer, an exception was thrown
    // after overloading the new operator in a test and returning a null pointer, the "make_shared" itself crashes
    // So this check seems to be unreachable
    if (!m_kvsImpl || !m_kvsImpl->valid())
    {
        Log.LogError() << "PersistencyKvsStorage - kvs creation failed";
        m_error.EmplaceError(PerErrc::kNotInitialized);
        return;
    }

    m_kvsImpl->connectPipe(std::move(blockStream));

    m_error.EmplaceValue();
}

// Interface IPersistencyStorage
Result<void>
PersistencyKvsStorage::recover()
{
    CHRONO_MEASUREMENT;
    // Try to acquire a lock
    if (!acquireLock())
    {
        Log.LogError() << "PersistencyKvsStorage::recover - KVS open or another operation is already active";
        return Result<void>::FromError(PerErrc::kResourceBusy);
    }

    // Before attempting to recover, check if the storage exists in the filesystem
    auto userDataDirPath = PerElementHelper::getStorageUserDataPath(m_kvsConfig.mainDeploymentUri().data());
    if (FileSystemHelper::getFileType(userDataDirPath.c_str()) != FileSystemHelper::FileType::E_IS_DIRECTORY)
    {
        releaseLock();
        Log.LogError() << "PersistencyKvsStorage::" << __func__ << "storage directory does not exist in the filesystem";
        return ara::core::Result<void>::FromError(PerErrc::kExtRecoveryFailed);
    }

    Result<void> result = m_kvsImpl->RecoverKeyValueStorage();
    if (result)
    {
        result = m_kvsImpl->SyncToStorage();
        if (!result)
        {
            Log.LogError() << "PersistencyKvsStorage::recover - SyncToStorage failed";
        }

        releaseLock();
    }
    else
    {
        Log.LogInfo() << "PersistencyKvsStorage::recover failed to recover storage, resetting to initial data";

        releaseLock();  // Release lock so that reset() can take it again
        result = reset();
    }

    return result;
}

Result<void>
PersistencyKvsStorage::reset()
{
    CHRONO_MEASUREMENT;

    // Try to acquire a lock
    if (!acquireLock())
    {
        Log.LogError() << "PersistencyKvsStorage::reset - KVS open or another operation is already active";
        return Result<void>::FromError(PerErrc::kResourceBusy);
    }

    // remove existing kvs
    Result<void> result = remove();
    if (result)
    {
        // update kvs with initial values
        result = update(true);
        if (!result)
        {
            Log.LogError() << "PersistencyKvsStorage::reset - update failed";
        }
    }
    else
    {
        Log.LogError() << "PersistencyKvsStorage::reset - removal failed";
    }

    // Release the lock
    releaseLock();

    return result;
}

ara::core::Result<void>
PersistencyKvsStorage::restoreBackupHelper() const
{
    // will throw bad_alloc if failed
    auto update = update_and_install::makeUpdateStrategy(m_kvsConfig, m_kvsImpl);

    auto versionResult = Result<void>::FromValue();

    if (update->restoreBackup(m_kvsConfig, m_sizeObserver))
    {
        // restoreBackup successful then Initialise the KVS and update the storage info
        /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Exception for BitmaskType.", false) */
        ExtnOpenMode openMode = ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn;
        m_kvsImpl->ioctl(pipeline::PipeIoctl::REOPEN, &openMode);

        // intialise the kvs with backup Data
        if (m_kvsImpl->init())
        {
            // update the Storage Info
            if (!update_and_install::updatePersistencyStorageInfo(m_kvsConfig))
            {
                Log.LogError() << "PersistencyKvsStorage::restoreBackupHelper : updatePersistencyStorageInfo failed";
                versionResult.EmplaceError(PerErrc::kExtInternal);
            }
        }
        else
        {
            Log.LogError() << "PersistencyKvsStorage::restoreBackupHelper : kvs init failed";
            versionResult.EmplaceError(PerErrc::kExtInternal);
        }
    }
    else
    {
        // if restoreBackup set the error
        Log.LogError() << "PersistencyKvsStorage::restoreBackupHelper : restoreBackup failed";
        versionResult.EmplaceError(PerErrc::kExtInternal);
    }

    return versionResult;
}

ara::core::Result<void>
PersistencyKvsStorage::updatePersistentDataHelper() const
{
    // will throw bad_alloc if failed
    auto update = update_and_install::makeUpdateStrategy(m_kvsConfig, m_kvsImpl);

    auto versionResult = Result<void>::FromValue();

    if (!update->updatePersistentData())
    {
        Log.LogError() << "PersistencyKvsStorage::updatePersistentDataHelper: updatePersistentData failed - roll back";
        versionResult.EmplaceError(PerErrc::kExtInternal);
    }
    else
    {
        if (!update_and_install::updatePersistencyStorageInfo(m_kvsConfig))
        {
            Log.LogError() << "PersistencyKvsStorage::updatePersistentDataHelper:  - updatePersistencyStorageInfo "
                              "failed";
            versionResult.EmplaceError(PerErrc::kExtInternal);
        }
    }

    return versionResult;
}

Result<void>
PersistencyKvsStorage::update(bool appInitiatedRecoveryInProgress)
{
    CHRONO_MEASUREMENT;
    // No locking needed - the lock was acquired already one level above

    // check versions and figure out if update/install is needed
    auto updateStrategy = update_and_install::comparePersistencyVersion(m_kvsConfig);
    if (!updateStrategy)
    {
        Log.LogError() << "PersistencyKvsStorage::update error in comparePersistencyVersion";
        return Result<void>::FromError(updateStrategy.Error());
    }

    // [SWS_PER_00388] When a new PortPrototype typed by a PersistencyKeyValueDatabaseInterface
    // is detected in an updated manifest, the Persistency shall create a Key-Value Storage
    auto mnOpt = m_kvsConfig.redundancyHandling(RedundancyHandling::Kind::M_OUT_OF_N);
    std::uint32_t cfgM = 0U;
    std::uint32_t cfgN = 0U;
    if (mnOpt.has_value())
    {
        auto mn = *mnOpt->asMOutOfN();
        cfgM = mn.mike();
        cfgN = mn.november();
    }
    bool isCrcConfigured = m_kvsConfig.redundancyHandling(RedundancyHandling::Kind::CHECKSUM_CRC).has_value();

    const ara::core::String storageDirPath = m_kvsConfig.mainDeploymentUri().data();
    const ara::core::String userDataDirPath = PerElementHelper::getStorageUserDataPath(storageDirPath);

    // if update strategy is install, then create the necessary files
    if (updateStrategy.Value() == update_and_install::EUpdateStrategy::install)
    {
        int64_t reserveSize {};

        // If the storage directory already exists before setup, don't include its current size in the size to be reserved
        if (utils::FileSystemHelper::getFileType(storageDirPath.c_str()) != utils::FileSystemHelper::FileType::E_NO_EXISTS)
        {
            auto storageDirSize = FileSystemHelper::getOccupiedSize(
                storageDirPath.c_str(), FileSystemHelper::SizeKind::E_REAL_SIZE);
            if ((!storageDirSize) && (storageDirSize.Error() != PerErrc::kFileNotFound))
            {
                Log.LogError() << "PersistencyKvsStorage::" << __func__ << "couldn't get size for" << storageDirPath;
                return Result<void>::FromError(storageDirSize.Error());
            }
            reserveSize -= static_cast<int64_t>(storageDirSize.Value());
        }

        // Create the new kvs and configured redundancy files in the user data directory
        if (!PerElementHelper::setup(userDataDirPath, cfgN, isCrcConfigured))
        {
            Log.LogError() << "PersistencyKvsStorage::update - Unable to create folder";
            // Unable to create folder
            return Result<void>::FromError(PerErrc::kPhysicalStorageFailure);
        }

        // Calculate how much space the new kvs occupies on the file system
        auto dirRes = FileSystemHelper::getOccupiedSize(storageDirPath.c_str(), FileSystemHelper::SizeKind::E_REAL_SIZE);
        if (!dirRes)
        {
            return Result<void>::FromError(dirRes.Error());
        }

        reserveSize += static_cast<int64_t>(dirRes.Value());

        // Storage space is reserved after the kvs is created, so we can confirm it immediately after reserving
        auto reserveResult = m_sizeObserver->reserveStorage(reserveSize);
        if (!reserveResult)
        {
            return Result<void>::FromError(reserveResult.Error());
        }
        auto confirmResult = m_sizeObserver->confirmStorage(reserveResult.Value());
        if (!confirmResult)
        {
            return Result<void>::FromError(confirmResult.Error());
        }
    }

    if (!appInitiatedRecoveryInProgress)
    {
        // physically verify the KVS based on configuration
        if (!PerElementHelper::verify(userDataDirPath, cfgM, cfgN, isCrcConfigured))
        {
            Log.LogError() << "PersistencyKvsStorage::update - Verification of KVS failed";
            return Result<void>::FromError(PerErrc::kIntegrityCorrupted);
        }
    }

    m_kvsImpl->ioctl(pipeline::PipeIoctl::RESET);
    auto resultVoid = m_kvsImpl->init(appInitiatedRecoveryInProgress);
    if (!resultVoid)
    {
        // init from iostream failed
        Log.LogError() << "PersistencyKvsStorage::update m_kvsImpl failed";
        return resultVoid;
    }

    // will throw bad_alloc if failed
    auto update = update_and_install::makeUpdateStrategy(m_kvsConfig, m_kvsImpl);

    auto versionResult = Result<void>::FromValue();

    switch (updateStrategy.Value())
    {
        case update_and_install::EUpdateStrategy::update:
            Log.LogDebug() << "PersistencyKvsStorage::update - update";

            // backing up
            versionResult = update->createBackup(m_kvsConfig, m_sizeObserver);
            if (!versionResult)
            {
                // backup failed - abort
                Log.LogError() << "PersistencyKvsStorage::update , update: createBackup failed";
            }
            else
            {
                // install the data from manifest
                versionResult = updatePersistentDataHelper();

                if (versionResult)
                {
                    // call registered callback
                    PersistencyCallback::CallApplicationDataUpdateCallback(m_kvsConfig.specifier());
                }
            }
            break;
        case update_and_install::EUpdateStrategy::install:
            // install the data from manifest
            Log.LogDebug() << "PersistencyKvsStorage::update - install";
            versionResult = updatePersistentDataHelper();
            break;
        case update_and_install::EUpdateStrategy::restore:
            Log.LogDebug() << "PersistencyKvsStorage::update - restore";

            // clear the Data
            if (m_kvsImpl->RemoveAllKeys())
            {
                // compare backup version and figure out if restore/install is needed
                auto backupVersionRes = update_and_install::compareBackupVersion(m_kvsConfig);
                if (!backupVersionRes)
                {
                    // compareBackupVersion failed - abort
                    versionResult.EmplaceError(PerErrc::kExtInternal);
                    Log.LogError() << "PersistencyKvsStorage::update , restore :  compareBackupVersion failed";
                }
                else if (backupVersionRes.Value() == update_and_install::EUpdateStrategy::restore)
                {
                    // restore the stored backup
                    versionResult = restoreBackupHelper();
                }
                else
                {
                    // install the data from manifest
                    versionResult = updatePersistentDataHelper();
                }
            }
            else
            {
                Log.LogError() << "PersistencyKvsStorage::update , restore : RemoveAllKeys failed";
                versionResult.EmplaceError(PerErrc::kExtInternal);
            }

            break;
        case update_and_install::EUpdateStrategy::invalid:
            Log.LogError() << "PersistencyKvsStorage::update - invalid";
            versionResult.EmplaceError(PerErrc::kExtInternal);
            break;
        case update_and_install::EUpdateStrategy::remove_backup:
            Log.LogDebug() << "PersistencyKvsStorage::update - remove_backup";
            // remove backup if exists
            versionResult = update->removeBackup(m_kvsConfig, m_sizeObserver);
            break;
        default:
            Log.LogError() << "PersistencyKvsStorage::update invalid EUpdateStrategy case";
            versionResult.EmplaceError(PerErrc::kExtInternal);
            break;
    }

    return versionResult;
}

Result<void>
PersistencyKvsStorage::remove()
{
    CHRONO_MEASUREMENT;

    // Remove the kvs
    auto removeRes = m_kvsImpl->RemoveKeyValueStorage();
    if (!removeRes)
    {
        Log.LogError() << "PersistencyKvsStorage::remove - RemoveKeyValueStorage failed";
        return Result<void>::FromError(removeRes.Error());
    }

    // Reset the size observer
    m_sizeObserver->reset();

    auto storageDirPath = m_kvsConfig.mainDeploymentUri().data();

    // Remove the whole storage directory
    if (!FileSystemHelper::removeRecursive(storageDirPath))
    {
        Log.LogError() << "PersistencyKvsStorage::remove - removeRecursive failed for : " << storageDirPath;
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    // get the PersistencyStorageInfo handle
    auto storageList = PersistencyStorageInfo::getStorageListHandle();
    if (storageList)
    {
        // remove Info from PersistencyStorageInfo List
        // and call sync
        if (!storageList.Value()->remove(m_kvsConfig.specifier()))
        {
            Log.LogError() << "PersistencyKvsStorage::remove - PersistencyStorageInfo::remove failed!";
            return Result<void>::FromError(PerErrc::kExtInternal);
        }
        if (!storageList.Value()->syncListToStorage())
        {
            Log.LogError() << "PersistencyKvsStorage::remove - PersistencyStorageInfo::syncListToStorage failed!";
            return Result<void>::FromError(PerErrc::kExtInternal);
        }

        Log.LogDebug() << "PersistencyKvsStorage::remove - success";
        return Result<void>::FromValue();
    }
    else
    {
        Log.LogError() << "PersistencyKvsStorage::remove - call to getStorageListHandle failed!";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
}

// Interface IPersistencyKvsStorage
Result<SharedHandle<KeyValueStorage>>
PersistencyKvsStorage::Open()
{
    CHRONO_MEASUREMENT;
    auto result = Result<SharedHandle<KeyValueStorage>>::FromError(PerErrc::kExtInternal);

    // Try to acquire a lock of type "open"
    if (!acquireLock(ELockRequestType::open))
    {
        Log.LogError() << "PersistencyKvsStorage::Open - Another operation is already active!";
        return Result<SharedHandle<KeyValueStorage>>::FromError(PerErrc::kResourceBusy);
    }

    auto resultVoid = valid();
    if (!resultVoid)
    {
        // initialization was not successfull
        Log.LogError() << "PersistencyKvsStorage::Open failed";
        result.EmplaceError(resultVoid.Error());
        // Open failed -> release lock
        releaseLock();
    }
    else if (!checkIntegrity())
    {
        // integrity of KVS failed
        Log.LogError() << "PersistencyKvsStorage::Open - integrity check failed";
        result.EmplaceError(PerErrc::kIntegrityCorrupted);
        // Open failed -> release lock
        releaseLock();
    }
    else
    {
        // If the KVS is already in use, no need to open it
        if (m_kvsImpl.unique())
        {  // not in use -> open
            m_kvsImpl->ioctl(pipeline::PipeIoctl::RESET);
            resultVoid = m_kvsImpl->init();
            if (!resultVoid)
            {
                // init from iostream failed
                Log.LogError() << "PersistencyKvsStorage::Open m_kvsImpl failed";
                result.EmplaceError(resultVoid.Error());

                // Open failed -> release lock
                releaseLock();
                return result;
            }
        }

        Log.LogDebug() << "PersistencyKvsStorage::Open success";
        result.EmplaceValue(SharedHandle<KeyValueStorage>(m_kvsImpl));

        // Important: No releaseLock in good-case, as the FS is open now!
    }

    return result;
}

Result<uint64_t>
PersistencyKvsStorage::getSize() const
{
    CHRONO_MEASUREMENT;
    // TODO: Implementation missing
    auto result = Result<uint64_t>::FromError(PerErrc::kExtInternal);

    return result;
}

Result<uint64_t>
PersistencyKvsStorage::getCurrentStorageSize() const
{
    CHRONO_MEASUREMENT;
    return m_kvsImpl->GetCurrentKeyValueStorageSize();
}

Result<void>
PersistencyKvsStorage::valid() const
{
    CHRONO_MEASUREMENT;
    // return the saved result from constructor
    return m_error;
}

Result<void>
PersistencyKvsStorage::checkIntegrity() const
{
    CHRONO_MEASUREMENT;
    // check the integrity of KVS
    auto integrityResult = Result<void>::FromError(PerErrc::kExtInternal);

    // get config
    auto mnOpt = m_kvsConfig.redundancyHandling(RedundancyHandling::Kind::M_OUT_OF_N);
    std::uint32_t cfgM = 0U;
    std::uint32_t cfgN = 0U;
    if (mnOpt.has_value())
    {
        auto mn = *mnOpt->asMOutOfN();
        cfgM = mn.mike();
        cfgN = mn.november();
    }
    bool isCrcConfigured = m_kvsConfig.redundancyHandling(RedundancyHandling::Kind::CHECKSUM_CRC).has_value();

    // physically verify the KVS based on configuration
    if (!PerElementHelper::verify(
            PerElementHelper::getStorageUserDataPath(m_kvsConfig.mainDeploymentUri().data()), cfgM, cfgN, isCrcConfigured))
    {
        Log.LogError() << "PersistencyKvsStorage::checkIntegrity - Verification of KVS failed";
        integrityResult.EmplaceError(PerErrc::kIntegrityCorrupted);
    }
    else
    {
        Log.LogDebug() << "PersistencyKvsStorage::checkIntegrity - Verification of KVS success";
        integrityResult.EmplaceValue();
    }

    return integrityResult;
}

bool
PersistencyKvsStorage::acquireLock(const ELockRequestType type)
{
    CHRONO_MEASUREMENT;
    const std::lock_guard<std::mutex> guard(m_mutexGuard);
    ELockType lock = m_storageLock.load();
    bool retVal = false;

    Log.LogDebug() << "requested KVS lock of type" << static_cast<uint8_t>(type)
                   << "- current lockstate:" << static_cast<uint8_t>(lock);
    // First check if an exising Open-Lock is still valid
    // unique() returns true, when only this class is holding a ref to it
    if ((lock == ELockType::lock_open) && m_kvsImpl.unique())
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
PersistencyKvsStorage::releaseLock()
{
    CHRONO_MEASUREMENT;
    const std::lock_guard<std::mutex> guard(m_mutexGuard);

    m_storageLock = ELockType::unlocked;

    Log.LogDebug() << "released lock";
}

// factory method will be implemented in the derived class/mocked class in case of testing
std::shared_ptr<IPersistencyKvsStorage>
make_KvsStorage(const config::KeyValueStorage& kvsConfig)
{
    CHRONO_MEASUREMENT;
    auto kvs = std::make_shared<PersistencyKvsStorage>(kvsConfig);

    if (kvs->valid())
    {
        Log.LogDebug() << "PersistencyKvsStorage make_KvsStorage success";
        return kvs;
    }
    else
    {
        Log.LogError() << "PersistencyKvsStorage make_KvsStorage failed";
    }
    return nullptr;
}

}  // namespace persistency
