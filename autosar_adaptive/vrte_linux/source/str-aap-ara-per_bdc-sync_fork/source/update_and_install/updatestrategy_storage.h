/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UPDATE_AND_INSTALL_UPDATESTRATEGY_STORAGE_H
#define UPDATE_AND_INSTALL_UPDATESTRATEGY_STORAGE_H

#include "updatestrategy_interface.h"

#include <ara/core/instance_specifier.h>
#include <ara/core/result.h>

// Forward declarations
namespace resource_management
{
class SizeObserver;
};  // namespace resource_management

namespace update_and_install
{

//## class UpdateStrategyStorage
class UpdateStrategyStorage : public UpdateStrategyInterface
{
public:
    UpdateStrategyStorage() = default;

    // rule of five
    // no copy, no move to prevent slicing
    ~UpdateStrategyStorage() override = default;
    UpdateStrategyStorage(const UpdateStrategyStorage&) = delete;
    UpdateStrategyStorage&
    operator=(const UpdateStrategyStorage&) = delete;
    UpdateStrategyStorage(UpdateStrategyStorage&&) = delete;
    UpdateStrategyStorage&
    operator=(UpdateStrategyStorage&&) = delete;

    /**
     * @brief create a backup of the storage
     * @param[in] storageConfig storage for which backup has to be created
     * @return result or error
     *
     * @verbatim embed:rst:leading-asterisk
     *    .. uml:: create_backup_SD.puml
     * @endverbatim
     */
    ara::core::Result<void>
    createBackup(const config::Storage& storageConfig,
                 const std::shared_ptr<resource_management::SizeObserver>& sizeObserver) override;

    /**
     * @brief restore previously created backup of the storage
     * @param[in] storageConfig storage of which backup has to be restored
     * @return result or error
     *
     * @verbatim embed:rst:leading-asterisk
     *    .. uml:: restore_backup_SD.puml
     * @endverbatim
     */
    ara::core::Result<void>
    restoreBackup(const config::Storage& storageConfig,
                  const std::shared_ptr<resource_management::SizeObserver>& sizeObserver) override;

    /**
     * @brief remove previously created backup of the storage
     * @param[in] storageConfig storage of which backup has to be removed
     * @return result or error
     *
     * @verbatim embed:rst:leading-asterisk
     *    .. uml:: remove_backup_SD.puml
     * @endverbatim
     */
    ara::core::Result<void>
    removeBackup(const config::Storage& storageConfig,
                 const std::shared_ptr<resource_management::SizeObserver>& sizeObserver) override;

    /**
     * @brief update the storage
     * @return result or error
     */
    ara::core::Result<void>
    updatePersistentData() override;

private:
    /**
     * @brief Reserves the storage for creating a backup
     * @return result with reserveId or error
     */
    ara::core::Result<uint16_t>
    reserveCreateBackupStorage(const ara::core::String& userDataPath,
                               const ara::core::String& backupDirPath,
                               const std::shared_ptr<resource_management::SizeObserver>& sizeObserver);

    /**
     * @brief Reserves the storage for restoring a backup
     * @return result with reserveId or error
     */
    ara::core::Result<uint16_t>
    reserveRestoreBackupStorage(const ara::core::String& userDataDirPath,
                                const ara::core::String& backupDirPath,
                                const std::shared_ptr<resource_management::SizeObserver>& sizeObserver);

    /**
     * @brief Reserves the storage for removing a backup
     * @return result with reserveId or error
     */
    ara::core::Result<uint16_t>
    reserveRemoveBackupStorage(const ara::core::String& backupDirPath,
                               const std::shared_ptr<resource_management::SizeObserver>& sizeObserver);
};

}  // namespace update_and_install

#endif  // UPDATE_AND_INSTALL_UPDATESTRATEGY_STORAGE_H
