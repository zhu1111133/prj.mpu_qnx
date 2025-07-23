/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "persistency_storage_info.h"

#include "config/config.h"
#include "utils/chrono_measurement.h"
#include "utils/environment.h"
#include "utils/file_system_helper.h"
#include "utils/global_constants.h"
#include "utils/persistency_elmnt_helper.h"
#include "utils/pmr.h"
#include "utils/serializer.h"
#include "utils/work_transaction.h"

#include <ara/per/per_error_domain.h>

#include <ara/core/pmr/safe_memory_resource.h>

#include <fstream>
#include <limits>

namespace persistency
{

using ara::core::Result;
using ara::per::PerErrc;

using utils::CCrcFactory;
using utils::CrcAlgo;
using utils::Environment;
using utils::FileSystemHelper;
using utils::WorkTransaction;

//**************************** INSTALLED STORAGES PATHS ****************************************

/// Full path of the storage info file:
/// /[CENTRAL_STORAGE_URI]/[APP_NAME]/storages.csv
/// where CENTRAL_STORAGE_URI is dynamic based on what it has been configured to in the manifest,
// and APP_NAME is dynamic and based on the name of the current app

// File name for the storage info file
// coverity[autosar_cpp14_m3_4_1_violation] constants grouped at top of file for easy configuration, increasing readability.
constexpr const char* INSTALLED_STORAGES_FILE_NAME { "storages.csv" };

//***********************************************************************************************

/// @brief constructor sets installedStoragesFileName
/// @details Dynamic Allocations pool[PersistencyStorageInfo]: 2 * PATH_MAX + ((PATH_MAX + PATH_MAX + VERSION_MAX) * storages)
PersistencyStorageInfo::PersistencyStorageInfo(ara::core::StringView storageDir)
{
    CHRONO_MEASUREMENT;
    mAraPerMetaDataPath = storageDir;
    installedStoragesFileName = storageDir;
    installedStoragesFileName += "/";
    installedStoragesFileName += INSTALLED_STORAGES_FILE_NAME;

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
    // loading m_storageInfoMap from file
    if (!loadListFromStorage())
    {
        ARA_PER_LOG_ERROR() << "failed to load storageInfo from file";
        m_isValid = false;
        return;
    }
}

/// @details Dynamic Allocations: 0
std::shared_ptr<PersistencyStorageInfo>&
PersistencyStorageInfo::persistencyStorageInfoHdl() noexcept
{
    // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "This is safe because the static is a function local.", true);
    static std::shared_ptr<PersistencyStorageInfo> hdl_ { nullptr };
    return hdl_;
}

/// @brief getStorageListHandle() returns PersistencyStorageInfo class pointer if successful
///                               or kPhysicalStorageFailure if failed
/// @details Dynamic Allocations: 0
ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>
PersistencyStorageInfo::getStorageListHandle()
{
    CHRONO_MEASUREMENT;
    using Resultptr = ara::core::Result<std::shared_ptr<PersistencyStorageInfo>>;

    if (!persistencyStorageInfoHdl())
    {
        persistencyStorageInfoHdl() = createShared();
    }

    if (persistencyStorageInfoHdl() != nullptr)
    {
        return Resultptr::FromValue(persistencyStorageInfoHdl());
    }
    else
    {
        ARA_PER_LOG_ERROR() << "persistencyStorageInfoHdl() is nullptr";
        return Resultptr::FromError(ara::per::PerErrc::kPhysicalStorageFailure);
    }
}

/// @brief createShared() creates installedStorageDirpath and PersistencyStorageInfo ptr
///                       and returns PersistencyStorageInfo shared_ptr
/// @details Dynamic Allocations pool[PersistencyStorageInfo]: PATH_MAX
std::shared_ptr<PersistencyStorageInfo>
PersistencyStorageInfo::createShared()
{
    CHRONO_MEASUREMENT;
    ara::core::String araPerMetaDataPath { config::Config().centralStorageUri() };
    araPerMetaDataPath += '/';
    araPerMetaDataPath += Environment::processIdentifier();

    // check araPerMetaDataPath path is dir and it exists
    if (FileSystemHelper::getFileType(araPerMetaDataPath.c_str()) != FileSystemHelper::FileType::E_IS_DIRECTORY)
    {
        // If not create one
        if (!FileSystemHelper::createRecursive(araPerMetaDataPath.c_str(), FileSystemHelper::FileType::E_IS_DIRECTORY))
        {
            ARA_PER_LOG_ERROR() << "Create directory failed!" << araPerMetaDataPath.c_str();
            return nullptr;
        }
    }

    auto storageInfoPtr { std::make_shared<PersistencyStorageInfo>(araPerMetaDataPath.c_str()) };

    if (storageInfoPtr->m_isValid)
    {
        return storageInfoPtr;
    }
    else
    {
        return nullptr;
    }
}

/// @brief setStorageInfo stores the storage(KVS/FS) Info to storageInfo map
/// @details Dynamic Allocations pool[PersistencyStorageInfo]: PATH_MAX + VERSION_MAX + VERSION_MAX + INSTANCE_SPECIFIER_MAX
void
PersistencyStorageInfo::setStorageInfo(const config::Storage& storageConfig,
                                       utils::pmr::String executableVersion,
                                       utils::pmr::String storageVersion) noexcept
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard { mutexGuard };

