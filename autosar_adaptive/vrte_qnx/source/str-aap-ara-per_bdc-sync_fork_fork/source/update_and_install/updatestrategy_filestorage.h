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
#include <ara/core/pmr/memory_resource.h>
#include <ara/core/result.h>
#include <ara/core/string_view.h>

#include <mutex>

namespace update_and_install
{

// class UpdateStrategyFileStorage
class UpdateStrategyFileStorage : public UpdateStrategyStorage
{

public:
    /// @note No default constructor
    UpdateStrategyFileStorage() = delete;

    /// @brief     Constructor for UpdateStrategyFileStorage
    /// @param[in] fsConfig Config for the file storage to be created
    /// @param[in] fs Pointer to the file storage implementation object
    UpdateStrategyFileStorage(const config::FileStorage& fsConfig, std::shared_ptr<file_storage::FileStorageImpl> fs);

    /// @brief Default destructor
    ~UpdateStrategyFileStorage() override = default;

    /// @note Rule of five : no Copy Constructor, Copy Assignment Operator, Move Constructor, Move Assignment Operator
    ///       to prevent slicing
    UpdateStrategyFileStorage(const UpdateStrategyFileStorage&) = delete;
    UpdateStrategyFileStorage&
    operator=(const UpdateStrategyFileStorage&) = delete;
    UpdateStrategyFileStorage(UpdateStrategyFileStorage&&) = delete;
    UpdateStrategyFileStorage&
    operator=(UpdateStrategyFileStorage&&) = delete;

    /// @brief  Update the manifest data for the file storage
    /// @note   Called in UpdatePersistency()
    /// @return A Result of type void containing the update status, or one of the errors defined for Persistency in
    ///         PerErrc in case of error
    ara::core::Result<void>
    updatePersistentData() override;

private:

    /// @brief     Deploy the file if the file is not existing in the file storage
    /// @param[in] fileName Name of the file to be deployed
    /// @return    A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    keepExistingFile(ara::core::StringView fileName) const;

    /// @brief     Check if the file exists in the file storage and delete it if it exists
    /// @param[in] fileName Name of the file to be deleted
    /// @return    A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ara::core::Result<void>
    deleteExistingFile(ara::core::StringView fileName) const;

    std::shared_ptr<file_storage::FileStorageImpl> m_fs;
    config::FileStorage m_fsConfig;
};

/// @brief     Factory method for creating an instance of UpdateStrategyFileStorage
/// @details   Invokes the constructor and returns a pointer to the created UpdateStrategyFileStorage object
/// @param[in] fsConfig Config for the file storage to be created
/// @param[in] fs Pointer to the file storage implementation object
/// @return    Shared pointer to the created UpdateStrategyFileStorage object
std::shared_ptr<UpdateStrategyInterface>
makeUpdateStrategy(const config::FileStorage& fsConfig, std::shared_ptr<file_storage::FileStorageImpl> fs);

}  // namespace update_and_install

#endif  // UPDATE_AND_INSTALL_UPDATESTRATEGY_FILESTORAGE_H
