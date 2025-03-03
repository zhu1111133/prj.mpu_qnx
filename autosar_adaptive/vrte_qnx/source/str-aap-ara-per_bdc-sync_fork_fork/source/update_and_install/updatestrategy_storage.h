/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UPDATE_AND_INSTALL_UPDATESTRATEGY_STORAGE_H
#define UPDATE_AND_INSTALL_UPDATESTRATEGY_STORAGE_H

#include "updatestrategy_interface.h"
#include "utils/pmr.h"

#include <ara/core/instance_specifier.h>
#include <ara/core/result.h>

// Forward declarations
namespace resource_management
{
class SizeObserver;
}  // namespace resource_management

namespace update_and_install
{

// class UpdateStrategyStorage
class UpdateStrategyStorage : public UpdateStrategyInterface
{
public:
    /// @brief Default constructor
    UpdateStrategyStorage() = default;

    /// @brief Virtual destructor
    ~UpdateStrategyStorage() override = default;

    /// @note Rule of five : no Copy Constructor, Copy Assignment Operator, Move Constructor, Move Assignment Operator
    ///       to prevent slicing
    UpdateStrategyStorage(const UpdateStrategyStorage&) = delete;
    UpdateStrategyStorage&
    operator=(const UpdateStrategyStorage&) = delete;
    UpdateStrategyStorage(UpdateStrategyStorage&&) = delete;
    UpdateStrategyStorage&
    operator=(UpdateStrategyStorage&&) = delete;

    /// @brief     Create a backup of the storage
    /// @param[in] storageConfig Config for the storage whose backup has to be created
    /// @param[in] sizeObserver Size observer object for the given instance
    /// @return    A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ///
    /// @verbatim embed:rst:leading-asterisk
    ///    .. uml:: create_backup_SD.puml
    /// @endverbatim
    ara::core::Result<void>
    createBackup(const config::Storage& storageConfig, resource_management::SizeObserver& sizeObserver) override;

    /// @brief     Restore previously created backup of the storage
    /// @param[in] storageConfig Config for the storage whose backup has to be restored
    /// @param[in] sizeObserver Size observer object for the given instance
    /// @return    A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ///
    /// @verbatim embed:rst:leading-asterisk
    ///    .. uml:: restore_backup_SD.puml
    /// @endverbatim
    ara::core::Result<void>
    restoreBackup(const config::Storage& storageConfig, resource_management::SizeObserver& sizeObserver) override;

    /// @brief     Remove previously created backup of the storage
    /// @param[in] storageConfig Config for the storage whose backup has to be removed
    /// @param[in] sizeObserver Size observer object for the given instance
    /// @return    A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    ///
    /// @verbatim embed:rst:leading-asterisk
    ///    .. uml:: remove_backup_SD.puml
    /// @endverbatim
    ara::core::Result<void>
    removeBackup(const config::Storage& storageConfig, resource_management::SizeObserver& sizeObserver) override;

    /// @brief  Update the manifest data for the storage
    /// @return A Result of type void containing the update status, or one of the errors defined for Persistency in
    ///         PerErrc in case of error
    ara::core::Result<void>
    updatePersistentData() override;

private:
    /// @brief     Reserve the storage for creating a backup
    /// @param[in] userDataPath Path to the user data directory
    /// @param[in] backupDirPath Path to the backup data directory
    /// @param[in] sizeObserver Size observer object for the given instance
    /// @return    A Result containing the reservation ID, or one of the errors defined for Persistency in PerErrc in
    ///            case of error
    ara::core::Result<uint16_t>
    reserveCreateBackupStorage(const utils::pmr::String& userDataPath,
                               const utils::pmr::String& backupDirPath,
                               resource_management::SizeObserver& sizeObserver);

    /// @brief     Reserve the storage for restoring a backup
    /// @param[in] userDataPath Path to the user data directory
    /// @param[in] backupDirPath Path to the backup data directory
    /// @param[in] sizeObserver Size observer object for the given instance
    /// @return    A Result containing the reservation ID, or one of the errors defined for Persistency in PerErrc in
    ///            case of error
    ara::core::Result<uint16_t>
    reserveRestoreBackupStorage(const utils::pmr::String& userDataDirPath,
                                const utils::pmr::String& backupDirPath,
                                resource_management::SizeObserver& sizeObserver);

    /// @brief     Reserve the storage for removing a backup
    /// @param[in] backupDirPath Path to the backup data directory
    /// @param[in] sizeObserver Size observer object for the given instance
    /// @return    A Result containing the reservation ID, or one of the errors defined for Persistency in PerErrc in
    ///            case of error
    ara::core::Result<uint16_t>
    reserveRemoveBackupStorage(const utils::pmr::String& backupDirPath, resource_management::SizeObserver& sizeObserver);
};

}  // namespace update_and_install

#endif  // UPDATE_AND_INSTALL_UPDATESTRATEGY_STORAGE_H
