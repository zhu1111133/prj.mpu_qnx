/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UPDATE_AND_INSTALL_UPDATESTRATEGY_INTERFACE_H
#define UPDATE_AND_INSTALL_UPDATESTRATEGY_INTERFACE_H

#include "config/storage.h"
#include "utils/work_transaction.h"

#include <ara/per/shared_handle.h>

#include <ara/core/instance_specifier.h>
#include <ara/core/map.h>
#include <ara/core/result.h>

#include <mutex>

// Forward declarations
namespace resource_management
{
class SizeObserver;
}  // namespace resource_management

namespace update_and_install
{

// class UpdateStrategyInterface
class UpdateStrategyInterface
{
public:
    /// @brief Default constructor
    UpdateStrategyInterface() = default;

    /// @brief Virtual destructor
    virtual ~UpdateStrategyInterface() = default;

    /// @note Rule of five : no Copy Constructor, Copy Assignment Operator, Move Constructor, Move Assignment Operator
    ///       to prevent slicing
    UpdateStrategyInterface(const UpdateStrategyInterface&) = delete;
    UpdateStrategyInterface&
    operator=(const UpdateStrategyInterface&) = delete;
    UpdateStrategyInterface(UpdateStrategyInterface&&) = delete;
    UpdateStrategyInterface&
    operator=(UpdateStrategyInterface&&) = delete;

    /// @brief     Create a backup of the storage
    /// @param[in] storageConfig Config for the storage whose backup has to be created
    /// @param[in] sizeObserver Size observer object for the given instance
    /// @return    A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    virtual ara::core::Result<void>
    createBackup(const config::Storage& storageConfig, resource_management::SizeObserver& sizeObserver) = 0;

    /// @brief     Restore previously created backup of the storage
    /// @param[in] storageConfig Config for the storage whose backup has to be restored
    /// @param[in] sizeObserver Size observer object for the given instance
    /// @return    A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    virtual ara::core::Result<void>
    restoreBackup(const config::Storage& storageConfig, resource_management::SizeObserver& sizeObserver) = 0;

    /// @brief     Remove previously created backup of the storage
    /// @param[in] storageConfig Config for the storage whose backup has to be removed
    /// @param[in] sizeObserver Size observer object for the given instance
    /// @return    A Result of type void, or one of the errors defined for Persistency in PerErrc in case of error
    virtual ara::core::Result<void>
    removeBackup(const config::Storage& storageConfig, resource_management::SizeObserver& sizeObserver) = 0;

    /// @brief  Update the manifest data for the storage
    /// @return A Result of type void containing the update status, or one of the errors defined for Persistency in
    ///         PerErrc in case of error
    virtual ara::core::Result<void>
    updatePersistentData() = 0;
};

}  // namespace update_and_install

#endif  // UPDATE_AND_INSTALL_UPDATESTRATEGY_INTERFACE_H
