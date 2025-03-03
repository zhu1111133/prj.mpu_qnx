/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include "file_state_info.h"

#include "resource_management/size_observer.h"
#include "utils/chrono_measurement.h"
#include "utils/file_system_helper.h"
#include "utils/global_constants.h"
#include "utils/persistency_elmnt_helper.h"
#include "utils/pmr.h"
#include "utils/serializer.h"
#include "utils/work_transaction.h"

#include <ara/per/file_storage.h>
#include <ara/per/per_error_domain.h>

#include <ara/core/pmr/memory_resource.h>
#include <ara/core/pmr/safe_memory_resource.h>

#include <dirent.h>

#include <fstream>
#include <limits>

namespace file_storage
{

using ara::core::Result;
using ara::per::PerErrc;

using utils::CCrcFactory;
using utils::CrcAlgo;
using utils::FileSystemHelper;
using utils::PerElementHelper;
using utils::WorkTransaction;

// Name of the file state info file
// coverity[autosar_cpp14_m3_4_1_violation] constants grouped at top of file for easy configuration, increasing readability.
static constexpr const char* fileStateFileName { "file_state_info.csv" };

/// @brief constructor sets m_fileStateInfoFilePath
/// @detail Dynamic Allocations mem_pool[GLOBAL_MEM]: 1 path string
FileStateInfo::FileStateInfo(utils::pmr::String storagePath,
                             std::shared_ptr<resource_management::SizeObserver>& sizeObserver)
    : m_alloc { GLOBAL_MEM::get().get_memory_resource() }
    , m_sizeObserver(sizeObserver)
{
    CHRONO_MEASUREMENT;

    m_userDataDirPath = PerElementHelper::getStorageUserDataPath(storagePath);

    // Build the path to the file_state_info.csv file - no need to create the dir, it should already exist at this point
    m_fileStateInfoFilePath = std::move(storagePath);
    m_fileStateInfoFilePath += "/";
    m_fileStateInfoFilePath += fileStateFileName;

    auto lCrcFactory { std::make_shared<CCrcFactory>() };
    auto crc32 { lCrcFactory->create(32U, CrcAlgo::CRC_ETHERNET) };
    if (crc32)
    {
        mInfoCrc = crc32.Value();
    }
    else
    {
        ARA_PER_LOG_ERROR() << "crc32 object creation failed: " << crc32.Error().Message();
        m_isValid = false;
        return;
    }

    // loading m_fileStateMap from file
    if (!loadListFromStorage())
    {
        ARA_PER_LOG_ERROR() << "loadListFromStorage failed in constructor";
        m_isValid = false;
        return;
    }
}

/// @detail Dynamic Allocations mem_pool[GLOBAL_MEM]: 0
FileStateInfo::~FileStateInfo()
{
    // write data from fileStateInfo to FileStateInfo.csv
    syncListToStorage();
}

/// @brief updateFileStateInfo stores the File State Info to stateInfo map
/// @detail Dynamic Allocations mem_pool[GLOBAL_MEM]: 0
ara::core::Result<void>
FileStateInfo::updateFileStateInfo(utils::pmr::String filePath, FileStateInfoEvent event, bool create) noexcept
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard { mutexGuard };

    // check if file at filePath has fileStateInfo recorded in the map
    if (!hasFileStateInfo(filePath))
    {
        return createFileStateInfo(filePath, event);
    }
    else
    {
        return overwriteFileStateInfo(filePath, event, create);
    }
}

