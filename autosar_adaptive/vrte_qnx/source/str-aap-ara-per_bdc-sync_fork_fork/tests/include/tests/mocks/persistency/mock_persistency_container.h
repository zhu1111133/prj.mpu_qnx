/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_PERSISTENCY_CONTAINER_H
#define MOCK_PERSISTENCY_CONTAINER_H

#include "persistency/persistency_container.h"

#include <gmock/gmock.h>

using ara::core::InstanceSpecifier;
using ara::core::Optional;
using ara::core::StringView;

using persistency::IPersistencyFileStorage;
using persistency::IPersistencyKvsStorage;
using persistency::PersistencyContainer;

class MockPersistencyContainer
{
public:
    MOCK_METHOD(bool, containsFs, (const InstanceSpecifier&), (noexcept));
    MOCK_METHOD(Optional<std::shared_ptr<IPersistencyFileStorage>>, getFs, (const config::FileStorage&), (noexcept));
    MOCK_METHOD(Optional<std::shared_ptr<IPersistencyFileStorage>>, getFs, (const InstanceSpecifier&), (noexcept));
    MOCK_METHOD(Optional<std::shared_ptr<IPersistencyFileStorage>>, getFs, (StringView), (noexcept));
    MOCK_METHOD(const PersistencyContainer::FsMapT&, getFsMap, (), (noexcept));
    MOCK_METHOD(ara::core::Result<void>, setFs, (const config::FileStorage&, const std::shared_ptr<IPersistencyFileStorage>&), (noexcept));

    MOCK_METHOD(bool, containsKvs, (const InstanceSpecifier&), (noexcept));
    MOCK_METHOD(Optional<std::shared_ptr<IPersistencyKvsStorage>>, getKvs, (const config::KeyValueStorage&), (noexcept));
    MOCK_METHOD(Optional<std::shared_ptr<IPersistencyKvsStorage>>, getKvs, (const InstanceSpecifier&), (noexcept));
    MOCK_METHOD(Optional<std::shared_ptr<IPersistencyKvsStorage>>, getKvs, (StringView), (noexcept));
    MOCK_METHOD(Optional<std::shared_ptr<IPersistencyKvsStorage>>, getKvs, (const std::shared_ptr<void>), (noexcept));
    MOCK_METHOD(const PersistencyContainer::KvsMapT&, getKvsMap, (), (noexcept));
    MOCK_METHOD(ara::core::Result<void>, setKvs, (const config::KeyValueStorage&, const std::shared_ptr<IPersistencyKvsStorage>&), (noexcept));

    MOCK_METHOD(void, clear, (), (noexcept));
};

MockPersistencyContainer* mockPersistencyContainerPtr = nullptr;

namespace persistency
{

bool
PersistencyContainer::containsFs(const InstanceSpecifier& fsSpecifier) noexcept
{
    return mockPersistencyContainerPtr->containsFs(fsSpecifier);
}

Optional<PersistencyContainer::FsMapT::mapped_type>
PersistencyContainer::getFs(const config::FileStorage& fsConfig) noexcept
{
    return mockPersistencyContainerPtr->getFs(fsConfig);
}

Optional<PersistencyContainer::FsMapT::mapped_type>
PersistencyContainer::getFs(const InstanceSpecifier& fsSpecifier) noexcept
{
    return mockPersistencyContainerPtr->getFs(fsSpecifier);
}

Optional<PersistencyContainer::FsMapT::mapped_type>
PersistencyContainer::getFs(StringView fsPortName) noexcept
{
    return mockPersistencyContainerPtr->getFs(fsPortName);
}

const PersistencyContainer::FsMapT&
PersistencyContainer::getFsMap() noexcept
{
    return mockPersistencyContainerPtr->getFsMap();
}

ara::core::Result<void>
PersistencyContainer::setFs(const config::FileStorage& fsConfig, const FsMapT::mapped_type& fs) noexcept
{
    return mockPersistencyContainerPtr->setFs(fsConfig, fs);
}

bool
PersistencyContainer::containsKvs(const InstanceSpecifier& kvsSpecifier) noexcept
{
    return mockPersistencyContainerPtr->containsKvs(kvsSpecifier);
}

Optional<PersistencyContainer::KvsMapT::mapped_type>
PersistencyContainer::getKvs(const config::KeyValueStorage& kvsConfig) noexcept
{
    return mockPersistencyContainerPtr->getKvs(kvsConfig);
}

Optional<PersistencyContainer::KvsMapT::mapped_type>
PersistencyContainer::getKvs(const InstanceSpecifier& kvsSpecifier) noexcept
{
    return mockPersistencyContainerPtr->getKvs(kvsSpecifier);
}

Optional<PersistencyContainer::KvsMapT::mapped_type>
PersistencyContainer::getKvs(StringView kvsPortName) noexcept
{
    return mockPersistencyContainerPtr->getKvs(kvsPortName);
}

Optional<PersistencyContainer::KvsMapT::mapped_type>
PersistencyContainer::getKvs(const std::shared_ptr<void> kvsImpl) noexcept
{
    return mockPersistencyContainerPtr->getKvs(kvsImpl);
}

const PersistencyContainer::KvsMapT&
PersistencyContainer::getKvsMap() noexcept
{
    return mockPersistencyContainerPtr->getKvsMap();
}

ara::core::Result<void>
PersistencyContainer::setKvs(const config::KeyValueStorage& kvsConfig, const KvsMapT::mapped_type& kvs) noexcept
{
    return mockPersistencyContainerPtr->setKvs(kvsConfig, kvs);
}

void
PersistencyContainer::clear() noexcept
{
    return mockPersistencyContainerPtr->clear();
}

}  // namespace persistency

#endif  // MOCK_PERSISTENCY_CONTAINER_H
