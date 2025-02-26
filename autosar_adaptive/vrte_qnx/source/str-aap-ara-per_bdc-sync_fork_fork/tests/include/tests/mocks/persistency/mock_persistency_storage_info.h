/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_PERSISTENCY_STORAGE_INFO_H
#define MOCK_PERSISTENCY_STORAGE_INFO_H

#include "persistency/persistency_storage_info.h"

#include <gmock/gmock.h>

#include "utils/pmr.h"

using ara::core::InstanceSpecifier;
using ara::core::Result;
using ara::core::StringView;

using persistency::PersistencyStorageInfo;

class MockPersistencyStorageInfo
{
public:
    MOCK_METHOD(Result<std::shared_ptr<PersistencyStorageInfo>>, getStorageListHandle, ());

    MOCK_METHOD(Result<utils::pmr::Vector<utils::pmr::String>>, getAllListKeys, (), (const));
    MOCK_METHOD(Result<bool>, hasStorageInfo, (const InstanceSpecifier&), (const));

    MOCK_METHOD(void, setStorageInfo, (const config::Storage&, utils::pmr::String, utils::pmr::String), (noexcept));
    MOCK_METHOD(Result<void>, loadListFromStorage, ());
    MOCK_METHOD(Result<void>, syncListToStorage, ());
    MOCK_METHOD(Result<void>, remove, (const InstanceSpecifier&));
    MOCK_METHOD(Result<void>, clear, ());

    MOCK_METHOD(Result<utils::pmr::String>, getExecVersion, (const InstanceSpecifier&), (const));
    MOCK_METHOD(Result<utils::pmr::String>, getStorageVersion, (const InstanceSpecifier&), (const));
    MOCK_METHOD(Result<utils::pmr::String>, getUri, (const InstanceSpecifier&), (const));
};

MockPersistencyStorageInfo* mockPersistencyStorageInfoPtr = nullptr;

namespace persistency
{

PersistencyStorageInfo::PersistencyStorageInfo(StringView)
{ }

Result<std::shared_ptr<PersistencyStorageInfo>>
PersistencyStorageInfo::getStorageListHandle()
{
    return mockPersistencyStorageInfoPtr->getStorageListHandle();
}

Result<utils::pmr::Vector<utils::pmr::String>>
PersistencyStorageInfo::getAllListKeys() const
{
    return mockPersistencyStorageInfoPtr->getAllListKeys();
}

Result<bool>
PersistencyStorageInfo::hasStorageInfo(const InstanceSpecifier& instanceSpecifier) const
{
    return mockPersistencyStorageInfoPtr->hasStorageInfo(instanceSpecifier);
}

void
PersistencyStorageInfo::setStorageInfo(const config::Storage& storageConfig,
                                       utils::pmr::String executableVersion,
                                       utils::pmr::String storageVersion) noexcept
{
    return mockPersistencyStorageInfoPtr->setStorageInfo(storageConfig, executableVersion, storageVersion);
}

Result<void>
PersistencyStorageInfo::loadListFromStorage()
{
    return mockPersistencyStorageInfoPtr->loadListFromStorage();
}

Result<void>
PersistencyStorageInfo::syncListToStorage()
{
    return mockPersistencyStorageInfoPtr->syncListToStorage();
}

Result<void>
PersistencyStorageInfo::remove(const InstanceSpecifier& instanceSpecifier)
{
    return mockPersistencyStorageInfoPtr->remove(instanceSpecifier);
}

Result<void>
PersistencyStorageInfo::clear()
{
    return mockPersistencyStorageInfoPtr->clear();
}

Result<utils::pmr::String>
PersistencyStorageInfo::getExecVersion(const InstanceSpecifier& instanceSpecifier) const
{
    return mockPersistencyStorageInfoPtr->getExecVersion(instanceSpecifier);
}

Result<utils::pmr::String>
PersistencyStorageInfo::getStorageVersion(const InstanceSpecifier& instanceSpecifier) const
{
    return mockPersistencyStorageInfoPtr->getStorageVersion(instanceSpecifier);
}

Result<utils::pmr::String>
PersistencyStorageInfo::getUri(const InstanceSpecifier& instanceSpecifier) const
{
    return mockPersistencyStorageInfoPtr->getUri(instanceSpecifier);
}

}  // namespace persistency

#endif  // MOCK_PERSISTENCY_STORAGE_INFO_H
