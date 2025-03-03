/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UPDATE_AND_INSTALL_BACKUP_INFO_H
#define UPDATE_AND_INSTALL_BACKUP_INFO_H

#include "utils/ccrc_factory.h"
#include "utils/icrc.h"
#include "utils/logging.h"

#include "ara/core/instance_specifier.h"
#include "ara/core/map.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/vector.h"

#include <memory>
#include <mutex>

namespace update_and_install
{

using utils::CICrc;

//***********************************************************************************************

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// \brief     class to Handle Backup Info File
/// \details   BackupInfo is a singleton Class,
///            a global shared ptr of class is accessible through getBackupInfoHandle()
///
///            BackupInfo is used to store the info of backup of Persistency's Storages (KVS, FS)
///
///            Info getting stored:
///               instanceSpecifier
///               SoftwareClusterName
///               storagePath(path to the storage)
///
///            Above info is stored in csv format in file using ',' as separator
///
///            crc is calculated on the concated string of Info (instanceSpecifier,SoftwareClusterName,storagePath)
///            without separator ','
///
///            To save a Backup info to file followings function can be used-->
///
///            call addBackupInfo(instanceSpecifier,storagePath,SWCVersion)
///                 It will create a backupInfo struct from info passed as input and will store it in a Map
///                 with key as instanceSpecifier and value as struct created above
///            call sync()
///                 It writes the data from backupInfoMap to backups.csv file
///
///            To loadBackupInfoMap storage info from file follow function can be used-->
///            call loadBackupInfoMap()
///                 It will loadBackupInfoMap values from backupInfo(backups.csv) file line by line
///                 parse the line to obtain storage Info string and crc
///                 check if crc Valid
///                 configure the Map with Values obtained
///            check if Backup Info exist for an instanceSpecifier using hasBackupInfo(instanceSpecifier)
///            call  getSwcVersion(instanceSpecifier)
///                  to get the stored softwareClusterVersion
///            call  getUserDataPath(instanceSpecifier)
///                  to get the path to the user data of a stored storage
///            call  getBackupPath(instanceSpecifier)
///                  to get the path to the backup of a stored storage
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
class BackupInfo
{
private:
    struct BackupInfoData
    {
        ara::core::String softwareClusterVersion {};
        ara::core::String storagePath;
    };

public:
    ///\brief constructor create a backup Dir for the first call,
    ///       sets the backupInfo map from backups.csv file,
    ///       create the crc from factory
    BackupInfo();
    BackupInfo(ara::core::StringView storagedir) = delete;
    BackupInfo(const BackupInfo&) = delete;
    BackupInfo&
    operator=(const BackupInfo&) = delete;
    BackupInfo&
    operator=(BackupInfo&&) = delete;

    ~BackupInfo() noexcept = default;

    ///\brief  returns a handle to BackupInfo class
    static ara::core::Result<std::shared_ptr<BackupInfo>>
    getBackupHandle();

    ///\brief  store the backup Info to backupInfoMap
    /// \param[in] instanceSpecifier (instanceSpecifier (portName|processName) of storage)
    /// \param[in] storagePath (uri path stored in persistencyStorageInfo)
    /// \param[in] storedSWCVersion (SWCVersion path stored in persistencyStorageInfo)
    void
    addBackupInfo(const ara::core::InstanceSpecifier& instanceSpecifier,
                  ara::core::String& storagePath,
                  ara::core::String& storedSWCVersion) noexcept;

    ///\brief   loadBackupInfoMap the data from backup Info file to backupInfoMap
    ///\details data is read from backupInfoFile file and map is prepared from the fetched data
    ara::core::Result<void>
    loadBackupInfoMap();

    ///\brief   write data from storageInfoMap to backups.csv file
    ara::core::Result<void>
    sync();

    ///\brief empty the backupInfoMap
    void
    clear();

    ///\brief returns all stored keys
    ara::core::Result<ara::core::Vector<ara::core::String>>
    getAllKeys() const;

    ///\brief remove the respective element from backupInfoMap
    /// \param[in] instanceSpecifier (portNmae/processName)
    void
    removeBackupInfo(const ara::core::InstanceSpecifier& instanceSpecifier);

    ///\brief returns the Software Cluster Version of respective Storage
    /// \param[in] instanceSpecifier (portNmae/processName)
    ara::core::Result<ara::core::String>
    getSwcVersion(const ara::core::InstanceSpecifier& instanceSpecifier) const;

    ///\brief returns the uri(storagePath) of respective Storage
    /// \param[in]  instanceSpecifier (portNmae/processName)
    ara::core::Result<ara::core::String>
    getStoragePath(const ara::core::InstanceSpecifier& instanceSpecifier) const;

    ///\brief check if respective backup present in backupInfoMap
    /// \param[in] instanceSpecifier (portNmae/processName)
    bool
    hasBackupInfo(const ara::core::InstanceSpecifier& instanceSpecifier) const;

private:
    ///\brief backupInfoMap holding the backup Info
    /// key : portName/processName
    ara::core::Map<ara::core::String, BackupInfoData> m_backupInfoMap {};

    bool m_isValid { true };

    ///\brief path to backup info file
    ara::core::String m_backupInfoStoragePath {};

    ///\brief mSeparator to write string values in csv format to file
    ara::core::String mSeparator { "," };

    ///\brief mInfoCrc used for CRC redundancy
    std::shared_ptr<CICrc> mInfoCrc { nullptr };

    static std::shared_ptr<BackupInfo>
    createShared();

    ///\brief create a Vector of String from a string line
    ara::core::Vector<ara::core::String>
    lineToElementPair(ara::core::String line) const;

    ///\brief creates a concated helper string line from a Vector of string
    static ara::core::String
    getLineHelper(const ara::core::Vector<ara::core::String>& dataVec);

    ///\brief creates a concated helper string line from a map iterator
    static ara::core::String
    getLineHelper(const ara::core::Map<ara::core::String, BackupInfoData>::iterator& it);

    ///\brief Calculate checksum 32(Ethernet) for the given string
    /// \param[in] data String for which the CRC shall be calculated
    /// \return    Checksum if the calculation was successful
    ara::core::Result<uint64_t>
    calculateCrc32(ara::core::String& data) const noexcept;

    ///\brief global shared ptr for BackupInfo
    static std::shared_ptr<BackupInfo> backupInfoHdl;

    mutable std::mutex mutexGuard {};
};

}  // namespace update_and_install

#endif  // UPDATE_AND_INSTALL_BACKUP_INFO_H