/// @brief matchFileStateInfoAndStorage updates whole stateInfo in the map to the latest stateInfo
/// @detail Dynamic Allocations mem_pool[GLOBAL_MEM]: Vector of path strings, Vector of keys strings
ara::core::Result<void>
FileStateInfo::matchFileStateInfoAndStorage(FileStateInfoEvent event,
                                            utils::pmr::Vector<utils::pmr::String> baseLists) noexcept
{
    CHRONO_MEASUREMENT;

    // extract file list from the storage
    utils::pmr::Vector<utils::pmr::String> storageDirFilePaths { m_alloc };

    // do not share returned DIR* between threads, so readdir() is thread safe
    DIR* dir { opendir(m_userDataDirPath.c_str()) };
    if (dir == nullptr)
    {
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    while (true)
    {
        errno = 0;
#if defined(__QNXNTO__) || defined(__GLIBC__)
        // glibc documentation states that readdir() is safe to use as long as the directory stream is not shared between threads. QNX customer support has confirmed that the same applies for QNX.
        struct dirent* entry { readdir(dir) };
#else
        static_assert(false,
                      "you need to check if readdir() used is thread safe unless sharing directory stream between "
                      "threads");
#endif
        if (entry == nullptr)
        {
            if (errno != 0)
            {
                // coverity[autosar_cpp14_a0_1_1_violation] for OS-provided processing.
                ARA_PER_LOG_ERROR() << "readdir failed with errno" << errno;
                static_cast<void>(closedir(dir));
                return Result<void>::FromError(PerErrc::kExtInternal);
            }
            else
            {
                // end of directory
                break;
            }
        }
        // Don't add the parent directory and current directory paths
        utils::pmr::String fileName { entry->d_name, m_alloc };
        if ((fileName != ".") && (fileName != ".."))
        {
            // Other string already has allocator
            utils::pmr::String str { m_userDataDirPath };
            str += PerElementHelper::fileSep;
            str += fileName;
            storageDirFilePaths.push_back(str);
        }
    }
    static_cast<void>(closedir(dir));

    mutexGuard.lock();
    // extract file List in m_fileStateMap
    utils::pmr::Vector<utils::pmr::String> keys { m_alloc };
    for (auto it { m_fileStateMap.begin() }; it != m_fileStateMap.end(); it++)
    {
        keys.push_back(it->first);
    }
    mutexGuard.unlock();

    // compare Storage File List and File List in Map
    for (auto itKey { keys.begin() }; itKey != keys.end(); ++itKey)
    {
        auto itr { std::find(storageDirFilePaths.cbegin(), storageDirFilePaths.cend(), *itKey) };
        if (itr == storageDirFilePaths.end())
        {
            removeFileStateInfo(*itKey);
        }
        else
        {
            static_cast<void>(storageDirFilePaths.erase(itr));
            auto found { (std::find(baseLists.begin(), baseLists.end(), *itKey) == baseLists.end()) };
            updateFileStateInfo(*itKey, event, found);
        }
    }

    // installed file info(for Files restored from backup)
    if (!storageDirFilePaths.empty())
    {
        for (auto file : storageDirFilePaths)
        {
            updateFileStateInfo(file, event);
        }
    }

    return Result<void>::FromValue();
}

/// @brief matchFileStateInfoAndStorage updates whole stateInfo in the map to the latest stateInfo
/// @detail Dynamic Allocations mem_pool[GLOBAL_MEM]: Vector of path strings
ara::core::Result<void>
FileStateInfo::matchFileStateInfoAndStorage(FileStateInfoEvent event) noexcept
{
    CHRONO_MEASUREMENT;
    utils::pmr::Vector<utils::pmr::String> listOfFiles { m_alloc };
    return matchFileStateInfoAndStorage(event, listOfFiles);
}

/// @brief createFileStateInfo creates new File State Info to steteInfo map
/// @detail Dynamic Allocations mem_pool[GLOBAL_MEM]: 0
ara::core::Result<void>
FileStateInfo::createFileStateInfo(utils::pmr::String filePath, FileStateInfoEvent event)
{
    CHRONO_MEASUREMENT;

    FileStateInfo::FileStatesInfo stateInfo {};
    switch (event)
    {
        case FileStateInfoEvent::kInstall:
            stateInfo.creationState = ara::per::FileCreationState::kCreatedDuringInstallion;
            stateInfo.modificationState = ara::per::FileModificationState::kModifiedDuringUpdate;
            break;
        case FileStateInfoEvent::kUpdate:
            stateInfo.creationState = ara::per::FileCreationState::kCreatedDuringUpdate;
            stateInfo.modificationState = ara::per::FileModificationState::kModifiedDuringUpdate;
            break;
        case FileStateInfoEvent::kReset:
            stateInfo.creationState = ara::per::FileCreationState::kCreatedDuringReset;
            stateInfo.modificationState = ara::per::FileModificationState::kModifiedDuringReset;
            break;
        case FileStateInfoEvent::kRecover:
            stateInfo.creationState = ara::per::FileCreationState::kCreatedDuringRecovery;
            stateInfo.modificationState = ara::per::FileModificationState::kModifiedDuringRecovery;
            break;
        case FileStateInfoEvent::kByApplication:
            stateInfo.creationState = ara::per::FileCreationState::kCreatedByApplication;
            stateInfo.modificationState = ara::per::FileModificationState::kModifiedByApplication;
            break;
        default:
            // coverity[autosar_cpp14_a0_1_1_violation] for OS-provided processing.
            ARA_PER_LOG_ERROR() << "failed!";
            return Result<void>::FromError(PerErrc::kExtInternal);
    }

    m_fileStateMap[filePath] = stateInfo;

    // write data from fileStateInfo to FileStateInfo.csv
    syncListToStorageImpl();

    return ara::core::Result<void>::FromValue();
}

/// @brief overwriteFileStateInfo overwrites File State Info already in steteInfo map
/// @detail Dynamic Allocations mem_pool[GLOBAL_MEM]: 0
ara::core::Result<void>
FileStateInfo::overwriteFileStateInfo(utils::pmr::String filePath, FileStateInfoEvent event, bool create)
{
    CHRONO_MEASUREMENT;

    FileStatesInfo stateInfo { m_fileStateMap[filePath] };
    switch (event)
    {
        case FileStateInfoEvent::kInstall:
            // new creation
            stateInfo.creationState = ara::per::FileCreationState::kCreatedDuringInstallion;
            stateInfo.modificationState = ara::per::FileModificationState::kModifiedDuringUpdate;
            break;
        case FileStateInfoEvent::kUpdate:
            if (create)
            {
                stateInfo.creationState = ara::per::FileCreationState::kCreatedDuringUpdate;
            }
            stateInfo.modificationState = ara::per::FileModificationState::kModifiedDuringUpdate;
            break;
        case FileStateInfoEvent::kReset:
            if (create)
            {
                stateInfo.creationState = ara::per::FileCreationState::kCreatedDuringReset;
            }
            stateInfo.modificationState = ara::per::FileModificationState::kModifiedDuringReset;
            break;
        case FileStateInfoEvent::kRecover:
            if (create)
            {
                stateInfo.creationState = ara::per::FileCreationState::kCreatedDuringRecovery;
            }
            stateInfo.modificationState = ara::per::FileModificationState::kModifiedDuringRecovery;
            break;
        case FileStateInfoEvent::kByApplication:
            stateInfo.modificationState = ara::per::FileModificationState::kModifiedByApplication;
            break;
        default:
            // coverity[autosar_cpp14_a0_1_1_violation] for OS-provided processing.
            ARA_PER_LOG_ERROR() << "failed!" << m_fileStateInfoFilePath.c_str();
            return Result<void>::FromError(PerErrc::kExtInternal);
    }

    m_fileStateMap[filePath] = stateInfo;

    // write data from fileStateInfo to FileStateInfo.csv
    syncListToStorageImpl();

    return ara::core::Result<void>::FromValue();
}

/// @brief getFileStateInfo provides the File State Info in stateInfo map
/// @detail Dynamic Allocations mem_pool[GLOBAL_MEM]: 0
ara::core::Result<FileStateInfo::FileStatesInfo>
FileStateInfo::getFileStateInfo(const utils::pmr::String filePath)
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard { mutexGuard };

    auto it { m_fileStateMap.find(filePath.data()) };
    if (it == m_fileStateMap.end())
    {
        ARA_PER_LOG_ERROR() << "none of the filePath in FileStatesInfo File.";
        return Result<FileStateInfo::FileStatesInfo>::FromError(PerErrc::kExtInternal);
    }
    auto retVal { ara::core::Result<FileStateInfo::FileStatesInfo>::FromValue(it->second) };
    return retVal;
}

