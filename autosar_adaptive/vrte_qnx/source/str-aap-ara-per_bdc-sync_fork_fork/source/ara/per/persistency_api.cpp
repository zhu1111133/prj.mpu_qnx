/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

/// @details
/// In this file all functions that are the ara-per public interfaces and do not contain to a class are implemented
/// As these functions-prototypes are scattered over multiple headers, they are commented here additionally!
///
/// Hint on locking:
/// - UpdatePersistency() and ResetPersistency() need to lock all storages to be able to do their work.
/// - All other functions (all of them taking an InstanceSpecifier as argument) work on one storage.
///   Locking is done inside the called ipersistency_*storage-functions.

#include "config/config.h"
#include "persistency/IVersionPersistency.h"
#include "persistency/ipersistency_file_storage.h"
#include "persistency/ipersistency_keyvalue_storage.h"
#include "persistency/persistency.h"
#include "persistency/persistency_container.h"
#include "utils/chrono_measurement.h"
#include "utils/logging.h"
#include "utils/persistency_helper.h"

#include <ara/per/file_storage.h>
#include <ara/per/key_value_storage.h>
#include <ara/per/per_error_domain.h>
#include <ara/per/persistency_callback.h>
#include <ara/per/recovery.h>
#include <ara/per/update.h>

#include <ara/core/result.h>

namespace ara
{
namespace per
{

using namespace persistency;

using ara::core::InstanceSpecifier;
using ara::core::Result;
using ara::per::PerErrc;
using persistency::Persistency;
using persistency::PersistencyContainer;

// ------------------------------------------------------------------------------------------------
// Persistency general functions
// ------------------------------------------------------------------------------------------------

/// @brief Merges an OpenMode modifier into this OpenMode.
///
/// @traceid{SWS_PER_00434}@tracestatus{valid}
OpenMode&
operator|=(OpenMode& left, const OpenMode& right)
{
    /* RULECHECKER_comment(1, 1, check_enum_usage_overloaded_operator, "Exception for BitmaskType.", false) */
    left = left | right;
    return left;
}

/// @brief Register an application data update callback with persistency
///
/// @uptrace{SWS_PER_00356}
void
RegisterApplicationDataUpdateCallback(
    std::function<void(const InstanceSpecifier&, ara::core::String)> appDataUpdateCallback) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called";
    PersistencyCallback::RegisterApplicationDataUpdateCallback(appDataUpdateCallback);
}

/// @brief Register a recovery reporting callback with persistency
///
/// @uptrace{SWS_PER_00433}
void
RegisterRecoveryReportCallback(std::function<void(const ara::core::InstanceSpecifier& storage,
                                                  ara::per::RecoveryReportKind recoveryReportKind,
                                                  ara::core::Vector<ara::core::String> reportedElements,
                                                  ara::core::Vector<uint8_t> reportedInstances)> recoveryReportCallback) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called";
    PersistencyCallback::RegisterRecoveryReportCallback(recoveryReportCallback);
}

