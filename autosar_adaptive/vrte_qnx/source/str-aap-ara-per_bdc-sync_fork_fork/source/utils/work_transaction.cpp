/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "file_system_helper.h"

#include "utils/chrono_measurement.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"
#include "utils/work_transaction.h"

#include <cstdlib>
#include <cstring>
#include <iostream>

namespace utils
{

using utils::FileSystemHelper;
using utils::PerElementHelper;

/// @detail Dynamic Allocations pool[from parameter]: 3 * PATH_MAX
WorkTransaction::WorkTransaction(const utils::pmr::String& parentDir, const utils::pmr::String& fileName) noexcept
    : m_isTransactionActive(false)
    , m_workingPath { parentDir.get_allocator() }
    , m_backupPath { parentDir.get_allocator() }
    , m_tempPath { parentDir.get_allocator() }
{
    CHRONO_MEASUREMENT;

    /// Name of the postfix of the backup path
    static constexpr const char* BACKUP_EXTENSION { "_backup" };

    /// Name of the postfix of the temporary path
    static constexpr const char* TEMP_EXTENSION { "_temp" };
    if ((parentDir.empty()) || (fileName.empty()))
    {
        ARA_PER_LOG_ERROR() << "invalid parentDir" << parentDir << "or fileName" << fileName;
        return;
    }

    m_workingPath = parentDir;
    m_workingPath += '/';
    m_workingPath += fileName;

    // Create a path for the WorkTransaction directory in the given parent directory
    // The paths to the WorkTransaction files will be:
    //      /parent_dir/work_transaction/file_name_backup
    //      /parent_dir/work_transaction/file_name_temp
    utils::pmr::String workTransactionDir { PerElementHelper::getStorageWorkTransactionPath(parentDir) };
    workTransactionDir += '/';
    workTransactionDir += fileName;

    // Store the paths internally.
    m_backupPath = workTransactionDir + BACKUP_EXTENSION;
    m_tempPath = workTransactionDir + TEMP_EXTENSION;
}

/// @brief move constructor
/// @detail Dynamic Allocations pool[from parameter]: 3 * PATH_MAX
WorkTransaction::WorkTransaction(WorkTransaction&& w) noexcept
    : m_isTransactionActive(w.m_isTransactionActive)
    , m_workingPath(w.m_workingPath)
    , m_backupPath(w.m_backupPath)
    , m_tempPath(w.m_tempPath)
{
    CHRONO_MEASUREMENT;

    w.m_workingPath.clear();
    w.m_backupPath.clear();
    w.m_tempPath.clear();
}

/// @brief move assignment
/// @detail Dynamic Allocations pool[from parameter]: 3 * PATH_MAX
WorkTransaction&
WorkTransaction::operator=(WorkTransaction&& w) noexcept
{
    CHRONO_MEASUREMENT;
    m_isTransactionActive = w.m_isTransactionActive;
    m_workingPath = w.m_workingPath;
    m_backupPath = w.m_backupPath;
    m_tempPath = w.m_tempPath;

    w.m_isTransactionActive = false;
    w.m_workingPath.clear();
    w.m_backupPath.clear();
    w.m_tempPath.clear();

    return *this;
}

/// @brief destructor
/// @detail Dynamic Allocations: 0
WorkTransaction::~WorkTransaction()
{
    // if a transaction is active, then do a rollback
    if (m_isTransactionActive)
    {
        static_cast<void>(Rollback());  // nothing to switch here, depending on what Rollback() returns
    }
}

/// @brief helper function that checks if all paths exist
/// @detail Dynamic Allocations: 0
bool
WorkTransaction::checkAllPaths() const noexcept
{
    CHRONO_MEASUREMENT;
    if (m_workingPath.empty())
    {
        ARA_PER_LOG_FATAL() << "m_workingPath is empty";
        return false;
    }
    if (m_backupPath.empty())
    {
        ARA_PER_LOG_FATAL() << "m_backupPath is empty";
        return false;
    }
    if (m_tempPath.empty())
    {
        ARA_PER_LOG_FATAL() << "m_tempPath is empty";
        return false;
    }

    return true;
}

/// @brief helper function that creates the transaction safety directory if it does not exist
/// @detail Dynamic Allocations pool[from parameter]: PATH_MAX
bool
WorkTransaction::createTransactionBaseDirectory() const noexcept
{
    CHRONO_MEASUREMENT;

    if (m_backupPath.empty())
    {
        ARA_PER_LOG_ERROR() << "m_backupPath is empty";
        return false;
    }

    // Get the transaction safety directory by removing everything after the last '/' in the backup path
    utils::pmr::String workTransactionDirPath;
    const size_t pos { m_backupPath.rfind('/') };
    if (pos != utils::pmr::String::npos)
    {
        workTransactionDirPath = m_backupPath.substr(0U, pos);
    }
    else
    {
        ARA_PER_LOG_ERROR() << "'/' not found in path " << workTransactionDirPath;
        return false;
    }

    // Check if the worktransaction directory exists
    if (FileSystemHelper::getFileType(workTransactionDirPath.c_str()) != FileSystemHelper::FileType::E_IS_DIRECTORY)
    {
        // If not, create one
        if (!FileSystemHelper::createRecursive(workTransactionDirPath.c_str(), FileSystemHelper::FileType::E_IS_DIRECTORY))
        {
            ARA_PER_LOG_ERROR() << "Create directory failed!" << workTransactionDirPath;
            return false;
        }
    }

    return true;
}

/// @brief initial checks and recovery
/// @detail Dynamic Allocations pool[from parameter]: PATH_MAX
bool
WorkTransaction::setupAndRecover(bool deleteBackup) const noexcept
{
    CHRONO_MEASUREMENT;
    /////////
    // Checks
    /////////

    // Check that paths are not empty
    if (!checkAllPaths())
    {
        ARA_PER_LOG_ERROR() << "checkAllPaths failed";
        return false;
    }

    // Check that WORKING or BACKUP exist
    auto path_checked { m_backupPath };
    auto check_result { FileSystemHelper::getFileType(path_checked.c_str()) };
    if (check_result == FileSystemHelper::FileType::E_NO_EXISTS)
    {
        path_checked = m_workingPath;
        check_result = FileSystemHelper::getFileType(path_checked.c_str());
    }
    if ((check_result != FileSystemHelper::FileType::E_IS_FILE) &&
        (check_result != FileSystemHelper::FileType::E_IS_DIRECTORY))
    {
        ARA_PER_LOG_INFO() << "Neither working (" << m_workingPath << ") nor backup path (" << m_backupPath
                           << ") exist or are accessible";
        return false;
    }

    // Delete TEMP if it exists
    if (FileSystemHelper::getFileType(m_tempPath.c_str()) != FileSystemHelper::FileType::E_NO_EXISTS)
    {
        if (!FileSystemHelper::removeRecursive(m_tempPath.c_str()))
        {
            ARA_PER_LOG_ERROR() << "removeRecursive failed " << m_tempPath;
            return false;
        }
    }

    ////////////////////
    // Recover if needed
    ////////////////////

    // Check if BACKUP exists
    if (FileSystemHelper::getFileType(m_backupPath.c_str()) != FileSystemHelper::FileType::E_NO_EXISTS)
    {
        // BACKUP exists: the transaction was interrupted and WORKING is in undefined state
        // -> Restore WORKING from BACKUP

        // Delete WORKING (if it exists)
        if (FileSystemHelper::getFileType(m_workingPath.c_str()) != FileSystemHelper::FileType::E_NO_EXISTS)
        {
            if (!FileSystemHelper::removeRecursive(m_workingPath.c_str()))
            {
                ARA_PER_LOG_ERROR() << "removeRecursive failed " << m_workingPath;
                return false;
            }
        }

        if (deleteBackup)
        {
            // Move BACKUP to WORKING
            if (!FileSystemHelper::move(m_backupPath.c_str(), m_workingPath.c_str()))
            {
                ARA_PER_LOG_ERROR() << "move failed " << m_backupPath << " -> " << m_workingPath;
                return false;
            }
        }
        else
        {
            // Copy BACKUP to WORKING
            if (!FileSystemHelper::copyRecursive(m_backupPath.c_str(), m_workingPath.c_str()))
            {
                ARA_PER_LOG_ERROR() << "copyRecursive failed " << m_backupPath << " -> " << m_workingPath;
                return false;
            }
        }
    }

    return true;
}

/// @brief Create backup copy (check if old backup exists and restore first)
/// @detail Dynamic Allocations: 2 * PATH_MAX
bool
WorkTransaction::Start() noexcept
{
    CHRONO_MEASUREMENT;
    if (m_isTransactionActive)
    {
        ARA_PER_LOG_ERROR() << "Transaction is already active - please finish or abort it before "
                               "starting another";
        return false;
    }

    // Run initial checks and recover if necessary
    if (!setupAndRecover(false))
    {
        ARA_PER_LOG_INFO() << "setup failed";
        return false;
    }

    // Check if BACKUP exists
    if (FileSystemHelper::getFileType(m_backupPath.c_str()) != FileSystemHelper::FileType::E_NO_EXISTS)
    {
        // BACKUP exists: As the recovery was already done in setupAndRecover()
        // WORKING is identical to BACKUP, so nothing is to be done here
    }
    else
    {
        // BACKUP does not exist: Create it

        // Create transaction base directory if using it and it does not exist
        if (!createTransactionBaseDirectory())
        {
            ARA_PER_LOG_ERROR() << "createTransactionBaseDirectory failed";
            return false;
        }

        // Copy WORKING to TEMP
        if (!FileSystemHelper::copyRecursive(m_workingPath.c_str(), m_tempPath.c_str()))
        {
            ARA_PER_LOG_ERROR() << "copyRecursive failed" << m_workingPath << " -> " << m_tempPath;
            return false;
        }

        // Move TEMP to BACKUP
        if (!FileSystemHelper::move(m_tempPath.c_str(), m_backupPath.c_str()))
        {
            ARA_PER_LOG_ERROR() << "move failed" << m_tempPath << " -> " << m_backupPath;
            return false;
        }
    }

    // Force writing the changes to "disk"
    if (!FileSystemHelper::synchronize())
    {
        ARA_PER_LOG_ERROR() << "synchronize failed";
        return false;
    }

    m_isTransactionActive = true;
    return true;
}

/// @brief Check if old transaction exists and recover if yes
/// @detail Dynamic Allocations: PATH_MAX
bool
WorkTransaction::RecoverFailed() const noexcept
{
    CHRONO_MEASUREMENT;
    if (m_isTransactionActive)
    {
        ARA_PER_LOG_ERROR() << "Transaction is already active"
                               " - Recovery only works before a transaction is started";
        return false;
    }

    // Run initial checks and recover if necessary
    if (!setupAndRecover(true))
    {
        ARA_PER_LOG_ERROR() << "setupAndRecover failed";
        return false;
    }

    // Force writing the changes to "disk"
    if (!FileSystemHelper::synchronize())
    {
        ARA_PER_LOG_ERROR() << "synchronize failed";
        return false;
    }

    return true;
}

/// @brief Remove BACKUP as it is no longer needed.
/// @detail Dynamic Allocations: 0
bool
WorkTransaction::Commit() noexcept
{
    CHRONO_MEASUREMENT;
    if (!m_isTransactionActive)
    {
        ARA_PER_LOG_ERROR() << "Transaction has to be started before";
        return false;
    }

    // Force writing the changes to "disk"
    if (!FileSystemHelper::synchronize())
    {
        ARA_PER_LOG_ERROR() << "synchronize failed";
        return false;
    }

    // Move BACKUP to TEMP
    if (!FileSystemHelper::move(m_backupPath.c_str(), m_tempPath.c_str()))
    {
        ARA_PER_LOG_ERROR() << "move failed" << m_backupPath << " -> " << m_tempPath;
        return false;
    }

    // Delete TEMP
    if (!FileSystemHelper::removeRecursive(m_tempPath.c_str()))
    {
        ARA_PER_LOG_ERROR() << " removeRecursive failed" << m_tempPath;
        return false;
    }

    // Force writing the changes to "disk"
    if (!FileSystemHelper::synchronize())
    {
        ARA_PER_LOG_ERROR() << "synchronize failed";
        return false;
    }

    // Reset flag, as no WORKING exists anymore
    m_isTransactionActive = false;

    return true;
}

/// @brief Copy WORKING to BACKUP and allow more changes.
/// @detail Dynamic Allocations: 0
bool
WorkTransaction::Flush() const noexcept
{
    CHRONO_MEASUREMENT;
    if (!m_isTransactionActive)
    {
        ARA_PER_LOG_ERROR() << "Transaction has to be started before";
        return false;
    }

    // Force writing the changes to "disk"
    if (!FileSystemHelper::synchronize())
    {
        ARA_PER_LOG_ERROR() << "synchronize failed";
        return false;
    }

    // Move BACKUP to TEMP
    if (!FileSystemHelper::move(m_backupPath.c_str(), m_tempPath.c_str()))
    {
        ARA_PER_LOG_ERROR() << "move failed" << m_backupPath << " -> " << m_tempPath;
        return false;
    }

    // Delete TEMP
    if (!FileSystemHelper::removeRecursive(m_tempPath.c_str()))
    {
        ARA_PER_LOG_ERROR() << "removeRecursive failed " << m_tempPath;
        return false;
    }

    // Copy WORKING to TEMP
    if (!FileSystemHelper::copyRecursive(m_workingPath.c_str(), m_tempPath.c_str()))
    {
        ARA_PER_LOG_ERROR() << "copyRecursive failed" << m_workingPath << " -> " << m_tempPath;
        return false;
    }

    // Move TEMP to BACKUP
    if (!FileSystemHelper::move(m_tempPath.c_str(), m_backupPath.c_str()))
    {
        ARA_PER_LOG_ERROR() << "move failed" << m_tempPath << " -> " << m_backupPath;
        return false;
    }

    return true;
}

/// @brief Replace WORKING with BACKUP
/// @detail Dynamic Allocations: 0
bool
WorkTransaction::Rollback() noexcept
{
    CHRONO_MEASUREMENT;
    if (!m_isTransactionActive)
    {
        ARA_PER_LOG_ERROR() << "Transaction has to be started before";
        return false;
    }

    // Force writing the changes to "disk"
    if (!FileSystemHelper::synchronize())
    {
        ARA_PER_LOG_ERROR() << "synchronize failed";
        return false;
    }

    // Remove WORKING
    if (!FileSystemHelper::removeRecursive(m_workingPath.c_str()))
    {
        ARA_PER_LOG_ERROR() << "removeRecursive failed " << m_workingPath;
        return false;
    }

    // Move BACKUP to WORKING
    if (!FileSystemHelper::move(m_backupPath.c_str(), m_workingPath.c_str()))
    {
        ARA_PER_LOG_ERROR() << "move failed " << m_backupPath << " -> " << m_workingPath;
        return false;
    }

    // Set transaction to inactive
    m_isTransactionActive = false;
    return true;
}

}  // namespace utils