/// @brief calculateCrc32 calculate crc for input string returns calculated crc
/// @detail Dynamic Allocations mem_pool[GLOBAL_MEM]: 0
ara::core::Result<uint64_t>
FileStateInfo::calculateCrc32(utils::pmr::String& data) const noexcept
{
    CHRONO_MEASUREMENT;
    if (mInfoCrc != nullptr)
    {
        return mInfoCrc->calc(data, 0U, true);
    }
    else
    {
        ARA_PER_LOG_ERROR() << "mInfoCrc is nullptr";
        return ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal);
    }
}

/// @brief splitLineByComma parse the FileStateInfo string and returns Vector of string
/// @detail Dynamic Allocations (Global memory pool): A Vector of the strings split by the given delimiter
utils::pmr::Vector<utils::pmr::String>
FileStateInfo::splitLineByComma(utils::pmr::String line)
{
    CHRONO_MEASUREMENT;

    utils::pmr::Vector<utils::pmr::String> vec { line.get_allocator() };
    while (!line.empty())
    {
        auto pos { line.find(',') };
        if (pos != std::string::npos)
        {
            vec.push_back(line.substr(0U, pos));
            static_cast<void>(line.erase(0U, pos + 1U));
        }
        else
        {
            vec.push_back(line);
            line.clear();
        }
    }
    return vec;
}