/// @brief Update all persistency file and key-value storages after a new manifest was installed
/// @note  This function acquires/releases the lock for all storages
///
/// @uptrace{SWS_PER_00357}
// RULECHECKER_comment(2, 2, check_max_cyclomatic_complexity, "Nested conditionals formatted clearly so not adding to complexity, easy for reviewer to understand.", true);
// RULECHECKER_comment(1, 2, check_max_instructions, "Functionality can be separated into 2 logical units(2 functions).", true)
Result<void>
UpdatePersistency() noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called";

    Result<void> retValue { Result<void>::FromValue() };

    utils::AbortIfPersistencyNotInitialized();

    auto loadConfigResult { Persistency::loadConfig() };
    if (!loadConfigResult)
    {
        return Result<void>::FromError(loadConfigResult.Error());
    }
    auto installResult { Persistency::installAllStorages() };
    if (!installResult)
    {
        return installResult;
    }

    // Lock all FS and KVS and, if that was successful, run Update on each Storage

    // initialize lockFailIteratorKVS to end() to be able to unlock all KVS when FS locks fail
    auto lockFailIteratorKvs { PersistencyContainer::getKvsMap().end() };
    // initialize lockFailIteratorFS to begin() as no FS are locked if KVS locks fail
    auto lockFailIteratorFs { PersistencyContainer::getFsMap().begin() };

    // Try to lock the KVS
    for (auto it { PersistencyContainer::getKvsMap().begin() };
         retValue && (it != PersistencyContainer::getKvsMap().end());
         ++it)
    {
        ARA_PER_LOG_DEBUG() << "Trying to lock KVS" << it->first;
        if (!(it->second->acquireLock()))
        {  // Lock for this KVS failed - abort the Update
            ARA_PER_LOG_ERROR() << "locking the KVS" << it->first << "failed";

            lockFailIteratorKvs = it;
            retValue.EmplaceError(PerErrc::kResourceBusy);
        }
    }

    // Try to lock the FS
    for (auto it { PersistencyContainer::getFsMap().begin() }; retValue && (it != PersistencyContainer::getFsMap().end());
         ++it)
    {
        ARA_PER_LOG_DEBUG() << "Trying to lock FS" << it->first;
        if (!(it->second->acquireLock()))
        {  // Lock for this FS failed - abort the Update
            ARA_PER_LOG_ERROR() << "locking the FS" << it->first << "failed";

            lockFailIteratorFs = it;
            retValue.EmplaceError(PerErrc::kResourceBusy);
        }
    }

    if (!retValue)
    {  // Release the acquired locks as proceeding is not possible
        for (auto it { PersistencyContainer::getKvsMap().begin() }; it != lockFailIteratorKvs; ++it)
        {
            ARA_PER_LOG_DEBUG() << "Releasing lock of KVS" << it->first << "as locking-stage failed";
            it->second->releaseLock();
        }

        for (auto it { PersistencyContainer::getFsMap().begin() }; it != lockFailIteratorFs; ++it)
        {
            ARA_PER_LOG_DEBUG() << "Releasing lock of FS" << it->first << "as locking-stage failed";
            it->second->releaseLock();
        }

        return retValue;
    }

    // Do the Update

    // Perform the update of all KVS:
    // Iterate over the global map of KVS and call PersistencyKvsStorage::UpdatePersistency()
    for (auto it { PersistencyContainer::getKvsMap().begin() };
         retValue && (it != PersistencyContainer::getKvsMap().end());
         ++it)
    {
        // we can skip update if it was already installed, since that means the update already took place
        if (!it->second->isInstalled())
        {
            // calls the PersistencyKvsStorage::UpdatePersistency()
            retValue = it->second->update(CheckValidity::ENABLE);
            if (!retValue)
            {
                ARA_PER_LOG_ERROR() << "Update operation failed for kvs: " << it->first;
                lockFailIteratorKvs = it;
            }
        }
    }

    // Perform the update of all FS:
    // Iterate over the global map of FS and call PersistencyFileStorage::UpdatePersistency()
    for (auto it { PersistencyContainer::getFsMap().begin() }; retValue && (it != PersistencyContainer::getFsMap().end());
         ++it)
    {
        // we can skip update if it was already installed, since that means the update already took place
        if (!it->second->isInstalled())
        {
            // calls the PersistencyFileStorage::UpdatePersistency()
            retValue = it->second->update(CheckValidity::ENABLE);
            if (!retValue)
            {
                ARA_PER_LOG_ERROR() << "Update operation failed for fs: " << it->first;
                lockFailIteratorFs = it;
            }
        }
    }

    // Remove Storages not existing in manifest after Update
    // existing storages are stored in PersistencyStorageInfo
    if (retValue)
    {
        retValue = cleanUpPersistencyStorageInfo();
        if (!retValue)
        {
            ARA_PER_LOG_ERROR() << "cleanUpPersistencyStorageInfo failed";
        }
    }

    // Release the the locks
    for (auto it { PersistencyContainer::getKvsMap().begin() }; it != PersistencyContainer::getKvsMap().end(); ++it)
    {
        ARA_PER_LOG_DEBUG() << "Releasing lock of KVS" << it->first;
        it->second->releaseLock();
    }

    for (auto it { PersistencyContainer::getFsMap().begin() }; it != PersistencyContainer::getFsMap().end(); ++it)
    {
        ARA_PER_LOG_DEBUG() << "Releasing lock of FS" << it->first;
        it->second->releaseLock();
    }

    if (retValue)
    {
        // save the version details
        retValue = savePersistencyStorageInfo();
        if (!retValue)
        {
            ARA_PER_LOG_ERROR() << "Version file save failed";
        }
    }
    return retValue;
}