    // Replace the allocator to our own since we're owning these strings now
    utils::pmr::String tempExecutableVersion { executableVersion, m_alloc };
    utils::pmr::String tempStorageVersion { storageVersion, m_alloc };
    utils::pmr::String tempUri { storageConfig.mainDeploymentUri().data(), m_alloc };

    StorageInfo infoVal { tempExecutableVersion, tempStorageVersion, tempUri };

    m_storageInfoMap[storageConfig.specifier().ToString().data()] = infoVal;
}

/// @brief calculateCrc32 calculate crc for input string
/// @details Dynamic Allocations pool[PersistencyStorageInfo]: 0
ara::core::Result<uint64_t>
PersistencyStorageInfo::calculateCrc32(utils::pmr::String& data) const noexcept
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

/// @brief lineToElementPair parse the csv string and returns Vector of string
/// @details Dynamic Allocations pool[PersistencyStorageInfo]: PATH_MAX + VERSION_MAX + VERSION_MAX + INSTANCE_SPECIFIER_MAX
utils::pmr::Vector<utils::pmr::String>
PersistencyStorageInfo::lineToElementPair(utils::pmr::String line) const
{
    CHRONO_MEASUREMENT;
    utils::pmr::Vector<utils::pmr::String> vec { line.get_allocator() };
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
/// @details Dynamic Allocations pool[PersistencyStorageInfo]: PATH_MAX + VERSION_MAX + VERSION_MAX + INSTANCE_SPECIFIER_MAX
utils::pmr::String
PersistencyStorageInfo::getLineHelper(const utils::pmr::Vector<utils::pmr::String>& dataVec)
{
    CHRONO_MEASUREMENT;
    // concatenated string to contains all storage info in a single string
    utils::pmr::String lineHelper { dataVec.get_allocator() };

    lineHelper += dataVec[0U];
    lineHelper += dataVec[1U];
    lineHelper += dataVec[2U];
    lineHelper += dataVec[3U];

    return lineHelper;
}

/// @brief     getLineHelper combines the input param to form a single helper string
/// @param[in] it m_storageInfoMap iterator containing information for storage Info
/// @details Dynamic Allocations pool[PersistencyStorageInfo]: PATH_MAX + VERSION_MAX + VERSION_MAX + INSTANCE_SPECIFIER_MAX
utils::pmr::String
PersistencyStorageInfo::getLineHelper(const utils::pmr::Map<utils::pmr::String, StorageInfo>::iterator& it)
{
    CHRONO_MEASUREMENT;

    // appending all storage info in a single string
    utils::pmr::String lineHelper { "", it->first.get_allocator() };
    lineHelper += it->first;
    lineHelper += it->second.executableVersion;
    lineHelper += it->second.storageVersion;
    lineHelper += it->second.uri;

    return lineHelper;
}

/// @brief loadListfromStorage fetch the data from storage and creates storageInfo map
/// @details Dynamic Allocations pool[PersistencyStorageInfo]: (PATH_MAX + VERSION_MAX + VERSION_MAX + INSTANCE_SPECIFIER_MAX) * storages
ara::core::Result<void>
PersistencyStorageInfo::loadListFromStorage()
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard { mutexGuard };

    ara::core::Result<void> retVal { ara::core::Result<void>::FromValue() };

    std::fstream inFile { installedStoragesFileName.c_str(), std::ios::in };
    if (!inFile.is_open())
    {
        ARA_PER_LOG_DEBUG() << "failed to open" << installedStoragesFileName << "- the file will be created on next sync";
        return Result<void>::FromValue();
    }

    utils::pmr::String line { m_alloc };

    // fetch the line from file(installedStoragesFileName) to string 'line'
    while (ara::core::getline(inFile, line) && inFile.good() && retVal)
    {

        // line fetched from storage is in csv format(line containing strings separated by',')
        // separate out each string Value from line using lineToElementPair
        // get the Vector of Strings from lineToElementPair
        auto persistencyElementVec { lineToElementPair(line.c_str()) };

        // check if persistencyElementVec is not Empty and it contains all five String elements
        // why 5 ?...->  installedStoragesFileName is storing mainly five info as string
        // instanceSpecifier, executableversion, storageVersion, uriPath, crc
        if (!persistencyElementVec.empty() && (persistencyElementVec.size() == 5U))
        {
            // get the crc Value from stored crc String in file
            uint64_t storedCrc { static_cast<uint64_t>(atol(persistencyElementVec[4U].c_str())) };

            // get a concatenated String of different StorageInfo String present in persistencyElementVec
            // e.g, (instanceSpecifierExecutableVersionStorageVersionUri)
            auto infoStr { getLineHelper(persistencyElementVec) };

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
                    // construct a storageInfo struct from stored Info Strings in  persistencyElementVec
                    StorageInfo element { persistencyElementVec[1U], persistencyElementVec[2U], persistencyElementVec[3U] };

                    // update the storageInfo struct in map
                    // persistencyElementVec[0] represents first String Value
                    // containing instanceSpecifier   .... PortName/ProcessName
                    m_storageInfoMap[persistencyElementVec[0U]] = element;
                }
            }
        }
        else
        {
            ARA_PER_LOG_ERROR() << "Storage List ElementsVec is empty or returned size is not appropriate.";
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
    }
    inFile.close();
    return retVal;
}

