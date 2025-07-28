/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_PERSISTENCY_FILESTORAGE_H
#define MOCK_PERSISTENCY_FILESTORAGE_H

#include "persistency/persistency_file_storage.h"

#include <gmock/gmock.h>

using ara::core::Result;

using ara::per::FileStorage;
using ara::per::SharedHandle;

using persistency::PersistencyFileStorage;

class MockPersistencyFileStorage
{
public:
    MOCK_METHOD(Result<void>, update, (CheckValidity));
    MOCK_METHOD(Result<void>, recover, ());
    MOCK_METHOD(Result<void>, remove, ());
    MOCK_METHOD(Result<void>, reset, ());
    MOCK_METHOD(void, removeStorageCache, ());

    MOCK_METHOD(Result<std::uint64_t>, getSize, (), (const));
    MOCK_METHOD(Result<std::uint64_t>, getCurrentStorageSize, (), (const));

    MOCK_METHOD(bool, acquireLock, (PersistencyFileStorage::ELockRequestType));
    MOCK_METHOD(void, releaseLock, ());

    MOCK_METHOD(Result<SharedHandle<FileStorage>>, Open, ());
    MOCK_METHOD(Result<void>, valid, (), (const));
    MOCK_METHOD(bool, isInstalled, (), (const, noexcept));
};

MockPersistencyFileStorage* mockPersistencyFileStoragePtr = nullptr;
bool mockWorks_make_FileStorage = true;

namespace persistency
{

PersistencyFileStorage::PersistencyFileStorage(const config::FileStorage& fsConfig) : m_fsConfig(fsConfig)
{ }

Result<void>
PersistencyFileStorage::update(CheckValidity checkValidity)
{
    return mockPersistencyFileStoragePtr->update(checkValidity);
}

Result<void>
PersistencyFileStorage::recover()
{
    return mockPersistencyFileStoragePtr->recover();
}

Result<void>
PersistencyFileStorage::remove()
{
    return mockPersistencyFileStoragePtr->remove();
}

Result<void>
PersistencyFileStorage::reset()
{
    return mockPersistencyFileStoragePtr->reset();
}

void
PersistencyFileStorage::removeStorageCache()
{
    return mockPersistencyFileStoragePtr->removeStorageCache();
}

Result<std::uint64_t>
PersistencyFileStorage::getSize() const
{
    return mockPersistencyFileStoragePtr->getSize();
}

Result<std::uint64_t>
PersistencyFileStorage::getCurrentStorageSize() const
{
    return mockPersistencyFileStoragePtr->getCurrentStorageSize();
}

bool
PersistencyFileStorage::acquireLock(ELockRequestType type)
{
    return mockPersistencyFileStoragePtr->acquireLock(type);
}

void
PersistencyFileStorage::releaseLock()
{
    return mockPersistencyFileStoragePtr->releaseLock();
}

Result<SharedHandle<FileStorage>>
PersistencyFileStorage::Open()
{
    return mockPersistencyFileStoragePtr->Open();
}

Result<void>
PersistencyFileStorage::valid() const
{
    return mockPersistencyFileStoragePtr->valid();
}

bool
PersistencyFileStorage::isInstalled() const noexcept
{
    return mockPersistencyFileStoragePtr->isInstalled();
}

std::shared_ptr<IPersistencyFileStorage>
make_FileStorage(const config::FileStorage& fsConfig)
{
    if (mockWorks_make_FileStorage)
    {
        return std::make_shared<PersistencyFileStorage>(fsConfig);
    }
    else
    {
        return nullptr;
    }
}

}  // namespace persistency

#endif  // MOCK_PERSISTENCY_FILESTORAGE_H
