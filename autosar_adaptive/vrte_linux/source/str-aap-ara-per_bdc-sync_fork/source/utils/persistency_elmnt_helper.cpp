/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "chrono_measurement.h"
#include "execution_client.h"
#include "file_system_helper.h"
#include "logging.h"
#include "persistency_elmnt_helper.h"

#include "persistency/persistency_container.h"
#include "persistency/persistency_storage_info.h"
#include "update_and_install/backup_file_info.h"

#include <ara/core/string.h>
#include <ara/core/string_view.h>
#include <ara/core/vector.h>

namespace utils
{

using utils::FileSystemHelper;

using ara::core::Result;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;

using ara::per::PerErrc;

using persistency::PersistencyStorageInfo;
using utils::make_ExecutionClientExt;

ara::core::Map<ara::core::StringView, bool> PerElementHelper::m_integrityCheckOverrideMap;

/*******************************************************
 *
 *      private methods
 *
 ******************************************************/
void
PerElementHelper::computeInternalFiles(const ara::core::String perElementPath,
                                       const unsigned int cfgN,
                                       const bool cfgCrc,
                                       ara::core::Vector<ara::core::String>& perElementInternals)
{
    CHRONO_MEASUREMENT;
    // compute N files path if configured
    for (unsigned int i = 1U; i <= cfgN; ++i)
    {
        perElementInternals.push_back(computePerMetaFilePath(perElementPath, std::to_string(i)));
    }

    // compute crc file path if configured
    if (cfgCrc == true)
    {
        perElementInternals.push_back(computePerMetaFilePath(perElementPath, PerElementHelper::crcFileName));
    }

    // compute the master file path
    perElementInternals.push_back(computePerMasterFilePath(perElementPath));

    return;
}

/*******************************************************
 *
 *      public methods
 *
 ******************************************************/
bool
PerElementHelper::setup(const ara::core::String perElementPath, const unsigned int cfgN, const bool cfgCrc)
{
    CHRONO_MEASUREMENT;
    ara::core::Vector<ara::core::String> createFiles;

    // compute the internal files based on configuration
    computeInternalFiles(perElementPath, cfgN, cfgCrc, createFiles);

    // create all the required files
    for (auto createFile : createFiles)
    {
        if (FileSystemHelper::createRecursive(createFile.c_str(), FileSystemHelper::FileType::E_IS_FILE, false) == false)
        {
            Log.LogError() << "PerElementHelper::setup : createRecursive failed for : " << createFile;
            return false;
        }
    }

    Log.LogDebug() << "PerElementHelper::" << __func__ << "successfully set up" << perElementPath << "with n =" << cfgN
                   << "and crc =" << cfgCrc;

    return true;
}

bool
PerElementHelper::verify(const ara::core::String perElementPath,
                         const unsigned int cfgM,
                         const unsigned int cfgN,
                         const bool cfgCrc)
{
    CHRONO_MEASUREMENT;
    ara::core::Vector<ara::core::String> internalFiles;

    // compute the internal files based on configuration
    computeInternalFiles(perElementPath, cfgN, cfgCrc, internalFiles);

    auto masterPath = computePerMasterFilePath(perElementPath);
    auto crcPath = computePerMetaFilePath(perElementPath, PerElementHelper::crcFileName);
    unsigned int errorRedundantFilesCount = 0U;

    // verify all the required files are present
    for (auto internalFile : internalFiles)
    {
        if (FileSystemHelper::getFileType(internalFile.c_str()) != FileSystemHelper::FileType::E_IS_FILE)
        {
            if ((internalFile == masterPath) && (cfgN == 0U))
            {
                // Master is corrupted and MoN is not configured
                Log.LogError() << "PerElementHelper::verify : Master is corrupted and MoN is not configured";
                return false;
            }
            else if (internalFile == crcPath)
            {
                Log.LogError() << "PerElementHelper::verify : crc file doesn't exist";
                return false;
            }
            else
            {
                ++errorRedundantFilesCount;
            }
        }
    }

    if (cfgN > 0U)
    {
        // check if valid files is equal or more than minimum valid database
        // there could be N redundant and 1 golden copy
        if (((cfgN + 1U) - errorRedundantFilesCount) < cfgM)
        {
            return false;
        }
    }

    return true;
}

bool
PerElementHelper::remove(const ara::core::String perElementPath)
{
    CHRONO_MEASUREMENT;
    return FileSystemHelper::removeRecursive(perElementPath.c_str());
}

ara::core::String
PerElementHelper::computePerMetaFilePath(const ara::core::String perElementPath, const ara::core::String perMetaFile)
{
    CHRONO_MEASUREMENT;
    return perElementPath + PerElementHelper::fileSep + perMetaFile;
}

ara::core::String
PerElementHelper::computePerMasterFilePath(const ara::core::String perElementPath)
{
    CHRONO_MEASUREMENT;
    return perElementPath + PerElementHelper::fileSep + PerElementHelper::masterFileName;
}

ara::core::String
PerElementHelper::getStorageUserDataPath(const ara::core::String storagePath)
{
    CHRONO_MEASUREMENT;
    return storagePath + PerElementHelper::fileSep + PerElementHelper::userDataDirName;
}

ara::core::String
PerElementHelper::getStorageWorkTransactionPath(const ara::core::String storagePath)
{
    CHRONO_MEASUREMENT;
    return storagePath + PerElementHelper::fileSep + PerElementHelper::workTransactionDirName;
}

ara::core::String
PerElementHelper::getStorageBackupDirPath(const ara::core::String storagePath)
{
    CHRONO_MEASUREMENT;
    return storagePath + PerElementHelper::fileSep + PerElementHelper::backupDirName;
}

}  // namespace utils
