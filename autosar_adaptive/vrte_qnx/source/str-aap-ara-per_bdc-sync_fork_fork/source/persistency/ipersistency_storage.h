/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PERSISTENCY_IPERSISTENCY_STORAGE_H
#define PERSISTENCY_IPERSISTENCY_STORAGE_H

#include "utils/common.h"

#include <ara/core/result.h>

#include <cstdint>

namespace persistency
{

class IPersistencyStorage
{
public:
    /// @brief Enum to define the different lock types that can be requested
    enum class ELockRequestType : uint8_t
    {
        normal = 0,  // normal lock - shall be used by all functions but open
        open = 1,    // open lock - shall be used by open
    };

    /// @brief Enum to define the different lock states
    enum class ELockType : uint8_t
    {
        unlocked = 0,     // No lock
        lock_open = 1,    // Locked by Opening a storage
        lock_normal = 2,  // Locked for any operation affecting the storage
    };

    /// @brief Default constructor
    IPersistencyStorage() = default;

    /// @brief Virtual destructor
    virtual ~IPersistencyStorage() = default;

    /// @note Rule of five : no Copy Constructor, Copy Assignment Operator, Move Constructor, Move Assignment Operator
    ///       to prevent slicing
    IPersistencyStorage(const IPersistencyStorage&) = delete;
    IPersistencyStorage&
    operator=(const IPersistencyStorage&) = delete;
    IPersistencyStorage(IPersistencyStorage&&) = delete;
    IPersistencyStorage&
    operator=(IPersistencyStorage&&) = delete;

    /// @brief  Recover all files in the FS / all Key/Value pairs in the KVS
    /// @note   This function acquires/releases the storage lock internally
    /// @return A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    virtual ara::core::Result<void>
    recover() = 0;

    /// @brief  Reset all files in the FS / all Key/Value pairs in the KVS
    /// @note   This function acquires/releases the storage lock internally
    /// @return A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    virtual ara::core::Result<void>
    reset() = 0;

    /// @brief Not implemented yet
    virtual ara::core::Result<uint64_t>
    getSize() const = 0;

    /// @brief   Get the size of the current storage in bytes
    /// @details The size of the storage is calculated based on the actual size of the underlying files, not based on
    ///          the size and amount of allocated blocks in the filesystem
    /// @return  A Result, containing the size of the storage in bytes, or one of the errors defined for Persistency
    ///          in PerErrc in case of error
    virtual ara::core::Result<uint64_t>
    getCurrentStorageSize() const = 0;

    /// @brief   Update the storage with the data from the manifest
    /// @details This function is called by UpdatePersistency() to import the new data from the manifest
    /// @note    This function _does not_ acquire/release the storage lock, this has to be done by the calling function!
    /// @param[in] checkValidity set to ENABLE if storage validity should be checked, otherwise SKIP
    /// @return  A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    virtual ara::core::Result<void>
    update(CheckValidity checkValidity) = 0;

    /// @brief   Remove all files from the FS / all Key/Value pairs from the KVS
    /// @details This function is called by ResetPersistency() to prepare removal of the app
    /// @note    This function _does not_ acquire/release the storage lock, this has to be done by the calling function!
    /// @return  A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    virtual ara::core::Result<void>
    remove() = 0;

    /// @brief Removes the removable portion of storage cache from memory.
    /// @details It clears the RAM DB if the storage is a KVS.
    /// @note  This function acquires/releases the lock for the storage.
    virtual void
    removeStorageCache() = 0;

    /// @brief   Acquire the lock for this storage
    /// @details There are two possibilities:
    ///          - open_lock:   This is used to lock the storage from other operations despite further open calls
    ///          - normal_lock: This is used to lock the storage from any other operation including open
    /// @param[in] type Type of the lock
    /// @return    true if the lock was acquired, false otherwise
    virtual bool
    acquireLock(const ELockRequestType type = ELockRequestType::normal) = 0;

    /// @brief Release the lock for this storage
    virtual void
    releaseLock() = 0;

    /// @brief Check if the storage has been installed
    virtual bool
    isInstalled() const noexcept = 0;
};

}  // namespace persistency

#endif  // PERSISTENCY_IPERSISTENCY_STORAGE_H
