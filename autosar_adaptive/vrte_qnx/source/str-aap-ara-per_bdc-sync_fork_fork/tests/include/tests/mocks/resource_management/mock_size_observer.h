/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_SIZE_OBSERVER_H
#define MOCK_SIZE_OBSERVER_H

#include "resource_management/size_observer.h"

#include <gmock/gmock.h>

using ara::core::Result;

using resource_management::RsvIdT;
using resource_management::RsvSizeT;
using resource_management::SizeObserver;
using resource_management::StorageSizeT;

class MockSizeObserver
{
public:
    MOCK_METHOD(Result<void>, valid, (), (const));

    MOCK_METHOD(StorageSizeT, getStorageSize, (), (const));
    MOCK_METHOD(Result<RsvIdT>, reserveStorage, (RsvSizeT));
    MOCK_METHOD(Result<RsvSizeT>, confirmStorage, (RsvIdT));
    MOCK_METHOD(Result<void>, cancelStorage, (RsvIdT));
    MOCK_METHOD(void, reset, ());
};

MockSizeObserver* mockSizeObserverPtr = nullptr;

namespace resource_management
{

SizeObserver::SizeObserver(const config::Storage&)
{ }

Result<void>
SizeObserver::valid() const
{
    return mockSizeObserverPtr->valid();
}

StorageSizeT
SizeObserver::getStorageSize() const
{
    return mockSizeObserverPtr->getStorageSize();
}

Result<RsvIdT>
SizeObserver::reserveStorage(RsvSizeT size)
{
    return mockSizeObserverPtr->reserveStorage(size);
}

Result<RsvSizeT>
SizeObserver::confirmStorage(RsvIdT id)
{
    return mockSizeObserverPtr->confirmStorage(id);
}

Result<void>
SizeObserver::cancelStorage(RsvIdT id)
{
    return mockSizeObserverPtr->cancelStorage(id);
}

void
SizeObserver::reset()
{
    return mockSizeObserverPtr->reset();
}

static bool makeSizeObserverWorks = true;

std::shared_ptr<SizeObserver>
makeSizeObserver(const config::Storage& cfg)
{
    if (makeSizeObserverWorks)
    {
        return std::make_shared<SizeObserver>(cfg);
    }
    else
    {
        return nullptr;
    }
}

}  // namespace resource_management

#endif  // MOCK_SIZE_OBSERVER_H