/// @brief concatenateStateInfoStrings combines the input param to form a single helper string
/// @param[in] dataVec Vector of String containing FileStateInfo string
/// @detail Dynamic Allocations mem_pool[GLOBAL_MEM]: String
utils::pmr::String
FileStateInfo::concatenateStateInfoStrings(const utils::pmr::Vector<utils::pmr::String>& dataVec)
{
    // TODO grab the allocator from the given parameter for the return variable

    CHRONO_MEASUREMENT;
    // concated string to contains all FileStateInfo info in a single string
    utils::pmr::String concatenatedStr { dataVec.get_allocator() };

    concatenatedStr += dataVec[0U];
    concatenatedStr += dataVec[1U];
    concatenatedStr += dataVec[2U];

    return concatenatedStr;
}

/// @brief concatenateStateInfoStrings combines the input param to form a single helper string
/// @param[in] it m_fileStateMap iterator containing information for FileStateInfo
/// @detail Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX + 47 bytes
utils::pmr::String
FileStateInfo::concatenateStateInfoStrings(const utils::pmr::Map<utils::pmr::String, FileStatesInfo>::iterator& it)
{
    CHRONO_MEASUREMENT;

    // appending all fileStateinfo in a single string
    utils::pmr::String concatenatedStr { "", it->first.get_allocator() };
    concatenatedStr += it->first;
    utils::pmr::String sCreationState { getStringCreationStateInfo(it->second.creationState) };
    utils::pmr::String sModificationState { getStringModificationStateInfo(it->second.modificationState) };
    concatenatedStr += sCreationState;
    concatenatedStr += sModificationState;

    return concatenatedStr;
}

