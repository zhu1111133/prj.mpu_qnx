/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PERSISTENCY_PERSISTENCY_KEYVALUE_STORAGE_H
#define PERSISTENCY_PERSISTENCY_KEYVALUE_STORAGE_H

#include "ipersistency_keyvalue_storage.h"

#include "config/key_value_storage.h"
#include "key_value_storage/kvs_impl.h"

namespace persistency
{

class PersistencyKvsStorage : public IPersistencyKvsStorage
{
public:
    PersistencyKvsStorage(const config::KeyValueStorage& kvsConfig);

    ~PersistencyKvsStorage() override = default;

    // Interface IPersistencyStorage
    /// @brief   Recover all Key/Value pairs in the KVS
    /// @details This function is called by RecoverKeyValueStorage() to recover all Key/Value pairs of this KVS
    /// @note    This function acquires/releases the storage lock internally
    ara::core::Result<void>
    recover() override;

    /// @brief   Reset all Key/Value pairs in the KVS
    /// @details This function is called by ResetKeyValueStorage() to reset all Key/Value pairs of this KVS
    /// @note    This function acquires/releases the storage lock internally
    ara::core::Result<void>
    reset() override;

    /// @brief   Update the KVS with the data from the manifest
    /// @details This function is called by UpdatePersistency() to import the new data from the manifest
    /// @note    This function _does not_ acquire/release the storage lock, this has to be done by the calling function!
    /// @verbatim embed:rst:leading-slashes
    /// .. uml:: persistency_kvs_storage_update_SD.puml
    /// @endverbatim
    ara::core::Result<void>
    update(bool appInitiatedRecoveryInProgress = false) override;

    /// @brief   Remove all files from the KVS
    /// @details This function is called by ResetPersistency() to prepare removal of the app
    /// @note    This function _does not_ acquire/release the storage lock, this has to be done by the calling function!
    ara::core::Result<void>
    remove() override;

    ara::core::Result<uint64_t>
    getSize() const override;

    ara::core::Result<uint64_t>
    getCurrentStorageSize() const override;

    // Interface IPersistencyKvsStorage
    /// @brief   Open the KVS and return a handle to it
    /// @details This function is called by the application when it wants to use the storage
    /// @note    This function acquires the storage lock (it will be released when the storage was closed)
    ara::core::Result<ara::per::SharedHandle<ara::per::KeyValueStorage>>
    Open() override;

    ara::core::Result<void>
    valid() const;

    /// @brief   Acquire the lock for this storage
    /// @details There are two possibilities:
    ///          - open_lock:   This is used to lock the storage from other operations despite further open calls
    ///          - normal_lock: This is used to lock the storage from any other operation including open
    /// @param[in] type Type of the lock
    /// @returns   true if the lock was acquired, false otherwise
    bool
    acquireLock(const ELockRequestType type = ELockRequestType::normal) override;

    /// @brief   Release the lock for this storage
    void
    releaseLock() override;

    /// @brief   Check the integrity of the KVS by checking the presence of required internal files
    /// @returns   specific error code in case of failure
    ara::core::Result<void>
    checkIntegrity() const;

private:
    std::shared_ptr<key_value_storage::KvsImpl> m_kvsImpl;
    config::KeyValueStorage m_kvsConfig;
    ara::core::Result<void> m_error;
    std::shared_ptr<resource_management::SizeObserver> m_sizeObserver;

    /// @brief   It restore the backup data for kvs.
    /// @details This function is called for restore case in update. It helps in restoring the kvs backup
    ///          data for given instance , and intialize the kvs with restored data
    /// @returns   result or error in case of failure
    ara::core::Result<void>
    restoreBackupHelper() const;

    /// @brief   It performs installation of kvs from manifest data
    /// @details This function is used where data from manifest needed to be installed.
    /// @returns   result or error in case of failure
    ara::core::Result<void>
    updatePersistentDataHelper() const;

    std::mutex m_mutexGuard;
    std::atomic<ELockType> m_storageLock {};
};

}  // namespace persistency

#endif  // PERSISTENCY_PERSISTENCY_KEYVALUE_STORAGE_H