/// @brief Remove all file and key-value storages
/// @note  This function acquires/releases the lock for all storages
///
/// @uptrace{SWS_PER_00358}
Result<void>
ResetPersistency() noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called";

    Result<void> retValue { Result<void>::FromValue() };

    utils::AbortIfPersistencyNotInitialized();
    auto loadConfigResult { Persistency::loadConfig() };
    if (!loadConfigResult)
    {
        return Result<void>::FromError(loadConfigResult.Error());
    }
    auto installResult { Persistency::installAllStorages() };
    if (!installResult)
    {
        return installResult;
    }

    // Lock all KVS and FS (order: first KVS, then FS!) and, if that was successful, run Reset on each Storage

    // initialize lockFailIteratorKVS to end() to be able to unlock all KVS when FS locks fail
    auto lockFailIteratorKvs { PersistencyContainer::getKvsMap().end() };
    // initialize lockFailIteratorFS to begin() as no FS are locked if KVS locks fail
    auto lockFailIteratorFs { PersistencyContainer::getFsMap().begin() };

    // Try to lock the KVS
    for (auto it { PersistencyContainer::getKvsMap().begin() };
         retValue && (it != PersistencyContainer::getKvsMap().end());
         ++it)
    {
        if (!(it->second->acquireLock()))
        {  // Lock for this KVS failed - abort the Update
            ARA_PER_LOG_ERROR() << "Locking the KVS failed";

            lockFailIteratorKvs = it;
            retValue.EmplaceError(PerErrc::kResourceBusy);
        }
    }

    // Try to lock the FS
    for (auto it { PersistencyContainer::getFsMap().begin() }; retValue && (it != PersistencyContainer::getFsMap().end());
         ++it)
    {
        if (!(it->second->acquireLock()))
        {  // Lock for this FS failed - abort the Update
            ARA_PER_LOG_ERROR() << "Locking the FS failed";

            lockFailIteratorFs = it;
            retValue.EmplaceError(PerErrc::kResourceBusy);
        }
    }

    if (!retValue)
    {  // Release the acquired locks when proceeding is not possible (= not all locks could be acquired)
        for (auto it { PersistencyContainer::getKvsMap().begin() }; it != lockFailIteratorKvs; ++it)
        {
            ARA_PER_LOG_DEBUG() << "Releasing lock of KVS" << it->first << "as locking-stage failed";
            it->second->releaseLock();
        }

        for (auto it { PersistencyContainer::getFsMap().begin() }; it != lockFailIteratorFs; ++it)
        {
            ARA_PER_LOG_DEBUG() << "Releasing lock of FS" << it->first << "as locking-stage failed";
            it->second->releaseLock();
        }

        return retValue;
    }

    // Do the Reset

    // Perform the reset of all KVS:
    // Iterate over the global map of KVS and call PersistencyKvsStorage::remove()
    for (auto it { PersistencyContainer::getKvsMap().begin() };
         retValue && (it != PersistencyContainer::getKvsMap().end());
         ++it)
    {
        retValue = it->second->remove();
        if (!retValue)
        {
            ARA_PER_LOG_ERROR() << "KVS reset operation failed";
        }
    }

    // Perform the reset of all FS:
    // Iterate over the global map of FS and call PersistencyFileStorage::remove()
    for (auto it { PersistencyContainer::getFsMap().begin() }; retValue && (it != PersistencyContainer::getFsMap().end());
         ++it)
    {
        retValue = it->second->remove();
        if (!retValue)
        {
            ARA_PER_LOG_ERROR() << "FS reset operation failed";
        }
    }

    // Unload the configuration because either no KVS/FS exist anymore or something failed
    // and then some configs are already gone and sth. else is weird, so it is better
    // to not allow any operation anymore
    Persistency::unloadConfig();

    return retValue;
}

