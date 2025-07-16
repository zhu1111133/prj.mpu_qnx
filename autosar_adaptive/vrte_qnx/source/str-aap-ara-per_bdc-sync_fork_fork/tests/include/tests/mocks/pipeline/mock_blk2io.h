/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_BLK2IO_H
#define MOCK_BLK2IO_H

#include "pipeline/blk2io.h"
#include "utils/pmr.h"

#include <gmock/gmock.h>

using ara::core::Byte;
using ara::core::Result;
using ara::core::Span;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;

using ara::per::Origin;
using ara::per::ReadWriteAccessor;

using pipeline::CIDriver;
using pipeline::CIPipe;
using pipeline::PipeIoctl;

class MockBlk2Io
{
public:
    MOCK_METHOD(Result<void>, connectDriver, (std::shared_ptr<CIDriver>));
    MOCK_METHOD(Result<void>, connectPipe, (std::unique_ptr<CIPipe>));
    MOCK_METHOD(Result<std::uint32_t>, PipeReadFwd, (std::uint8_t*, std::uint32_t));
    MOCK_METHOD(Result<std::uint32_t>, PipeWriteFwd, (std::uint8_t*, std::uint32_t, std::uint32_t));
    MOCK_METHOD(Result<void>, PipeIoctlFwd, (PipeIoctl));
    MOCK_METHOD(Result<bool>, getRecoveredFlag, ());
    MOCK_METHOD(Result<void>, clearRecoveredFlag, ());
    MOCK_METHOD(uint64_t, GetFileContentSize, (), (const, noexcept));

    MOCK_METHOD(Result<std::uint32_t>, read, (std::uint8_t*, std::uint32_t, CheckValidity));
    MOCK_METHOD(Result<std::uint32_t>, write, (std::uint8_t*, std::uint32_t, std::uint32_t, CheckValidity));
    MOCK_METHOD(Result<std::uint32_t>, recover, (std::uint8_t*, std::uint32_t));
    MOCK_METHOD(Result<void>, seek_p, (std::uint32_t));
    MOCK_METHOD(Result<std::uint32_t>, tell_p, ());
    MOCK_METHOD(Result<void>, ioctl, (PipeIoctl, void*));

    MOCK_METHOD(Result<void>, WriteText, (StringView), (noexcept));
    MOCK_METHOD(Result<void>, WriteBinary, (Span<const Byte>), (noexcept));
    MOCK_METHOD(Result<void>, SyncToFile, (), (noexcept));
    MOCK_METHOD(Result<void>, SyncToFileImpl, (CheckValidity), (noexcept));
    MOCK_METHOD(ReadWriteAccessor&, _op_lshift, (StringView), (noexcept));

    MOCK_METHOD(Result<char>, PeekChar, (), (const, noexcept));
    MOCK_METHOD(Result<Byte>, PeekByte, (), (const, noexcept));
    MOCK_METHOD(Result<char>, GetChar, (), (noexcept));
    MOCK_METHOD(Result<Byte>, GetByte, (), (noexcept));

    MOCK_METHOD(Result<String>, RecoverData, (), (noexcept));
    MOCK_METHOD(Result<String>, ReadLine, (char), (noexcept));
    MOCK_METHOD(Result<String>, ReadText, (), (noexcept));
    MOCK_METHOD(Result<String>, ReadText, (std::uint64_t), (noexcept));
    MOCK_METHOD(Result<Vector<Byte>>, ReadBinary, (), (noexcept));
    MOCK_METHOD(Result<Vector<Byte>>, ReadBinary, (std::uint64_t), (noexcept));

    MOCK_METHOD(std::uint64_t, GetPosition, (), (const, noexcept));
    MOCK_METHOD(Result<void>, SetPosition, (std::uint64_t), (noexcept));
    MOCK_METHOD(Result<std::uint64_t>, MovePosition, (Origin, std::int64_t), (noexcept));

    MOCK_METHOD(Result<void>, SetFileSize, (std::uint64_t), (noexcept));
    MOCK_METHOD(std::uint64_t, GetSize, (), (const, noexcept));
    MOCK_METHOD(bool, IsEof, (), (const, noexcept));
};

MockBlk2Io* mockBlk2IoPtr = nullptr;

