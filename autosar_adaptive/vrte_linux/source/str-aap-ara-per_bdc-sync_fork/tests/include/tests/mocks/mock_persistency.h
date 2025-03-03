/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_PERSISTENCY_H
#define MOCK_PERSISTENCY_H

#include "persistency/persistency.h"

#include <gmock/gmock.h>

using ara::core::Result;

class MockPersistency
{
public:
    MOCK_METHOD(Result<void>, initialize, ());
    MOCK_METHOD(Result<void>, deinitialize, ());
    MOCK_METHOD(bool, isInitialized, ());

    MOCK_METHOD(Result<bool>, loadConfig, (bool));
    MOCK_METHOD(void, unloadConfig, ());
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
Persistency::loadConfig(bool installStorages)
{
    return mockPersistencyPtr->loadConfig(installStorages);
}

void
Persistency::unloadConfig()
{
    mockPersistencyPtr->unloadConfig();
}

}  // namespace persistency

#endif  // MOCK_PERSISTENCY_H
