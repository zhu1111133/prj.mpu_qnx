/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_CBLOCKDRIVER_H
#define MOCK_CBLOCKDRIVER_H

#include "pipeline/blockdriver.h"

#include <gmock/gmock.h>

using ara::core::Result;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;

using pipeline::CIDriver;
using pipeline::ExtnOpenMode;

class MockCBlockDriver
{
public:
    MOCK_METHOD(Result<void>, open, ());
    MOCK_METHOD(Result<void>, reopen, (const ExtnOpenMode&));
    MOCK_METHOD(Result<void>, close, ());

    MOCK_METHOD(Result<std::uint32_t>, read, (std::int32_t, std::uint8_t*, std::uint32_t));
    MOCK_METHOD(Result<std::uint32_t>, write, (std::int32_t, std::uint8_t*, std::uint32_t, std::uint32_t));

    MOCK_METHOD(Result<void>, sync, ());
    MOCK_METHOD(Result<std::uint32_t>, tell, ());
    MOCK_METHOD(Result<void>, seek, (std::uint32_t));

    MOCK_METHOD(Result<Vector<CIDriver::FileInfo>>, getFilesInfo, ());
    MOCK_METHOD(const String&, getPathName, (), (const));
    MOCK_METHOD(std::uint64_t, getExtendedSize, (std::uint64_t), (const));
};

MockCBlockDriver* mockCBlockDriverPtr = nullptr;

namespace pipeline
{

CBlockDriver::CBlockDriver(StringView, const ExtnOpenMode&)
{ }

CBlockDriver::~CBlockDriver()
{ }

Result<void>
CBlockDriver::open()
{
    return mockCBlockDriverPtr->open();
}

Result<void>
CBlockDriver::reopen(const ExtnOpenMode& openMode)
{
    return mockCBlockDriverPtr->reopen(openMode);
}

Result<void>
CBlockDriver::close()
{
    return mockCBlockDriverPtr->close();
}

Result<std::uint32_t>
CBlockDriver::read(std::int32_t index, std::uint8_t* block, std::uint32_t blockId)
{
    return mockCBlockDriverPtr->read(index, block, blockId);
}

Result<std::uint32_t>
CBlockDriver::write(std::int32_t index, std::uint8_t* block, std::uint32_t blockId, std::uint32_t dataSize)
{
    return mockCBlockDriverPtr->write(index, block, blockId, dataSize);
}

Result<void>
CBlockDriver::sync()
{
    return mockCBlockDriverPtr->sync();
}

Result<std::uint32_t>
CBlockDriver::tell()
{
    return mockCBlockDriverPtr->tell();
}

Result<void>
CBlockDriver::seek(std::uint32_t blockId)
{
    return mockCBlockDriverPtr->seek(blockId);
}

Result<Vector<CIDriver::FileInfo>>
CBlockDriver::getFilesInfo()
{
    return mockCBlockDriverPtr->getFilesInfo();
}

const String&
CBlockDriver::getPathName() const
{
    return mockCBlockDriverPtr->getPathName();
}

std::uint64_t
CBlockDriver::getExtendedSize(std::uint64_t masterFileSize) const
{
    return mockCBlockDriverPtr->getExtendedSize(masterFileSize);
}

}  // namespace pipeline

#endif  // MOCK_CBLOCKDRIVER_H