// ------------------------------------------------------------------------------------------------
// FileStorage related functions
// ------------------------------------------------------------------------------------------------

/// @brief Opens a file storage.
/// @param[in] proxy Identifier of the file proxy.
/// @returns A Result, containing a SharedHandle, or one of the errors defined for Persistency in PerErrc.
/// @note  This function acquires/releases the lock for the requested storage
///
/// @uptrace{SWS_PER_00116}
Result<SharedHandle<FileStorage>>
OpenFileStorage(const InstanceSpecifier& fs) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << fs.ToString();

    Result<SharedHandle<FileStorage>> result { Result<SharedHandle<FileStorage>>::FromValue() };

    utils::AbortIfPersistencyNotInitialized();
    auto configResult { Persistency::loadConfig() };
    if (!configResult.HasValue())
    {
        // coverity[autosar_cpp14_a8_5_0_violation] This violation is not caused by the call of the EmplaceError method.
        // coverity[cert_exp33_c_violation] This violation is not caused by the call of the EmplaceError method.
        // coverity[cert_exp53_cpp_violation] This violation is not caused by the call of the EmplaceError method.
        result.EmplaceError(configResult.Error());
        return result;
    }
    auto installResult { Persistency::installStorage(fs, CheckValidity::ENABLE) };
    if (!installResult.HasValue())
    {
        // coverity[autosar_cpp14_a8_5_0_violation] This violation is not caused by the call of the EmplaceError method.
        // coverity[cert_exp33_c_violation] This violation is not caused by the call of the EmplaceError method.
        // coverity[cert_exp53_cpp_violation] This violation is not caused by the call of the EmplaceError method.
        result.EmplaceError(installResult.Error());
        return result;
    }

    // currently fs is just the portName, not an actual instance specifier, so convert to StringView
    auto persistencyFileStorageOpt { PersistencyContainer::getFs(fs.ToString()) };
    if (!persistencyFileStorageOpt.has_value())
    {
        ARA_PER_LOG_ERROR() << "Finding FS from InstanceSpecifier (" << fs.ToString() << ") failed";
        // coverity[autosar_cpp14_a8_5_0_violation] This violation is not caused by the call of the EmplaceError method.
        // coverity[cert_exp33_c_violation] This violation is not caused by the call of the EmplaceError method.
        // coverity[cert_exp53_cpp_violation] This violation is not caused by the call of the EmplaceError method.
        result.EmplaceError(PerErrc::kStorageNotFound);
        return result;
    }

    // Locking is done inside the Open()-function
    auto openResult { (*persistencyFileStorageOpt)->Open() };
    if (!openResult)
    {
        ARA_PER_LOG_ERROR() << "FS Open failed";
        // coverity[autosar_cpp14_a8_5_0_violation] This violation is not caused by the call of the EmplaceError method.
        // coverity[cert_exp33_c_violation] This violation is not caused by the call of the EmplaceError method.
        // coverity[cert_exp53_cpp_violation] This violation is not caused by the call of the EmplaceError method.
        result.EmplaceError(openResult.Error());
    }
    else
    {
        ARA_PER_LOG_DEBUG() << "FS Open success";
        // coverity[autosar_cpp14_a8_5_0_violation] This violation is not caused by the call of the EmplaceValue method.
        // coverity[cert_exp33_c_violation] This violation is not caused by the call of the EmplaceValue method.
        // coverity[cert_exp53_cpp_violation] This violation is not caused by the call of the EmplaceValue method.
        result.EmplaceValue(openResult.Value());
    }
    return result;
}

