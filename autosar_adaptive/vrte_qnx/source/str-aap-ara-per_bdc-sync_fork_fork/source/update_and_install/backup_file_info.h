/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UPDATE_AND_INSTALL_BACKUP_INFO_H
#define UPDATE_AND_INSTALL_BACKUP_INFO_H

#include "utils/ccrc_factory.h"
#include "utils/global_constants.h"
#include "utils/icrc.h"
#include "utils/logging.h"
#include "utils/pmr.h"

#include "ara/core/instance_specifier.h"
#include "ara/core/map.h"
#include "ara/core/result.h"
#include "ara/core/vector.h"
#include <ara/core/pmr/memory_resource.h>
#include <ara/core/pmr/safe_memory_resource.h>

#include <memory>
#include <mutex>

namespace update_and_install
{

using utils::CICrc;

//***********************************************************************************************

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief     class to Handle Backup Info File
/// @details   BackupInfo is a singleton Class, a global shared ptr of class is accessible through getBackupInfoHandle()
///
///            BackupInfo is used to store the info of backup of Persistency's Storages (KVS, FS)
///
///            Info getting stored:
///               instanceSpecifier
///               storageVersion
///               storagePath
///
///            Above info is stored in csv format in file using ',' as separator
///
///            crc is calculated on the concatenated string of Info (instanceSpecifier,storageVersion,storagePath)
///            without separator ','
///
///            To save a Backup info to file following function can be used-->
///
///            call addBackupInfo(instanceSpecifier,storagePath,storageVersion)
///                 It will create a backupInfo struct from info passed as input and will store it in a Map
///                 with key as instanceSpecifier and value as struct created above
///            call sync()
///                 It writes the data from m_backupInfoMap to backups.csv file
///
///            To loadBackupInfoMap storage info from file follow function can be used-->
///            call loadBackupInfoMap()
///                 It will loadBackupInfoMap values from backupInfo(backups.csv) file line by line
///                 parse the line to obtain storage Info string and crc
///                 check if crc Valid
///                 configure the Map with Values obtained
///            check if Backup Info exist for an instanceSpecifier using hasBackupInfo(instanceSpecifier)
///            call  getStorageVersion(instanceSpecifier)
///                  to get the stored storageVersion
///            call  getUserDataPath(instanceSpecifier)
///                  to get the path to the user data of a stored storage
///            call  getBackupPath(instanceSpecifier)
///                  to get the path to the backup of a stored storage
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
class BackupInfo
{
private:
    ara::core::pmr::safe_memory_resource m_mem { utils::GlobalConstants::PAGE_SIZE * 421U };
    ara::core::pmr::polymorphic_allocator<void> m_alloc { &m_mem };

    utils::pmr::String storageVersion { m_alloc };

    // @details Heap size: PATH_MAX + VERSION_MAX
    struct BackupInfoData
    {
        utils::pmr::String storageVersion;
        utils::pmr::String storagePath;
    };

public:
    /// @brief Constructor which creates a backup Dir for the first call, sets the m_backupInfoMap from backups.csv file,
    ///        creates the crc from factory
    BackupInfo();
    BackupInfo(ara::core::StringView storagedir) = delete;
    BackupInfo(const BackupInfo&) = delete;
    BackupInfo&
    operator=(const BackupInfo&) = delete;
    BackupInfo&
    operator=(BackupInfo&&) = delete;

    /// @brief Virtual destructor
    ~BackupInfo() noexcept = default;

    /// @brief  Returns a handle to BackupInfo class
    /// @return A handle to BackupInfo class
    static ara::core::Result<std::shared_ptr<BackupInfo>>
    getBackupHandle();

    /// @brief     Store the backup Info to m_backupInfoMap
    /// @param[in] instanceSpecifier (instanceSpecifier (portName|processName) of storage)
    /// @param[in] storagePath (uri path stored in persistencyStorageInfo)
    /// @param[in] storedStorageVersion (storage version stored in persistencyStorageInfo)
    void
    addBackupInfo(const ara::core::InstanceSpecifier& instanceSpecifier,
                  utils::pmr::String& storagePath,
                  utils::pmr::String& storedStorageVersion) noexcept;

