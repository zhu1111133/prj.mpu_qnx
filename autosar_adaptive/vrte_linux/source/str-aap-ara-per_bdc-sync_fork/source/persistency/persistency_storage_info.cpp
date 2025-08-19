/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "persistency_storage_info.h"

#include "config/config.h"
#include "utils/chrono_measurement.h"
#include "utils/execution_client.h"
#include "utils/file_system_helper.h"
#include "utils/persistency_elmnt_helper.h"
#include "utils/serializer.h"
#include "utils/work_transaction.h"

#include <ara/per/per_error_domain.h>

#include <fstream>

namespace persistency
{

using ara::core::Result;
using ara::per::PerErrc;

using utils::CCrcFactory;
using utils::CrcAlgo;
using utils::FileSystemHelper;
using utils::Log;
using utils::make_ExecutionClientExt;
using utils::WorkTransaction;

//**************************** INSTALLED STORAGES PATHS ****************************************

/// Full path of the storage info file:
/// /opt/vrte/str-aap-ara-per/var/[APP_NAME]/storages.csv
/// where APP_NAME is dynamic and based on the name of the current app

// File name for the storage info file
constexpr const char* INSTALLED_STORAGES_FILE_NAME = "storages.csv";

//***********************************************************************************************

///\brief constructor sets installedStoragesFileName
PersistencyStorageInfo::PersistencyStorageInfo(ara::core::StringView storageDir)
{
    CHRONO_MEASUREMENT;
    mAraPerMetaDataPath = storageDir;
    installedStoragesFileName = storageDir;
    installedStoragesFileName += "/";
    installedStoragesFileName += INSTALLED_STORAGES_FILE_NAME;

    auto lCrcFactory = std::make_shared<CCrcFactory>();
    auto crc32 = lCrcFactory->create(32U, CrcAlgo::CRC_ETHERNET);
    if (crc32)
    {
        mInfoCrc = crc32.Value();
    }
    else
    {
        Log.LogError() << "PersistencyStorageInfo::" << __func__
                       << "crc32 object creation failed: " << crc32.Error().Message();
        m_isValid = false;
        return;
    }
    // loading m_storageInfoMap from file
    if (!loadListFromStorage())
    {
        Log.LogError() << "PersistencyStorageInfo::" << __func__ << "failed to load storageInfo from file";
        m_isValid = false;
        return;
    }
}

std::shared_ptr<PersistencyStorageInfo> PersistencyStorageInfo::persistencyStorageInfoHdl = nullptr;

///\brief getStorageListHandle() returns PersistencyStorageInfo class pointer if successfull
///                              or kPhysicalStorageFailure if failed
ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>
PersistencyStorageInfo::getStorageListHandle()
{
    CHRONO_MEASUREMENT;
    using Resultptr = ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>;

    if (!persistencyStorageInfoHdl)
    {
        persistencyStorageInfoHdl = createShared();
    }

    if (persistencyStorageInfoHdl != nullptr)
    {
        return Resultptr::FromValue(persistencyStorageInfoHdl);
    }
    else
    {
        Log.LogError() << "PersistencyStorageInfo::" << __func__ << "persistencyStorageInfoHdl is nullptr";
        return Resultptr::FromError(ara::per::PerErrc::kPhysicalStorageFailure);
    }
}

///\brief createShared() creates installedStorageDirpath and PersistencyStorageInfo ptr
///                      and returns PersistencyStorageInfo shared_ptr
std::shared_ptr<PersistencyStorageInfo>
PersistencyStorageInfo::createShared()
{
    CHRONO_MEASUREMENT;
    auto execClientExt = make_ExecutionClientExt();

    ara::core::String araPerMetaDataPath { config::Config().centralStorageUri() };
    araPerMetaDataPath += '/';
    araPerMetaDataPath += execClientExt->GetProcessIdentifier();

    // check araPerMetaDataPath path is dir and it exists
    if (FileSystemHelper::getFileType(araPerMetaDataPath.c_str()) != FileSystemHelper::FileType::E_IS_DIRECTORY)
    {
        // If not create one
        if (!FileSystemHelper::createRecursive(araPerMetaDataPath.c_str(), FileSystemHelper::FileType::E_IS_DIRECTORY))
        {
            Log.LogError() << "PersistencyStorageInfo::" << __func__ << "Create directory failed!"
                           << araPerMetaDataPath.c_str();
            return nullptr;
        }
    }

    auto storageInfoPtr = std::make_shared<PersistencyStorageInfo>(araPerMetaDataPath.c_str());

    if (storageInfoPtr->m_isValid)
    {
        return storageInfoPtr;
    }
    else
    {
        return nullptr;
    }
}

///\brief setStorageInfo stores the storage(KVS/FS) Info to storageInfo map
void
PersistencyStorageInfo::setStorageInfo(const config::Storage& storageConfig,
                                       ara::core::String executableVersion,
                                       ara::core::String softwareClusterVersion) noexcept
{
    CHRONO_MEASUREMENT;

    StorageInfo infoVal { .executableVersion = executableVersion,
                          .softwareClusterVersion = softwareClusterVersion,
                          .uri = storageConfig.mainDeploymentUri().data() };

    m_storageInfoMap[storageConfig.specifier().ToString().data()] = infoVal;
}

///\brief calculateCrc32 calulate crc for input string
///                                returns calculated crc
ara::core::Result<uint64_t>
PersistencyStorageInfo::calculateCrc32(ara::core::String& data) const noexcept
{
    CHRONO_MEASUREMENT;
    if (mInfoCrc != nullptr)
    {
        return mInfoCrc->calc(data, 0U, true);
    }
    else
    {
        Log.LogError() << "PersistencyStorageInfo::" << __func__ << "mInfoCrc is nullptr";
        return ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal);
    }
}

