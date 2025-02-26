/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CPIPE_H
#define MOCK_CPIPE_H

#include "pipeline/pipe.h"

#include <gmock/gmock.h>

using ara::core::Result;

using pipeline::CIDriver;
using pipeline::CIPipe;
using pipeline::PipeIoctl;

class MockCIPipe : public CIPipe
{
public:
    MOCK_METHOD(Result<void>, connectDriver, (std::shared_ptr<CIDriver>), (override));
    MOCK_METHOD(Result<void>, connectPipe, (std::unique_ptr<CIPipe>), (override));
    MOCK_METHOD(Result<bool>, getRecoveredFlag, (), (override));
    MOCK_METHOD(Result<void>, clearRecoveredFlag, (), (override));
    MOCK_METHOD(std::uint64_t, getExtendedSize, (std::uint64_t), (const, override));

    MOCK_METHOD(Result<std::uint32_t>, read, (std::uint8_t*, std::uint32_t), (override));
    MOCK_METHOD(Result<std::uint32_t>, write, (std::uint8_t*, std::uint32_t, std::uint32_t), (override));
    MOCK_METHOD(Result<std::uint32_t>, recover, (std::uint8_t*, std::uint32_t), (override));
    MOCK_METHOD(Result<void>, seek_p, (std::uint32_t), (override));
    MOCK_METHOD(Result<std::uint32_t>, tell_p, (), (override));
    MOCK_METHOD(Result<void>, ioctl, (PipeIoctl, void*), (override));
};

#endif  // MOCK_CPIPE_H