    /// @brief   Load the data from BackupInfo file to m_backupInfoMap
    /// @details Data is read from BackupInfo file file and map is prepared from the fetched data
    /// @return  A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    loadBackupInfoMap();

    /// @brief  Write data from m_backupInfoMap to backups.csv file
    /// @return A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    sync();

    /// @brief Empty the m_backupInfoMap
    void
    clear();

    /// @brief  Returns all stored keys
    /// @return A Result containing the stored keys, or one of the errors defined for Persistency in PerErrc in case
    ///         of error
    ara::core::Result<utils::pmr::Vector<utils::pmr::String>>
    getAllKeys() const;

    /// @brief     Remove the respective element from m_BackupInfoMap
    /// @param[in] instanceSpecifier (portName/processName)
    void
    removeBackupInfo(const ara::core::InstanceSpecifier& instanceSpecifier);

    /// @brief     Returns the version of the respective Storage
    /// @param[in] instanceSpecifier (portName/processName)
    /// @return    A Result containing the version of the respective Storage, or one of the errors defined for
    ///            Persistency in PerErrc in case of error
    ara::core::Result<utils::pmr::String>
    getStorageVersion(const ara::core::InstanceSpecifier& instanceSpecifier) const;

    /// @brief     Returns the uri(storagePath) of the respective Storage
    /// @param[in] instanceSpecifier (portName/processName)
    /// @return    A Result containing the uri(storagePath) of the respective Storage, or one of the errors defined for
    ///            Persistency in PerErrc in case of error
    ara::core::Result<utils::pmr::String>
    getStoragePath(const ara::core::InstanceSpecifier& instanceSpecifier) const;

    /// @brief     Check if respective backup is present in m_backupInfoMap
    /// @param[in] instanceSpecifier (portName/processName)
    /// @return    true if respective backup present in m_backupInfoMap, false otherwise
    bool
    hasBackupInfo(const ara::core::InstanceSpecifier& instanceSpecifier) const;

private:
    /// Map holding the Backup Info
    /// Key : portName/processName
    utils::pmr::Map<utils::pmr::String, BackupInfoData> m_backupInfoMap { m_alloc };

    bool m_isValid { true };

    /// Path to backup info file
    utils::pmr::String m_backupInfoStoragePath { m_alloc };

    /// mSeparator to write string values in csv format to file
    ara::core::StringView mSeparator { "," };

    /// mInfoCrc used for CRC redundancy
    std::shared_ptr<CICrc> mInfoCrc { nullptr };

    /// @brief  Create a shared pointer of BackupInfo
    /// @return The shared pointer of BackupInfo
    static std::shared_ptr<BackupInfo>
    createShared();

    /// @brief     Split the string into sub-strings using mSeparator as the delimiter
    /// @param[in] line utils::pmr::String to be parsed
    /// @return    Vector of strings containing the sub-strings
    utils::pmr::Vector<utils::pmr::String>
    lineToElementPair(utils::pmr::String line) const;

    /// @brief     Creates a concatenated helper string line from a vector of strings
    /// @example   {"aa", "bb", "cc"} -> "aabbcc"
    /// @param[in] dataVec Input vector of strings
    /// @return    The concatenated string
    static utils::pmr::String
    getLineHelper(const utils::pmr::Vector<utils::pmr::String>& dataVec);

    /// @brief     Creates a concatenated helper string line from a map iterator
    /// @example   {"aa", "bb", "cc"} -> "aabbcc"
    /// @param[in] it Reference to the map iterator
    /// @return    The concatenated string
    static utils::pmr::String
    getLineHelper(const utils::pmr::Map<utils::pmr::String, BackupInfoData>::iterator& it);

    /// @brief     Calculate checksum 32(Ethernet) for the given string
    /// @param[in] data utils::pmr::String for which the CRC shall be calculated
    /// @return    Checksum if the calculation was successful, or one of the errors defined for Persistency in PerErrc
    ///            in case of error
    ara::core::Result<uint64_t>
    calculateCrc32(utils::pmr::String& data) const noexcept;

    /// global shared pointer for BackupInfo
    static std::shared_ptr<BackupInfo>&
    backupInfoHdl() noexcept;

    mutable std::mutex mutexGuard {};
};

}  // namespace update_and_install

#endif  // UPDATE_AND_INSTALL_BACKUP_INFO_H
