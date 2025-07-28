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
    MOCK_METHOD(Optional<std::shared_ptr<IPersistencyFileStorage>>, getFs, (const config::FileStorage&), (noexcept));
    MOCK_METHOD(Optional<std::shared_ptr<IPersistencyFileStorage>>, getFs, (const InstanceSpecifier&), (noexcept));
    MOCK_METHOD(Optional<std::shared_ptr<IPersistencyFileStorage>>, getFs, (StringView), (noexcept));
    MOCK_METHOD(const PersistencyContainer::FsMapT&, getFsMap, (), (noexcept));
    MOCK_METHOD(void, setFs, (const config::FileStorage&, const std::shared_ptr<IPersistencyFileStorage>&), (noexcept));

    MOCK_METHOD(Optional<std::shared_ptr<IPersistencyKvsStorage>>, getKvs, (const config::KeyValueStorage&), (noexcept));
    MOCK_METHOD(Optional<std::shared_ptr<IPersistencyKvsStorage>>, getKvs, (const InstanceSpecifier&), (noexcept));
    MOCK_METHOD(Optional<std::shared_ptr<IPersistencyKvsStorage>>, getKvs, (StringView), (noexcept));
    MOCK_METHOD(const PersistencyContainer::KvsMapT&, getKvsMap, (), (noexcept));
    MOCK_METHOD(void, setKvs, (const config::KeyValueStorage&, const std::shared_ptr<IPersistencyKvsStorage>&), (noexcept));

    MOCK_METHOD(void, clear, (), (noexcept));
};

MockPersistencyContainer* mockPersistencyContainerPtr = nullptr;

namespace persistency
{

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

void
PersistencyContainer::setFs(const config::FileStorage& fsConfig, const FsMapT::mapped_type& fs) noexcept
{
    return mockPersistencyContainerPtr->setFs(fsConfig, fs);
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

const PersistencyContainer::KvsMapT&
PersistencyContainer::getKvsMap() noexcept
{
    return mockPersistencyContainerPtr->getKvsMap();
}

void
PersistencyContainer::setKvs(const config::KeyValueStorage& kvsConfig, const KvsMapT::mapped_type& kvs) noexcept
{
    return mockPersistencyContainerPtr->setKvs(kvsConfig, kvs);
}

void
PersistencyContainer::clear() noexcept
{
    return mockPersistencyContainerPtr->clear();
}

PersistencyContainer::FsMapT PersistencyContainer::persistencyFsMap;
PersistencyContainer::KvsMapT PersistencyContainer::persistencyKvsMap;

}  // namespace persistency

#endif  // MOCK_PERSISTENCY_CONTAINER_H
