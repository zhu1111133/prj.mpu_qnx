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
    PersistencyFileStorage(const config::FileStorage& fsConfig);

    ~PersistencyFileStorage() override = default;

    // Interface IPersistencyStorage

    /// @brief   Recover all files in the FS
    /// @details This function is called by RecoverAllFiles() to recover the files for this FS
    /// @note    This function acquires/releases the storage lock internally
    ara::core::Result<void>
    recover() override;

    /// @brief   Reset all files in the FS
    /// @details This function is called by ResetAllFiles() to reset the files for this FS
    /// @note    This function acquires/releases the storage lock internally
    ara::core::Result<void>
    reset() override;

    /// @brief   Update the FS with the data from the manifest
    /// @details This function is called by UpdatePersistency() to import the new data from the manifest
    /// @note    This function _does not_ acquire/release the storage lock, this has to be done by the calling function!
    /// @verbatim embed:rst:leading-slashes
    /// .. uml:: persistency_file_storage_update_SD.puml
    /// @endverbatim
    ara::core::Result<void>
    update(bool appInitiatedRecoveryInProgress = false) override;

    /// @brief   Remove all files from the FS
    /// @details This function is called by ResetPersistency() to prepare removal of the app
    /// @note    This function _does not_ acquire/release the storage lock, this has to be done by the calling function!
    ara::core::Result<void>
    remove() override;

    ara::core::Result<uint64_t>
    getSize() const override;

    ara::core::Result<uint64_t>
    getCurrentStorageSize() const override;

    // Interface IPersistencyFileStorage
    /// @brief   Open the FS and return a handle to it
    /// @details This function is called by the application when it wants to use the storage
    /// @note    This function acquires the storage lock (it will be released when the storage was closed)
    ara::core::Result<ara::per::SharedHandle<ara::per::FileStorage>>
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

private:
    std::shared_ptr<file_storage::FileStorageImpl> m_fileStorage;
    std::shared_ptr<file_storage::FileStateInfo> m_fileStateInfo { nullptr };
    std::shared_ptr<resource_management::SizeObserver> m_sizeObserver { nullptr };

    config::FileStorage m_fsConfig;
    ara::core::Result<void> m_error;

    /// @brief   It restore the backup data for fs.
    /// @details This function is called for restore case in update. It helps in restoring the fs backup
    ///          data for given instance .
    /// @returns   result or error in case of failure
    ara::core::Result<void>
    restoreBackupHelper() const;

    /// @brief   It performs installation of fs from manifest data
    /// @details This function is used where data from manifest needed to be installed.
    /// @returns   result or error in case of failure
    ara::core::Result<void>
    updatePersistentDataHelper() const;

    std::mutex m_mutexGuard;
    std::atomic<ELockType> m_storageLock {};
};

}  // namespace persistency

#endif  // PERSISTENCY_PERSISTENCY_FILE_STORAGE_H
