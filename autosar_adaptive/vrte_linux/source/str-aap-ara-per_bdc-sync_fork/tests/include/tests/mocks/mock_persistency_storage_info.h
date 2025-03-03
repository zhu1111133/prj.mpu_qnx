/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_PERSISTENCY_STORAGE_INFO_H
#define MOCK_PERSISTENCY_STORAGE_INFO_H

#include "persistency/persistency_storage_info.h"

#include <gmock/gmock.h>

using ara::core::InstanceSpecifier;
using ara::core::Result;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;

using persistency::PersistencyStorageInfo;

class MockPersistencyStorageInfo
{
public:
    MOCK_METHOD(Result<std::shared_ptr<PersistencyStorageInfo>>, getStorageListHandle, ());

    MOCK_METHOD(Result<Vector<String>>, getAllListKeys, (), (const));
    MOCK_METHOD(Result<bool>, hasStorageInfo, (const InstanceSpecifier&), (const));

    MOCK_METHOD(void, setStorageInfo, (const config::Storage&, String, String), (noexcept));
    MOCK_METHOD(Result<void>, loadListFromStorage, ());
    MOCK_METHOD(Result<void>, syncListToStorage, ());
    MOCK_METHOD(Result<void>, remove, (const InstanceSpecifier&));
    MOCK_METHOD(Result<void>, clear, ());

    MOCK_METHOD(Result<String>, getExecVersion, (const InstanceSpecifier&), (const));
    MOCK_METHOD(Result<String>, getSwcVersion, (const InstanceSpecifier&), (const));
    MOCK_METHOD(Result<String>, getUri, (const InstanceSpecifier&), (const));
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

Result<Vector<String>>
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
                                       String executableVersion,
                                       String softwareClusterVersion) noexcept
{
    return mockPersistencyStorageInfoPtr->setStorageInfo(storageConfig, executableVersion, softwareClusterVersion);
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

Result<String>
PersistencyStorageInfo::getExecVersion(const InstanceSpecifier& instanceSpecifier) const
{
    return mockPersistencyStorageInfoPtr->getExecVersion(instanceSpecifier);
}

Result<String>
PersistencyStorageInfo::getSwcVersion(const InstanceSpecifier& instanceSpecifier) const
{
    return mockPersistencyStorageInfoPtr->getSwcVersion(instanceSpecifier);
}

Result<String>
PersistencyStorageInfo::getUri(const InstanceSpecifier& instanceSpecifier) const
{
    return mockPersistencyStorageInfoPtr->getUri(instanceSpecifier);
}

}  // namespace persistency

#endif  // MOCK_PERSISTENCY_STORAGE_INFO_H
