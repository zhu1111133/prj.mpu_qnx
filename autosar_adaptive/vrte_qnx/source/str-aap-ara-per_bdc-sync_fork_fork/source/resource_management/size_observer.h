/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#ifndef RESOURCE_MANAGER_SIZE_OBSERVER_H
#define RESOURCE_MANAGER_SIZE_OBSERVER_H

#include "config/storage.h"
#include "utils/global_constants.h"
#include "utils/pmr.h"

#include <ara/core/map.h>
#include <ara/core/pmr/memory_resource.h>
#include <ara/core/result.h>

#include <mutex>

namespace resource_management
{

using RsvIdT = uint16_t;
using RsvSizeT = int64_t;
using RsvMapT = utils::pmr::Map<RsvIdT, RsvSizeT>;
using FileSizeT = uint64_t;
using StorageSizeT = uint64_t;

/// @verbatim embed:rst:leading-slashes
/// .. uml:: SizeObserver_SD.puml
/// @endverbatim

/// @brief SizeObserver - A class that manages the size of a given storage. Each storage object shall have its own
/// instance of this class to observe its size limitations when changing the storage's internal files on the file
/// system.
///
/// @details SizeObserver ensures that the storage remains within the configured limits, set with mMinSize and mMaxSize.
/// mMaxSize must always be larger than mMinSize, and mMaxSize must have a value >0.
///
/// mMinSize is the minimum size that the storage must occupy. SizeObserver ensures this by using a filler file whose
/// size in addition to the size occupied by the storage itself equals to mMinSize.
///
/// mMaxSize is the maximum size that the storage can occupy. SizeObserver ensures this by returning
/// PerErrc::kOutOfStorageSpace if the storage attempts to reserve storage space past its capacity.
///
/// Whenever a storage is intending to make changes to the storage, it should reserve size via reserveStorage. Once the
/// storage has made the change, it should call confirmStorage to confirm that the change has happened. If the change
/// failed and the reserved storage is not needed anymore, the reserved space should be freed with cancelStorage.
///
class SizeObserver final
{
public:
    /// @verbatim embed:rst:leading-slashes
    /// .. uml:: SizeObserver_constructer_SD.puml
    /// @endverbatim
    explicit SizeObserver(const config::Storage& cfg);

    /// @brief Validate error has any errors
    /// @returns A Result of void. In case of an error, it contains error code.
    ara::core::Result<void>
    valid() const;

    /// @brief Get current storage size, that contains backup and filler file size
    /// @returns Current storage size
    StorageSizeT
    getStorageSize() const;

    /// @brief Reserves space in the storage
    /// @details Before the space is reserved, we check that there is enough space in the storage,
    /// if not, PerErrc::kOutOfStorageSpace is returned
    /// @param[in] size Size of storage space to reserve
    /// @returns Reservation ID on success, otherwise error code
    /// @verbatim embed:rst:leading-slashes
    /// .. uml:: SizeObserver_reserveStorage_SD.puml
    /// @endverbatim
    ara::core::Result<RsvIdT>
    reserveStorage(RsvSizeT size);

    /// @brief Deregister reservation and update storage size
    /// @param[in] id Id for the confirmed reservation
    /// @returns Storage size which is deregistered and updated, or error code
    ara::core::Result<RsvSizeT>
    confirmStorage(RsvIdT id);

    /// @brief Frees reserved storage space for the given reservation ID
    /// @param[in] id Id for the deregistered reservation
    /// @returns A Result of void. In case of an error, it contains error code
    ara::core::Result<void>
    cancelStorage(RsvIdT id);

    /// @brief Frees reserved storage space for the given reservation ID, without locking the mutex
    /// @param[in] id Id for the deregistered reservation
    /// @returns A Result of void. In case of an error, it contains error code
    ara::core::Result<void>
    cancelStorageImpl(RsvIdT id);

    /// @brief Resets the sizes observed, including filler file. Usually called when an entire storage is removed
    void
    reset();

