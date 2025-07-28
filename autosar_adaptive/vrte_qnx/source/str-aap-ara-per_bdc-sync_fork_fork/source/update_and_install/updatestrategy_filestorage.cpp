/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "updatestrategy_filestorage.h"

#include "utils/chrono_measurement.h"
#include "utils/file_system_helper.h"
#include "utils/global_constants.h"
#include "utils/logging.h"
#include "utils/persistency_elmnt_helper.h"

#include <ara/core/optional.h>
#include <ara/core/pmr/memory_resource.h>

#include <set>

namespace update_and_install
{

using ara::core::Optional;
using ara::core::StringView;

using ara::per::PerErrc;

using utils::FileSystemHelper;

// PersistencyFileStorage::UpdatePersistency() calls the makeUpdateStrategy(ara::core::InstanceSpecifier fs,
// SharedHandle<FileStorage> data) to return a UpdateStrategyFileStorage object
// This ctor does the following
// 1.receives the FileStorage Object and instance specifier and store them into
// the variables of UpdateStrategyFileStorage
// 2.From the global configuration structure,fetches the port specific config data
UpdateStrategyFileStorage::UpdateStrategyFileStorage(const config::FileStorage& fsConfig,
                                                     std::shared_ptr<file_storage::FileStorageImpl> fs)
    : UpdateStrategyStorage {}
    , m_fs(std::move(fs))
    , m_fsConfig { fsConfig }
{ }

// This method uses the Filestorage object and based on the update strategy mechanism from the manifest,
// update of files will be done
/// @details Dynamic Allocations mem_pool[GLOBAL_MEM]: 2 * PATH_MAX
// RULECHECKER_comment(4, 2, check_max_cyclomatic_complexity, "Nested conditionals formatted clearly so not adding to complexity, easy for reviewer to understand.", true);
// RULECHECKER_comment(3, 2, check_max_instructions, "Separating the functionality into 2 functions wouldn't increase code quality.", true)
// RULECHECKER_comment(2, 2, check_max_maintainable_code_lines, "Separating the functionality into 2 functions wouldn't increase code quality.", true)
// RULECHECKER_comment(1, 2, check_max_control_nesting_depth, "Nested conditionals formatted clearly, make understanding intention easier for reviewers.", true);
ara::core::Result<void>
UpdateStrategyFileStorage::updatePersistentData()
{
    CHRONO_MEASUREMENT;
    // variable to store the updated files
    std::set<StringView> updateDone {};
    ara::core::Result<void> retStatus {};

    // fetch the collection level update strategy
    config::StorageUpdateStrategy configUpdateStrategyCollectionLevel { m_fsConfig.updateStrategy() };

    ara::core::pmr::polymorphic_allocator<void> alloc { GLOBAL_MEM::get().get_memory_resource() };

    const utils::pmr::String storageDirPath { m_fsConfig.mainDeploymentUri().data(), alloc};
    const utils::pmr::String userDataDirPath { utils::PerElementHelper::getStorageUserDataPath(storageDirPath), alloc };

    // Check if the user data directory exists, if it doesn't, this might be a new file storage, so create a new
    // directory using FileSystemHelper
    if (FileSystemHelper::FileType::E_NO_EXISTS == FileSystemHelper::getFileType(userDataDirPath.c_str()))
    {
        int64_t storageToReserve { 0 };
        // The user data directory does not exist, but some other files might, so we need to get the size before creating
        // the user data directory, and then compare the before and after to reserve the correct storage size
        auto storageDirSizeRes { FileSystemHelper::getOccupiedSize(
            storageDirPath.c_str(), FileSystemHelper::SizeKind::E_REAL_SIZE) };
        if (!storageDirSizeRes)
        {
            if (storageDirSizeRes.Error() == PerErrc::kFileNotFound)
            {
                // File not found - so no storage to reserve
            }
            else
            {
                ARA_PER_LOG_ERROR() << "failed to get size of" << storageDirPath;
                return ara::core::Result<void>::FromError(storageDirSizeRes.Error());
            }
        }
        else
        {
            storageToReserve -= static_cast<int64_t>(storageDirSizeRes.Value());
        }

        if (!FileSystemHelper::createRecursive(userDataDirPath.c_str(), FileSystemHelper::FileType::E_IS_DIRECTORY))
        {
            ARA_PER_LOG_ERROR() << "not possible to create a folder";

            // not possible to create a folder
            return ara::core::Result<void>::FromError(PerErrc::kPhysicalStorageFailure);
        }

        auto sizeObserver { m_fs->getSizeObserver() };

        // Get the occupied size after creating the user data directory
        storageDirSizeRes = FileSystemHelper::getOccupiedSize(
            storageDirPath.c_str(), FileSystemHelper::SizeKind::E_REAL_SIZE);
        if (!storageDirSizeRes)
        {
            ARA_PER_LOG_ERROR() << "failed to get size of" << storageDirPath;
            return ara::core::Result<void>::FromError(storageDirSizeRes.Error());
        }
        storageToReserve += static_cast<int64_t>(storageDirSizeRes.Value());

        // Storage space is reserved after the fs is created, so we can confirm it immediately after reserving
        auto reserveResult { sizeObserver->reserveStorage(storageToReserve) };
        if (!reserveResult)
        {
            ARA_PER_LOG_ERROR() << "failed to reserve storage";
            return ara::core::Result<void>::FromError(reserveResult.Error());
        }
        auto confirmResult { sizeObserver->confirmStorage(reserveResult.Value()) };
        if (!confirmResult)
        {
            ARA_PER_LOG_ERROR() << "failed to confirm storage";
            return ara::core::Result<void>::FromError(confirmResult.Error());
        }
    }

    // Iterate through each file configuration and fetch 1.file name 2.element level update strategy
    for (auto&& fileConfig : m_fsConfig.fileElements())
    {
        if (!fileConfig.contentUri().has_value())
        {
            continue;
        }
        static_cast<void>(updateDone.insert(fileConfig.name()));

        // fetch element level update strategy
        Optional<config::ElementUpdateStrategy> config_updateStrategyelem { fileConfig.updateStrategy() };

        // Element level update strategy takes precedence over collection level
        //                col = no		col = keep	col = del
        //  elem = no	  key1=??	    key2=keep	key3=del
        //  elem = keep	  key4=keep     key5=keep	key6=keep
        //  elem = del	  key7=del      key8=del    key9=del
        //  elem = over	  key10=over    key11=over  key12=over
        if (config_updateStrategyelem == config::ElementUpdateStrategy::KEEP_EXISTING)
        {
            // updateStrategy = keep existing should be followed
            retStatus = keepExistingFile(fileConfig.name());
            if (!retStatus)
            {
                ARA_PER_LOG_ERROR() << "element level - keepExisting";
            }
        }
        else if (config_updateStrategyelem == config::ElementUpdateStrategy::DELETE)
        {
            // updateStrategy = delete should be followed
            retStatus = deleteExistingFile(fileConfig.name());
            if (!retStatus)
            {
                ARA_PER_LOG_ERROR() << "element level - delete";
            }
        }
        else if (config_updateStrategyelem == config::ElementUpdateStrategy::OVERWRITE)
        {
            // updateStrategy = overwrite should be followed
            retStatus = m_fs->ResetFileImpl(fileConfig.name());
            if (!retStatus)
            {
                ARA_PER_LOG_ERROR() << "element level - overwrite";
            }
        }
        else  // either element level update strategy not configured or different value than
              // e_ukeepexisting,e_udelete,e_overwrite,in that case use the collection level update strategy if
              // configured
        {
            if (configUpdateStrategyCollectionLevel == config::StorageUpdateStrategy::KEEP_EXISTING)
            {
                retStatus = keepExistingFile(fileConfig.name());
                if (!retStatus)
                {
                    ARA_PER_LOG_ERROR() << "collection level - keepExisting";
                }
            }
            else  // configUpdateStrategyCollectionLevel == config::StorageUpdateStrategy::DELETE
            {
                retStatus = deleteExistingFile(fileConfig.name());
                if (!retStatus)
                {
                    ARA_PER_LOG_ERROR() << "collection level - delete";
                }
            }
        }

        if (!retStatus)
        {
            ARA_PER_LOG_ERROR() << "updating file storage failed";
            // there is a error in deploying the initial file content from manifest
            return retStatus;
        }
    }
    // Get the Files from file storage and apply the collection level update strategy
    // for dynamically created files if the file is not exist in manifest

    auto getAllFileNamesRes { m_fs->GetAllFileNamesImpl() };
    if (!getAllFileNamesRes.HasValue())
    {
        ARA_PER_LOG_ERROR() << "failed to get file names";
        return ara::core::Result<void>::FromError(getAllFileNamesRes.Error());
    }

    for (StringView fileName : getAllFileNamesRes.Value())
    {
        // Based on the manifest,file update is done above.The files exist in the manifest which is updated
        // has been stored in the variable-updateDone.Hence use this variable to identify whether File storage
        // contains files which apart from manifest.if exist,then files might have created dynamically.
        // Hence use the Collection level update configuration for them
        if (updateDone.count(fileName) != 0U)
        {
            continue;
        }

        // Here at this place it is identified that the file "fsFile" has been created dynamically.
        // Hence check whether collection level update strategy is available for this file storage
        // if available then use it to perform the update of that file
        if (configUpdateStrategyCollectionLevel == config::StorageUpdateStrategy::KEEP_EXISTING)
        {
            // Collection Level is identified as keep existing
            retStatus = keepExistingFile(fileName);
            if (!retStatus)
            {
                ARA_PER_LOG_ERROR() << "non configured file, collection "
                                       "level - keepExisting";
            }
        }
        else  // configUpdateStrategyCollectionLevel == config::StorageUpdateStrategy::DELETE
        {
            // Collection Level is identified as delete
            retStatus = deleteExistingFile(fileName);
            if (!retStatus)
            {
                ARA_PER_LOG_ERROR() << "non configured file, collection "
                                       "level - delete";
            }
        }

        if (!retStatus)
        {
            ARA_PER_LOG_ERROR() << "updating file storage failed";
            // there is a error in deploying the initial file content from manifest
            return ara::core::Result<void>::FromError(retStatus.Error());
        }
        // If the if (it == updateDone.end()) is failing then File is
        // identified in the "updateDone" no need to perform update for that
    }
    // here at this place either update is done successfully for all the files in the manifest and dynamically created
    // files or there is no files from manifest or File storage to perform update operation
    return ara::core::Result<void>::FromValue();
}

// This method is used to deploy the file if the file is not existing in FS
ara::core::Result<void>
UpdateStrategyFileStorage::keepExistingFile(ara::core::StringView key) const
{
    CHRONO_MEASUREMENT;
    // this is only valid bc FileExists returns always a value
    auto value { m_fs->FileExistsImpl(key).Value() };
    if (!value)
    {
        // if file not exist in Target File system then ResetFile will create a file and deploy the initial values from
        // the manifest
        // simply return the value of ResetFile() as FileStorage::ResetFile() and
        // UpdateStrategyFileStorage::m_fs->ResetFile() has the same return type
        return m_fs->ResetFileImpl(key);
    }
    return ara::core::Result<void>::FromValue();  // file already exist hence do nothing
}

// This method is used to check if the file existing in FS and delete it
ara::core::Result<void>
UpdateStrategyFileStorage::deleteExistingFile(ara::core::StringView key) const
{
    CHRONO_MEASUREMENT;
    // this is only valid bc FileExists returns always a value
    auto value { m_fs->FileExistsImpl(key).Value() };
    if (value)
    {
        // DeleteFile
        // if file not exist in Target File system then DeleteFileImpl will return an error
        // we check the file if exist and then invoke the m_fs->DeleteFileImpl()
        // UpdateStrategyFileStorage::m_fs->DeleteFileImpl() has the same return type
        return m_fs->DeleteFileImpl(key, false);
    }
    return ara::core::Result<void>::FromValue();  // file already exist hence do nothing
}

std::shared_ptr<UpdateStrategyInterface>
makeUpdateStrategy(const config::FileStorage& fsConfig, std::shared_ptr<file_storage::FileStorageImpl> fs)
{
    return std::make_shared<UpdateStrategyFileStorage>(fsConfig, fs);
}

}  // namespace update_and_install
