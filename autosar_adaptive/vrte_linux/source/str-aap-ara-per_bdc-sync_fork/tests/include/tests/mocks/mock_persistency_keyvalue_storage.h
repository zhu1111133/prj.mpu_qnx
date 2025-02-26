/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_PERSISTENCY_KEYVALUE_STORAGE_H
#define MOCK_PERSISTENCY_KEYVALUE_STORAGE_H

#include "persistency/persistency_keyvalue_storage.h"

#include <gmock/gmock.h>

using ara::core::Result;

using ara::per::KeyValueStorage;
using ara::per::SharedHandle;

using persistency::PersistencyKvsStorage;

class MockPersistencyKvsStorage
{
public:
    MOCK_METHOD(Result<void>, update, ());
    MOCK_METHOD(Result<void>, recover, ());
    MOCK_METHOD(Result<void>, remove, ());
    MOCK_METHOD(Result<void>, reset, ());

    MOCK_METHOD(Result<std::uint64_t>, getSize, (), (const));
    MOCK_METHOD(Result<std::uint64_t>, getCurrentStorageSize, (), (const));

    MOCK_METHOD(bool, acquireLock, (PersistencyKvsStorage::ELockRequestType));
    MOCK_METHOD(void, releaseLock, ());

    MOCK_METHOD(Result<SharedHandle<KeyValueStorage>>, Open, ());
    MOCK_METHOD(Result<void>, valid, (), (const));
};

MockPersistencyKvsStorage* mockPersistencyKvsStoragePtr = nullptr;
bool mockWorks_make_KvsStorage = true;

namespace persistency
{

PersistencyKvsStorage::PersistencyKvsStorage(const config::KeyValueStorage& kvsConfig) : m_kvsConfig(kvsConfig)
{ }

Result<void>
PersistencyKvsStorage::update()
{
    return mockPersistencyKvsStoragePtr->update();
}

Result<void>
PersistencyKvsStorage::recover()
{
    return mockPersistencyKvsStoragePtr->recover();
}

Result<void>
PersistencyKvsStorage::remove()
{
    return mockPersistencyKvsStoragePtr->remove();
}

Result<void>
PersistencyKvsStorage::reset()
{
    return mockPersistencyKvsStoragePtr->reset();
}

Result<std::uint64_t>
PersistencyKvsStorage::getSize() const
{
    return mockPersistencyKvsStoragePtr->getSize();
}

Result<std::uint64_t>
PersistencyKvsStorage::getCurrentStorageSize() const
{
    return mockPersistencyKvsStoragePtr->getCurrentStorageSize();
}

bool
PersistencyKvsStorage::acquireLock(ELockRequestType type)
{
    return mockPersistencyKvsStoragePtr->acquireLock(type);
}

void
PersistencyKvsStorage::releaseLock()
{
    return mockPersistencyKvsStoragePtr->releaseLock();
}

Result<SharedHandle<KeyValueStorage>>
PersistencyKvsStorage::Open()
{
    return mockPersistencyKvsStoragePtr->Open();
}

Result<void>
PersistencyKvsStorage::valid() const
{
    return mockPersistencyKvsStoragePtr->valid();
}

std::shared_ptr<IPersistencyKvsStorage>
make_KvsStorage(const config::KeyValueStorage& kvsConfig)
{
    if (mockWorks_make_KvsStorage)
    {
        return std::make_shared<PersistencyKvsStorage>(kvsConfig);
    }
    else
    {
        return nullptr;
    }
}

}  // namespace persistency

#endif  // MOCK_PERSISTENCY_KEYVALUE_STORAGE_H
