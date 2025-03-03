/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_PERSISTENCY_H
#define MOCK_PERSISTENCY_H

#include "persistency/persistency.h"

#include <gmock/gmock.h>

using ara::core::InstanceSpecifier;
using ara::core::Result;

class MockPersistency
{
public:
    MOCK_METHOD(Result<void>, initialize, ());
    MOCK_METHOD(Result<void>, deinitialize, ());
    MOCK_METHOD(bool, isInitialized, ());

    MOCK_METHOD(Result<bool>, loadConfig, ());
    MOCK_METHOD(void, unloadConfig, ());

    MOCK_METHOD(Result<void>, installStorage, (const InstanceSpecifier&, CheckValidity), (noexcept));
    MOCK_METHOD(Result<void>, installAllStorages, (), (noexcept));
};

MockPersistency* mockPersistencyPtr = nullptr;

namespace persistency
{

Result<void>
Persistency::initialize()
{
    return mockPersistencyPtr->initialize();
}

Result<void>
Persistency::deinitialize()
{
    return mockPersistencyPtr->deinitialize();
}

bool
Persistency::isInitialized()
{
    return mockPersistencyPtr->isInitialized();
}

Result<bool>
Persistency::loadConfig()
{
    return mockPersistencyPtr->loadConfig();
}

void
Persistency::unloadConfig()
{
    mockPersistencyPtr->unloadConfig();
}

Result<void>
Persistency::installStorage(const InstanceSpecifier& storage, CheckValidity checkValidity) noexcept
{
    return mockPersistencyPtr->installStorage(storage, checkValidity);
}

Result<void>
Persistency::installAllStorages() noexcept
{
    return mockPersistencyPtr->installAllStorages();
}

}  // namespace persistency

#endif  // MOCK_PERSISTENCY_H