/// @brief Recover the whole file storage, including all files
/// @param[in] proxy Identifier of the file proxy.
/// @returns A Result, or one of the errors defined for Persistency in PerErrc.
/// @note  This function acquires/releases the lock for the requested storage
///
/// @uptrace{SWS_PER_00335}
Result<void>
RecoverAllFiles(const InstanceSpecifier& fs) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << fs.ToString();

    utils::AbortIfPersistencyNotInitialized();

    auto loadConfigResult { Persistency::loadConfig() };
    if (!loadConfigResult.HasValue())
    {
        return Result<void>::FromError(loadConfigResult.Error());
    }

    auto fsConfig { config::Config().fileStorage(fs) };
    if (!fsConfig.has_value())
    {
        ARA_PER_LOG_ERROR() << "storage" << fs.ToString() << "not found in config";
        return Result<void>::FromError(PerErrc::kStorageNotFound);
    }

    auto installResult { Persistency::installStorage(fs, CheckValidity::SKIP) };
    if (!installResult.HasValue())
    {
        return Result<void>::FromError(installResult.Error());
    }

    // currently fs is just the portName, not an actual instance specifier, so convert to StringView
    auto persistencyFileStorageOpt { PersistencyContainer::getFs(fs.ToString()) };
    if (!persistencyFileStorageOpt.has_value())
    {
        ARA_PER_LOG_ERROR() << "Finding FS from InstanceSpecifier failed";
        return Result<void>::FromError(PerErrc::kStorageNotFound);
    }

    // Locking is done inside the recover()-function
    // Delegate resetting of the files to the FS
    Result<void> result { (*persistencyFileStorageOpt)->recover() };
    return result;
}

/// @brief Reset the whole file storage, including all files
/// @param[in] proxy Identifier of the file proxy.
/// @returns A Result, or one of the errors defined for Persistency in PerErrc.
/// @note  This function acquires/releases the lock for the requested storage
///
/// @uptrace{SWS_PER_00336}
Result<void>
ResetAllFiles(const InstanceSpecifier& fs) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << fs.ToString();

    Result<void> result { Result<void>::FromValue() };

    utils::AbortIfPersistencyNotInitialized();

    auto loadConfigResult { Persistency::loadConfig() };
    if (!loadConfigResult.HasValue())
    {
        return Result<void>::FromError(loadConfigResult.Error());
    }

    auto fsConfig { config::Config().fileStorage(fs) };
    if (!fsConfig.has_value())
    {
        ARA_PER_LOG_ERROR() << "storage" << fs.ToString() << "not found in config";
        return Result<void>::FromError(PerErrc::kStorageNotFound);
    }

    auto installResult { Persistency::installStorage(fs, CheckValidity::ENABLE) };
    if (!installResult.HasValue())
    {
        return Result<void>::FromError(installResult.Error());
    }

    // currently fs is just the portName, not an actual instance specifier, so convert to StringView
    auto persistencyFileStorageOpt { PersistencyContainer::getFs(fs.ToString()) };
    if (!persistencyFileStorageOpt.has_value())
    {
        ARA_PER_LOG_ERROR() << "Finding FS from InstanceSpecifier failed";
        result.EmplaceError(PerErrc::kStorageNotFound);
        return result;
    }

    // Locking is done inside the reset()-function
    // Delegate resetting of the files to the FS
    result = (*persistencyFileStorageOpt)->reset();
    return result;
}