namespace pipeline
{

CBlk2Io::CBlk2Io(ara::core::StringView, const utils::ExtnOpenMode&, const ara::core::pmr::polymorphic_allocator<void>& allocator) : m_nextPipeError(0U)
{ }

CBlk2Io::~CBlk2Io()
{ }

Result<void>
CBlk2Io::connectDriver(std::shared_ptr<CIDriver> driver)
{
    return mockBlk2IoPtr->connectDriver(driver);
}

Result<void>
CBlk2Io::connectPipe(std::unique_ptr<CIPipe> pipe)
{
    return mockBlk2IoPtr->connectPipe(std::move(pipe));
}

Result<std::uint32_t>
CBlk2Io::PipeReadFwd(uint8_t* block, uint32_t blockId)
{
    return mockBlk2IoPtr->PipeReadFwd(block, blockId);
}

Result<std::uint32_t>
CBlk2Io::PipeWriteFwd(uint8_t* block, uint32_t blockId, uint32_t dataSize)
{
    return mockBlk2IoPtr->PipeWriteFwd(block, blockId, dataSize);
}

Result<void>
CBlk2Io::PipeIoctlFwd(pipeline::PipeIoctl cmd)
{
    return mockBlk2IoPtr->PipeIoctlFwd(cmd);
}

Result<bool>
CBlk2Io::getRecoveredFlag()
{
    return mockBlk2IoPtr->getRecoveredFlag();
}

Result<void>
CBlk2Io::clearRecoveredFlag()
{
    return mockBlk2IoPtr->clearRecoveredFlag();
}

uint64_t
CBlk2Io::GetFileContentSize() const noexcept
{
    return mockBlk2IoPtr->GetFileContentSize();
}

Result<std::uint32_t>
CBlk2Io::read(std::uint8_t* block, std::uint32_t blockId, CheckValidity checkValidity)
{
    return mockBlk2IoPtr->read(block, blockId, checkValidity);
}

Result<std::uint32_t>
CBlk2Io::write(std::uint8_t* block, std::uint32_t blockId, std::uint32_t dataSize, CheckValidity checkValidity)
{
    return mockBlk2IoPtr->write(block, blockId, dataSize, checkValidity);
}

Result<std::uint32_t>
CBlk2Io::recover(std::uint8_t* block, std::uint32_t blockId)
{
    return mockBlk2IoPtr->recover(block, blockId);
}

Result<void>
CBlk2Io::seek_p(std::uint32_t blockId)
{
    return mockBlk2IoPtr->seek_p(blockId);
}

Result<std::uint32_t>
CBlk2Io::tell_p()
{
    return mockBlk2IoPtr->tell_p();
}

Result<void>
CBlk2Io::ioctl(PipeIoctl cmd, void* args)
{
    return mockBlk2IoPtr->ioctl(cmd, args);
}

Result<void>
CBlk2Io::WriteText(StringView sv) noexcept
{
    return mockBlk2IoPtr->WriteText(sv);
}

Result<void>
CBlk2Io::WriteBinary(Span<const Byte> bytes) noexcept
{
    return mockBlk2IoPtr->WriteBinary(bytes);
}

Result<void>
CBlk2Io::SyncToFile() noexcept
{
    return mockBlk2IoPtr->SyncToFile();
}

Result<void>
CBlk2Io::SyncToFileImpl(CheckValidity checkValidity) noexcept
{
    return mockBlk2IoPtr->SyncToFileImpl(checkValidity);
}

ReadWriteAccessor&
CBlk2Io::operator<<(StringView string) noexcept
{
    return mockBlk2IoPtr->_op_lshift(string);
}

Result<char>
CBlk2Io::PeekChar() const noexcept
{
    return mockBlk2IoPtr->PeekChar();
}

Result<Byte>
CBlk2Io::PeekByte() const noexcept
{
    return mockBlk2IoPtr->PeekByte();
}

Result<char>
CBlk2Io::GetChar() noexcept
{
    return mockBlk2IoPtr->GetChar();
}

Result<Byte>
CBlk2Io::GetByte() noexcept
{
    return mockBlk2IoPtr->GetByte();
}

Result<String>
CBlk2Io::RecoverData() noexcept
{
    return mockBlk2IoPtr->RecoverData();
}

Result<String>
CBlk2Io::ReadLine(char delim) noexcept
{
    return mockBlk2IoPtr->ReadLine(delim);
}

Result<String>
CBlk2Io::ReadText() noexcept
{
    return mockBlk2IoPtr->ReadText();
}

Result<String>
CBlk2Io::ReadText(std::uint64_t n) noexcept
{
    return mockBlk2IoPtr->ReadText(n);
}

Result<Vector<Byte>>
CBlk2Io::ReadBinary() noexcept
{
    return mockBlk2IoPtr->ReadBinary();
}

Result<Vector<Byte>>
CBlk2Io::ReadBinary(std::uint64_t n) noexcept
{
    return mockBlk2IoPtr->ReadBinary(n);
}

std::uint64_t
CBlk2Io::GetPosition() const noexcept
{
    return mockBlk2IoPtr->GetPosition();
}

Result<void>
CBlk2Io::SetPosition(std::uint64_t position) noexcept
{
    return mockBlk2IoPtr->SetPosition(position);
}

Result<std::uint64_t>
CBlk2Io::MovePosition(Origin origin, std::int64_t offset) noexcept
{
    return mockBlk2IoPtr->MovePosition(origin, offset);
}

Result<void>
CBlk2Io::SetFileSize(std::uint64_t size) noexcept
{
    return mockBlk2IoPtr->SetFileSize(size);
}

std::uint64_t
CBlk2Io::GetSize() const noexcept
{
    return mockBlk2IoPtr->GetSize();
}

bool
CBlk2Io::IsEof() const noexcept
{
    return mockBlk2IoPtr->IsEof();
}

}  // namespace pipeline

#endif  // MOCK_BLK2IO_H