/// @brief getStringCreationStateInfo converts FileCreationState to string
/// @detail Dynamic Allocations mem_pool[GLOBAL_MEM]: 23 bytes
utils::pmr::String
FileStateInfo::getStringCreationStateInfo(const ara::per::FileCreationState creationState)
{
    utils::pmr::String retVal { GLOBAL_MEM::get().get_memory_resource() };
    switch (creationState)
    {
        case ara::per::FileCreationState::kCreatedDuringInstallion:
            retVal = "kCreatedDuringInstallion";
            break;
        case ara::per::FileCreationState::kCreatedDuringUpdate:
            retVal = "kCreatedDuringUpdate";
            break;
        case ara::per::FileCreationState::kCreatedDuringReset:
            retVal = "kCreatedDuringReset";
            break;
        case ara::per::FileCreationState::kCreatedDuringRecovery:
            retVal = "kCreatedDuringRecovery";
            break;
        case ara::per::FileCreationState::kCreatedByApplication:
            retVal = "kCreatedByApplication";
            break;
        default:
            retVal = "";
    }
    return retVal;
}

/// @brief getStringModificationStateInfo converts FileModificationState to string
/// @detail Dynamic Allocations mem_pool[GLOBAL_MEM]: 24 bytes
utils::pmr::String
FileStateInfo::getStringModificationStateInfo(const ara::per::FileModificationState modificationState)
{
    ara::core::pmr::polymorphic_allocator<void> alloc { GLOBAL_MEM::get().get_memory_resource() };

    utils::pmr::String retVal { alloc };
    switch (modificationState)
    {
        case ara::per::FileModificationState::kModifiedDuringUpdate:
            retVal = "kModifiedDuringUpdate";
            break;
        case ara::per::FileModificationState::kModifiedDuringReset:
            retVal = "kModifiedDuringReset";
            break;
        case ara::per::FileModificationState::kModifiedDuringRecovery:
            retVal = "kModifiedDuringRecovery";
            break;
        case ara::per::FileModificationState::kModifiedByApplication:
            retVal = "kModifiedByApplication";
            break;
        default:
            retVal = "";
    }
    return retVal;
}

