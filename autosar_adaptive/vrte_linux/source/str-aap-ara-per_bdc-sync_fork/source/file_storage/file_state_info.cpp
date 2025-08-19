/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include "file_state_info.h"

#include "resource_management/size_observer.h"
#include "utils/chrono_measurement.h"
#include "utils/file_system_helper.h"
#include "utils/persistency_elmnt_helper.h"
#include "utils/serializer.h"
#include "utils/work_transaction.h"

#include <ara/per/file_storage.h>
#include <ara/per/per_error_domain.h>

#include <dirent.h>

#include <fstream>

namespace file_storage
{

using ara::core::Result;
using ara::per::PerErrc;

using utils::CCrcFactory;
using utils::CrcAlgo;
using utils::FileSystemHelper;
using utils::Log;
using utils::PerElementHelper;
using utils::WorkTransaction;

// Name of the file state info file
static constexpr const char* fileStateFileName { "file_state_info.csv" };

///\brief constructor sets m_fileStateInfoFilePath
FileStateInfo::FileStateInfo(ara::core::String storagePath,
                             std::shared_ptr<resource_management::SizeObserver>& sizeObserver)
    : m_sizeObserver(sizeObserver)
{
    CHRONO_MEASUREMENT;

    m_userDataDirPath = PerElementHelper::getStorageUserDataPath(storagePath);

    // Build the path to the file_state_info.csv file - no need to create the dir, it should already exist at this point
    m_fileStateInfoFilePath = std::move(storagePath);
    m_fileStateInfoFilePath += "/";
    m_fileStateInfoFilePath += fileStateFileName;

    auto lCrcFactory = std::make_shared<CCrcFactory>();
    auto crc32 = lCrcFactory->create(32U, CrcAlgo::CRC_ETHERNET);
    if (crc32)
    {
        mInfoCrc = crc32.Value();
    }
    else
    {
        Log.LogError() << "FileStateInfo::" << __func__ << "crc32 object creation failed: " << crc32.Error().Message();
        m_isValid = false;
        return;
    }

    // loading m_fileStateMap from file
    if (!loadListFromStorage())
    {
        Log.LogError() << "FileStateInfo::" << __func__ << "loadListFromStorage failed in constructor";
        m_isValid = false;
        return;
    }
}

FileStateInfo::~FileStateInfo()
{
    // write data from fileStateInfo to FileStateInfo.csv
    syncListToStorage();
};

///\brief updateFileStateInfo stores the File State Info to stateInfo map
ara::core::Result<void>
FileStateInfo::updateFileStateInfo(ara::core::String filePath, FileStateInfoEvent event, bool create) noexcept
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard(mutexGuard);

    // check if file at filePath has fileStateInfo recorded in the map
    if (!hasFileStateInfo(filePath).Value())
    {
        return createFileStateInfo(filePath, event);
    }
    else
    {
        return overwriteFileStateInfo(filePath, event, create);
    }
}