///\brief lineToElementPair parse the csv string and returns Vector of string
ara::core::Vector<ara::core::String>
PersistencyStorageInfo::lineToElementPair(ara::core::String line) const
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
PersistencyStorageInfo::getLineHelper(const ara::core::Vector<ara::core::String>& dataVec)
{
    CHRONO_MEASUREMENT;
    ara::core::String lineHelper;  // concated string to contains all storage info in a single string

    lineHelper += dataVec[0U];
    lineHelper += dataVec[1U];
    lineHelper += dataVec[2U];
    lineHelper += dataVec[3U];

    return lineHelper;
}

///\brief getLineHelper combines the input param to form a single helper string
/// \param[in] it m_storageInfoMap iterator containing information for storage Info
ara::core::String
PersistencyStorageInfo::getLineHelper(const ara::core::Map<ara::core::String, StorageInfo>::iterator& it)
{
    CHRONO_MEASUREMENT;

    // appending all storage info in a single string
    ara::core::String lineHelper = "";  // helper string to calulate crc for storage Info to be stored
    lineHelper += it->first;
    lineHelper += it->second.executableVersion;
    lineHelper += it->second.softwareClusterVersion;
    lineHelper += it->second.uri;

    return lineHelper;
}

///\brief loadListfromStorage fetch the data from storage and creates storageInfo map
ara::core::Result<void>
PersistencyStorageInfo::loadListFromStorage()
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard(mutexGuard);

    ara::core::Result<void> retVal = ara::core::Result<void>::FromValue();

    std::fstream inFile(installedStoragesFileName.c_str());
    if (!inFile.is_open())
    {
        Log.LogDebug() << "PersistencyStorageInfo::" << __func__ << "is_open failed for" << installedStoragesFileName;
        return Result<void>::FromValue();
    }
    std::string line = "";

    // fetch the line from file(installedStoragesFileName) to string 'line'
    while (getline(inFile, line) && inFile.good() && retVal)
    {

        // line fetched from storage is in csv format(line containing strings separated by',')
        // seprate out each string Value from line using lineToElementPair
        // get the Vector of Strings from lineToElementPair
        auto persistencyElementVec = lineToElementPair(line.c_str());

        // check if persistencyElementVec is not Empty and it contains all five String elements
        // why 5 ?...->  installedStoragesFileName is storing mainly five info as string
        // instanceSpecifier, Executableversion, SoftwareClusterVersion, uriPath, crc
        if (!persistencyElementVec.empty() && (persistencyElementVec.size() == 5U))
        {
            // get the crc Value from stored crc String in file
            auto storedCrc = static_cast<uint32_t>(atol(persistencyElementVec[4U].c_str()));

            // get a concated String of different StorageInfo String present in persistencyElementVec
            // e.g, (instanceSpecifierexecutableVersionNosoftwareClusterVersionNouri)
            auto infoStr = getLineHelper(persistencyElementVec);

            // calculate crc on concated infoString
            auto crcResult = calculateCrc32(infoStr);

            if (!crcResult)
            {
                Log.LogError() << "PersistencyStorageInfo::" << __func__ << "CalculateCrc32 failed for data: " << infoStr;
                retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
            }
            else
            {
                auto calcCrc = static_cast<uint32_t>(crcResult.Value());

                // Compare the crc Value obtained from stored crc string
                // and crc calculated on concated stored String data
                if (storedCrc != calcCrc)
                {
                    Log.LogError() << "PersistencyStorageInfo::" << __func__
                                   << "crc mismatch: crc from storage = " << storedCrc
                                   << ", crc calculated for string = " << calcCrc;
                    retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
                }
                else
                {
                    // if crc Values are equal
                    // construct a storageInfo struct from stored Info Strings in  persistencyElementVec
                    StorageInfo element = { .executableVersion = persistencyElementVec[1U],
                                            .softwareClusterVersion = persistencyElementVec[2U],
                                            .uri = persistencyElementVec[3U] };

                    // update the storageInfo struct in map
                    // persistencyElementVec[0] represents first String Value
                    // containing instanceSpecifier   .... PortName/ProcessName
                    m_storageInfoMap[persistencyElementVec[0U]] = element;
                }
            }
        }
        else
        {
            Log.LogError() << "PersistencyStorageInfo::" << __func__
                           << "Storage List ElementsVec is empty or returned size is not appropriate.";
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
    }
    inFile.close();
    return retVal;
}

