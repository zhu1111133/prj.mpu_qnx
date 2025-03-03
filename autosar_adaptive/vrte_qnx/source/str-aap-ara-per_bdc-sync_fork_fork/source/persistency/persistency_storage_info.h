/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef PERSISTENCY_PERSISTENCY_STORAGE_INFO_H
#define PERSISTENCY_PERSISTENCY_STORAGE_INFO_H

#include "config/storage.h"
#include "utils/ccrc_factory.h"
#include "utils/global_constants.h"
#include "utils/icrc.h"
#include "utils/logging.h"
#include "utils/pmr.h"

#include <ara/core/instance_specifier.h>
#include <ara/core/map.h>
#include <ara/core/pmr/safe_memory_resource.h>
#include <ara/core/result.h>
#include <ara/core/vector.h>

#include <memory>
#include <mutex>

namespace persistency
{

using utils::CICrc;

//***********************************************************************************************

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief     class to Handle PersistencyStorageList
/// @details   PersistencyStorageInfo is a singleton Class
///            a global shared ptr of class is accessible through getStorageListHandle()
///
///            PersistencyStorageInfo is used to store Persistency's Storages (KVS, FS) Info
///            Info getting stored: instanceSpecifier, executableVersion, storageVersion, uri(path of storage) , crc
///            Above info is stored in csv format in file using ',' as separator
///
///            crc is calculated on the concated string of Info (instanceSpecifier, executableVersion, storageVersion, uri)
///            without separator ','
///
///            To save a storage info to file follow function can be used-->
///            call setStorageInfo(instanceSpecifier,executableVersion,storageVersion)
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
///            call  getStorageVersion(instanceSpecifier)
///                  to get the stored storageVersion
///            call  getUri(instanceSpecifier)
///                  to get the stored uriPath
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
class PersistencyStorageInfo
{
private:
    /// @details HeapSize 12288 bytes
    struct StorageInfo
    {
        utils::pmr::String executableVersion;
        utils::pmr::String storageVersion;
        utils::pmr::String uri;
    };

public:
    PersistencyStorageInfo() = delete;
    PersistencyStorageInfo(ara::core::StringView storageDir);
    PersistencyStorageInfo(const PersistencyStorageInfo&) = delete;
    PersistencyStorageInfo&
    operator=(const PersistencyStorageInfo&) = delete;
    PersistencyStorageInfo&
    operator=(PersistencyStorageInfo&&) = delete;

    /// @brief Default destructor
    ~PersistencyStorageInfo() noexcept = default;

    /// @brief   Returns a pointer to PersistencyStorageInfo class
    /// @details If the global handle persistencyStorageInfoHdl is not initialized, it will be initialized with a
    ///          call to createShared()
    /// @return  PersistencyStorageInfo class pointer if successful, or kPhysicalStorageFailure if handle initialization
    ///          fails
    static ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>
    getStorageListHandle();

    /// @brief     Store the executableVersion and storageVersion in m_storageInfoMap
    /// @param[in] storageConfig (configuration of a storage)
    /// @param[in] executableVersion (Executable version no of Application to be stored)
    /// @param[in] storageVersion (storage version no of Application to be stored)
    void
    setStorageInfo(const config::Storage& storageConfig,
                   utils::pmr::String executableVersion,
                   utils::pmr::String storageVersion) noexcept;

    /// @brief   Load the data from storageList file to m_storageInfoMap
    /// @details Data is read from installed_storages file and map is prepare
    /// @return  A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    loadListFromStorage();

    /// @brief  Write data from m_storageInfoMap to file
    /// @return A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    syncListToStorage();

    /// @brief  Empty the m_storageInfoMap
    /// @return A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    clear();

    /// @brief  Returns instance specifiers for all storages in m_storageInfoMap
    /// @return A Result of a vector of strings containing the stored instance specifiers, or one of the errors
    ///         defined for Persistency in PerErrc in case of error
    ara::core::Result<utils::pmr::Vector<utils::pmr::String>>
    getAllListKeys() const;

    /// @brief     Remove the respective storage from m_storageInfoMap
    /// @param[in] instanceSpecifier (portName/processName)
    /// @return    A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    remove(const ara::core::InstanceSpecifier& instanceSpecifier);