/// @brief loadListFromStorage fetch the data from FileStateInfoFile and create m_fileStateMap
/// @detail Dynamic Allocations mem_pool[GLOBAL_MEM]: String
ara::core::Result<void>
FileStateInfo::loadListFromStorage()
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard { mutexGuard };

    ara::core::Result<void> retVal { ara::core::Result<void>::FromValue() };

    std::fstream inFile { m_fileStateInfoFilePath.c_str(), std::ios::in };
    if (!inFile.is_open())
    {
        ARA_PER_LOG_DEBUG() << "could not open FileStateInfo file - assume it doesn't exist";
        return Result<void>::FromValue();
    }
    utils::pmr::String line { "", m_alloc };

    // fetch the line from file(m_fileStateInfoFilePath) to string 'line'
    while (ara::core::getline(inFile, line) && inFile.good() && retVal)
    {
        // line fetched from storage is in Storage format(line containing strings separated by',')
        // separate out each string Value from line using splitLineByComma
        // get the Vector of Strings from splitLineByComma
        auto fileStateInfoVec { splitLineByComma(line.c_str()) };

        // check if fileStateInfoVec contains all four String elements
        // why 4 ?...->  m_fileStateInfoFilePath is storing four info as string
        // filePath, fileCreationState, fileModificationState, crc
        if (fileStateInfoVec.size() == 4U)
        {
            // get the crc Value from stored crc String in file
            uint64_t storedCrc { static_cast<uint64_t>(atol(fileStateInfoVec[3U].c_str())) };

            // get a concated String of different fileStateInfo String present in fileStateInfoVec
            auto infoStr { concatenateStateInfoStrings(fileStateInfoVec) };

            // calculate crc on concated infoString
            auto crcResult { calculateCrc32(infoStr) };

            if (!crcResult)
            {
                ARA_PER_LOG_ERROR() << "CalculateCrc32 failed for data: " << infoStr;
                retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
            }
            else
            {
                auto calcCrc { crcResult.Value() };

                // Compare the crc Value obtained from stored crc string
                // and crc calculated on concated stored String data
                if (storedCrc != calcCrc)
                {
                    ARA_PER_LOG_ERROR() << "crc mismatch: crc from storage = " << storedCrc
                                        << ", crc calculated for string = " << calcCrc;
                    retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
                }
                else
                {
                    // if crc Values are equal
                    // construct a fileStateInfo struct from stored Info Strings in  fileStateInfoVec
                    FileStatesInfo stateInfo {};
                    if (fileStateInfoVec[1U] == "kCreatedDuringInstallion")
                    {
                        stateInfo.creationState = ara::per::FileCreationState::kCreatedDuringInstallion;
                    }
                    else if (fileStateInfoVec[1U] == "kCreatedDuringUpdate")
                    {
                        stateInfo.creationState = ara::per::FileCreationState::kCreatedDuringUpdate;
                    }
                    else if (fileStateInfoVec[1U] == "kCreatedDuringReset")
                    {
                        stateInfo.creationState = ara::per::FileCreationState::kCreatedDuringReset;
                    }
                    else if (fileStateInfoVec[1U] == "kCreatedDuringRecovery")
                    {
                        stateInfo.creationState = ara::per::FileCreationState::kCreatedDuringRecovery;
                    }
                    else if (fileStateInfoVec[1U] == "kCreatedByApplication")
                    {
                        stateInfo.creationState = ara::per::FileCreationState::kCreatedByApplication;
                    }
                    else
                    {
                        ARA_PER_LOG_ERROR() << "invalid file state info!";
                        continue;
                    }

                    if (fileStateInfoVec[2U] == "kModifiedDuringUpdate")
                    {
                        stateInfo.modificationState = ara::per::FileModificationState::kModifiedDuringUpdate;
                    }
                    else if (fileStateInfoVec[2U] == "kModifiedDuringReset")
                    {
                        stateInfo.modificationState = ara::per::FileModificationState::kModifiedDuringReset;
                    }
                    else if (fileStateInfoVec[2U] == "kModifiedDuringRecovery")
                    {
                        stateInfo.modificationState = ara::per::FileModificationState::kModifiedDuringRecovery;
                    }
                    else if (fileStateInfoVec[2U] == "kModifiedByApplication")
                    {
                        stateInfo.modificationState = ara::per::FileModificationState::kModifiedByApplication;
                    }
                    else
                    {
                        ARA_PER_LOG_ERROR() << "invalid file state info!";
                        continue;
                    }
                    // update the fileStateInfo struct in map
                    // fileStateInfoVec[0] represents first String Value
                    m_fileStateMap.emplace(fileStateInfoVec[0U], stateInfo);
                }
            }
        }
        else
        {
            ARA_PER_LOG_ERROR() << "Storage List ElementsVec is empty or returned size "
                                   "is not appropriate.";
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
    }
    return retVal;
}

/// @brief Uses lock, then calls the lock free implementation syncListToStorageImpl()
/// @detail Dynamic Allocations mem_pool[GLOBAL_MEM]: (3 * PATH_MAX) + ((PATH_MAX + 71 bytes) * files)
ara::core::Result<void>
FileStateInfo::syncListToStorage()
{
    std::lock_guard<std::mutex> guard { mutexGuard };

    return syncListToStorageImpl();
}