ara::core::Result<void>
PersistencyStorageInfo::syncListToStorage()
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard(mutexGuard);

    ara::core::Result<void> retVal = ara::core::Result<void>::FromValue();

    // check installedStorage file exists
    if (FileSystemHelper::getFileType(installedStoragesFileName.c_str()) != FileSystemHelper::FileType::E_IS_FILE)
    {
        // If not create one
        if (!FileSystemHelper::createRecursive(installedStoragesFileName.c_str(), FileSystemHelper::FileType::E_IS_FILE))
        {
            Log.LogError() << "PersistencyStorageInfo::" << __func__ << "Create installedStoragesFile failed!"
                           << installedStoragesFileName.c_str();
            return Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    auto pos = installedStoragesFileName.rfind('/');
    WorkTransaction transaction(installedStoragesFileName.substr(0, pos), installedStoragesFileName.substr(pos + 1));

    if (!transaction.Start())
    {
        Log.LogError() << "PersistencyStorageInfo::" << __func__ << "WorkTransaction::Start failed";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }

    std::ofstream outFile(installedStoragesFileName.c_str());

    if (!outFile.is_open())
    {
        Log.LogError() << "PersistencyStorageInfo::" << __func__ << "is_open failed for Installedstorage_List file";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
    outFile.clear();
    // iterate through all the m_storageInfoMap elements
    for (auto it = m_storageInfoMap.begin(); (it != m_storageInfoMap.end()) && (outFile.good()) && (retVal); ++it)
    {
        // get concated string formed from m_storageInfoMap element
        // getLineHelper will be concating data(nstanceSpecifier , ExecutableVersion, SoftwareClusterVersion,
        // uriPath)
        //  into single string as instanceSpecifierExecutableVersionSoftwareClusterVersionuriPath
        auto infoStr = getLineHelper(it);

        // calculate crc of concated info string
        auto crcResult = calculateCrc32(infoStr);  // calculate crc for Storage Info string

        if (crcResult)
        {
            // push the storage info and crc into the file
            outFile << it->first << mSeparator  // ',' used to store storageInfo in csv format
                    << it->second.executableVersion << mSeparator << it->second.softwareClusterVersion << mSeparator
                    << it->second.uri << mSeparator << static_cast<uint32_t>(crcResult.Value()) << std::endl;
        }
        else
        {
            Log.LogError() << "PersistencyStorageInfo::" << __func__
                           << "Writing InstalledStorage_List failed: calculateCrc32 failed";
            // outFile.close();
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    if (retVal)
    {
        static_cast<void>(outFile.flush());
        if (outFile.fail())
        {
            Log.LogError() << "PersistencyStorageInfo::" << __func__
                           << "something went wrong when trying to write to Installedstorage_List file";
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
    }
    outFile.close();
    if (retVal)
    {
        if (!transaction.Commit())
        {
            Log.LogError() << "PersistencyStorageInfo::" << __func__ << "WorkTransaction::Commit failed";
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
    }
    else
    {
        if (!transaction.Rollback())
        {
            Log.LogError() << "PersistencyStorageInfo::" << __func__ << "WorkTransaction::Rollback failed";
        }
    }
    return retVal;
}

ara::core::Result<void>
PersistencyStorageInfo::clear()
{
    CHRONO_MEASUREMENT;
    m_storageInfoMap.clear();
    return Result<void>::FromValue();
}

ara::core::Result<ara::core::Vector<ara::core::String>>
PersistencyStorageInfo::getAllListKeys() const
{
    CHRONO_MEASUREMENT;

    ara::core::Vector<ara::core::String> keys;
    keys.reserve(m_storageInfoMap.size());

    static_cast<void>(std::transform(m_storageInfoMap.cbegin(),
                                     m_storageInfoMap.cend(),
                                     std::back_inserter(keys),
                                     [](std::pair<ara::core::String, StorageInfo>&& x) {
                                         return std::get<0>(x);
                                     }));
    return Result<ara::core::Vector<ara::core::String>>::FromValue(std::move(keys));
}

ara::core::Result<void>
PersistencyStorageInfo::remove(const ara::core::InstanceSpecifier& instanceSpecifier)
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard(mutexGuard);

    auto it = m_storageInfoMap.find(instanceSpecifier.ToString().data());
    if (it == m_storageInfoMap.end())
    {
        return Result<void>::FromValue();
    }
    static_cast<void>(m_storageInfoMap.erase(it));
    return Result<void>::FromValue();
}

ara::core::Result<ara::core::String>
PersistencyStorageInfo::getExecVersion(const ara::core::InstanceSpecifier& instanceSpecifier) const
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard(mutexGuard);

    auto position = m_storageInfoMap.find(instanceSpecifier.ToString().data());
    if (position != m_storageInfoMap.end())
    {
        return Result<ara::core::String>::FromValue(position->second.executableVersion);
    }
    Log.LogError() << "PersistencyStorageInfo::" << __func__ << "getExecVersion called on non exisisting Value";
    return Result<ara::core::String>::FromError(PerErrc::kExtInternal);
}

ara::core::Result<ara::core::String>
PersistencyStorageInfo::getSwcVersion(const ara::core::InstanceSpecifier& instanceSpecifier) const
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard(mutexGuard);

    auto position = m_storageInfoMap.find(instanceSpecifier.ToString().data());

    if (position != m_storageInfoMap.end())
    {
        return Result<ara::core::String>::FromValue(position->second.softwareClusterVersion);
    }
    Log.LogError() << "PersistencyStorageInfo::" << __func__ << "getSwcVersion called on non exisisting Value";
    return Result<ara::core::String>::FromError(PerErrc::kExtInternal);
}

ara::core::Result<ara::core::String>
PersistencyStorageInfo::getUri(const ara::core::InstanceSpecifier& instanceSpecifier) const
{
    CHRONO_MEASUREMENT;
    auto position = m_storageInfoMap.find(instanceSpecifier.ToString().data());

    if (position != m_storageInfoMap.end())
    {
        return Result<ara::core::String>::FromValue(position->second.uri);
    }
    else
    {
        Log.LogError() << "PersistencyStorageInfo::" << __func__ << "getUri called on non exisisting Value";
        return Result<ara::core::String>::FromError(PerErrc::kExtInternal);
    }
}

ara::core::Result<bool>
PersistencyStorageInfo::hasStorageInfo(const ara::core::InstanceSpecifier& instanceSpecifier) const
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard(mutexGuard);

    auto hasKey = m_storageInfoMap.count(instanceSpecifier.ToString().data()) > 0U;
    return Result<bool>::FromValue(hasKey);
}

}  // namespace persistency
