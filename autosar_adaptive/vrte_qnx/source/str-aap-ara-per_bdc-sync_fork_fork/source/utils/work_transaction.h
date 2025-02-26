/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UTILS_WORK_TRANSACTION_H
#define UTILS_WORK_TRANSACTION_H

#include "utils/pmr.h"
#include <ara/core/pmr/memory_resource.h>

namespace utils
{
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief   This class provides means to implement transaction safety for files/folders
/// @details Here with Transaction safety it is not meant that the modifications are not visible until all changes are
///          done but that, when the system is restarted unexpectedly, no data corruption occurs.
///
///          To *Start* a transaction the function Start() has to be called.
///          It creates a backup (BACKUP) of the yet unmodified data (WORKING).\n
///          To ease the work, the given path (c'tor) is WORKING. So the calling code does not need to be aware that
///          other paths are created and used.
///
///          To *Rollback* a transaction the function Rollback() has to be called.
///          It replaces the modified data in WORKING with BACKUP.
///
///          To *Commit* a transaction the function Commit() has to be called.
///          It removes BACKUP as WORKING contains now the newest/valid data.
///
///          If no transaction shall be started but a check if a transaction was interrupted before
///          shall be performed RecoverFailed() can be called.
///          The function checks if BACKUP exists and replaces WORKING with BACKUP if it does.
///          ! This function is not needed if Start() will be called (it does this internally) !
///
///          The BACKUP and TEMP files are stored in a separate directory, dictated by the paths given to the
///          constructor. This is done to avoid polluting the file namespace in storages and causing unwanted
///          behaviour if the BACKUP and TEMP file names collide with user-defined file names.
///
///          (More detailed descriptions can be found in the respective functions)
///
///          Covered power failure scenarios:
///          - Power loss during operation (working on the data): BACKUP is unmodified and will be restored.
///          - Power loss during Flush (WORKING->BACKUP): Either WORKING or BACKUP and WORKING are intact -> no problem
///          - Power loss during Rollback: "Replacing" WORKING with BACKUP is atomic
///          - Power loss during Commit: WORKING is not modified, "removing" BACKUP is atomic
///
/// @warning Multiple transactions on the same path/file are not allowed and will lead to unpredictable results
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

class WorkTransaction
{
public:
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief default constructor
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    WorkTransaction() = delete;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief     Constructor
    /// @details   Creates a WorkTransaction instance for the given working path
    /// @param[in] parentDir    Path to the parent directory containing the file/directory
    /// @param[in] fileName     Name of the file/directory
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    WorkTransaction(const utils::pmr::String& parentDir, const utils::pmr::String& fileName) noexcept;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief Copy constructor (removed)
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    WorkTransaction(const WorkTransaction&) = delete;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief Move constructor
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    WorkTransaction(WorkTransaction&& w) noexcept;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief copy assignment (removed)
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    WorkTransaction&
    operator=(const WorkTransaction&) = delete;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief move assignment
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    WorkTransaction&
    operator=(WorkTransaction&& w) noexcept;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief destructor
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    virtual ~WorkTransaction();

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief   Start a transaction: Create Backup of the data
    /// @details Creates a backup (BACKUP) of the directory for which the transaction was created (WORKING).\n
    ///          Workflow:
    ///          - if TMP exists delete it
    ///          - check if BACKUP exists
    ///            - YES: a transaction was interrupted before -> restore BACKUP
    ///              - if WORKING exists delete it
    ///              - copy BACKUP to WORKING
    ///            - NO: no transaction was interrupted -> create BACKUP
    ///              - copy WORKING to TMP
    ///              - move TMP to BACKUP
    /// @return true if BACKUP was created successfully, false otherwise
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    bool
    Start() noexcept;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief   Commit the active transaction: Remove the backup of the data.
    /// @details Finishing a transaction is done by removing BACKUP as WORKING contains the newest data.\n
    ///          Workflow:
    ///          - delete BACKUP
    /// @return  true if BACKUP was removed successfully, false otherwise
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    bool
    Commit() noexcept;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief   Rollback the active transaction. The backup is restored.
    /// @details All changes have to be undone. This is achieved by restoring the backup.\n
    ///          Workflow:
    ///          - delete WORKING
    ///          - move BACKUP to WORKING
    /// @return  true if restoring was successful, false otherwise
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    bool
    Rollback() noexcept;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief   Flush the active transaction. Like Commit() but the Transaction is kept active for further usage.
    /// @details Updates the backup with the modified data.\n
    ///          Workflow:
    ///          - move BACKUP to TMP
    ///          - delete TMP
    ///          - copy WORKING to TMP
    ///          - move TMP to BACKUP
    /// @return  true if WORKING was copied to BACKUP successfully, false otherwise
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    bool
    Flush() const noexcept;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief   Check if an old transaction exists and recover if yes.
    /// @details Check if an old transaction exists. This is the case if the transaction was interrupted by eg.
    ///          a crash or power-loss.\n
    ///          If an old transaction exists (BACKUP exists) the backup has to be restored.\n
    ///          Workflow (if recover is needed):
    ///          - delete WORKING
    ///          - move BACKUP to WORKING
    /// @return  true if no error occurred, false otherwise
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    bool
    RecoverFailed() const noexcept;

private:
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief  Helper function to do initial checks and recovery if needed
    /// @param[in] deleteBackup Flag to show if BACKUP shall be deleted or retained
    /// @return true if the checks and operations were successful, false otherwise
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    bool
    setupAndRecover(bool deleteBackup) const noexcept;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief  Helper function to check if all required paths exit
    /// @return true if the checks were successful, false otherwise
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    bool
    checkAllPaths() const noexcept;

    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    /// @brief  Helper function that creates the directory where BACKUP and TEMP files shall be located if it does not
    /// exist
    /// @return true if the the transaction safety directory exists after function execution, false otherwise
    ///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
    bool
    createTransactionBaseDirectory() const noexcept;

    /// Flag to ensure that Commit() can only be called if Start() was called before
    bool m_isTransactionActive {};

    /// Path to the working file/directory
    utils::pmr::String m_workingPath;

    /// Path to the backup file/directory
    utils::pmr::String m_backupPath;

    /// Path to the temporary file/directory
    utils::pmr::String m_tempPath;
};

}  // namespace utils

#endif  // UTILS_WORK_TRANSACTION_H
