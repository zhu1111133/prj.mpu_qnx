/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#ifndef FILE_STATE_INFO_H
#define FILE_STATE_INFO_H

#include "utils/ccrc_factory.h"
#include "utils/icrc.h"
#include "utils/logging.h"
#include "utils/pmr.h"

#include <ara/per/file_storage.h>

#include <ara/core/instance_specifier.h>
#include <ara/core/map.h>
#include <ara/core/pmr/memory_resource.h>
#include <ara/core/result.h>
#include <ara/core/vector.h>

#include <memory>
#include <mutex>

// Forward declarations
namespace resource_management
{
class SizeObserver;
}  // namespace resource_management

namespace file_storage
{

using utils::CICrc;

enum class FileStateInfoEvent : std::uint32_t
{
    kInstall = 1,
    kUpdate = 2,
    kReset = 3,
    kRecover = 4,
    kByApplication = 5
};

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief     class to Handle FileStateList
/// @details
///            FileStateInfo is used to store Persistency's File State Information
///            Info getting stored: filePath, fileCreationState, fileModificationState, crc
///            Above info is stored in csv format in file named FileStateInfo.csv using ',' as separator
///
///            crc is calculated on the concated string of Info (filePath, fileCreationState, fileModificationState)
///            without separator ','
///
///            To save a file info to file follow function can be used-->
///            call updateFileStateInfo(filePath, event, create)
///                 It will create a FileStatesInfo struct from info passed as input and will store it in a Map
///            call matchFileStateInfoAndStorage()
///                 compare file list in a Map with file list in Storage
///                 if there is any difference, update the Map information according to the Storage file information
///            call syncListToStorage()
///                 It will fetch values from map
///                 concate Values thus fetched into single string and calculate crc on it
///                 write the Values and crc in file in csv format
///
///            To fetch file info from file follow function can be used-->
///            call loadListfromStorage()
///                 It will fetch values from file line by line
///                 parse the line to obtain file info string and crc
///                 check if crc Valid
///                 configure the Map with Values obtained
///            check if Info exist for a file using hasFileStateInfo(filePath)
///            call  getFileStateInfo(filePath)
///                  to get the stored FileStatesInfo of a file path passed as input
///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
class FileStateInfo
{
public:
    struct FileStatesInfo
    {
        ara::per::FileCreationState creationState {};
        ara::per::FileModificationState modificationState {};
    };

    FileStateInfo(utils::pmr::String storagePath, std::shared_ptr<resource_management::SizeObserver>& sizeObserver);
    // non-copyable
    FileStateInfo(const FileStateInfo&) = delete;
    FileStateInfo&
    operator=(const FileStateInfo&) = delete;
    // non-moveable
    FileStateInfo(FileStateInfo&&) = delete;
    FileStateInfo&
    operator=(FileStateInfo&&) = delete;

    ~FileStateInfo();

    /// @brief Store the information of FileState to FileStateMap
    /// @param[in] filePath path to the file
    /// @param[in] event event that caused the information to be updated
    /// @param[in] create flag to indicate whether the file was created (True if created)
    /// @return ara::core::Result value on success, Error otherwise
    ///
    /// @verbatim embed:rst:leading-slashes
    ///    .. uml:: FileStateInfo_updateFileStateInfo.puml
    /// @endverbatim
    ara::core::Result<void>
    updateFileStateInfo(utils::pmr::String filePath, FileStateInfoEvent event, bool create = false) noexcept;

    /// @brief Make state information in FileStateMap equal to Storage
    /// @param[in] event event that caused the information to be updated
    /// @param[in] baseLists list of files contained in storage
    /// @return ara::core::Result value on success, Error otherwise
    ///
    /// @verbatim embed:rst:leading-slashes
    ///    .. uml:: FileStateInfo_matchFileStateInfoAndStorage.puml
    /// @endverbatim
    ara::core::Result<void>
    matchFileStateInfoAndStorage(FileStateInfoEvent event, utils::pmr::Vector<utils::pmr::String> baseLists) noexcept;

    /// @brief Make state information in FileStateMap equal to Storage
    /// @param[in] event event that caused the information to be updated
    /// @return ara::core::Result value on success, Error otherwise
    ara::core::Result<void>
    matchFileStateInfoAndStorage(FileStateInfoEvent event) noexcept;

    /// @brief Returns the fileStatesInfo of the file path
    /// @param[in] filePath path to the file
    /// @result fileStatesInfo as ara::core::Result value on success, Error otherwise
    ara::core::Result<FileStatesInfo>
    getFileStateInfo(const utils::pmr::String filePath);

    /// @brief Remove the respective file path from FileStateMap
    /// @param[in] filePath path to the file
    void
    removeFileStateInfo(const utils::pmr::String filePath);

    /// @brief Check if respective element present FileStateMap
    /// @param[in] filePath path to the file
    /// @result bool true if FileStateInfo exists, or bool false otherwise
    bool
    hasFileStateInfo(const utils::pmr::String filePath) const;

    /// @brief Returns a vector containing the names of all files that have an entry in m_fileStateMap
    /// @result vector of strings containing file names
    utils::pmr::Vector<utils::pmr::String>
    getAllInstalledFileNames() const;

