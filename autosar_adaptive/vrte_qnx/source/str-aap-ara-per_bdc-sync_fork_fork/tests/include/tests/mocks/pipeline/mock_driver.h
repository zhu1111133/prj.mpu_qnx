/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CDRIVER_H
#define MOCK_CDRIVER_H

#include "pipeline/idriver.h"

#include <gmock/gmock.h>

using utils::ExtnOpenMode;

class MockCDriver : public pipeline::CIDriver
{
public:
    MOCK_METHOD(ara::core::Result<void>, open, (), (override));
    MOCK_METHOD(ara::core::Result<void>, reopen, (const ExtnOpenMode&), (override));
    MOCK_METHOD(ara::core::Result<void>, close, (), (override));

    MOCK_METHOD(ara::core::Result<std::uint32_t>, read, (std::int32_t, std::uint8_t*, std::uint32_t), (override));
    MOCK_METHOD(ara::core::Result<std::uint32_t>, write, (std::int32_t, std::uint8_t*, std::uint32_t, std::uint32_t), (override));

    MOCK_METHOD(ara::core::Result<void>, sync, (), (override));
    MOCK_METHOD(ara::core::Result<void>, seek, (std::uint32_t), (override));
    MOCK_METHOD(ara::core::Result<std::uint32_t>, tell, (), (override));

    MOCK_METHOD(ara::core::Result<utils::pmr::Vector<FileInfo>>, getFilesInfo, (), (override));
    MOCK_METHOD(const utils::pmr::String&, getPathName, (), (const, override));
    MOCK_METHOD(void, addDummyFile, (int32_t), (override));
};

#endif  // MOCK_CDRIVER_H
