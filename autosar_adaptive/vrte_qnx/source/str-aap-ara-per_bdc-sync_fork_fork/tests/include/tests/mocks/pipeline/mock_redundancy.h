/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_REDUNDANCY_H
#define MOCK_REDUNDANCY_H

#include "pipeline/redundancy.h"

#include "ara/core/pmr/memory_resource.h"

#include <gmock/gmock.h>

using ara::core::Result;

using pipeline::CIDriver;
using pipeline::CIPipe;
using pipeline::PipeIoctl;

class MockRedundancy
{
public:
    MOCK_METHOD(Result<void>, connectDriver, (std::shared_ptr<CIDriver>));
    MOCK_METHOD(Result<void>, connectPipe, (std::unique_ptr<CIPipe>));
    MOCK_METHOD(Result<bool>, getRecoveredFlag, ());
    MOCK_METHOD(Result<void>, clearRecoveredFlag, ());

    MOCK_METHOD(Result<std::uint32_t>, read, (std::uint8_t*, std::uint32_t, CheckValidity));
    MOCK_METHOD(Result<std::uint32_t>, write, (std::uint8_t*, std::uint32_t, std::uint32_t, CheckValidity));
    MOCK_METHOD(Result<std::uint32_t>, recover, (std::uint8_t*, std::uint32_t));
    MOCK_METHOD(Result<void>, seek_p, (std::uint32_t));
    MOCK_METHOD(Result<std::uint32_t>, tell_p, ());
    MOCK_METHOD(Result<void>, ioctl, (PipeIoctl, void*));

    MOCK_METHOD(Result<void>, parseConfig, (const config::Storage&));
};

MockRedundancy* mockRedundancy = nullptr;

namespace pipeline
{

Redundancy::Redundancy(const ara::core::pmr::polymorphic_allocator<void>& alloc)
{ }

Result<void>
Redundancy::connectDriver(std::shared_ptr<CIDriver> driver)
{
    return mockRedundancy->connectDriver(driver);
}

Result<void>
Redundancy::connectPipe(std::unique_ptr<CIPipe> pipe)
{
    return mockRedundancy->connectPipe(std::move(pipe));
}

Result<bool>
Redundancy::getRecoveredFlag()
{
    return mockRedundancy->getRecoveredFlag();
}

Result<void>
Redundancy::clearRecoveredFlag()
{
    return mockRedundancy->clearRecoveredFlag();
}

Result<std::uint32_t>
Redundancy::read(std::uint8_t* block, std::uint32_t blockId, CheckValidity checkValidity)
{
    return mockRedundancy->read(block, blockId, checkValidity);
}

Result<std::uint32_t>
Redundancy::write(std::uint8_t* block, std::uint32_t blockId, std::uint32_t datasize, CheckValidity checkValidity)
{
    return mockRedundancy->write(block, blockId, datasize, checkValidity);
}

Result<std::uint32_t>
Redundancy::recover(std::uint8_t* block, std::uint32_t blockId)
{
    return mockRedundancy->recover(block, blockId);
}

Result<void>
Redundancy::seek_p(std::uint32_t blockId)
{
    return mockRedundancy->seek_p(blockId);
}

Result<std::uint32_t>
Redundancy::tell_p()
{
    return mockRedundancy->tell_p();
}

Result<void>
Redundancy::ioctl(PipeIoctl cmd, void* args)
{
    return mockRedundancy->ioctl(cmd, args);
}

Result<void>
Redundancy::parseConfig(const config::Storage& storageConfig)
{
    return mockRedundancy->parseConfig(storageConfig);
}

}  // namespace pipeline

#endif  // MOCK_REDUNDANCY_H