    // rule of five
    // no copy, no move to prevent slicing
    ~SizeObserver() = default;
    SizeObserver(const SizeObserver&) = delete;
    SizeObserver&
    operator=(const SizeObserver&) = delete;
    SizeObserver(SizeObserver&&) = delete;
    SizeObserver&
    operator=(SizeObserver&&) = delete;

private:
    ara::core::pmr::polymorphic_allocator<void> m_alloc { GLOBAL_MEM::get().get_memory_resource() };
    ara::core::Result<void> error {};

    // Configuration parameters
    StorageSizeT mMinSize { 0U };            ///< configured minimum size
    StorageSizeT mMaxSize { 0U };            ///< configured maximum size
    utils::pmr::String mFolder { m_alloc };  ///< absolute path name for storage

    // for management size
    utils::pmr::String mFillerPathName { m_alloc };  ///< absolute path name for filler file
    FileSizeT mFillerSize { 0U };                    ///< current filler file size
    StorageSizeT mStorageSize { 0U };                ///< current storage size

    // for reservation of storage
    mutable std::mutex mMutex {};
    RsvMapT mRsvMap { GLOBAL_MEM::get().get_memory_resource() };
    RsvIdT mRsvId { 0U };
    RsvSizeT mReservedSizePositive { 0 };  ///< reserved storage size to check for overflow of size limitations
    RsvSizeT mReservedSizeNegative { 0 };  ///< reserved storage size to check for underflow of available storage size

    // for configuration parameter
    /// @brief Parse config for resource management
    /// @param[in] cfg Storage configuration instance
    /// @returns A Result of void. In case of an error, it contains error code
    ara::core::Result<void>
    parseConfig(const config::Storage& cfg) noexcept;

    // for reservation of storage
    /// @brief Register a storage reservation to mRsvMap
    /// @param[in] size Reserved storage size
    /// @returns Reserved id or error code
    ara::core::Result<RsvIdT>
    registerReservation(RsvSizeT size) noexcept;

    /// @brief Deregister a storage reservation from mRsvMap
    /// @param[in] id Id for the deregistered reservation
    /// @returns Size that the deregistered reservation had
    RsvSizeT
    deregisterReservation(RsvIdT id) noexcept;

    /// @brief Confirm the reservation is registered in mRsvMap
    /// @param[in] id  Id for the confirmed reservation
    /// @returns True when reservation is registered, false otherwise
    bool
    existsReservation(RsvIdT id) const noexcept;

    // for management size
    /// @brief Update Storage size
    /// @param[in] diffSize Delta size to update
    /// @returns A Result of void. In case of an error, it contains error code
    ara::core::Result<void>
    updateStorageSize(RsvSizeT diffSize) noexcept;

    /// @brief Get current fill file size
    /// @returns A Result of void. In case of an error, it contains error code
    ara::core::Result<void>
    readFillerSize() noexcept;

    /// @brief Adjust fill file size
    /// @param[in] fillSize Size to fill
    /// @returns A Result of void. In case of an error, it contains error code
    ara::core::Result<void>
    adjustFillSize(FileSizeT fillSize) noexcept;

    /// @brief Calculate required fill size
    /// @param[in] size Size to calculate fill size
    /// @returns Required fill size when storage size is argument 'size'
    uint64_t
    calcFillSize(StorageSizeT size) const noexcept;

    /// @brief Get occupied observed size of the storage specified in the path
    /// @param[in] storagePath Path to a storage which to get the size from
    /// @returns Occupied size or error code
    ara::core::Result<uint64_t>
    getOccupiedObservedSize(const char* storagePath) noexcept;
};

/// @brief Make shared pointer of SizeObserver
/// @param[in] cfg Storage configuration instance
/// @returns Shared pointer of SizeObserver
std::shared_ptr<SizeObserver>
makeSizeObserver(const config::Storage& cfg);

}  // namespace resource_management

#endif  // RESOURCE_MANAGER_SIZE_OBSERVER_H
