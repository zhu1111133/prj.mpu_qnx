/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_IPIPE_MEDIATOR_H
#define MOCK_IPIPE_MEDIATOR_H

#include "pipeline/ipipe_mediator.h"

#include <gmock/gmock.h>

using ara::core::Result;

using pipeline::IPipeMediator;
using pipeline::PipeIoctl;

class MockIPipeMediator : public IPipeMediator
{
public:
    MOCK_METHOD(Result<std::uint32_t>, PipeReadFwd, (std::uint8_t*, std::uint32_t), (override));
    MOCK_METHOD(Result<std::uint32_t>, PipeWriteFwd, (std::uint8_t*, std::uint32_t, std::uint32_t), (override));
    MOCK_METHOD(Result<void>, PipeIoctlFwd, (PipeIoctl), (override));
    MOCK_METHOD(uint64_t, GetFileContentSize, (), (const, noexcept, override));
};

#endif  // MOCK_IPIPE_MEDIATOR_H
