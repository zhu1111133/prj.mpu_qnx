/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PERSISTENCY_PERSISTENCY_KEYVALUE_STORAGE_H
#define PERSISTENCY_PERSISTENCY_KEYVALUE_STORAGE_H

#include "ipersistency_keyvalue_storage.h"

#include "config/key_value_storage.h"
#include "key_value_storage/kvs_impl.h"
#include "utils/pmr.h"

#include <ara/core/pmr/memory_resource.h>
#include <ara/core/pmr/safe_memory_resource.h>

namespace persistency
{

class PersistencyKvsStorage : public IPersistencyKvsStorage
{
public:
    /// @brief     Constructor
    /// @details   Creates and validates the necessary objects for the initialisation:
    ///            Key/Value Storage pipe, SizeObserver, Key/Value Storage implementation
    ///            If there is an error during creating any of these objects, the constructor will place an error
    ///            in the m_error member variable, and the construction process stops
    /// @param[in] kvsConfig object containing configuration data for the key/value storage
    PersistencyKvsStorage(const config::KeyValueStorage& kvsConfig);

    /// @brief Default destructor
    ~PersistencyKvsStorage() override = default;

    /// Interface IPersistencyStorage

    /// @brief   Recover all Key/Value pairs in the KVS
    /// @details This function is called by RecoverKeyValueStorage() to recover all Key/Value pairs of this KVS
    /// @note    This function acquires/releases the storage lock internally
    /// @return  A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    recover() override;

    /// @brief   Reset all Key/Value pairs in the KVS
    /// @details This function is called by ResetKeyValueStorage() to reset all Key/Value pairs of this KVS
    /// @note    This function acquires/releases the storage lock internally
    /// @return  A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    reset() override;

    /// @brief   Update the KVS with the data from the manifest
    /// @details This function is called by UpdatePersistency() to import the new data from the manifest
    /// @note    This function _does not_ acquire/release the storage lock, this has to be done by the calling function!
    /// @param[in] checkValidity set to ENABLE if storage validity should be checked, otherwise SKIP
    /// @return  A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ///
    /// @verbatim embed:rst:leading-slashes
    /// .. uml:: persistency_kvs_storage_update_SD.puml
    /// @endverbatim
    ara::core::Result<void>
    update(CheckValidity checkValidity) override;

    /// @brief   Remove all Key/Value pairs from the KVS
    /// @details This function is called by ResetPersistency() to prepare removal of the app
    /// @note    This function _does not_ acquire/release the storage lock, this has to be done by the calling function!
    /// @return  A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    remove() override;

    /// @brief Removes the removable portion of KVS cache from memory.
    /// @details It clears the RAM DB of the KVS.
    /// @note  This function acquires/releases the lock for the storage.
    void
    removeStorageCache() override;

    /// @brief Not implemented yet
    ara::core::Result<uint64_t>
    getSize() const override;

    /// @brief   Get the size of the current key/value storage in bytes
    /// @details The size of the storage is calculated based on the size of file contents, not based on the size
    ///          and amount of allocated blocks in the filesystem
    /// @return  A Result, containing the size of the key/value storage in bytes, or one of the errors defined for
    ///          Persistency in PerErrc in case of error
    ara::core::Result<uint64_t>
    getCurrentStorageSize() const override;

    /// Interface IPersistencyKvsStorage

    /// @brief   Open the KVS and return a handle to it
    /// @details This function is called by the application when it wants to use the storage
    /// @note    This function acquires the storage lock (it will be released when the storage was closed)
    /// @return  A Result, containing the shared handle to the key/value storage, or one of the errors defined for
    ///          Persistency in PerErrc in case of error
    ara::core::Result<ara::per::SharedHandle<ara::per::KeyValueStorage>>
    Open() override;

    /// @brief   Check if the key/value storage is valid
    /// @returns A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    valid() const;

    /// @brief   Acquire the lock for this storage
    /// @details There are two possibilities:
    ///          - open_lock:   This is used to lock the storage from other operations despite further open calls
    ///          - normal_lock: This is used to lock the storage from any other operation including open
    /// @param[in] type Type of the lock
    /// @return    true if the lock was acquired, false otherwise
    bool
    acquireLock(const ELockRequestType type = ELockRequestType::normal) override;

    /// @brief   Release the lock for this storage
    void
    releaseLock() override;

    /// @brief   Check the integrity of the KVS by checking the presence of required internal files
    /// @return  A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    checkIntegrity() const;

    /// @brief Check if the storage has been installed
    bool
    isInstalled() const noexcept override;

    /// @brief  Returns a shared pointer to the KvsImpl member of a KVS
    /// @return Shared pointer to the KvsImpl member of a KVS
    std::shared_ptr<key_value_storage::KvsImpl>
    getKvsImpl() const noexcept override;

private:
    ara::core::pmr::polymorphic_allocator<void> m_alloc { GLOBAL_MEM::get().get_memory_resource() };

    ara::core::pmr::safe_memory_resource m_pipe_mem { utils::GlobalConstants::PAGE_SIZE * 120U };
    ara::core::pmr::polymorphic_allocator<void> m_pipe_alloc { &m_pipe_mem };
    std::shared_ptr<key_value_storage::KvsImpl> m_kvsImpl;
    config::KeyValueStorage m_kvsConfig;
    ara::core::Result<void> m_error;
    std::shared_ptr<resource_management::SizeObserver> m_sizeObserver;
    bool m_isInstalled;

    /// @brief   It restore the backup data for kvs.
    /// @details This function is called for restore case in update. It helps in restoring the kvs backup
    ///          data for given instance , and initialize the kvs with restored data
    /// @return  A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    restoreBackupHelper() const;

    /// @brief   It performs installation of kvs from manifest data
    /// @details This function is used where data from manifest needed to be installed.
    /// @return  A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    updatePersistentDataHelper() const;

    /// @brief   Reset all Key/Value pairs in the KVS
    /// @details Called internally for use without taking the lock for this storage
    /// @return  A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    resetImpl();

    std::mutex m_mutexGuard;
    std::atomic<ELockType> m_storageLock;
};

}  // namespace persistency

#endif  // PERSISTENCY_PERSISTENCY_KEYVALUE_STORAGE_H