///\brief matchFileStateInfoAndStorage updates whole stateInfo in the map to the latest stateInfo
ara::core::Result<void>
FileStateInfo::matchFileStateInfoAndStorage(FileStateInfoEvent event,
                                            ara::core::Vector<ara::core::String> baseLists) noexcept
{
    CHRONO_MEASUREMENT;

    // extract file list from the storage
    ara::core::Vector<ara::core::String> storageDirFilePaths;
    struct dirent** nameList;
    int32_t listCount;
    listCount = scandir(m_userDataDirPath.c_str(), &nameList, 0, alphasort);
    if (listCount < 0)
    {
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
    else
    {
        for (auto count = 0; count < listCount; count++)
        {
            // Don't add the parent directory and current directory paths
            ara::core::String fileName = nameList[count]->d_name;
            if ((fileName != ".") && (fileName != ".."))
            {
                ara::core::String str(m_userDataDirPath);
                str += PerElementHelper::fileSep;
                str += fileName;
                storageDirFilePaths.push_back(str);
            }

            free(nameList[count]);
        }
        free(nameList);
    }

    mutexGuard.lock();
    // extract file List in m_fileStateMap
    ara::core::Vector<ara::core::String> keys;
    for (auto it = m_fileStateMap.begin(); it != m_fileStateMap.end(); it++)
    {
        keys.push_back(it->first);
    }
    mutexGuard.unlock();

    // compare Storage File List and File List in Map
    for (auto itKey = keys.begin(); itKey != keys.end(); ++itKey)
    {
        auto itr = std::find(storageDirFilePaths.begin(), storageDirFilePaths.end(), *itKey);
        if (itr == storageDirFilePaths.end())
        {
            removeFileStateInfo(*itKey);
        }
        else
        {
            static_cast<void>(storageDirFilePaths.erase(itr));
            auto found = (std::find(baseLists.begin(), baseLists.end(), *itKey) == baseLists.end());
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

    syncListToStorage();

    return Result<void>::FromValue();
}

///\brief matchFileStateInfoAndStorage updates whole stateInfo in the map to the latest stateInfo
ara::core::Result<void>
FileStateInfo::matchFileStateInfoAndStorage(FileStateInfoEvent event) noexcept
{
    CHRONO_MEASUREMENT;
    ara::core::Vector<ara::core::String> listOfFiles;
    return matchFileStateInfoAndStorage(event, listOfFiles);
}

///\brief createFileStateInfo creates new File State Info to steteInfo map
ara::core::Result<void>
FileStateInfo::createFileStateInfo(ara::core::String filePath, FileStateInfoEvent event)
{
    CHRONO_MEASUREMENT;

    FileStateInfo::FileStatesInfo stateInfo;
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
            Log.LogError() << "FileStateInfo::" << __func__ << "failed!";
            return Result<void>::FromError(PerErrc::kExtInternal);
    }

    m_fileStateMap[filePath] = stateInfo;
    return ara::core::Result<void>::FromValue();
}

///\brief overwriteFileStateInfo overwrites File State Info already in steteInfo map
ara::core::Result<void>
FileStateInfo::overwriteFileStateInfo(ara::core::String filePath, FileStateInfoEvent event, bool create)
{
    CHRONO_MEASUREMENT;

    FileStatesInfo stateInfo = m_fileStateMap[filePath];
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
            stateInfo.modificationState = ara::per::FileModificationState::kModifiedDuringRecovery;
            break;
        case FileStateInfoEvent::kByApplication:
            stateInfo.modificationState = ara::per::FileModificationState::kModifiedByApplication;
            break;
        default:
            Log.LogError() << "FileStateInfo::" << __func__ << "failed!" << m_fileStateInfoFilePath.c_str();
            return Result<void>::FromError(PerErrc::kExtInternal);
    }

    m_fileStateMap[filePath] = stateInfo;
    return ara::core::Result<void>::FromValue();
}

///\brief getFileStateInfo provides the File State Info in stateInfo map
ara::core::Result<FileStateInfo::FileStatesInfo>
FileStateInfo::getFileStateInfo(const ara::core::String filePath)
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard(mutexGuard);

    auto it = m_fileStateMap.find(filePath.data());
    if (it == m_fileStateMap.end())
    {
        Log.LogError() << "FileStateInfo::" << __func__ << "none of the filePath in FileStatesInfo File.";
        return Result<FileStateInfo::FileStatesInfo>::FromError(PerErrc::kExtInternal);
    }
    auto retVal = ara::core::Result<FileStateInfo::FileStatesInfo>::FromValue(it->second);
    return retVal;
}

///\brief calculateCrc32 calulate crc for input string returns calculated crc
ara::core::Result<uint64_t>
FileStateInfo::calculateCrc32(ara::core::String& data) const noexcept
{
    CHRONO_MEASUREMENT;
    if (mInfoCrc != nullptr)
    {
        return mInfoCrc->calc(data, 0U, true);
    }
    else
    {
        Log.LogError() << "FileStateInfo::" << __func__ << "mInfoCrc is nullptr";
        return ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal);
    }
}

