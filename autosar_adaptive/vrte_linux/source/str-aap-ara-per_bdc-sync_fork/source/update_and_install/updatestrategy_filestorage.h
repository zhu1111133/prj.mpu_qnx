/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UPDATE_AND_INSTALL_UPDATESTRATEGY_FILESTORAGE_H
#define UPDATE_AND_INSTALL_UPDATESTRATEGY_FILESTORAGE_H

#include "updatestrategy_storage.h"

#include "config/file_storage.h"
#include "file_storage/file_storage_impl.h"
#include "utils/file_system_helper.h"
#include "utils/work_transaction.h"

#include <ara/per/file_storage.h>
#include <ara/per/shared_handle.h>

#include <ara/core/instance_specifier.h>
#include <ara/core/result.h>
#include <ara/core/string.h>
#include <ara/core/string_view.h>

#include <mutex>

namespace update_and_install
{

//## class UpdateStrategyFileStorage
class UpdateStrategyFileStorage : public UpdateStrategyStorage
{

public:
    UpdateStrategyFileStorage() = delete;
    UpdateStrategyFileStorage(const config::FileStorage& fsConfig, std::shared_ptr<file_storage::FileStorageImpl> fs);

    // rule of five
    // no copy, no move to prevent slicing
    ~UpdateStrategyFileStorage() override = default;
    UpdateStrategyFileStorage(const UpdateStrategyFileStorage&) = delete;
    UpdateStrategyFileStorage&
    operator=(const UpdateStrategyFileStorage&) = delete;
    UpdateStrategyFileStorage(UpdateStrategyFileStorage&&) = delete;
    UpdateStrategyFileStorage&
    operator=(UpdateStrategyFileStorage&&) = delete;

    /**
     **************************************************************************************************
     * \brief Used to update the manifest data for file storage
     * \param[in]  None
     * \return     Result having error or update status
     **
     * Called in UpdatePersistency()
     **************************************************************************************************/
    ara::core::Result<void>
    updatePersistentData() override;  // this method is used to update the manifest data

private:
    ara::core::Result<void>
    keepExistingFile(ara::core::StringView fileName) const;  // to deploy the file if not exist

    ara::core::Result<void>
    deleteExistingFile(ara::core::StringView fileName) const;  // to delete the file if exist

    std::shared_ptr<file_storage::FileStorageImpl> m_fs;
    config::FileStorage m_fsConfig;
};

std::shared_ptr<UpdateStrategyInterface>
makeUpdateStrategy(const config::FileStorage& fsConfig, std::shared_ptr<file_storage::FileStorageImpl> fs);
}  // namespace update_and_install

#endif  // UPDATE_AND_INSTALL_UPDATESTRATEGY_FILESTORAGE_H
