/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_UPDATE_STRATEGY_STORAGE_H
#define MOCK_UPDATE_STRATEGY_STORAGE_H

#include "update_and_install/updatestrategy_storage.h"

#include <gmock/gmock.h>

using ara::core::Result;

class MockUpdateStrategyStorage
{
public:
    MOCK_METHOD(Result<void>,
                createBackup,
                (const config::Storage&, const std::shared_ptr<resource_management::SizeObserver>&));
    MOCK_METHOD(Result<void>,
                restoreBackup,
                (const config::Storage&, const std::shared_ptr<resource_management::SizeObserver>&));
    MOCK_METHOD(Result<void>,
                removeBackup,
                (const config::Storage&, const std::shared_ptr<resource_management::SizeObserver>&));
    MOCK_METHOD(Result<void>, updatePersistentData, ());
};

MockUpdateStrategyStorage* mockUpdateStoragePtr = nullptr;

namespace update_and_install
{

Result<void>
UpdateStrategyStorage::createBackup(const config::Storage& storageConfig,
                                    const std::shared_ptr<resource_management::SizeObserver>& sizeObserver)
{
    return mockUpdateStoragePtr->createBackup(storageConfig, sizeObserver);
}

Result<void>
UpdateStrategyStorage::restoreBackup(const config::Storage& storageConfig,
                                     const std::shared_ptr<resource_management::SizeObserver>& sizeObserver)
{
    return mockUpdateStoragePtr->restoreBackup(storageConfig, sizeObserver);
}

Result<void>
UpdateStrategyStorage::removeBackup(const config::Storage& storageConfig,
                                    const std::shared_ptr<resource_management::SizeObserver>& sizeObserver)
{
    return mockUpdateStoragePtr->removeBackup(storageConfig, sizeObserver);
}

Result<void>
UpdateStrategyStorage::updatePersistentData()
{
    return mockUpdateStoragePtr->updatePersistentData();
}

}  // namespace update_and_install

#endif  // MOCK_UPDATE_STRATEGY_STORAGE_H
