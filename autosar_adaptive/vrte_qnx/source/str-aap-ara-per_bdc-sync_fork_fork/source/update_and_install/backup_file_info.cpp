/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "backup_file_info.h"

#include "config/config.h"
#include "utils/chrono_measurement.h"
#include "utils/environment.h"
#include "utils/file_system_helper.h"
#include "utils/global_constants.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"
#include "utils/serializer.h"
#include "utils/work_transaction.h"
#include "utils/zstring_view.h"

#include <ara/per/per_error_domain.h>

#include <ara/core/pmr/safe_memory_resource.h>

#include <fstream>
#include <limits>

namespace update_and_install
{

using ara::core::Result;
using ara::per::PerErrc;

using utils::CCrcFactory;
using utils::CrcAlgo;
using utils::Environment;
using utils::FileSystemHelper;
using utils::PerElementHelper;
using utils::WorkTransaction;

// File name for the backup info file
// coverity[autosar_cpp14_m3_4_1_violation] constants grouped at top of file for easy configuration, increasing readability.
constexpr const char* INSTALLED_STORAGES_FILE_NAME { "backups.csv" };

/// @brief BackupInfo constructor
/// @details Dynamic Allocations pool[BackupInfo]: PATH_MAX + (PATH_MAX + VERSION_MAX + INSTANCE_SPECIFIER_MAX) * files
BackupInfo::BackupInfo()
{
    CHRONO_MEASUREMENT;

    m_backupInfoStoragePath = config::Config().centralStorageUri();
    m_backupInfoStoragePath += Environment::processIdentifier();
    m_backupInfoStoragePath += PerElementHelper::fileSep;
    m_backupInfoStoragePath += INSTALLED_STORAGES_FILE_NAME;

    // creating crc for backup data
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

    // loading m_backupInfoMap from file
    if (!loadBackupInfoMap())
    {
        ARA_PER_LOG_ERROR() << "loadBackupInfoMap failed in constructor ";
        m_isValid = false;
    }
}

/// @brief BackupInfo static pointer
/// @details Dynamic Allocations pool[BackupInfo]: 0
std::shared_ptr<BackupInfo>&
BackupInfo::backupInfoHdl() noexcept
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is safe because the static is a function local.", true);
    static std::shared_ptr<BackupInfo> hdl_ { nullptr };
    return hdl_;
}

/// @brief   getBackupHandle() returns BackupInfo class pointer if successful or kPhysicalStorageFailure if failed
/// @details Dynamic Allocations pool[BackupInfo]: 0
ara::core::Result<std::shared_ptr<BackupInfo>>
BackupInfo::getBackupHandle()
{
    CHRONO_MEASUREMENT;
    using Resultptr = ara::core::Result<std::shared_ptr<BackupInfo>>;

    if (!backupInfoHdl())
    {
        backupInfoHdl() = createShared();
    }

    if (backupInfoHdl() != nullptr)
    {
        return Resultptr::FromValue(backupInfoHdl());
    }
    else
    {
        ARA_PER_LOG_ERROR() << "backupInfoHdl() is nullptr";
        return Resultptr::FromError(PerErrc::kExtInternal);
    }
}

/// @brief   createShared create a shared ptr of BackupInfo
/// @details Dynamic Allocations pool[BackupInfo]: 0
std::shared_ptr<BackupInfo>
BackupInfo::createShared()
{
    CHRONO_MEASUREMENT;

    auto getBackupPtr { std::make_shared<BackupInfo>() };

    if (getBackupPtr->m_isValid)
    {
        return getBackupPtr;
    }
    else
    {
        return nullptr;
    }
}

/// @brief  addBackupInfo, adds the info to m_backupInfoMap
/// @details Dynamic Allocations pool[BackupInfo]: INSTANCE_SPECIFIER_MAX + PATH_MAX + VERSION_MAX
void
BackupInfo::addBackupInfo(const ara::core::InstanceSpecifier& instanceSpecifier,
                          utils::pmr::String& storagePath,
                          utils::pmr::String& storedStorageVersion) noexcept
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard { mutexGuard };

    // create backupInfo data
    // Making a new string since
    utils::pmr::String tempStoredStorageVersion { storedStorageVersion, m_alloc };
    utils::pmr::String tempStoragePath { storagePath, m_alloc };
    BackupInfoData infoVal { tempStoredStorageVersion, tempStoragePath };

    // store the info in map
    m_backupInfoMap[instanceSpecifier.ToString().data()] = infoVal;

    return;
}

