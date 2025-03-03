/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CDRIVER_H
#define MOCK_CDRIVER_H

#include "pipeline/idriver.h"

#include <gmock/gmock.h>

using ara::core::Result;
using ara::core::String;
using ara::core::Vector;

using pipeline::ExtnOpenMode;

class MockCDriver : public pipeline::CIDriver
{
public:
    MOCK_METHOD(Result<void>, open, (), (override));
    MOCK_METHOD(Result<void>, reopen, (const ExtnOpenMode&), (override));
    MOCK_METHOD(Result<void>, close, (), (override));

    MOCK_METHOD(Result<std::uint32_t>, read, (std::int32_t, std::uint8_t*, std::uint32_t), (override));
    MOCK_METHOD(Result<std::uint32_t>, write, (std::int32_t, std::uint8_t*, std::uint32_t, std::uint32_t), (override));

    MOCK_METHOD(Result<void>, sync, (), (override));
    MOCK_METHOD(Result<void>, seek, (std::uint32_t), (override));
    MOCK_METHOD(Result<std::uint32_t>, tell, (), (override));

    MOCK_METHOD(Result<Vector<FileInfo>>, getFilesInfo, (), (override));
    MOCK_METHOD(const String&, getPathName, (), (const, override));
    MOCK_METHOD(std::uint64_t, getExtendedSize, (std::uint64_t), (const, override));
};

#endif  // MOCK_CDRIVER_H