    /// @brief     Returns the Executable Version of respective Storage
    /// @param[in] instanceSpecifier (portName/processName)
    /// @return    A Result, containing the executable version, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<utils::pmr::String>
    getExecVersion(const ara::core::InstanceSpecifier& instanceSpecifier) const;

    /// @brief     Returns the Storage Version of respective Storage
    /// @param[in] instanceSpecifier (portName/processName)
    /// @return    A Result, containing the storage version, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<utils::pmr::String>
    getStorageVersion(const ara::core::InstanceSpecifier& instanceSpecifier) const;

    /// @brief     Returns the uri(storagePath) of respective Storage
    /// @param[in] instanceSpecifier (portName/processName)
    /// @return    A Result, containing the uri(storage path), or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<utils::pmr::String>
    getUri(const ara::core::InstanceSpecifier& instanceSpecifier) const;

    /// @brief     Check if respective storage is present in m_storageInfoMap
    /// @param[in] instanceSpecifier (portName/processName)
    /// @return    A Result of type bool, or one of the errors defined for Persistency in PerErrc in case of error
    ///            The result is true if the storage info map is not empty, false otherwise
    ara::core::Result<bool>
    hasStorageInfo(const ara::core::InstanceSpecifier& instanceSpecifier) const;

private:
    ara::core::pmr::safe_memory_resource m_mem { utils::GlobalConstants::PAGE_SIZE * 427U };
    ara::core::pmr::polymorphic_allocator<void> m_alloc { &m_mem };

    // Map holding the Storage Info
    // Key : portName/processName (InstanceSpecifier)
    utils::pmr::Map<utils::pmr::String, StorageInfo> m_storageInfoMap { m_alloc };

    // ara-per data path, used for metadata and other non-user data
    utils::pmr::String mAraPerMetaDataPath { m_alloc };

    // fileName to contain the installedStorages file path
    utils::pmr::String installedStoragesFileName { m_alloc };

    // mSeparator to write string values in csv format to file
    ara::core::StringView mSeparator { "," };

    bool m_isValid { true };

    // mInfoCrc used for CRC redundancy
    std::shared_ptr<CICrc> mInfoCrc { nullptr };

    /// @brief  Creates installedStorageDirpath and PersistencyStorageInfo ptr
    /// @return PersistencyStorageInfo shared_ptr
    static std::shared_ptr<PersistencyStorageInfo>
    createShared();

    /// @brief     Split the string into sub-strings using mSeparator as the delimiter
    /// @param[in] line String to be parsed
    /// @return    Result vector of strings, or one of the errors defined for Persistency in PerErrc in case of error
    utils::pmr::Vector<utils::pmr::String>
    lineToElementPair(utils::pmr::String line) const;

    /// @brief     Creates a concatenated helper string line from a vector of strings
    /// @example   {"aa", "bb", "cc"} -> "aabbcc"
    /// @param[in] dataVec Input vector of strings
    /// @return    Result concatenated string, or one of the errors defined for Persistency in PerErrc in case of error
    static utils::pmr::String
    getLineHelper(const utils::pmr::Vector<utils::pmr::String>& dataVec);

    /// @brief     Creates a concatenated helper string line from a map iterator
    /// @example   {"aa", "bb", "cc"} -> "aabbcc"
    /// @param[in] it Reference to the map iterator
    /// @return    Result concatenated string, or one of the errors defined for Persistency in PerErrc in case of error
    static utils::pmr::String
    getLineHelper(const utils::pmr::Map<utils::pmr::String, StorageInfo>::iterator& it);

    /// @brief     Calculate checksum 32(Ethernet) for the given string
    /// @param[in] data String for which the CRC shall be calculated
    /// @return    Checksum if the calculation was successful, or one of the errors defined for Persistency in PerErrc
    ///            in case of error
    ara::core::Result<uint64_t>
    calculateCrc32(utils::pmr::String& data) const noexcept;

    // global shared ptr for PersistencyStorageInfo
    static std::shared_ptr<PersistencyStorageInfo>&
    persistencyStorageInfoHdl() noexcept;

    mutable std::mutex mutexGuard {};
};

}  // namespace persistency

#endif  // PERSISTENCY_PERSISTENCY_STORAGE_INFO_H
