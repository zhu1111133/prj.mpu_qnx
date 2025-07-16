/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PERSISTENCY_PERSISTENCY_STORAGE_INFO_H
#define PERSISTENCY_PERSISTENCY_STORAGE_INFO_H

#include "config/storage.h"
#include "utils/ccrc_factory.h"
#include "utils/icrc.h"
#include "utils/logging.h"

#include <ara/core/instance_specifier.h>
#include <ara/core/map.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/vector.h>

#include <memory>
#include <mutex>

namespace persistency
{

using utils::CICrc;

//***********************************************************************************************

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// \brief     class to Handle PersistencyStorageList
/// \details   PersistencyStorageInfo is a singleton Class
///            a global shared ptr of class is accessible through getStorageListHandle()
///
///            PersistencyStorageInfo is used to store Persistency's Storages (KVS, FS) Info
///            Info getting stored: instanceSpecifier, ExecutableName, SoftwareClusterName, uri(path of storage) , crc
///            Above info is stored in csv format in file using ',' as separator
///
///            crc is calculated on the concated string of Info (instanceSpecifier, ExecutableName, SoftwareClusterName,
///            uri) without separator ','
///
///            To save a storage info to file follow function can be used-->
///            call setStorageInfo(instanceSpecifier,executableVersion,softwareClusterVersion)
///                 It will create a StorageInfo struct from info passed as input and will store it in a Map
///            call syncListToStorage()
///                 It will fetch values from map
///                 concate Values thus fetched into single string and calculate crc on it
///                 write the Values and crc in file in csv format
///
///            To fetch storage info from file follow function can be used-->
///            call loadListfromStorage()
///                 It will fetch values from file line by line
///                 parse the line to obtain storage Info string and crc
///                 check if crc Valid
///                 configure the Map with Values obtained
///            check if Info exist for an instanceSpecifier using hasStorageInfo(instanceSpecifier)
///            call  getExecVersion(instanceSpecifier)
///                  to get the stored executableVersion
///            call  getSwcVersion(instanceSpecifier)
///                  to get the stored softwareClusterVersion
///            call  getUri(instanceSpecifier)
///                  to get the stored uriPath
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
class PersistencyStorageInfo
{
private:
    struct StorageInfo
    {
        ara::core::String executableVersion {};
        ara::core::String softwareClusterVersion {};
        ara::core::String uri {};
    };

public:
    PersistencyStorageInfo() = delete;
    PersistencyStorageInfo(ara::core::StringView storageDir);
    PersistencyStorageInfo(const PersistencyStorageInfo&) = delete;
    PersistencyStorageInfo&
    operator=(const PersistencyStorageInfo&) = delete;
    PersistencyStorageInfo&
    operator=(PersistencyStorageInfo&&) = delete;

    ~PersistencyStorageInfo() noexcept = default;

    ///\brief returns a handle to PersistencyStorageInfo class
    static ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>
    getStorageListHandle();

    ///\brief store the PersistencyElement to m_storageInfoMap
    /// \param[in] storageConfig (configuration of a storage)
    /// \param[in] executableVersion (Executable version no of Application to be stored)
    /// \param[in] softwareClusterVersion (Software Cluster version no of Application to be stored)
    void
    setStorageInfo(const config::Storage& storageConfig,
                   ara::core::String executableVersion,
                   ara::core::String softwareClusterVersion) noexcept;

    ///\brief load the data from storageList file to m_storageInfoMap
    ///\details data is read from installed_storages file and map is prepare
    ara::core::Result<void>
    loadListFromStorage();

    ///\brief write data from m_storageInfoMap to file
    ara::core::Result<void>
    syncListToStorage();

    ///\brief empty the m_storageInfoMap
    ara::core::Result<void>
    clear();

    ///\brief returns all stored keys
    ara::core::Result<ara::core::Vector<ara::core::String>>
    getAllListKeys() const;

    ///\brief remove the respective element from m_storageInfoMap
    /// \param[in] instanceSpecifier (portNmae/processName)
    ara::core::Result<void>
    remove(const ara::core::InstanceSpecifier& instanceSpecifier);

    ///\brief returns the Executable Version of respective Storage
    /// \param[in] instanceSpecifier (portNmae/processName)
    ara::core::Result<ara::core::String>
    getExecVersion(const ara::core::InstanceSpecifier& instanceSpecifier) const;

    ///\brief returns the Executable Version of respective Storage
    /// \param[in] instanceSpecifier (portNmae/processName)
    ara::core::Result<ara::core::String>
    getSwcVersion(const ara::core::InstanceSpecifier& instanceSpecifier) const;

    ///\brief returns the uri(storagePath) of respective Storage
    /// \param[in]  instanceSpecifier (portNmae/processName)
    ara::core::Result<ara::core::String>
    getUri(const ara::core::InstanceSpecifier& instanceSpecifier) const;

    ///\brief check if respective element present m_storageInfoMap
    /// \param[in] instanceSpecifier (portNmae/processName)
    ara::core::Result<bool>
    hasStorageInfo(const ara::core::InstanceSpecifier& instanceSpecifier) const;

private:
    ///\brief map holding the storage Info
    /// key : portName/processName
    ara::core::Map<ara::core::String, StorageInfo> m_storageInfoMap {};

    // ara-per data path, used for metadata and other non-user data
    ara::core::String mAraPerMetaDataPath {};

    // fileName to contain the installedStorages file path
    ara::core::String installedStoragesFileName {};

    // mSeparator to write string values in csv format to file
    ara::core::String mSeparator { "," };

    bool m_isValid { true };

    /// mInfoCrc used for CRC redundancy
    std::shared_ptr<CICrc> mInfoCrc { nullptr };

    static std::shared_ptr<PersistencyStorageInfo>
    createShared();

    // create a Vector of String from a string line
    ara::core::Vector<ara::core::String>
    lineToElementPair(ara::core::String line) const;

    // creates a concated helper string line from a Vector of string
    static ara::core::String
    getLineHelper(const ara::core::Vector<ara::core::String>& dataVec);

    // creates a concated helper string line from a map iterator
    static ara::core::String
    getLineHelper(const ara::core::Map<ara::core::String, StorageInfo>::iterator& it);

    ///\brief Calculate checksum 32(Ethernet) for the given string
    /// \param[in] data String for which the CRC shall be calculated
    /// \return    Checksum if the calculation was successful
    ara::core::Result<uint64_t>
    calculateCrc32(ara::core::String& data) const noexcept;

    // global shared ptr for PersistencyStorageInfo
    static std::shared_ptr<PersistencyStorageInfo> persistencyStorageInfoHdl;

    mutable std::mutex mutexGuard {};
};

}  // namespace persistency

#endif  // PERSISTENCY_PERSISTENCY_STORAGE_INFO_H