/// @brief Returns the space in bytes currently occupied by a File Storage.
/// @param[in] The shortName path of a PortPrototype typed by a PersistencyFileProxyInterface.
/// @returns A Result, containing the occupied space in bytes, or one of the errors defined for Persistency in PerErrc.
/// @note  This function acquires/releases the lock for the requested storage
///
/// @uptrace{SWS_PER_00406}
Result<uint64_t>
GetCurrentFileStorageSize(const InstanceSpecifier& fs) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << fs.ToString();

    utils::AbortIfPersistencyNotInitialized();

    // Load config without installing storages
    auto configResult { Persistency::loadConfig() };
    if (!configResult)
    {
        return Result<uint64_t>::FromError(configResult.Error());
    }

    // currently fs is just the portName, not an actual instance specifier, so convert to StringView
    auto fsOpt { PersistencyContainer::getFs(fs.ToString()) };
    if (!fsOpt.has_value())
    {
        ARA_PER_LOG_ERROR() << "Finding file storage from InstanceSpecifier (" << fs.ToString() << ") failed";
        return Result<uint64_t>::FromError(PerErrc::kStorageNotFound);
    }

    auto res { (*fsOpt)->getCurrentStorageSize() };
    if (res.CheckError(PerErrc::kFileNotFound))
    {
        // If the FS could not be found on the filesystem, return size 0
        return Result<uint64_t>::FromValue(0U);
    }

    return res;
}

// ------------------------------------------------------------------------------------------------
// KeyValueStorage related functions
// ------------------------------------------------------------------------------------------------

/// @brief Opens a key-value storage.
/// @param[in] kvs The shortName of a PortPrototype typed by a PersistencyKeyValueDatabaseInterface.
/// @returns A Result, containing a SharedHandle, or one of the errors defined for Persistency in PerErrc.
/// @note  This function acquires/releases the lock for the requested storage
///
/// @uptrace{SWS_PER_00052}
Result<SharedHandle<KeyValueStorage>>
OpenKeyValueStorage(const InstanceSpecifier& kvs) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << kvs.ToString();

    Result<SharedHandle<KeyValueStorage>> result { Result<SharedHandle<KeyValueStorage>>::FromValue() };
    utils::AbortIfPersistencyNotInitialized();

    auto configResult { Persistency::loadConfig() };
    if (!configResult.HasValue())
    {
        // coverity[autosar_cpp14_a8_5_0_violation] This violation is not caused by the call of the EmplaceError method.
        // coverity[cert_exp33_c_violation] This violation is not caused by the call of the EmplaceError method.
        // coverity[cert_exp53_cpp_violation] This violation is not caused by the call of the EmplaceError method.
        result.EmplaceError(configResult.Error());
        return result;
    }
    auto installResult { Persistency::installStorage(kvs, CheckValidity::ENABLE) };
    if (!installResult.HasValue())
    {
        // coverity[autosar_cpp14_a8_5_0_violation] This violation is not caused by the call of the EmplaceError method.
        // coverity[cert_exp33_c_violation] This violation is not caused by the call of the EmplaceError method.
        // coverity[cert_exp53_cpp_violation] This violation is not caused by the call of the EmplaceError method.
        result.EmplaceError(installResult.Error());
        return result;
    }

    // currently kvs is just a port name, not an instance specifier, so convert to StringView
    auto persistencyKeyValueStorageOpt { PersistencyContainer::getKvs(kvs.ToString()) };
    if (!persistencyKeyValueStorageOpt.has_value())
    {
        ARA_PER_LOG_ERROR() << "Finding KVS from InstanceSpecifier (" << kvs.ToString() << ") failed";
        // coverity[autosar_cpp14_a8_5_0_violation] This violation is not caused by the call of the EmplaceError method.
        // coverity[cert_exp33_c_violation] This violation is not caused by the call of the EmplaceError method.
        // coverity[cert_exp53_cpp_violation] This violation is not caused by the call of the EmplaceError method.
        result.EmplaceError(PerErrc::kStorageNotFound);
        return result;
    }

    // Locking is done inside the Open()-function
    auto openResult { (*persistencyKeyValueStorageOpt)->Open() };
    if (!openResult)
    {
        ARA_PER_LOG_ERROR() << "KVS Open failed";
        // coverity[autosar_cpp14_a8_5_0_violation] This violation is not caused by the call of the EmplaceError method.
        // coverity[cert_exp33_c_violation] This violation is not caused by the call of the EmplaceError method.
        // coverity[cert_exp53_cpp_violation] This violation is not caused by the call of the EmplaceError method.
        result.EmplaceError(openResult.Error());
    }
    else
    {
        ARA_PER_LOG_DEBUG() << "KVS Open success";
        // coverity[autosar_cpp14_a8_5_0_violation] This violation is not caused by the call of the EmplaceValue method.
        // coverity[cert_exp33_c_violation] This violation is not caused by the call of the EmplaceValue method.
        // coverity[cert_exp53_cpp_violation] This violation is not caused by the call of the EmplaceValue method.
        result.EmplaceValue(openResult.Value());
    }
    return result;
}