/// @details Dynamic Allocations pool[PersistencyStorageInfo]: 5 * PATH_MAX
ara::core::Result<void>
PersistencyStorageInfo::syncListToStorage()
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

    // check installedStorage file exists
    if (FileSystemHelper::getFileType(installedStoragesFileName.c_str()) != FileSystemHelper::FileType::E_IS_FILE)
    {
        // If not create one
        if (!FileSystemHelper::createRecursive(installedStoragesFileName.c_str(), FileSystemHelper::FileType::E_IS_FILE))
        {
            ARA_PER_LOG_ERROR() << "Create installedStoragesFile failed!" << installedStoragesFileName.c_str();
            return Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    auto pos { installedStoragesFileName.rfind('/') };
    if (std::numeric_limits<uint64_t>::max() == pos)
    {
        ARA_PER_LOG_ERROR() << "installedStoragesFileName substr overflow";
        return Result<void>::FromError(PerErrc::kExtArithmeticOverflow);
    }
    WorkTransaction transaction { installedStoragesFileName.substr(0U, pos), installedStoragesFileName.substr(pos + 1U) };

    if (!transaction.Start())
    {
        ARA_PER_LOG_ERROR() << "WorkTransaction::Start failed";
        return ara::core::Result<void>::FromError(PerErrc::kExtInternal);
    }

    std::ofstream outFile { installedStoragesFileName.c_str() };

    if (!outFile.is_open())
    {
        ARA_PER_LOG_ERROR() << "is_open failed for Installedstorage_List file";
        return Result<void>::FromError(PerErrc::kExtInternal);
    }
    outFile.clear();
    // iterate through all the m_storageInfoMap elements
    for (auto it { m_storageInfoMap.begin() }; (it != m_storageInfoMap.end()) && (outFile.good()) && (retVal); ++it)
    {
        // get concated string formed from m_storageInfoMap element
        // getLineHelper will be concatenating data(instanceSpecifier , executableVersion, storageVersion, uriPath)
        // into single string as instanceSpecifierExecutableVersionStorageVersionVersionUriPath

        utils::pmr::String infoStr { getLineHelper(it) };

        // calculate crc of concated info string
        auto crcResult { calculateCrc32(infoStr) };  // calculate crc for Storage Info string

        if (crcResult)
        {
            // push the storage info and crc into the file
            outFile << it->first << mSeparator  // ',' used to store storageInfo in csv format
                    << it->second.executableVersion << mSeparator << it->second.storageVersion << mSeparator
                    << it->second.uri << mSeparator << crcResult.Value() << std::endl;
        }
        else
        {
            ARA_PER_LOG_ERROR() << "Writing InstalledStorage_List failed: calculateCrc32 failed";
            // outFile.close();
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
    }

    if (retVal)
    {
        static_cast<void>(outFile.flush());
        if (outFile.fail())
        {
            ARA_PER_LOG_ERROR() << "something went wrong when trying to write to Installedstorage_List file";
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
    }
    outFile.close();
    if (retVal)
    {
        if (!transaction.Commit())
        {
            ARA_PER_LOG_ERROR() << "WorkTransaction::Commit failed";
            retVal = ara::core::Result<void>::FromError(PerErrc::kExtInternal);
        }
    }
    else
    {
        if (!transaction.Rollback())
        {
            ARA_PER_LOG_ERROR() << "WorkTransaction::Rollback failed";
        }
    }
    return retVal;
}

/// @details Dynamic Allocations pool[PersistencyStorageInfo]: 0
ara::core::Result<void>
PersistencyStorageInfo::clear()
{
    CHRONO_MEASUREMENT;
    m_storageInfoMap.clear();
    return Result<void>::FromValue();
}

/// @details Dynamic Allocations pool[PersistencyStorageInfo]: (INSTANCE_SPECIFIER_MAX) * storages
ara::core::Result<utils::pmr::Vector<utils::pmr::String>>
PersistencyStorageInfo::getAllListKeys() const
{
    CHRONO_MEASUREMENT;

    utils::pmr::Vector<utils::pmr::String> keys { m_alloc };
    keys.reserve(m_storageInfoMap.size());

    static_cast<void>(std::transform(m_storageInfoMap.cbegin(),
                                     m_storageInfoMap.cend(),
                                     std::back_inserter(keys),
                                     [](std::pair<utils::pmr::String, StorageInfo>&& x) {
                                         return std::get<0>(x);
                                     }));
    return Result<utils::pmr::Vector<utils::pmr::String>>::FromValue(std::move(keys));
}

/// @details Dynamic Allocations pool[PersistencyStorageInfo]: 0
ara::core::Result<void>
PersistencyStorageInfo::remove(const ara::core::InstanceSpecifier& instanceSpecifier)
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard { mutexGuard };
    auto it { m_storageInfoMap.find(instanceSpecifier.ToString().data()) };
    if (it == m_storageInfoMap.end())
    {
        return Result<void>::FromValue();
    }
    static_cast<void>(m_storageInfoMap.erase(it));
    return Result<void>::FromValue();
}

/// @details Dynamic Allocations pool[PersistencyStorageInfo]: VERSION_MAX
ara::core::Result<utils::pmr::String>
PersistencyStorageInfo::getExecVersion(const ara::core::InstanceSpecifier& instanceSpecifier) const
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard { mutexGuard };

    auto position { m_storageInfoMap.find(instanceSpecifier.ToString().data()) };
    if (position != m_storageInfoMap.end())
    {
        return Result<utils::pmr::String>::FromValue(position->second.executableVersion, m_alloc);
    }
    ARA_PER_LOG_ERROR() << "getExecVersion called on non exisisting Value";
    return Result<utils::pmr::String>::FromError(PerErrc::kExtInternal);
}

/// @details Dynamic Allocations pool[PersistencyStorageInfo]: VERSION_MAX
ara::core::Result<utils::pmr::String>
PersistencyStorageInfo::getStorageVersion(const ara::core::InstanceSpecifier& instanceSpecifier) const
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard { mutexGuard };

    auto position { m_storageInfoMap.find(instanceSpecifier.ToString().data()) };

    if (position != m_storageInfoMap.end())
    {
        return Result<utils::pmr::String>::FromValue(position->second.storageVersion, m_alloc);
    }
    ARA_PER_LOG_ERROR() << "getStorageVersion called on non exisisting Value";
    return Result<utils::pmr::String>::FromError(PerErrc::kExtInternal);
}

/// @details Dynamic Allocations pool[PersistencyStorageInfo]: PATH_MAX
ara::core::Result<utils::pmr::String>
PersistencyStorageInfo::getUri(const ara::core::InstanceSpecifier& instanceSpecifier) const
{
    CHRONO_MEASUREMENT;
    auto position { m_storageInfoMap.find(instanceSpecifier.ToString().data()) };

    if (position != m_storageInfoMap.end())
    {
        return Result<utils::pmr::String>::FromValue(position->second.uri, m_alloc);
    }
    else
    {
        ARA_PER_LOG_ERROR() << "getUri called on non exisisting Value";
        return Result<utils::pmr::String>::FromError(PerErrc::kExtInternal);
    }
}

/// @details Dynamic Allocations pool[PersistencyStorageInfo]: 0
ara::core::Result<bool>
PersistencyStorageInfo::hasStorageInfo(const ara::core::InstanceSpecifier& instanceSpecifier) const
{
    CHRONO_MEASUREMENT;
    std::lock_guard<std::mutex> guard { mutexGuard };

    bool hasKey { m_storageInfoMap.count(instanceSpecifier.ToString().data()) > 0U };
    return Result<bool>::FromValue(hasKey);
}

}  // namespace persistency
