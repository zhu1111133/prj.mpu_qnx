/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PERSISTENCY_PERSISTENCY_FILE_STORAGE_H
#define PERSISTENCY_PERSISTENCY_FILE_STORAGE_H

#include "ipersistency_file_storage.h"

#include "config/file_storage.h"
#include "file_storage/file_storage_impl.h"

#include <ara/core/result.h>

#include <atomic>

namespace persistency
{

class PersistencyFileStorage : public IPersistencyFileStorage
{
public:
    /// @brief     Constructor
    /// @details   Creates and validates the necessary objects for the initialisation:
    ///            SizeObserver, FileStateInfo, File Storage implementation
    ///            If there is an error during creating any of these objects, the constructor will place an error
    ///            in the m_error member variable, and the construction process stops
    /// @param[in] fsConfig object containing configuration data for the file storage
    PersistencyFileStorage(const config::FileStorage& fsConfig);

    /// @brief Default destructor
    ~PersistencyFileStorage() override = default;

    /// Interface IPersistencyStorage

    /// @brief   Recover all files in the FS
    /// @details This function is called by RecoverAllFiles() to recover the files for this FS
    /// @note    This function acquires/releases the storage lock internally
    /// @return  A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    recover() override;

    /// @brief   Reset all files in the FS
    /// @details This function is called by ResetAllFiles() to reset the files for this FS
    /// @note    This function acquires/releases the storage lock internally
    /// @return  A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    reset() override;

    /// @brief   Update the FS with the data from the manifest
    /// @details This function is called by UpdatePersistency() to import the new data from the manifest
    /// @note    This function _does not_ acquire/release the storage lock, this has to be done by the calling function!
    /// @param[in] checkValidity set to ENABLE if storage validity should be checked, otherwise SKIP
    /// @return  A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ///
    /// @verbatim embed:rst:leading-slashes
    /// .. uml:: persistency_file_storage_update_SD.puml
    /// @endverbatim
    ara::core::Result<void>
    update(CheckValidity checkValidity) override;

    /// @brief   Remove all files from the FS
    /// @details This function is called by ResetPersistency() to prepare removal of the app
    /// @note    This function _does not_ acquire/release the storage lock, this has to be done by the calling function!
    /// @return  A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    remove() override;

    /// @brief Removes the removable portion of FS cache from memory.
    /// @note  Not implemented as no portion of FS cache is removed from memory
    void
    removeStorageCache() override;

    /// @brief Not implemented yet
    ara::core::Result<uint64_t>
    getSize() const override;

    /// @brief   Get the size of the current file storage in bytes
    /// @details The size of the storage is calculated based on the size of file contents, not based on the size
    ///          and amount of allocated blocks in the filesystem
    /// @return  A Result, containing the size of the file storage in bytes, or one of the errors defined for Persistency
    ///          in PerErrc in case of error
    ara::core::Result<uint64_t>
    getCurrentStorageSize() const override;

    /// Interface IPersistencyFileStorage

    /// @brief   Open the FS and return a handle to it
    /// @details This function is called by the application when it wants to use the storage
    /// @note    This function acquires the storage lock (it will be released when the storage was closed)
    /// @return  A Result, containing the shared handle to the file storage, or one of the errors defined for Persistency
    ///          in PerErrc in case of error
    ara::core::Result<ara::per::SharedHandle<ara::per::FileStorage>>
    Open() override;

    /// @brief  Check if the file storage is valid
    /// @return A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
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

    /// @brief Check if the storage has been installed
    bool
    isInstalled() const noexcept override;

private:
    ara::core::pmr::polymorphic_allocator<void> m_alloc { GLOBAL_MEM::get().get_memory_resource() };
    std::shared_ptr<file_storage::FileStorageImpl> m_fileStorage;
    std::shared_ptr<file_storage::FileStateInfo> m_fileStateInfo { nullptr };
    std::shared_ptr<resource_management::SizeObserver> m_sizeObserver { nullptr };

    config::FileStorage m_fsConfig;
    ara::core::Result<void> m_error;
    bool m_isInstalled;

    /// @brief   It restore the backup data for fs.
    /// @details This function is called for restore case in update. It helps in restoring the fs backup
    ///          data for given instance .
    /// @return  A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    restoreBackupHelper() const;

    /// @brief   It performs installation of fs from manifest data
    /// @details This function is used where data from manifest needed to be installed.
    /// @return  A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    updatePersistentDataHelper() const;

    std::mutex m_mutexGuard;
    std::atomic<ELockType> m_storageLock {};
};

}  // namespace persistency

#endif  // PERSISTENCY_PERSISTENCY_FILE_STORAGE_H
