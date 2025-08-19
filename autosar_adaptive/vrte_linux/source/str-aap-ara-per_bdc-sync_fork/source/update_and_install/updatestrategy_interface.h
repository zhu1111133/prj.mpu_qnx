/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UPDATE_AND_INSTALL_UPDATESTRATEGY_INTERFACE_H
#define UPDATE_AND_INSTALL_UPDATESTRATEGY_INTERFACE_H

#include "config/storage.h"
#include "utils/work_transaction.h"

#include <ara/per/shared_handle.h>

#include <ara/core/instance_specifier.h>
#include <ara/core/map.h>
#include <ara/core/result.h>

// Forward declarations
namespace resource_management
{
class SizeObserver;
};  // namespace resource_management

namespace update_and_install
{

//## class UpdateStrategyInterface
class UpdateStrategyInterface
{
public:
    UpdateStrategyInterface() = default;

    // rule of five
    // no copy, no move to prevent slicing
    virtual ~UpdateStrategyInterface() = default;
    UpdateStrategyInterface(const UpdateStrategyInterface&) = delete;
    UpdateStrategyInterface&
    operator=(const UpdateStrategyInterface&) = delete;
    UpdateStrategyInterface(UpdateStrategyInterface&&) = delete;
    UpdateStrategyInterface&
    operator=(UpdateStrategyInterface&&) = delete;

    /**
     * @brief create a backup of the storage
     * @param[in] storageConfig config for the storage whose backup has to be created
     * @param[in] sizeObserver size observer object for the given instance
     * @return result or error
     */
    virtual ara::core::Result<void>
    createBackup(const config::Storage& storageConfig,
                 const std::shared_ptr<resource_management::SizeObserver>& sizeObserver) = 0;

    /**
     * @brief restore previously created backup of the storage
     * @param[in] storageConfig config for the storage whose backup has to be restored
     * @param[in] sizeObserver size observer object for the given instance
     * @return result or error
     */
    virtual ara::core::Result<void>
    restoreBackup(const config::Storage& storageConfig,
                  const std::shared_ptr<resource_management::SizeObserver>& sizeObserver) = 0;

    /**
     * @brief remove previously created backup of the storage
     * @param[in] storageConfig config for the storage whose backup has to be removed
     * @param[in] sizeObserver size observer object for the given instance
     * @return result or error
     */
    virtual ara::core::Result<void>
    removeBackup(const config::Storage& storageConfig,
                 const std::shared_ptr<resource_management::SizeObserver>& sizeObserver) = 0;

    /**
     * @brief update the storage
     * @return result or error
     */
    virtual ara::core::Result<void>
    updatePersistentData() = 0;
};

// variable to hold the worktransaction object which requires for rollback operation
// this will be used to restore the FS data during rollback operation
static ara::core::Map<ara::core::InstanceSpecifier, ara::per::SharedHandle<utils::WorkTransaction>> s_worktransaction;
// global mutex is used to prevent the race condition which may happen for a global variable- s_worktransaction
static std::mutex m_;

}  // namespace update_and_install

#endif  // UPDATE_AND_INSTALL_UPDATESTRATEGY_INTERFACE_H