    /// @brief Clears the internal map. Usually called when an entire storage is removed.
    void
    reset();

    /// @brief Checks if the object is valid and initialised correctly
    /// @result bool true if the object is valid
    bool
    isValid() const;

private:
    ara::core::pmr::polymorphic_allocator<void> m_alloc;

    // Storage path to the file containing fileStateInfo details
    utils::pmr::String m_fileStateInfoFilePath { m_alloc };

    /// @brief FileStateMap holding the file state Info
    /// key: file path
    utils::pmr::Map<utils::pmr::String, FileStatesInfo> m_fileStateMap { m_alloc };

    // Path to the user data directory where all the files of the storage are contained
    utils::pmr::String m_userDataDirPath { m_alloc };

    bool m_isValid { true };

    /// mInfoCrc used for CRC redundancy
    std::shared_ptr<CICrc> mInfoCrc { nullptr };

    std::shared_ptr<resource_management::SizeObserver> m_sizeObserver { nullptr };

    /// @brief Create the FileStateInfo in m_fileStateMap from the file path
    /// @param[in] filePath path to the file
    /// @param[in] event event that caused the information to be updated
    /// @return ara::core::Result value on success, Error otherwise
    ara::core::Result<void>
    createFileStateInfo(utils::pmr::String filePath, FileStateInfoEvent event);

    /// @brief Overwrites FileStateInfo already in m_fileStateMap from the file path
    /// @param[in] filePath path to the file
    /// @param[in] event event that caused the information to be updated
    /// @param[in] create flag to indicate whether the file was created (True if created)
    /// @return ara::core::Result value on success, Error otherwise
    ara::core::Result<void>
    overwriteFileStateInfo(utils::pmr::String filePath, FileStateInfoEvent event, bool create);

    /// @brief Fetch the data from FileStateInfoFile and create m_fileStateMap
    /// @return ara::core::Result value on success, Error otherwise
    ///
    /// @verbatim embed:rst:leading-slashes
    ///    .. uml:: FileStateInfo_loadListFromStorage.puml
    /// @endverbatim
    ara::core::Result<void>
    loadListFromStorage();

    /// @brief  Uses lock, then calls the lock free implementation syncListToStorageImpl()
    /// @return ara::core::Result value on success, Error otherwise
    ///
    /// @verbatim embed:rst:leading-slashes
    ///    .. uml:: FileStateInfo_syncListToStorage.puml
    /// @endverbatim
    ara::core::Result<void>
    syncListToStorage();

    /// @brief  Write the FileStateInfos from m_fileStateMap to FileStateInfoFile
    /// @return ara::core::Result value on success, Error otherwise
    ///
    /// @verbatim embed:rst:leading-slashes
    ///    .. uml:: FileStateInfo_syncListToStorage.puml
    /// @endverbatim
    ara::core::Result<void>
    syncListToStorageImpl();

    /// @brief  Get the current size occupied by the StateInfoFile on the filesystem
    /// @return size as ara::core::Result value on success, Error otherwise
    /// @endverbatim
    ara::core::Result<uint64_t>
    getCurrentStateInfoFileSize();

    /// @brief Separate one line of string (one FileStateInfo data) into elements with a delimiter ','
    /// @param[in] line one line of string data (as one FileStateInfo data)
    /// @return vector of String as ara::core::Result value on success, Error otherwise
    static utils::pmr::Vector<utils::pmr::String>
    splitLineByComma(utils::pmr::String line);

    /// @brief Creates a concated helper string line from a Vector of string
    /// @details Concatenates the first three strings (filePath, fileCreationState, fileModificationState) of the vector
    /// into a single string, used to calculate crc
    /// @param[in] dataVec vector of string containing FileStateInfo as string
    /// @return concated helper string
    static utils::pmr::String
    concatenateStateInfoStrings(const utils::pmr::Vector<utils::pmr::String>& dataVec);

    /// @brief Creates a concated helper string line from a map iterator
    /// @details Concatenates the three strings (filePath, fileCreationState, fileModificationState) of the map into a
    /// single string, used to calculate crc
    /// @param[in] it m_fileStateMap iterator containing information for FileStateInfo
    /// @return concated helper string
    static utils::pmr::String
    concatenateStateInfoStrings(const utils::pmr::Map<utils::pmr::String, FileStatesInfo>::iterator& it);

    /// @brief Calculate checksum 32(Ethernet) for the given string
    /// @param[in] data string for which the CRC shall be calculated
    /// @return checksum as ara::core::Result if the calculation was successful, Error otherwise
    ara::core::Result<uint64_t>
    calculateCrc32(utils::pmr::String& data) const noexcept;

    /// @brief Convert FileCreationState to string
    /// @param[in] creationState value of information on how and by whom the file was created
    /// @return converted string
    static utils::pmr::String
    getStringCreationStateInfo(const ara::per::FileCreationState creationState);

    /// @brief Convert FileModificationState to string
    /// @param[in] modificationState value of information on how and by whom the file was last modified
    /// @return converted string
    static utils::pmr::String
    getStringModificationStateInfo(const ara::per::FileModificationState modificationState);

    mutable std::mutex mutexGuard {};

};

}  // namespace file_storage

#endif  // FILE_STATE_INFO_H
