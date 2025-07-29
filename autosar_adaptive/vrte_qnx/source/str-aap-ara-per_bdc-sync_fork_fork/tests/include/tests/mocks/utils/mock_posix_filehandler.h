/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_POSIX_FILEHANDLER_H
#define MOCK_POSIX_FILEHANDLER_H

#include "utils/posix_filehandler.h"

#include <gmock/gmock.h>

using ara::core::Result;
using ara::core::Span;

using utils::ExtnOpenMode;
using utils::PosixFileHandler;

class MockPosixFileHandler
{
public:
    MOCK_METHOD(Result<void>, Open, (const utils::pmr::String&, ExtnOpenMode));
    MOCK_METHOD(Result<void>, Close, ());
    MOCK_METHOD(Result<std::uint32_t>, Read, (Span<char>), (const));
    MOCK_METHOD(Result<std::uint32_t>, Read, (Span<uint8_t>), (const));
    MOCK_METHOD(Result<std::uint32_t>, Write, (Span<const char>), (const));
    MOCK_METHOD(Result<std::uint32_t>, Write, (Span<const uint8_t>), (const));
    MOCK_METHOD(Result<std::uint64_t>, Seek, (PosixFileHandler::Origin, std::int64_t), (const));
    MOCK_METHOD(Result<void>, Flush, (), (const));
};

static MockPosixFileHandler* mockPosixFileHandlerPtr = nullptr;

namespace utils
{

PosixFileHandler::PosixFileHandler(const utils::pmr::String&, ExtnOpenMode)
{ }

PosixFileHandler::~PosixFileHandler()
{ }

Result<void>
PosixFileHandler::Open(const utils::pmr::String& path, ExtnOpenMode openMode)
{
    return mockPosixFileHandlerPtr->Open(path, openMode);
}

Result<void>
PosixFileHandler::Close()
{
    return mockPosixFileHandlerPtr->Close();
}

Result<std::uint32_t>
PosixFileHandler::Read(Span<char> s) const
{
    return mockPosixFileHandlerPtr->Read(s);
}

Result<std::uint32_t>
PosixFileHandler::Read(Span<uint8_t> s) const
{
    return mockPosixFileHandlerPtr->Read(s);
}

Result<std::uint32_t>
PosixFileHandler::Write(Span<const char> s) const
{
    return mockPosixFileHandlerPtr->Write(s);
}

Result<std::uint32_t>
PosixFileHandler::Write(Span<const uint8_t> s) const
{
    return mockPosixFileHandlerPtr->Write(s);
}

Result<std::uint64_t>
PosixFileHandler::Seek(Origin origin, std::int64_t offset) const
{
    return mockPosixFileHandlerPtr->Seek(origin, offset);
}

Result<void>
PosixFileHandler::Flush() const
{
    return mockPosixFileHandlerPtr->Flush();
}

}  // namespace utils

#endif  // MOCK_POSIX_FILEHANDLER_H
