/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CBLOCKDRIVER_H
#define MOCK_CBLOCKDRIVER_H

#include "pipeline/blockdriver.h"
#include "ara/core/pmr/memory_resource.h"

#include <gmock/gmock.h>

using pipeline::CIDriver;
using utils::ExtnOpenMode;

class MockCBlockDriver
{
public:
    MOCK_METHOD(ara::core::Result<void>, open, ());
    MOCK_METHOD(ara::core::Result<void>, reopen, (const ExtnOpenMode&));
    MOCK_METHOD(ara::core::Result<void>, close, ());

    MOCK_METHOD(ara::core::Result<std::uint32_t>, read, (std::int32_t, std::uint8_t*, std::uint32_t));
    MOCK_METHOD(ara::core::Result<std::uint32_t>, write, (std::int32_t, std::uint8_t*, std::uint32_t, std::uint32_t));

    MOCK_METHOD(ara::core::Result<void>, sync, ());
    MOCK_METHOD(ara::core::Result<std::uint32_t>, tell, ());
    MOCK_METHOD(ara::core::Result<void>, seek, (std::uint32_t));

    MOCK_METHOD(ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>, getFilesInfo, ());
    MOCK_METHOD(const utils::pmr::String&, getPathName, (), (const));
    MOCK_METHOD(void, addDummyFile, (int32_t), ());
};

MockCBlockDriver* mockCBlockDriverPtr = nullptr;

namespace pipeline
{

CBlockDriver::CBlockDriver(ara::core::StringView, const ExtnOpenMode&, const ara::core::pmr::polymorphic_allocator<void>& allocator)
{ }

CBlockDriver::~CBlockDriver()
{ }

ara::core::Result<void>
CBlockDriver::open()
{
    return mockCBlockDriverPtr->open();
}

ara::core::Result<void>
CBlockDriver::reopen(const ExtnOpenMode& openMode)
{
    return mockCBlockDriverPtr->reopen(openMode);
}

ara::core::Result<void>
CBlockDriver::close()
{
    return mockCBlockDriverPtr->close();
}

ara::core::Result<std::uint32_t>
CBlockDriver::read(std::int32_t index, std::uint8_t* block, std::uint32_t blockId)
{
    return mockCBlockDriverPtr->read(index, block, blockId);
}

ara::core::Result<std::uint32_t>
CBlockDriver::write(std::int32_t index, std::uint8_t* block, std::uint32_t blockId, std::uint32_t dataSize)
{
    return mockCBlockDriverPtr->write(index, block, blockId, dataSize);
}

ara::core::Result<void>
CBlockDriver::sync()
{
    return mockCBlockDriverPtr->sync();
}

ara::core::Result<std::uint32_t>
CBlockDriver::tell()
{
    return mockCBlockDriverPtr->tell();
}

ara::core::Result<void>
CBlockDriver::seek(std::uint32_t blockId)
{
    return mockCBlockDriverPtr->seek(blockId);
}

ara::core::Result<utils::pmr::Vector<CIDriver::FileInfo>>
CBlockDriver::getFilesInfo()
{
    return mockCBlockDriverPtr->getFilesInfo();
}

const utils::pmr::String&
CBlockDriver::getPathName() const
{
    return mockCBlockDriverPtr->getPathName();
}

void
CBlockDriver::addDummyFile(int32_t index)
{
    return mockCBlockDriverPtr->addDummyFile(index);
}

}  // namespace pipeline

#endif  // MOCK_CBLOCKDRIVER_H
