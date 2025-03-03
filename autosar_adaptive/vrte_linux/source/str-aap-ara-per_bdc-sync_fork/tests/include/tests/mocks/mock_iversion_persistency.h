/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_IVERSION_PERSISTENCY_H
#define MOCK_IVERSION_PERSISTENCY_H

#include "update_and_install/IVersionPersistency.h"

#include <gmock/gmock.h>

using ara::core::Result;

using update_and_install::EUpdateStrategy;

class MockIVersionPersistency
{
public:
    MOCK_METHOD(Result<EUpdateStrategy>, comparePersistencyVersion, (const config::Storage&));
    MOCK_METHOD(Result<EUpdateStrategy>, compareBackupVersion, (const config::Storage&));

    MOCK_METHOD(Result<void>, updatePersistencyStorageInfo, (const config::Storage&));
    MOCK_METHOD(Result<void>, savePersistencyStorageInfo, ());
    MOCK_METHOD(Result<void>, cleanUpPersistencyStorageInfo, ());
};

MockIVersionPersistency* mockIVersionPersistencyPtr = nullptr;

namespace update_and_install
{

Result<EUpdateStrategy>
comparePersistencyVersion(const config::Storage& storageConfig)
{
    return mockIVersionPersistencyPtr->comparePersistencyVersion(storageConfig);
}

Result<EUpdateStrategy>
compareBackupVersion(const config::Storage& storageConfig)
{
    return mockIVersionPersistencyPtr->compareBackupVersion(storageConfig);
}

Result<void>
updatePersistencyStorageInfo(const config::Storage& storageConfig)
{
    return mockIVersionPersistencyPtr->updatePersistencyStorageInfo(storageConfig);
}

Result<void>
savePersistencyStorageInfo()
{
    return mockIVersionPersistencyPtr->savePersistencyStorageInfo();
}

Result<void>
cleanUpPersistencyStorageInfo()
{
    return mockIVersionPersistencyPtr->cleanUpPersistencyStorageInfo();
}

}  // namespace update_and_install

#endif  // MOCK_IVERSION_PERSISTENCY_H