/// @brief Recover an instance of KeyValueStorage. Recovers a key-value storage when the redundancy checks fail.
/// @param[in] kvs The shortName of a PortPrototype typed by a PersistencyKeyValueDatabaseInterface.
/// @returns A Result, being either empty or containing one of the errors defined for Persistency in PerErrc.
/// @note  This function acquires/releases the lock for the requested storage
///
/// @uptrace{SWS_PER_00333}
Result<void>
RecoverKeyValueStorage(const InstanceSpecifier& kvs) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << kvs.ToString();

    utils::AbortIfPersistencyNotInitialized();

    auto loadConfigResult { Persistency::loadConfig() };
    if (!loadConfigResult.HasValue())
    {
        return Result<void>::FromError(loadConfigResult.Error());
    }

    auto kvsConfig { config::Config().keyValueStorage(kvs) };
    if (!kvsConfig.has_value())
    {
        ARA_PER_LOG_ERROR() << "storage" << kvs.ToString() << "not found in config";
        return Result<void>::FromError(PerErrc::kStorageNotFound);
    }

    auto installResult { Persistency::installStorage(kvs, CheckValidity::SKIP) };
    if (!installResult.HasValue())
    {
        return Result<void>::FromError(installResult.Error());
    }

    // currently kvs is just a port name, not an instance specifier, so convert to StringView
    auto kvsOpt { PersistencyContainer::getKvs(kvs.ToString()) };
    if (!kvsOpt.has_value())
    {
        ARA_PER_LOG_ERROR() << "Finding KVS from InstanceSpecifier (" << kvs.ToString() << ") failed";
        return Result<void>::FromError(PerErrc::kStorageNotFound);
    }
    return (*kvsOpt)->recover();
}

/// @brief Reset an instance of KeyValueStorage.
/// @details Reset a key-value storage to the initial state,
///          containing only keys which were deployed from the manifest, with their initial values.
/// @param[in] kvs The shortName of a PortPrototype typed by a PersistencyKeyValueDatabaseInterface.
/// @returns A Result, being either empty or containing one of the errors defined for Persistency in PerErrc.
/// @note  This function acquires/releases the lock for the requested storage
///
/// @uptrace{SWS_PER_00334}
/// @threadsafety{re-entrant}
Result<void>
ResetKeyValueStorage(const InstanceSpecifier& kvs) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << kvs.ToString();

    utils::AbortIfPersistencyNotInitialized();

    auto loadConfigResult { Persistency::loadConfig() };
    if (!loadConfigResult.HasValue())
    {
        return Result<void>::FromError(loadConfigResult.Error());
    }

    auto kvsConfig { config::Config().keyValueStorage(kvs) };
    if (!kvsConfig.has_value())
    {
        ARA_PER_LOG_ERROR() << "storage" << kvs.ToString() << "not found in config";
        return Result<void>::FromError(PerErrc::kStorageNotFound);
    }

    // currently kvs is just a port name, not an instance specifier, so convert to StringView
    auto kvsOpt { PersistencyContainer::getKvs(kvs.ToString()) };
    if (!kvsOpt.has_value())
    {
        ARA_PER_LOG_ERROR() << "Finding KVS from InstanceSpecifier (" << kvs.ToString() << ") failed";
        return Result<void>::FromError(PerErrc::kStorageNotFound);
    }

    return (*kvsOpt)->reset();
}