///\brief splitLineByComma parse the FileStateInfo string and returns Vector of string
ara::core::Vector<ara::core::String>
FileStateInfo::splitLineByComma(ara::core::String line)
{
    CHRONO_MEASUREMENT;
    ara::core::Vector<ara::core::String> vec;
    while (!line.empty())
    {
        auto pos = line.find(',');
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

///\brief concatenateStateInfoStrings combines the input param to form a single helper string
/// \param[in] dataVec Vector of String containing FileStateInfo string
ara::core::String
FileStateInfo::concatenateStateInfoStrings(const ara::core::Vector<ara::core::String>& dataVec)
{
    CHRONO_MEASUREMENT;
    ara::core::String concatenatedStr;  // concated string to contains all FileStateInfo info in a single string

    concatenatedStr += dataVec[0U];
    concatenatedStr += dataVec[1U];
    concatenatedStr += dataVec[2U];

    return concatenatedStr;
}

///\brief concatenateStateInfoStrings combines the input param to form a single helper string
/// \param[in] it m_fileStateMap iterator containing information for FileStateInfo
ara::core::String
FileStateInfo::concatenateStateInfoStrings(const ara::core::Map<ara::core::String, FileStatesInfo>::iterator& it)
{
    CHRONO_MEASUREMENT;

    // appending all fileStateinfo in a single string
    ara::core::String concatenatedStr = "";  // helper string to calulate crc for fileStateInfo to be stored
    concatenatedStr += it->first;
    ara::core::String sCreationState = getStringCreationStateInfo(it->second.creationState);
    ara::core::String sModificationState = getStringModificationStateInfo(it->second.modificationState);
    concatenatedStr += sCreationState;
    concatenatedStr += sModificationState;

    return concatenatedStr;
}

///\brief getStringCreationStateInfo converts FileCreationState to string
ara::core::String
FileStateInfo::getStringCreationStateInfo(const ara::per::FileCreationState creationState)
{
    ara::core::String retVal;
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

///\brief getStringModificationStateInfo converts FileModificationState to string
ara::core::String
FileStateInfo::getStringModificationStateInfo(const ara::per::FileModificationState modificationState)
{
    ara::core::String retVal;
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

///\brief loadListFromStorage fetch the data from FileStateInfoFile and create m_fileStateMap
ara::core::Result<void>
FileStateInfo::loadListFromStorage()
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard(mutexGuard);

    ara::core::Result<void> retVal = ara::core::Result<void>::FromValue();

    std::fstream inFile(m_fileStateInfoFilePath.c_str());
    if (!inFile.is_open())
    {
        Log.LogDebug() << "FileStateInfo::" << __func__ << "could not open FileStateInfo file - assume it doesn't exist";
        return Result<void>::FromValue();
    }
    std::string line = "";

    // fetch the line from file(m_fileStateInfoFilePath) to string 'line'
    while (getline(inFile, line) && inFile.good() && retVal)
    {
        // line fetched from storage is in Storage format(line containing strings separated by',')
        // separate out each string Value from line using splitLineByComma
        // get the Vector of Strings from splitLineByComma
        auto fileStateInfoVec = splitLineByComma(line.c_str());

        // check if fileStateInfoVec contains all four String elements
        // why 4 ?...->  m_fileStateInfoFilePath is storing four info as string
        // filePath, fileCreationState, fileModificationState, crc
        if (fileStateInfoVec.size() == 4U)
        {
            // get the crc Value from stored crc String in file
            auto storedCrc = static_cast<uint32_t>(atol(fileStateInfoVec[3U].c_str()));

            // get a concated String of different fileStateInfo String present in fileStateInfoVec
            auto infoStr = concatenateStateInfoStrings(fileStateInfoVec);

            // calculate crc on concated infoString
            auto crcResult = calculateCrc32(infoStr);

            if (!crcResult)
            {
                Log.LogError() << "FileStateInfo::" << __func__ << "CalculateCrc32 failed for data: " << infoStr;
                retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
            }
            else
            {
                auto calcCrc = static_cast<uint32_t>(crcResult.Value());

                // Compare the crc Value obtained from stored crc string
                // and crc calculated on concated stored String data
                if (storedCrc != calcCrc)
                {
                    Log.LogError() << "FileStateInfo::" << __func__ << "crc mismatch: crc from storage = " << storedCrc
                                   << ", crc calculated for string = " << calcCrc;
                    retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
                }
                else
                {
                    // if crc Values are equal
                    // construct a fileStateInfo struct from stored Info Strings in  fileStateInfoVec
                    FileStatesInfo stateInfo;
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
                        Log.LogError() << "FileStateInfo::" << __func__ << "invalid file state info!";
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
                        Log.LogError() << "FileStateInfo::" << __func__ << "invalid file state info!";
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
            Log.LogError() << "FileStateInfo::" << __func__
                           << "Storage List ElementsVec is empty or returned size "
                              "is not appropriate.";
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
    }
    return retVal;
}

///\brief syncListToStorage writes the FileStateInfos from m_fileStateMap to FileStateInfoFile
ara::core::Result<void>
FileStateInfo::syncListToStorage()
{
    auto retVal = ara::core::Result<void>::FromValue();

    if (m_fileStateMap.empty())
    {
        Log.LogDebug() << "FileStateInfo::" << __func__ << "empty file state map, skipping write";
        return retVal;
    }

    // check m_fileStateInfoFilePath file exists
    if (FileSystemHelper::getFileType(m_fileStateInfoFilePath.c_str()) != FileSystemHelper::FileType::E_IS_FILE)
    {
        // If not create one
        if (!FileSystemHelper::createRecursive(m_fileStateInfoFilePath.c_str(), FileSystemHelper::FileType::E_IS_FILE))
        {
            Log.LogError() << "FileStateInfo::" << __func__ << "failed to create fileStateInfo file"
                           << m_fileStateInfoFilePath.c_str();
            return Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    auto pos = m_fileStateInfoFilePath.rfind('/');
    WorkTransaction transaction(m_fileStateInfoFilePath.substr(0, pos), m_fileStateInfoFilePath.substr(pos + 1));

    if (!transaction.Start())
    {
        Log.LogError() << "FileStateInfo::" << __func__ << "WorkTransaction::Start failed";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    // Get the current size of the FileStateInfo file
    auto currentFileSize = getCurrentStateInfoFileSize();
    if (!currentFileSize)
    {
        Log.LogError() << "FileStateInfo::" << __func__ << "failed get current size of the FileStateInfo file";
        return Result<void>::FromError(currentFileSize.Error());
    }

    std::ofstream outFile(m_fileStateInfoFilePath.c_str());

    if (!outFile.is_open())
    {
        Log.LogError() << "FileStateInfo::" << __func__ << "is_open failed for" << m_fileStateInfoFilePath;
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    // Clear status bits for write operation
    outFile.clear();

    int64_t newFileSize = 0;  // Size to reserve for writing the file

    // iterate through all the m_fileStateMap elements and create a vector of strings to be written to the file
    ara::core::Vector<ara::core::String> linesToWrite;
    for (auto it = m_fileStateMap.begin(); (it != m_fileStateMap.end()) && (retVal); ++it)
    {
        // get concated string formed from m_fileStateMap element
        auto infoStr = concatenateStateInfoStrings(it);

        // calculate crc of concated info string
        auto crcResult = calculateCrc32(infoStr);  // calculate crc for fileStateInfo string
        if (crcResult)
        {
            ara::core::String line = it->first;
            line += ",";
            line += getStringCreationStateInfo(it->second.creationState);
            line += ",";
            line += getStringModificationStateInfo(it->second.modificationState);
            line += ",";
            line += ara::core::to_string(static_cast<uint32_t>(crcResult.Value()));
            line += "\n";

            // Add the line's length to the size to be reserved for writing the file
            newFileSize += line.length();

            linesToWrite.emplace_back(line);
        }
        else
        {
            Log.LogError() << "FileStateInfo::" << __func__ << "Writing FileStateInfo_List failed: calculateCrc32 failed";
            return Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    auto reserveResult = Result<uint16_t>::FromValue();

    // Calculate the size difference to reserve for the file write and reserve that storage
    int64_t sizeDiff = newFileSize - static_cast<int64_t>(currentFileSize.Value());
    reserveResult = m_sizeObserver->reserveStorage(sizeDiff);
    if (!reserveResult)
    {
        Log.LogError() << "FileStateInfo::" << __func__ << "failed to reserve storage for FileStateInfo file";
        return Result<void>::FromError(reserveResult.Error());
    }

    // Write lines to the file
    for (auto it = linesToWrite.begin(); (it != linesToWrite.end()) && (outFile.good()); ++it)
    {
        outFile << *it;
    }

    static_cast<void>(outFile.flush());
    if (outFile.fail())
    {
        Log.LogError() << "FileStateInfo::" << __func__
                       << "something went wrong when trying to write to FileStateInfo file";

        // Cancel the storage we failed to write
        auto cancelResult = m_sizeObserver->cancelStorage(reserveResult.Value());
        if (!cancelResult)
        {
            Log.LogError() << "FileStateInfo::" << __func__ << "failed to cancel storage for FileStateInfo file";
            return Result<void>::FromError(cancelResult.Error());
        }

        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    // Confirm the successfully written storage
    auto confirmResult = m_sizeObserver->confirmStorage(reserveResult.Value());
    if (!confirmResult)
    {
        Log.LogError() << "FileStateInfo::" << __func__ << "failed to confirm storage for FileStateInfo file";
        return Result<void>::FromError(confirmResult.Error());
    }

    if (!transaction.Commit())
    {
        Log.LogError() << "FileStateInfo::" << __func__ << "WorkTransaction::Commit failed";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }

    return retVal;
}

/// @brief fetch the current size occupied by the StateInfoFile on the filesystem
ara::core::Result<uint64_t>
FileStateInfo::getCurrentStateInfoFileSize()
{
    CHRONO_MEASUREMENT;

    auto result = FileSystemHelper::getOccupiedSize(
        m_fileStateInfoFilePath.c_str(), FileSystemHelper::SizeKind::E_REAL_SIZE);
    if (!result)
    {
        if (result.Error() == PerErrc::kFileNotFound)
        {
            // The file doesn't exist, so the current size can be reported as 0
            return ara::core::Result<uint64_t>::FromValue(0U);
        }

        Log.LogError() << "FileStateInfo::" << __func__ << "getOccupiedSize for FileStateInfo file failed";
        return Result<uint64_t>::FromError(PerErrc::kExtInternal);
    }

    return result;
}

///\brief removeFileStateInfo removes the respective file path from FileStateMap
void
FileStateInfo::removeFileStateInfo(const ara::core::String filePath)
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard(mutexGuard);

    auto it = m_fileStateMap.find(filePath.data());
    if (it == m_fileStateMap.end())
    {
        // File not found, not an issue but we should still flag a warning
        Log.LogWarn() << "FileStateInfo::" << __func__ << filePath << "was not found in the map";
        return;
    }
    static_cast<void>(m_fileStateMap.erase(it));

    syncListToStorage();
    return;
}

///\brief hasFileStateInfo checks if respective element present FileStateMap
ara::core::Result<bool>
FileStateInfo::hasFileStateInfo(const ara::core::String filePath) const
{
    CHRONO_MEASUREMENT;
    auto hasKey = m_fileStateMap.count(filePath.data()) > 0U;
    return Result<bool>::FromValue(hasKey);
}

void
FileStateInfo::reset()
{
    CHRONO_MEASUREMENT;

    std::lock_guard<std::mutex> guard(mutexGuard);

    // Only clear the map of file state info. The other member variables are necessary for creating the file again
    m_fileStateMap.clear();

    syncListToStorage();
}

bool
FileStateInfo::isValid() const
{
    CHRONO_MEASUREMENT;
    return m_isValid;
}

}  // namespace file_storage
