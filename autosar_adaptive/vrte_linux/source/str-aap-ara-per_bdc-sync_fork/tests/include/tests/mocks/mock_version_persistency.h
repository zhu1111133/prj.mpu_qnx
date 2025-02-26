/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_IVERSION_PERSISTENCY_H
#define MOCK_IVERSION_PERSISTENCY_H

#include "update_and_install/IVersionPersistency.h"

#include <gmock/gmock.h>

using ara::core::Result;

using update_and_install::EUpdateStrategy;

class MockVersionPersistency
{
public:
    MOCK_METHOD(Result<EUpdateStrategy>, comparePersistencyVersion, (const config::Storage&));
    MOCK_METHOD(Result<EUpdateStrategy>, compareBackupVersion, (const config::Storage&));
    MOCK_METHOD(Result<void>, updatePersistencyStorageInfo, (const config::Storage&));
    MOCK_METHOD(Result<void>, savePersistencyStorageInfo, ());
    MOCK_METHOD(Result<void>, cleanUpPersistencyStorageInfo, ());
};

static MockVersionPersistency* mockVersionPersistencyPtr = nullptr;

namespace update_and_install
{

Result<EUpdateStrategy>
comparePersistencyVersion(const config::Storage& storageConfig)
{
    return mockVersionPersistencyPtr->comparePersistencyVersion(storageConfig);
}

Result<EUpdateStrategy>
compareBackupVersion(const config::Storage& storageConfig)
{
    return mockVersionPersistencyPtr->compareBackupVersion(storageConfig);
}

Result<void>
updatePersistencyStorageInfo(const config::Storage& storageConfig)
{
    return mockVersionPersistencyPtr->updatePersistencyStorageInfo(storageConfig);
}

Result<void>
savePersistencyStorageInfo()
{
    return mockVersionPersistencyPtr->savePersistencyStorageInfo();
}

Result<void>
cleanUpPersistencyStorageInfo()
{
    return mockVersionPersistencyPtr->cleanUpPersistencyStorageInfo();
}

}  // namespace update_and_install

#endif  // MOCK_IVERSION_PERSISTENCY_H