/// @brief Removes the removable portion of KVS storage cache from memory.
/// @details It clears the RAM DB of the KVS.
/// @param[in] Shared pointer to the KvsImpl member of the KVS.
/// @returns A Result of void. In case of an error, it contains any of the errors defined below, or a vendor
///          specific error.
/// @note  This function acquires/releases the lock for the requested storage.
Result<void>
// coverity[autosar_cpp14_a8_4_11_violation] Smart pointer usage is necessary for searching purpose.
RemoveKeyValueStorageCache(std::shared_ptr<void> kvsImpl) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << kvsImpl.get();

    Result<void> result { Result<void>::FromValue() };

    if (persistency::Persistency::isInitialized())
    {
        auto persistencyKeyValueStorageOpt { PersistencyContainer::getKvs(kvsImpl) };
        if (!persistencyKeyValueStorageOpt.has_value())
        {
            ARA_PER_LOG_ERROR() << "Finding KVS from KVS Impl (" << kvsImpl.get() << ") failed";
            result.EmplaceError(PerErrc::kStorageNotFound);
            return result;
        }

        (*persistencyKeyValueStorageOpt)->removeStorageCache();
        ARA_PER_LOG_DEBUG() << "KVS cache removed";
    }

    return result;
}

/// @brief Returns the space in bytes currently occupied by a Key-Value Storage.
///
/// The returned size includes all meta data and the space used for redundancy and backups.
///
/// The returned size is only accurate if no other operation on the Key-Value Storage takes place at the same time.
///
/// @traceid{SWS_PER_00405}@tracestatus{valid}
/// @uptrace{RS_PER_00017}
/// @uptrace{RS_AP_00119}
/// @uptrace{RS_AP_00120}
/// @uptrace{RS_AP_00121}
/// @uptrace{RS_AP_00127}
/// @uptrace{RS_AP_00128}
/// @uptrace{RS_AP_00129}
/// @uptrace{RS_AP_00132}
/// @threadsafety{re-entrant}
/// @param[in] kvs The shortName path of a PortPrototype typed by a PersistencyKeyValueStorageInterface.
/// @returns A Result containing the occupied space in bytes. In case of an error, it contains any of the errors defined
///          below, or a vendor specific error.
/// @error PerErrc::kStorageNotFound Returned if the passed InstanceSpecifier does not match any
///                                  PersistencyKeyValueStorageInterface configured for this Executable.
/// @error PerErrc::kPhysicalStorageFailure Returned if access to the storage fails.
Result<uint64_t>
GetCurrentKeyValueStorageSize(const InstanceSpecifier& kvs) noexcept
{
    CHRONO_MEASUREMENT;
    ARA_PER_LOG_PUBLIC_INTERFACE() << "called with" << kvs.ToString();

    utils::AbortIfPersistencyNotInitialized();

    // Load config without installing storages
    auto configResult { Persistency::loadConfig() };
    if (!configResult)
    {
        return Result<uint64_t>::FromError(configResult.Error());
    }

    // currently kvs is just a port name, not an instance specifier, so convert to StringView
    auto kvsOpt { PersistencyContainer::getKvs(kvs.ToString()) };
    if (!kvsOpt.has_value())
    {
        ARA_PER_LOG_ERROR() << "Finding KVS from InstanceSpecifier (" << kvs.ToString() << ") failed";
        return Result<uint64_t>::FromError(PerErrc::kStorageNotFound);
    }

    auto res { (*kvsOpt)->getCurrentStorageSize() };
    if (res.CheckError(PerErrc::kFileNotFound))
    {
        // If the KVS could not be found on the filesystem, return size 0
        return Result<uint64_t>::FromValue(0U);
    }

    return res;
}

}  // namespace per
}  // namespace ara
