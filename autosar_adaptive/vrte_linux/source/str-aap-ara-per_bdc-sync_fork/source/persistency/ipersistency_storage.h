/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PERSISTENCY_IPERSISTENCY_STORAGE_H
#define PERSISTENCY_IPERSISTENCY_STORAGE_H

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

    IPersistencyStorage() = default;

    // rule of five
    // no copy, no move to prevent slicing
    virtual ~IPersistencyStorage() = default;
    IPersistencyStorage(const IPersistencyStorage&) = delete;
    IPersistencyStorage&
    operator=(const IPersistencyStorage&) = delete;
    IPersistencyStorage(IPersistencyStorage&&) = delete;
    IPersistencyStorage&
    operator=(IPersistencyStorage&&) = delete;

    virtual ara::core::Result<void>
    recover() = 0;
    virtual ara::core::Result<void>
    reset() = 0;
    virtual ara::core::Result<uint64_t>
    getSize() const = 0;
    virtual ara::core::Result<uint64_t>
    getCurrentStorageSize() const = 0;
    virtual ara::core::Result<void>
    update(bool appInitiatedRecoveryInProgress) = 0;
    virtual ara::core::Result<void>
    remove() = 0;

    virtual bool
    acquireLock(const ELockRequestType type = ELockRequestType::normal) = 0;
    virtual void
    releaseLock() = 0;
};

}  // namespace persistency

#endif  // PERSISTENCY_IPERSISTENCY_STORAGE_H