/// @brief syncListToStorageImpl writes the FileStateInfos from m_fileStateMap to FileStateInfoFile
/// @detail Dynamic Allocations mem_pool[GLOBAL_MEM]: (3 * PATH_MAX) + ((PATH_MAX + 71 bytes) * files)
// RULECHECKER_comment(3, 2, check_max_number_of_called_functions, "Separating the functionality into 2 functions wouldn't increase code quality.", true)
// RULECHECKER_comment(2, 2, check_max_cyclomatic_complexity, "Nested conditionals formatted clearly so not adding to complexity, easy for reviewer to understand.", true);
// RULECHECKER_comment(1, 2, check_max_instructions, "Separating the functionality into 2 functions wouldn't increase code quality.", true)
ara::core::Result<void>
FileStateInfo::syncListToStorageImpl()
{
    CHRONO_MEASUREMENT;

    auto retVal { ara::core::Result<void>::FromValue() };

    if (m_fileStateMap.empty())
    {
        ARA_PER_LOG_DEBUG() << "empty file state map, skipping write";
        return retVal;
    }

    // check m_fileStateInfoFilePath file exists
    if (FileSystemHelper::getFileType(m_fileStateInfoFilePath.c_str()) != FileSystemHelper::FileType::E_IS_FILE)
    {
        // If not create one
        if (!FileSystemHelper::createRecursive(m_fileStateInfoFilePath.c_str(), FileSystemHelper::FileType::E_IS_FILE))
        {
            ARA_PER_LOG_ERROR() << "failed to create fileStateInfo file" << m_fileStateInfoFilePath.c_str();
            return Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    auto pos { m_fileStateInfoFilePath.rfind('/') };
    if (std::numeric_limits<uint64_t>::max() == pos)
    {
        ARA_PER_LOG_ERROR() << "m_fileStateInfoFilePath substr overflow";
        return Result<void>::FromError(PerErrc::kExtArithmeticOverflow);
    }
    WorkTransaction transaction { m_fileStateInfoFilePath.substr(0U, pos), m_fileStateInfoFilePath.substr(pos + 1U) };

    if (!transaction.Start())
    {
        ARA_PER_LOG_ERROR() << "WorkTransaction::Start failed";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    // Get the current size of the FileStateInfo file
    auto currentFileSize { getCurrentStateInfoFileSize() };
    if (!currentFileSize)
    {
        ARA_PER_LOG_ERROR() << "failed get current size of the FileStateInfo file";
        return Result<void>::FromError(currentFileSize.Error());
    }

    std::ofstream outFile { m_fileStateInfoFilePath.c_str() };

    if (!outFile.is_open())
    {
        ARA_PER_LOG_ERROR() << "is_open failed for" << m_fileStateInfoFilePath;
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    // Clear status bits for write operation
    outFile.clear();

    int64_t newFileSize { 0 };  // Size to reserve for writing the file

    // iterate through all the m_fileStateMap elements and create a vector of strings to be written to the file
    utils::pmr::Vector<utils::pmr::String> linesToWrite { m_alloc };
    for (auto it { m_fileStateMap.begin() }; (it != m_fileStateMap.end()) && (retVal); ++it)
    {
        // get concated string formed from m_fileStateMap element
        auto infoStr { concatenateStateInfoStrings(it) };

        // calculate crc of concated info string
        auto crcResult { calculateCrc32(infoStr) };  // calculate crc for fileStateInfo string
        if (crcResult)
        {
            utils::pmr::String line { it->first };
            line += ",";
            line += getStringCreationStateInfo(it->second.creationState);
            line += ",";
            line += getStringModificationStateInfo(it->second.modificationState);
            line += ",";
            line += ara::core::to_string<ara::core::pmr::polymorphic_allocator<char>>(crcResult.Value(), m_alloc);
            line += "\n";

            // Add the line's length to the size to be reserved for writing the file
            newFileSize += static_cast<int64_t>(line.length());

            linesToWrite.emplace_back(line);
        }
        else
        {
            ARA_PER_LOG_ERROR() << "Writing FileStateInfo_List failed: calculateCrc32 failed";
            return Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    auto reserveResult { Result<uint16_t>::FromValue() };

    // Calculate the size difference to reserve for the file write and reserve that storage
    int64_t sizeDiff { newFileSize - static_cast<int64_t>(currentFileSize.Value()) };
    reserveResult = m_sizeObserver->reserveStorage(sizeDiff);
    if (!reserveResult)
    {
        ARA_PER_LOG_ERROR() << "failed to reserve storage for FileStateInfo file";
        return Result<void>::FromError(reserveResult.Error());
    }

    // Write lines to the file
    for (auto it { linesToWrite.begin() }; (it != linesToWrite.end()) && (outFile.good()); ++it)
    {
        outFile << *it;
    }

    static_cast<void>(outFile.flush());
    if (outFile.fail())
    {
        ARA_PER_LOG_ERROR() << "something went wrong when trying to write to FileStateInfo file";

        // Cancel the storage we failed to write
        auto cancelResult { m_sizeObserver->cancelStorage(reserveResult.Value()) };
        if (!cancelResult)
        {
            ARA_PER_LOG_ERROR() << "failed to cancel storage for FileStateInfo file";
            return Result<void>::FromError(cancelResult.Error());
        }

        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    // Confirm the successfully written storage
    auto confirmResult { m_sizeObserver->confirmStorage(reserveResult.Value()) };
    if (!confirmResult)
    {
        ARA_PER_LOG_ERROR() << "failed to confirm storage for FileStateInfo file";
        return Result<void>::FromError(confirmResult.Error());
    }

    if (!transaction.Commit())
    {
        ARA_PER_LOG_ERROR() << "WorkTransaction::Commit failed";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    return retVal;
}

/// @brief fetch the current size occupied by the StateInfoFile on the filesystem
ara::core::Result<uint64_t>
FileStateInfo::getCurrentStateInfoFileSize()
{
    CHRONO_MEASUREMENT;

    auto result { FileSystemHelper::getOccupiedSize(
        m_fileStateInfoFilePath.c_str(), FileSystemHelper::SizeKind::E_REAL_SIZE) };
    if (!result)
    {
        if (result.Error() == PerErrc::kFileNotFound)
        {
            // The file doesn't exist, so the current size can be reported as 0
            return ara::core::Result<uint64_t>::FromValue(0U);
        }

        ARA_PER_LOG_ERROR() << "getOccupiedSize for FileStateInfo file failed";
        return Result<uint64_t>::FromError(PerErrc::kExtInternal);
    }

    return result;
}

/// @brief removeFileStateInfo removes the respective file path from FileStateMap
void
FileStateInfo::removeFileStateInfo(const utils::pmr::String filePath)
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard { mutexGuard };

    auto it { m_fileStateMap.find(filePath.data()) };
    if (it == m_fileStateMap.end())
    {
        // File not found, not an issue but we should still flag a warning
        ARA_PER_LOG_WARN() << filePath << "was not found in the map";
        return;
    }
    static_cast<void>(m_fileStateMap.erase(it));

    // write data from fileStateInfo to FileStateInfo.csv
    syncListToStorageImpl();

    return;
}

/// @brief hasFileStateInfo checks if respective element present FileStateMap
bool
FileStateInfo::hasFileStateInfo(const utils::pmr::String filePath) const
{
    CHRONO_MEASUREMENT;
    return (m_fileStateMap.count(filePath.data()) > 0U);
}

/// @detail Dynamic Allocations mem_pool[GLOBAL_MEM]: PATH_MAX * files
utils::pmr::Vector<utils::pmr::String>
FileStateInfo::getAllInstalledFileNames() const
{
    CHRONO_MEASUREMENT;

    utils::pmr::Vector<utils::pmr::String> retVal { m_alloc };
    for (auto& entry : m_fileStateMap)
    {
        uint64_t it { entry.first.find_last_of("/\\") };
        if (it == utils::pmr::String::npos)
        {
            retVal.emplace_back(entry.first);
        }
        else
        {
            // Get file name from the file path
            utils::pmr::String fileName { entry.first.substr(it + 1U), m_alloc };
            retVal.emplace_back(fileName);
        }
    }

    return retVal;
}

void
FileStateInfo::reset()
{
    CHRONO_MEASUREMENT;

    // Only clear the map of file state info. The other member variables are necessary for creating the file again
    m_fileStateMap.clear();

    // write data from fileStateInfo to FileStateInfo.csv
    syncListToStorage();
}

bool
FileStateInfo::isValid() const
{
    CHRONO_MEASUREMENT;
    return m_isValid;
}

}  // namespace file_storage
