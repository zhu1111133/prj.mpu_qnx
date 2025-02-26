/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "backup_file_info.h"

#include "config/config.h"
#include "utils/chrono_measurement.h"
#include "utils/execution_client.h"
#include "utils/file_system_helper.h"
#include "utils/persistency_elmnt_helper.h"
#include "utils/serializer.h"
#include "utils/work_transaction.h"

#include <ara/per/per_error_domain.h>

#include <fstream>

namespace update_and_install
{

using ara::core::Result;
using ara::core::String;
using ara::per::PerErrc;

using utils::CCrcFactory;
using utils::CrcAlgo;
using utils::FileSystemHelper;
using utils::Log;
using utils::make_ExecutionClientExt;
using utils::PerElementHelper;
using utils::WorkTransaction;

// File name for the backupi info file
constexpr const char* INSTALLED_STORAGES_FILE_NAME = "backups.csv";

///\brief BackupInfo constructor
BackupInfo::BackupInfo()
{
    CHRONO_MEASUREMENT;

    auto execClientExt = make_ExecutionClientExt();
    ara::core::StringView processIdentifier = execClientExt->GetProcessIdentifier();

    m_backupInfoStoragePath = config::Config().centralStorageUri();
    m_backupInfoStoragePath += processIdentifier;
    m_backupInfoStoragePath += PerElementHelper::fileSep;
    m_backupInfoStoragePath += INSTALLED_STORAGES_FILE_NAME;

    // creating crc for backup data
    auto lCrcFactory = std::make_shared<CCrcFactory>();
    auto crc32 = lCrcFactory->create(32U, CrcAlgo::CRC_ETHERNET);
    if (crc32)
    {
        mInfoCrc = crc32.Value();
    }
    else
    {
        Log.LogError() << "BackupInfo::" << __func__ << "crc32 object creation failed: " << crc32.Error().Message();
        m_isValid = false;
        return;
    }

    // loading m_backupInfoMap from file
    if (!loadBackupInfoMap())
    {
        Log.LogError() << "BackupInfo::" << __func__ << "loadBackupInfoMap failed in constructor ";
        m_isValid = false;
    }
}

///\brief BackupInfo static pointer
std::shared_ptr<BackupInfo> BackupInfo::backupInfoHdl = nullptr;

///\brief getBackupHandle() returns BackupInfo class pointer if successful
///                              or kPhysicalStorageFailure if failed
ara::core::Result<std::shared_ptr<BackupInfo>>
BackupInfo::getBackupHandle()
{
    CHRONO_MEASUREMENT;
    using Resultptr = ara::core::Result<std::shared_ptr<BackupInfo>>;

    if (!backupInfoHdl)
    {
        backupInfoHdl = createShared();
    }
    if (backupInfoHdl != nullptr)
    {
        return Resultptr::FromValue(backupInfoHdl);
    }
    else
    {
        Log.LogError() << "BackupInfo::" << __func__ << "backupInfoHdl is nullptr";
        return Resultptr::FromError(PerErrc::kExtInternal);
    }
}

///\brief createShared create a shared ptr of BackupInfo
std::shared_ptr<BackupInfo>
BackupInfo::createShared()
{
    CHRONO_MEASUREMENT;

    auto getBackupPtr = std::make_shared<BackupInfo>();

    if (getBackupPtr->m_isValid)
    {
        return getBackupPtr;
    }
    else
    {
        return nullptr;
    }
}

///\brief addBackupInfo, adds the info to m_backupInfoMap
void
BackupInfo::addBackupInfo(const ara::core::InstanceSpecifier& instanceSpecifier,
                          ara::core::String& storagePath,
                          ara::core::String& storedSWCVersion) noexcept
{
    CHRONO_MEASUREMENT;

    // create backupInfo data
    BackupInfoData infoVal { .softwareClusterVersion = storedSWCVersion, .storagePath = storagePath };

    // store the info in map
    m_backupInfoMap[instanceSpecifier.ToString().data()] = infoVal;

    return;
}

///\brief calculateCrc32 calulate crc for input string
///                                returns calculated crc
ara::core::Result<uint64_t>
BackupInfo::calculateCrc32(ara::core::String& data) const noexcept
{
    CHRONO_MEASUREMENT;
    if (mInfoCrc != nullptr)
    {
        return mInfoCrc->calc(data, 0U, true);
    }
    else
    {
        Log.LogError() << "BackupInfo::calculateCrc32 mInfoCrc is nullptr";
        return ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal);
    }
}