/// @brief   calculateCrc32 calculate crc for input string and returns calculated crc
/// @details Dynamic Allocations: 0
ara::core::Result<uint64_t>
BackupInfo::calculateCrc32(utils::pmr::String& data) const noexcept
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

/// @brief   lineToElementPair parse the csv string and returns Vector of string
/// @details Dynamic Allocations pool[BackupInfo]: PATH_MAX + VERSION_MAX + INSTANCE_SPECIFIER_MAX
utils::pmr::Vector<utils::pmr::String>
BackupInfo::lineToElementPair(utils::pmr::String line) const
{
    CHRONO_MEASUREMENT;
    utils::pmr::Vector<utils::pmr::String> vec { m_alloc };
    while (!line.empty())
    {
        auto pos { line.find(mSeparator) };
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

/// @brief     getLineHelper combines the input param to form a single helper string
/// @param[in] dataVec Vector of String containing Storage info string
/// @details   Dynamic Allocations pool[BackupInfo]: PATH_MAX + VERSION_MAX + INSTANCE_SPECIFIER_MAX
utils::pmr::String
BackupInfo::getLineHelper(const utils::pmr::Vector<utils::pmr::String>& dataVec)
{
    CHRONO_MEASUREMENT;

    // concatenated string to contains all storage info in a single string
    utils::pmr::String lineHelper { dataVec[0U].get_allocator() };
    lineHelper += dataVec[0U];
    lineHelper += dataVec[1U];
    lineHelper += dataVec[2U];
    return lineHelper;
}

/// @brief     getLineHelper combines the input param to form a single helper string
/// @param[in] it m_backupInfoMap iterator containing information for storage Info
/// @details   Dynamic Allocations pool[BackupInfo]: PATH_MAX + VERSION_MAX + INSTANCE_SPECIFIER_MAX
utils::pmr::String
BackupInfo::getLineHelper(const utils::pmr::Map<utils::pmr::String, BackupInfoData>::iterator& it)
{
    CHRONO_MEASUREMENT;

    // helper string to calculate crc for storage info to be stored
    utils::pmr::String lineHelper { "", it->first.get_allocator() };
    lineHelper += it->first;
    lineHelper += it->second.storageVersion;
    lineHelper += it->second.storagePath;

    return lineHelper;
}

/// @brief loadListfromStorage loadBackupInfoMap the data from storage and creates backupInfo map
/// @details   Dynamic Allocations pool[BackupInfo]: (PATH_MAX + VERSION_MAX + INSTANCE_SPECIFIER_MAX) * files
ara::core::Result<void>
BackupInfo::loadBackupInfoMap()
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard { mutexGuard };

    ara::core::Result<void> retVal { ara::core::Result<void>::FromValue() };

    std::fstream inFile { m_backupInfoStoragePath.c_str(), std::ios::in };
    if (!inFile.is_open())
    {
        ARA_PER_LOG_DEBUG() << "is_open failed for backupInfo file";
        return Result<void>::FromValue();
    }

    utils::pmr::String line { m_alloc };

    // loadBackupInfoMap the line from file(m_backupInfoStoragePath) to string 'line'
    while (ara::core::getline(inFile, line) && inFile.good() && retVal)
    {
        // line fetched from storage is in csv format(line containing strings separated by',')
        // lineToElementPair separate out each string Value from line using and store them in a vector

        auto backupInfoStringVec { lineToElementPair(line.c_str()) };

        // check if backupInfoStringVec contains all five String elements
        // why 5 ?...->  m_backupInfoStoragePath is storing mainly five info as string
        // instanceSpecifier,storageVersion,storagePath,crc
        if (!backupInfoStringVec.empty() && (backupInfoStringVec.size() == 4U))
        {
            // get the crc Value from stored crc String in file
            uint64_t storedCrc { static_cast<uint64_t>(atol(backupInfoStringVec[3U].c_str())) };

            // get a concatenated String of different backupInfo strings present in backupInfoStringVec
            // e.g, (instanceSpecifierstorageVersionstoragePathcrc)
            utils::pmr::String infoStr { getLineHelper(backupInfoStringVec) };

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
                // and crc calculated on concatenated stored String data
                if (storedCrc != calcCrc)
                {
                    ARA_PER_LOG_ERROR() << "crc mismatch: crc from storage = " << storedCrc
                                        << ", crc calculated for string = " << calcCrc;
                    retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
                }
                else
                {
                    // if crc Values are equal
                    // construct a backupInfo struct from stored Info Strings in backupInfoStringVec
                    BackupInfoData element { backupInfoStringVec[1U], backupInfoStringVec[2U] };

                    // update the backupInfo struct in map
                    // backupInfoStringVec[0] represents first String Value
                    // containing instanceSpecifier .... PortName/ProcessName
                    m_backupInfoMap[backupInfoStringVec[0U]] = element;
                }
            }
        }
        else
        {
            ARA_PER_LOG_ERROR() << "m_backupInfoStoragePath is empty or returned size is not"
                                << "appropriate.";
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    return retVal;
}

/// @details Dynamic Allocations pool[BackupInfo]: (PATH_MAX * 3) + (PATH_MAX + INSTANCE_SPECIFIER_MAX + VERSION_MAX)
ara::core::Result<void>
BackupInfo::sync()
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard { mutexGuard };

    ara::core::Result<void> retVal { ara::core::Result<void>::FromValue() };

    ara::core::StringView centralStorageUri { config::Config().centralStorageUri() };
    if (FileSystemHelper::getFileType(centralStorageUri.data()) != FileSystemHelper::FileType::E_IS_DIRECTORY)
    {
        // The centralStorageUri directory does not exist - display a warning so that users are aware of the upcoming change
        ARA_PER_LOG_WARN() << "centralStorageUri '" << centralStorageUri
                           << "' directory does not exist. This will be an error in future versions";
    }

    // check if backups.csv file exists
    if (FileSystemHelper::getFileType(m_backupInfoStoragePath.c_str()) != FileSystemHelper::FileType::E_IS_FILE)
    {
        // If not create one
        if (!FileSystemHelper::createRecursive(m_backupInfoStoragePath.c_str(), FileSystemHelper::FileType::E_IS_FILE))
        {
            ARA_PER_LOG_ERROR() << "Create m_backupInfoStoragePath failed!" << m_backupInfoStoragePath.c_str();
            return Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    auto pos { m_backupInfoStoragePath.rfind('/') };
    if (std::numeric_limits<uint64_t>::max() == pos)
    {
        ARA_PER_LOG_ERROR() << "m_backupInfoStoragePath substr overflow";
        return Result<void>::FromError(PerErrc::kExtArithmeticOverflow);
    }
    WorkTransaction transaction { m_backupInfoStoragePath.substr(0U, pos), m_backupInfoStoragePath.substr(pos + 1U) };

    if (!transaction.Start())
    {
        ARA_PER_LOG_ERROR() << "WorkTransaction::Start failed ";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }

    std::ofstream outFile { m_backupInfoStoragePath.c_str() };

    if (!outFile.is_open())
    {
        ARA_PER_LOG_ERROR() << "is_open failed for m_backupInfoStoragePath file";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
    outFile.clear();
    // iterate through all the m_backupInfoMap elements
    for (auto it { m_backupInfoMap.begin() }; (it != m_backupInfoMap.end()) && (outFile.good()) && (retVal); ++it)
    {
        // get concatenated string formed from m_backupInfoMap element
        // getLineHelper will be concatenating data(instanceSpecifier,storageVersion,storagePath)
        // into single string as instanceSpecifierstorageVersionstoragePath
        utils::pmr::String infoStr { getLineHelper(it) };
        // calculate crc of concatenated info string
        auto crcResult { calculateCrc32(infoStr) };  // calculate crc for Storage Info string

        if (crcResult)
        {
            // push the storage info and crc into the file
            outFile << it->first << mSeparator  // ',' used to store backupInfo in csv format
                    << it->second.storageVersion << mSeparator << it->second.storagePath << mSeparator
                    << crcResult.Value() << std::endl;
        }
        else
        {
            ARA_PER_LOG_ERROR() << "Writing backupInfoFile failed: calculateCrc32 failed";
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    if (retVal)
    {
        static_cast<void>(outFile.flush());
        if (outFile.fail())
        {
            ARA_PER_LOG_ERROR() << "something went wrong when trying to write to backupInfo file";
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    if (retVal)
    {
        if (!transaction.Commit())
        {
            ARA_PER_LOG_ERROR() << "WorkTransaction::Commit failed";
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    return retVal;
}

/// @details Dynamic Allocations: 0
void
BackupInfo::clear()
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard { mutexGuard };

    m_backupInfoMap.clear();
    return;
}

/// @details Dynamic Allocations pool[BackupInfo]: INSTANCE_SPECIFIER_MAX * files
ara::core::Result<utils::pmr::Vector<utils::pmr::String>>
BackupInfo::getAllKeys() const
{
    CHRONO_MEASUREMENT;

    utils::pmr::Vector<utils::pmr::String> keys { m_alloc };
    keys.reserve(m_backupInfoMap.size());

    static_cast<void>(std::transform(m_backupInfoMap.cbegin(),
                                     m_backupInfoMap.cend(),
                                     std::back_inserter(keys),
                                     [](std::pair<utils::pmr::String, BackupInfoData>&& x) {
                                         return std::get<0>(x);
                                     }));
    return Result<utils::pmr::Vector<utils::pmr::String>>::FromValue(std::move(keys));
}

/// @details Dynamic Allocations: 0
void
BackupInfo::removeBackupInfo(const ara::core::InstanceSpecifier& instanceSpecifier)
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard { mutexGuard };

    auto it { m_backupInfoMap.find(instanceSpecifier.ToString().data()) };
    if (it != m_backupInfoMap.end())
    {
        static_cast<void>(m_backupInfoMap.erase(it));
    }
}

/// @details Dynamic Allocations pool[BackupInfo]: VERSION_MAX
ara::core::Result<utils::pmr::String>
BackupInfo::getStorageVersion(const ara::core::InstanceSpecifier& instanceSpecifier) const
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard { mutexGuard };

    auto position { m_backupInfoMap.find(instanceSpecifier.ToString().data()) };
    if (position != m_backupInfoMap.end())
    {
        return Result<utils::pmr::String>::FromValue(position->second.storageVersion, m_alloc);
    }

    ARA_PER_LOG_ERROR() << "called on non existing Value";
    return Result<utils::pmr::String>::FromError(PerErrc::kExtInternal);
}

/// @details Dynamic Allocations pool[BackupInfo]: PATH_MAX
ara::core::Result<utils::pmr::String>
BackupInfo::getStoragePath(const ara::core::InstanceSpecifier& instanceSpecifier) const
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard { mutexGuard };

    auto position { m_backupInfoMap.find(instanceSpecifier.ToString().data()) };
    if (position != m_backupInfoMap.end())
    {
        // Get the user data path for the given storage
        return Result<utils::pmr::String>::FromValue(position->second.storagePath, m_alloc);
    }

    ARA_PER_LOG_ERROR() << "called on non existing Value";
    return Result<utils::pmr::String>::FromError(PerErrc::kExtInternal);
}

/// @details Dynamic Allocations: 0
bool
BackupInfo::hasBackupInfo(const ara::core::InstanceSpecifier& instanceSpecifier) const
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard { mutexGuard };

    bool hasKey { m_backupInfoMap.count(instanceSpecifier.ToString().data()) > 0U };
    return hasKey;
}

}  // namespace update_and_install
