/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "IVersionPersistency.h"
#include "persistency_keyvalue_storage.h"
#include "persistency_storage_info.h"

#include "key_value_storage/kvs_impl.h"
#include "pipeline/blk2io.h"
#include "pipeline/blockdriver.h"
#include "pipeline/pipe_factory.h"
#include "pipeline/redundancy.h"
#include "resource_management/size_observer.h"
#include "update_and_install/updatestrategy_kvs.h"
#include "utils/chrono_measurement.h"
#include "utils/global_constants.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"
#include "utils/pmr.h"

#include "ara/per/handle_factory.h"
#include <ara/per/key_value_storage.h>
#include <ara/per/per_error_domain.h>
#include <ara/per/persistency_callback.h>
#include <ara/per/shared_handle.h>

#include <ara/core/instance_specifier.h>
#include <ara/core/pmr/memory_resource.h>
#include <ara/core/result.h>

#include <cstdint>

namespace persistency
{

using ara::core::InstanceSpecifier;
using ara::core::Result;
using ara::core::StringView;

using ara::per::HandleFactory;
using ara::per::KeyValueStorage;
using ara::per::PerErrc;
using ara::per::PersistencyCallback;
using ara::per::SharedHandle;

using config::RedundancyHandling;

using utils::FileSystemHelper;
using utils::PerElementHelper;

using utils::ExtnOpenMode;
using utils::GlobalConstants;

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: 2 * PATH_MAX
PersistencyKvsStorage::PersistencyKvsStorage(const config::KeyValueStorage& kvsConfig)
    : IPersistencyKvsStorage {}
    , m_kvsImpl(nullptr)
    , m_kvsConfig(kvsConfig)
    , m_error {}
    , m_sizeObserver { nullptr }
    , m_isInstalled(false)
    , m_mutexGuard {}
    , m_storageLock(ELockType::unlocked)
{
    CHRONO_MEASUREMENT;
    auto blockStream { pipeline::PipeFactory::createKvsPipe(kvsConfig, m_pipe_alloc) };
    if (!blockStream)
    {
        ARA_PER_LOG_ERROR() << "pipe creation failed";
        m_error.EmplaceError(PerErrc::kExtInternal);
        return;
    }

    // make SizeObserver
    m_sizeObserver = resource_management::makeSizeObserver(kvsConfig);
    if (!m_sizeObserver)
    {
        ARA_PER_LOG_ERROR() << "Creation of SizeObserver failed";
        m_error.EmplaceError(PerErrc::kExtInternal);
        return;
    }

    m_kvsImpl = std::make_shared<key_value_storage::KvsImpl>(kvsConfig, m_sizeObserver);

    // after overloading malloc in a test and returning a null pointer, an exception was thrown
    // after overloading the new operator in a test and returning a null pointer, the "make_shared" itself crashes
    // So this check seems to be unreachable
    if (!m_kvsImpl || !m_kvsImpl->valid())
    {
        ARA_PER_LOG_ERROR() << "kvs creation failed";
        m_error.EmplaceError(PerErrc::kExtInternal);
        return;
    }

    m_kvsImpl->connectPipe(std::move(blockStream));

    m_error.EmplaceValue();
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: 2 * PATH_MAX
// Interface IPersistencyStorage
Result<void>
PersistencyKvsStorage::recover()
{
    CHRONO_MEASUREMENT;
    // Try to acquire a lock
    if (!acquireLock())
    {
        ARA_PER_LOG_ERROR() << "KVS open or another operation is already active";
        return Result<void>::FromError(PerErrc::kResourceBusy);
    }

    Result<void> result { Result<void>::FromError(PerErrc::kExtRecoveryFailed) };

    // Before attempting to recover, check the following 2 conditions and do the recovery only if both are true :
    // 1. the storage exists in the filesystem
    // 2. crc file for the storage exists in the filesystem OR M out of N type redundancy is configured for the storage
    utils::pmr::String userDataDirPath { PerElementHelper::getStorageUserDataPath(        utils::pmr::String(m_kvsConfig.mainDeploymentUri().data(), m_alloc)) };
    bool storageExistsOnFs { FileSystemHelper::getFileType(userDataDirPath.c_str()) == FileSystemHelper::FileType::E_IS_DIRECTORY };
    bool crcFileExistsOnFs { FileSystemHelper::getFileType((userDataDirPath + PerElementHelper::fileSep + PerElementHelper::crcFileName).c_str()) == FileSystemHelper::FileType::E_IS_FILE };
    bool mOutOfNConfigured { m_kvsConfig.redundancyHandling(RedundancyHandling::Kind::M_OUT_OF_N).has_value() };


    if (storageExistsOnFs && (crcFileExistsOnFs || mOutOfNConfigured))
    {
        result = m_kvsImpl->RecoverKeyValueStorage();
    }
    else
    {
        ARA_PER_LOG_WARN() << "storage directory" << userDataDirPath << "does not exist in the filesystem";
    }

    if (!result)
    {
        ARA_PER_LOG_INFO() << "Storage recovery failed, attempting to reset it to initial content instead";
        result = resetImpl();
    }

    if (result)
    {
        result = m_kvsImpl->SyncToStorageLocal();
        if (!result)
        {
            ARA_PER_LOG_ERROR() << "SyncToStorageLocal failed";
        }
    }

    releaseLock();

    return result;
}

Result<void>
PersistencyKvsStorage::resetImpl()
{
    CHRONO_MEASUREMENT;

    // remove existing kvs
    Result<void> result { remove() };
    if (result)
    {
        // update kvs with initial values
        result = update(CheckValidity::ENABLE);
        if (!result)
        {
            ARA_PER_LOG_ERROR() << "update failed";
        }
    }
    else
    {
        ARA_PER_LOG_ERROR() << "removal failed";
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
        ARA_PER_LOG_ERROR() << "KVS open or another operation is already active";
        return Result<void>::FromError(PerErrc::kResourceBusy);
    }

    Result<void> result { resetImpl() };

    // Release the lock
    releaseLock();

    return result;
}

ara::core::Result<void>
PersistencyKvsStorage::restoreBackupHelper() const
{
    // will throw bad_alloc if failed
    auto update { update_and_install::makeUpdateStrategy(m_kvsConfig, m_kvsImpl) };

    auto versionResult { Result<void>::FromValue() };

    if (update->restoreBackup(m_kvsConfig, *(m_sizeObserver.get())))
    {
        // restoreBackup successful then Initialise the KVS and update the storage info
        /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Exception for BitmaskType.", false) */
        ExtnOpenMode openMode { ExtnOpenMode::kAtTheEnd | ExtnOpenMode::kExtnOut | ExtnOpenMode::kExtnIn };
        m_kvsImpl->ioctl(pipeline::PipeIoctl::REOPEN, &openMode);

        // initialise the kvs with backup Data
        if (m_kvsImpl->init(CheckValidity::ENABLE))
        {
            // update the Storage Info
            if (!updatePersistencyStorageInfo(m_kvsConfig))
            {
                ARA_PER_LOG_ERROR() << "updatePersistencyStorageInfo failed";
                versionResult.EmplaceError(PerErrc::kExtInternal);
            }
        }
        else
        {
            ARA_PER_LOG_ERROR() << "kvs init failed";
            versionResult.EmplaceError(PerErrc::kExtInternal);
        }
    }
    else
    {
        // if restoreBackup set the error
        ARA_PER_LOG_ERROR() << "restoreBackup failed";
        versionResult.EmplaceError(PerErrc::kExtInternal);
    }

    return versionResult;
}

ara::core::Result<void>
PersistencyKvsStorage::updatePersistentDataHelper() const
{
    // will throw bad_alloc if failed
    auto update { update_and_install::makeUpdateStrategy(m_kvsConfig, m_kvsImpl) };

    auto versionResult { Result<void>::FromValue() };

    if (!update->updatePersistentData())
    {
        ARA_PER_LOG_ERROR() << "updatePersistentData failed";
        versionResult.EmplaceError(PerErrc::kExtInternal);
    }
    else
    {
        if (!updatePersistencyStorageInfo(m_kvsConfig))
        {
            ARA_PER_LOG_ERROR() << "updatePersistencyStorageInfo failed";
            versionResult.EmplaceError(PerErrc::kExtInternal);
        }
    }

    return versionResult;
}

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: 2 * PATH_MAX
// RULECHECKER_comment(5, 2, check_max_number_of_called_functions, "Functionality can be separated into 2 logical units(2 functions).", true)
// RULECHECKER_comment(4, 2, check_max_maintainable_code_lines, "Functionality can be separated into 2 logical units(2 functions).", true)
// RULECHECKER_comment(3, 2, check_max_cyclomatic_complexity, "Complexity is bordering on too much, may need refactoring to make understanding intention easier for reviewers.", true);
// RULECHECKER_comment(2, 2, check_max_instructions, "Functionality can be separated into 2 logical units(2 functions).", true)
// RULECHECKER_comment(1, 2, check_max_maintainable_code_lines, "Functionality can be separated into 2 logical units(2 functions).", true)
Result<void>
PersistencyKvsStorage::update(CheckValidity checkValidity)
{
    CHRONO_MEASUREMENT;
    // No locking needed - the lock was acquired already one level above

    // check versions and figure out if update/install is needed
    auto updateStrategy { comparePersistencyVersion(m_kvsConfig) };
    if (!updateStrategy)
    {
        ARA_PER_LOG_ERROR() << "error in comparePersistencyVersion";
        return Result<void>::FromError(updateStrategy.Error());
    }

    // [SWS_PER_00388] When a new PortPrototype typed by a PersistencyKeyValueDatabaseInterface
    // is detected in an updated manifest, the Persistency shall create a Key-Value Storage
    auto mnOpt { m_kvsConfig.redundancyHandling(RedundancyHandling::Kind::M_OUT_OF_N) };
    std::uint32_t cfgM { 0U };
    std::uint32_t cfgN { 0U };
    if (mnOpt.has_value())
    {
        auto mn { *mnOpt->asMOutOfN() };
        cfgM = mn.mike();
        cfgN = mn.november();
    }
    bool isCrcConfigured { m_kvsConfig.redundancyHandling(RedundancyHandling::Kind::CHECKSUM_CRC).has_value() };

    utils::pmr::String storagePath { m_kvsConfig.mainDeploymentUri().data(), m_alloc };
    utils::pmr::String storageUserDataPath = PerElementHelper::getStorageUserDataPath(storagePath);

    // if update strategy is install, then create the necessary files
    if (updateStrategy.Value() == EUpdateStrategy::install)
    {
        int64_t reserveSize {};

        // If the storage directory already exists before setup, don't include its current size in the size to be reserved
        if (utils::FileSystemHelper::getFileType(storagePath.c_str()) != utils::FileSystemHelper::FileType::E_NO_EXISTS)
        {
            auto storageDirSize { FileSystemHelper::getOccupiedSize(
                storagePath.c_str(), FileSystemHelper::SizeKind::E_REAL_SIZE) };
            if ((!storageDirSize) && (storageDirSize.Error() != PerErrc::kFileNotFound))
            {
                ARA_PER_LOG_ERROR() << "couldn't get size for" << storagePath;
                return Result<void>::FromError(storageDirSize.Error());
            }
            reserveSize -= static_cast<int64_t>(storageDirSize.Value());
        }

        // Create the new kvs and configured redundancy files in the user data directory
        if (!PerElementHelper::setup(storageUserDataPath, cfgN, isCrcConfigured))
        {
            ARA_PER_LOG_ERROR() << "Unable to create folder";
            // Unable to create folder
            return Result<void>::FromError(PerErrc::kPhysicalStorageFailure);
        }

        // Calculate how much space the new kvs occupies on the file system
        auto dirRes { FileSystemHelper::getOccupiedSize(storagePath.c_str(), FileSystemHelper::SizeKind::E_REAL_SIZE) };
        if (!dirRes)
        {
            return Result<void>::FromError(dirRes.Error());
        }

        reserveSize += static_cast<int64_t>(dirRes.Value());

        // Storage space is reserved after the kvs is created, so we can confirm it immediately after reserving
        auto reserveResult { m_sizeObserver->reserveStorage(reserveSize) };
        if (!reserveResult)
        {
            return Result<void>::FromError(reserveResult.Error());
        }
        auto confirmResult { m_sizeObserver->confirmStorage(reserveResult.Value()) };
        if (!confirmResult)
        {
            return Result<void>::FromError(confirmResult.Error());
        }
    }

    if (checkValidity == CheckValidity::ENABLE)
    {
        // physically verify the KVS based on configuration
        if (!PerElementHelper::verify(storageUserDataPath, cfgM, cfgN, isCrcConfigured))
        {
            ARA_PER_LOG_ERROR() << "Verification of KVS failed";
            return Result<void>::FromError(PerErrc::kIntegrityCorrupted);
        }

        m_kvsImpl->ioctl(pipeline::PipeIoctl::RESET);
    }

    auto resultVoid { m_kvsImpl->init(checkValidity) };
    if (!resultVoid)
    {
        // init from iostream failed
        ARA_PER_LOG_ERROR() << "m_kvsImpl failed";
        return resultVoid;
    }

    // will throw bad_alloc if failed
    auto update { update_and_install::makeUpdateStrategy(m_kvsConfig, m_kvsImpl) };

    auto versionResult { Result<void>::FromValue() };

    switch (updateStrategy.Value())
    {
        case EUpdateStrategy::update:
            ARA_PER_LOG_DEBUG() << "update";

            // backing up
            versionResult = update->createBackup(m_kvsConfig, *m_sizeObserver.get());
            if (!versionResult)
            {
                // backup failed - abort
                ARA_PER_LOG_ERROR() << "update: createBackup failed";
            }
            else
            {
                // get previous executable version
                ara::core::String storedExecVersion {};
                auto storageList { PersistencyStorageInfo::getStorageListHandle() };

                if (storageList)
                {
                    auto execVersionRes { storageList.Value()->getExecVersion(m_kvsConfig.specifier()) };
                    if (execVersionRes)
                    {
                        try
                        {
                            storedExecVersion = execVersionRes.Value();
                        }
                        catch (std::bad_alloc&)
                        {
                            ARA_PER_LOG_ALLOC_FAILED(execVersionRes.Value().size(), "ara::core::String");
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

                if (versionResult)
                {
                    // call registered callback
                    PersistencyCallback::CallApplicationDataUpdateCallback(m_kvsConfig.specifier(), storedExecVersion);
                }
            }
            break;
        case EUpdateStrategy::install:
            // install the data from manifest
            ARA_PER_LOG_DEBUG() << "install";
            versionResult = updatePersistentDataHelper();
            break;
        case EUpdateStrategy::restore:
            ARA_PER_LOG_DEBUG() << "restore";

            // clear the Data
            if (m_kvsImpl->RemoveAllKeysLocal())
            {
                // compare backup version and figure out if restore/install is needed
                auto backupVersionRes { compareBackupVersion(m_kvsConfig) };
                if (!backupVersionRes)
                {
                    // compareBackupVersion failed - abort
                    versionResult.EmplaceError(PerErrc::kExtInternal);
                    ARA_PER_LOG_ERROR() << "restore :  compareBackupVersion failed";
                }
                else if (backupVersionRes.Value() == EUpdateStrategy::restore)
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
                ARA_PER_LOG_ERROR() << "restore : RemoveAllKeys failed";
                versionResult.EmplaceError(PerErrc::kExtInternal);
            }

            break;
        case EUpdateStrategy::invalid:
            ARA_PER_LOG_ERROR() << "invalid";
            versionResult.EmplaceError(PerErrc::kExtInternal);
            break;
        case EUpdateStrategy::remove_backup:
            ARA_PER_LOG_DEBUG() << "remove_backup";
            // remove backup if exists
            versionResult = update->removeBackup(m_kvsConfig, *(m_sizeObserver.get()));
            break;
        default:
            ARA_PER_LOG_ERROR() << "invalid EUpdateStrategy case";
            versionResult.EmplaceError(PerErrc::kExtInternal);
            break;
    }

    // if we succeeded here, then consider the storage installed
    if (versionResult.HasValue())
    {
        m_isInstalled = true;
    }

    return versionResult;
}

Result<void>
PersistencyKvsStorage::remove()
{
    CHRONO_MEASUREMENT;

    // regardless of how successful this function is, the intention is to invalidate this instance
    // after being called, the user cannot rely on the storage being installed
    m_isInstalled = false;

    // Remove the kvs
    auto removeRes { m_kvsImpl->RemoveKeyValueStorage() };
    if (!removeRes)
    {
        ARA_PER_LOG_ERROR() << "RemoveKeyValueStorage failed";
        return Result<void>::FromError(removeRes.Error());
    }

    // Reset the size observer
    m_sizeObserver->reset();

    auto storageDirPath { m_kvsConfig.mainDeploymentUri().data() };

    // Remove the whole storage directory
    if (!FileSystemHelper::removeRecursive(storageDirPath))
    {
        ARA_PER_LOG_ERROR() << "removeRecursive failed for : " << storageDirPath;
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    // get the PersistencyStorageInfo handle
    auto storageList { PersistencyStorageInfo::getStorageListHandle() };
    if (storageList)
    {
        // remove Info from PersistencyStorageInfo List
        // and call sync
        if (!storageList.Value()->remove(m_kvsConfig.specifier()))
        {
            ARA_PER_LOG_ERROR() << "PersistencyStorageInfo::remove failed!";
            return Result<void>::FromError(PerErrc::kExtInternal);
        }
        if (!storageList.Value()->syncListToStorage())
        {
            ARA_PER_LOG_ERROR() << "PersistencyStorageInfo::syncListToStorage failed!";
            return Result<void>::FromError(PerErrc::kExtInternal);
        }

        ARA_PER_LOG_DEBUG() << "successfully removed storage" << m_kvsConfig.specifier();
        return Result<void>::FromValue();
    }
    else
    {
        ARA_PER_LOG_ERROR() << "call to getStorageListHandle failed!";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
}

void
PersistencyKvsStorage::removeStorageCache()
{
    CHRONO_MEASUREMENT;

    // Clear the KVS Ram DB
    m_kvsImpl->ClearKvsRamDb();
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
        ARA_PER_LOG_ERROR() << "Another operation is already active!";
        return Result<SharedHandle<KeyValueStorage>>::FromError(PerErrc::kResourceBusy);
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
    else if (!checkIntegrity())
    {
        // integrity of KVS failed
        ARA_PER_LOG_ERROR() << "integrity check failed";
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
            resultVoid = m_kvsImpl->init(CheckValidity::ENABLE);
            if (!resultVoid)
            {
                // init from iostream failed
                ARA_PER_LOG_ERROR() << "m_kvsImpl failed";
                result.EmplaceError(resultVoid.Error());

                // Open failed -> release lock
                releaseLock();
                return result;
            }
        }

        ARA_PER_LOG_DEBUG() << "success";
        auto basePtr { std::static_pointer_cast<KeyValueStorage>(m_kvsImpl) };
        result.EmplaceValue(HandleFactory::CreateSharedHandle(basePtr));

        // Important: No releaseLock in good-case, as the FS is open now!
    }

    return result;
}

Result<uint64_t>
PersistencyKvsStorage::getSize() const
{
    CHRONO_MEASUREMENT;
    // TODO: Implementation missing
    auto result { Result<uint64_t>::FromError(PerErrc::kExtInternal) };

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

/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX
Result<void>
PersistencyKvsStorage::checkIntegrity() const
{
    CHRONO_MEASUREMENT;
    // check the integrity of KVS
    auto integrityResult { Result<void>::FromError(PerErrc::kExtInternal) };

    // get config
    auto mnOpt { m_kvsConfig.redundancyHandling(RedundancyHandling::Kind::M_OUT_OF_N) };
    std::uint32_t cfgM { 0U };
    std::uint32_t cfgN { 0U };
    if (mnOpt.has_value())
    {
        auto mn { *mnOpt->asMOutOfN() };
        cfgM = mn.mike();
        cfgN = mn.november();
    }
    bool isCrcConfigured { m_kvsConfig.redundancyHandling(RedundancyHandling::Kind::CHECKSUM_CRC).has_value() };

    // physically verify the KVS based on configuration
    if (!PerElementHelper::verify(
            PerElementHelper::getStorageUserDataPath(utils::pmr::String(m_kvsConfig.mainDeploymentUri().data(), m_alloc)),
            cfgM,
            cfgN,
            isCrcConfigured))
    {
        ARA_PER_LOG_ERROR() << "Verification of KVS failed";
        integrityResult.EmplaceError(PerErrc::kIntegrityCorrupted);
    }
    else
    {
        ARA_PER_LOG_DEBUG() << "Verification of KVS success";
        integrityResult.EmplaceValue();
    }

    return integrityResult;
}

bool
PersistencyKvsStorage::acquireLock(const ELockRequestType type)
{
    CHRONO_MEASUREMENT;
    const std::lock_guard<std::mutex> guard { m_mutexGuard };
    ELockType lock { m_storageLock.load() };
    bool retVal { false };

    ARA_PER_LOG_DEBUG() << "requested KVS lock of type" << static_cast<uint8_t>(type)
                        << "- current lockstate:" << static_cast<uint8_t>(lock);
    // First check if an existing Open-Lock is still valid
    // unique() returns true, when only this class is holding a ref to it
    if ((lock == ELockType::lock_open) && m_kvsImpl.unique())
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
PersistencyKvsStorage::releaseLock()
{
    CHRONO_MEASUREMENT;
    const std::lock_guard<std::mutex> guard { m_mutexGuard };

    m_storageLock = ELockType::unlocked;

    ARA_PER_LOG_DEBUG() << "released lock";
}

bool
PersistencyKvsStorage::isInstalled() const noexcept
{
    return m_isInstalled;
}

std::shared_ptr<key_value_storage::KvsImpl>
PersistencyKvsStorage::getKvsImpl() const noexcept
{
    return m_kvsImpl;
}

// factory method will be implemented in the derived class/mocked class in case of testing
std::shared_ptr<IPersistencyKvsStorage>
make_KvsStorage(const config::KeyValueStorage& kvsConfig)
{
    CHRONO_MEASUREMENT;
    auto kvs { std::make_shared<PersistencyKvsStorage>(kvsConfig) };

    if (kvs->valid())
    {
        ARA_PER_LOG_DEBUG() << "PersistencyKvsStorage make_KvsStorage success";
        return kvs;
    }
    else
    {
        ARA_PER_LOG_ERROR() << "PersistencyKvsStorage make_KvsStorage failed";
    }
    return nullptr;
}

}  // namespace persistency