///\brief lineToElementPair parse the csv string and returns Vector of string
ara::core::Vector<ara::core::String>
BackupInfo::lineToElementPair(ara::core::String line) const
{
    CHRONO_MEASUREMENT;
    ara::core::Vector<ara::core::String> vec;
    while (!line.empty())
    {
        auto pos = line.find(mSeparator);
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

///\brief getLineHelper combines the input param to form a single helper string
/// \param[in] dataVec Vector of String containing Storage info string
ara::core::String
BackupInfo::getLineHelper(const ara::core::Vector<ara::core::String>& dataVec)
{
    CHRONO_MEASUREMENT;
    ara::core::String lineHelper;  // concated string to contains all storage info in a single string
    lineHelper += dataVec[0U];
    lineHelper += dataVec[1U];
    lineHelper += dataVec[2U];
    return lineHelper;
}

///\brief getLineHelper combines the input param to form a single helper string
/// \param[in] it m_backupInfoMap iterator containing information for storage Info
ara::core::String
BackupInfo::getLineHelper(const ara::core::Map<ara::core::String, BackupInfoData>::iterator& it)
{
    CHRONO_MEASUREMENT;

    // appending all storage info in a single string
    ara::core::String lineHelper = "";  // helper string to calulate crc for storage Info to be stored
    lineHelper += it->first;
    lineHelper += it->second.softwareClusterVersion;
    lineHelper += it->second.storagePath;

    return lineHelper;
}

///\brief loadListfromStorage loadBackupInfoMap the data from storage and creates backupInfo map
ara::core::Result<void>
BackupInfo::loadBackupInfoMap()
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard(mutexGuard);

    ara::core::Result<void> retVal = ara::core::Result<void>::FromValue();

    std::fstream inFile(m_backupInfoStoragePath.c_str());
    if (!inFile.is_open())
    {
        Log.LogDebug() << "BackupInfo::" << __func__ << "is_open failed for backupInfo file";
        return Result<void>::FromValue();
    }
    std::string line = "";

    // loadBackupInfoMap the line from file(m_backupInfoStoragePath) to string 'line'
    while (getline(inFile, line) && inFile.good() && retVal)
    {

        // line fetched from storage is in csv format(line containing strings separated by',')
        // lineToElementPair seprate out each string Value from line using and store them in a vector

        auto backupInfoStringVec = lineToElementPair(line.c_str());

        // check if backupInfoStringVec contains all five String elements
        // why 5 ?...->  m_backupInfoStoragePath is storing mainly five info as string
        // instanceSpecifier,SoftwareClusterVersion,storagePath,crc
        if (!backupInfoStringVec.empty() && (backupInfoStringVec.size() == 4U))
        {
            // get the crc Value from stored crc String in file
            auto storedCrc = static_cast<uint32_t>(atol(backupInfoStringVec[3U].c_str()));

            // get a concated String of different backupInfo strings present in backupInfoStringVec
            // e.g, (instanceSpecifierSoftwareClusterVersionstoragePathcrc)
            auto infoStr = getLineHelper(backupInfoStringVec);

            // calculate crc on concated infoString
            auto crcResult = calculateCrc32(infoStr);

            if (!crcResult)
            {
                Log.LogError() << "CalculateCrc32 failed for data: " << infoStr;
                retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
            }
            else
            {
                auto calcCrc = static_cast<uint32_t>(crcResult.Value());

                // Compare the crc Value obtained from stored crc string
                // and crc calculated on concated stored String data
                if (storedCrc != calcCrc)
                {
                    Log.LogError() << "crc mismatch: crc from storage = " << storedCrc
                                   << ", crc calculated for string = " << calcCrc;
                    retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
                }
                else
                {
                    // if crc Values are equal
                    // construct a backupInfo struct from stored Info Strings in backupInfoStringVec
                    BackupInfoData element = { .softwareClusterVersion = backupInfoStringVec[1U],
                                               .storagePath = backupInfoStringVec[2U] };

                    // update the backupInfo struct in map
                    // backupInfoStringVec[0] represents first String Value
                    // containing instanceSpecifier .... PortName/ProcessName
                    m_backupInfoMap[backupInfoStringVec[0U]] = element;
                }
            }
        }
        else
        {
            Log.LogError() << "BackupInfo::" << __func__ << "m_backupInfoStoragePath is empty or returned size is not"
                           << "appropriate.";
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    return retVal;
}

ara::core::Result<void>
BackupInfo::sync()
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard(mutexGuard);

    ara::core::Result<void> retVal = ara::core::Result<void>::FromValue();

    // check if backups.csv file exists
    if (FileSystemHelper::getFileType(m_backupInfoStoragePath.c_str()) != FileSystemHelper::FileType::E_IS_FILE)
    {
        // If not create one
        if (!FileSystemHelper::createRecursive(m_backupInfoStoragePath.c_str(), FileSystemHelper::FileType::E_IS_FILE))
        {
            Log.LogError() << "BackupInfo::" << __func__ << "Create m_backupInfoStoragePath failed!"
                           << m_backupInfoStoragePath.c_str();
            return Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    auto pos = m_backupInfoStoragePath.rfind('/');
    WorkTransaction transaction(m_backupInfoStoragePath.substr(0, pos), m_backupInfoStoragePath.substr(pos + 1));

    if (!transaction.Start())
    {
        Log.LogError() << "BackupInfo::" << __func__ << "WorkTransaction::Start failed ";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }

    std::ofstream outFile(m_backupInfoStoragePath.c_str());

    if (!outFile.is_open())
    {
        Log.LogError() << "BackupInfo::" << __func__ << "is_open failed for m_backupInfoStoragePath file";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
    outFile.clear();
    // iterate through all the m_backupInfoMap elements
    for (auto it = m_backupInfoMap.begin(); (it != m_backupInfoMap.end()) && (outFile.good()) && (retVal); ++it)
    {
        // get concated string formed from m_backupInfoMap element
        // getLineHelper will be concating data(instanceSpecifier,SoftwareClusterVersion,storagePath)
        //  into single string as instanceSpecifierSoftwareClusterVersionstoragePath
        auto infoStr = getLineHelper(it);

        // calculate crc of concated info string
        auto crcResult = calculateCrc32(infoStr);  // calculate crc for Storage Info string

        if (crcResult)
        {
            // push the storage info and crc into the file
            outFile << it->first << mSeparator  // ',' used to store backupInfo in csv format
                    << it->second.softwareClusterVersion << mSeparator << it->second.storagePath << mSeparator
                    << static_cast<uint32_t>(crcResult.Value()) << std::endl;
        }
        else
        {
            Log.LogError() << "BackupInfo::" << __func__ << "Writing backupInfoFile failed: calculateCrc32 failed";
            // outFile.close();
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    if (retVal)
    {
        static_cast<void>(outFile.flush());
        if (outFile.fail())
        {
            Log.LogError() << "BackupInfo::" << __func__
                           << "something went wrong when trying to write to backupInfo file";
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    if (retVal)
    {
        if (!transaction.Commit())
        {
            Log.LogError() << "BackupInfo::" << __func__ << "WorkTransaction::Commit failed";
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    return retVal;
}

void
BackupInfo::clear()
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard(mutexGuard);

    m_backupInfoMap.clear();
    return;
}

ara::core::Result<ara::core::Vector<ara::core::String>>
BackupInfo::getAllKeys() const
{
    CHRONO_MEASUREMENT;

    ara::core::Vector<ara::core::String> keys;
    keys.reserve(m_backupInfoMap.size());

    static_cast<void>(std::transform(m_backupInfoMap.cbegin(),
                                     m_backupInfoMap.cend(),
                                     std::back_inserter(keys),
                                     [](std::pair<ara::core::String, BackupInfoData>&& x) {
                                         return std::get<0>(x);
                                     }));
    return Result<ara::core::Vector<ara::core::String>>::FromValue(std::move(keys));
}

void
BackupInfo::removeBackupInfo(const ara::core::InstanceSpecifier& instanceSpecifier)
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard(mutexGuard);

    auto it = m_backupInfoMap.find(instanceSpecifier.ToString().data());
    if (it != m_backupInfoMap.end())
    {
        static_cast<void>(m_backupInfoMap.erase(it));
    }
}

ara::core::Result<ara::core::String>
BackupInfo::getSwcVersion(const ara::core::InstanceSpecifier& instanceSpecifier) const
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard(mutexGuard);

    auto position = m_backupInfoMap.find(instanceSpecifier.ToString().data());
    if (position != m_backupInfoMap.end())
    {
        return Result<ara::core::String>::FromValue(position->second.softwareClusterVersion);
    }

    Log.LogError() << "BackupInfo::" << __func__ << "called on non existing Value";
    return Result<ara::core::String>::FromError(PerErrc::kExtInternal);
}

ara::core::Result<ara::core::String>
BackupInfo::getStoragePath(const ara::core::InstanceSpecifier& instanceSpecifier) const
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard(mutexGuard);

    auto position = m_backupInfoMap.find(instanceSpecifier.ToString().data());
    if (position != m_backupInfoMap.end())
    {
        // Get the user data path for the given storage
        return Result<String>::FromValue(position->second.storagePath);
    }

    Log.LogError() << "BackupInfo::" << __func__ << "called on non existing Value";
    return Result<String>::FromError(PerErrc::kExtInternal);
}

bool
BackupInfo::hasBackupInfo(const ara::core::InstanceSpecifier& instanceSpecifier) const
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard(mutexGuard);

    auto hasKey = m_backupInfoMap.count(instanceSpecifier.ToString().data()) > 0U;
    return hasKey;
}

}  // namespace update_and_install
