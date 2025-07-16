/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_READ_WRITE_ACCESSOR_IMPL_H
#define MOCK_READ_WRITE_ACCESSOR_IMPL_H

#include "ara/per/read_write_accessor_impl.h"

#include <gmock/gmock.h>

using ara::core::Byte;
using ara::core::Result;
using ara::core::Span;
using ara::core::StringView;
using ara::core::Vector;

using ara::per::Origin;

using file_storage::FileStateInfo;

using utils::ExtnOpenMode;

using resource_management::SizeObserver;

class MockReadWriteAccessorImpl
{
public:
    MOCK_METHOD(Result<void>,
                Init,
                (const utils::pmr::String&,
                 const ExtnOpenMode&,
                 const config::FileStorage&,
                 std::shared_ptr<SizeObserver>,
                 std::shared_ptr<FileStateInfo>,
                 CheckValidity,
                 bool));

    MOCK_METHOD(Result<void>, WriteText, (StringView), (noexcept));
    MOCK_METHOD(Result<void>, WriteBinary, (Span<const Byte>), (noexcept));
    MOCK_METHOD(Result<void>, SetFileSize, (std::uint64_t), (noexcept));
    MOCK_METHOD(Result<void>, SyncToFile, (), (noexcept));
    MOCK_METHOD(ara::per::ReadWriteAccessor&, _op_lshift, (StringView), (noexcept));

    MOCK_METHOD(Result<char>, GetChar, (), (noexcept));
    MOCK_METHOD(Result<Byte>, GetByte, (), (noexcept));
    MOCK_METHOD(Result<char>, PeekChar, (), (const, noexcept));
    MOCK_METHOD(Result<Byte>, PeekByte, (), (const, noexcept));

    MOCK_METHOD(Result<ara::core::String>, ReadText, (), (noexcept));
    MOCK_METHOD(Result<ara::core::String>, ReadText, (std::uint64_t), (noexcept));
    MOCK_METHOD(Result<Vector<Byte>>, ReadBinary, (), (noexcept));
    MOCK_METHOD(Result<Vector<Byte>>, ReadBinary, (std::uint64_t), (noexcept));
    MOCK_METHOD(Result<ara::core::String>, ReadLine, (char), (noexcept));

    MOCK_METHOD(std::uint64_t, GetPosition, (), (const, noexcept));
    MOCK_METHOD(Result<void>, SetPosition, (std::uint64_t), (noexcept));
    MOCK_METHOD(Result<std::uint64_t>, MovePosition, (Origin, std::int64_t), (noexcept));

    MOCK_METHOD(bool, IsEof, (), (const, noexcept));
    MOCK_METHOD(std::uint64_t, GetSize, (), (const, noexcept));
};

static MockReadWriteAccessorImpl* mockReadWriteAccessorImplptr = nullptr;

namespace ara
{
namespace per
{

ReadWriteAccessorImpl::~ReadWriteAccessorImpl()
{ }

Result<void>
ReadWriteAccessorImpl::Init(const utils::pmr::String& fileName,
                            const ExtnOpenMode& openMode,
                            const config::FileStorage& fsConfig,
                            std::shared_ptr<SizeObserver> sizeObserver,
                            std::shared_ptr<FileStateInfo> fileStateInfo,
                            CheckValidity checkValidity,
                            bool isAlreadyLocked)
{
    return mockReadWriteAccessorImplptr->Init(
        fileName, openMode, fsConfig, sizeObserver, fileStateInfo, checkValidity, isAlreadyLocked);
}

Result<void>
ReadWriteAccessorImpl::WriteText(StringView s) noexcept
{
    return mockReadWriteAccessorImplptr->WriteText(s);
}

Result<void>
ReadWriteAccessorImpl::WriteBinary(Span<const Byte> b) noexcept
{
    return mockReadWriteAccessorImplptr->WriteBinary(b);
}

Result<void>
ReadWriteAccessorImpl::SetFileSize(std::uint64_t size) noexcept
{
    return mockReadWriteAccessorImplptr->SetFileSize(size);
}

Result<void>
ReadWriteAccessorImpl::SyncToFile() noexcept
{
    return mockReadWriteAccessorImplptr->SyncToFile();
}

ara::per::ReadWriteAccessor&
ReadWriteAccessorImpl::operator<<(StringView s) noexcept
{
    return mockReadWriteAccessorImplptr->_op_lshift(s);
}

Result<char>
ReadWriteAccessorImpl::GetChar() noexcept
{
    return mockReadWriteAccessorImplptr->GetChar();
}

Result<Byte>
ReadWriteAccessorImpl::GetByte() noexcept
{
    return mockReadWriteAccessorImplptr->GetByte();
}

Result<char>
ReadWriteAccessorImpl::PeekChar() const noexcept
{
    return mockReadWriteAccessorImplptr->PeekChar();
}

Result<Byte>
ReadWriteAccessorImpl::PeekByte() const noexcept
{
    return mockReadWriteAccessorImplptr->PeekByte();
}

Result<ara::core::String>
ReadWriteAccessorImpl::ReadText() noexcept
{
    return mockReadWriteAccessorImplptr->ReadText();
}

Result<ara::core::String>
ReadWriteAccessorImpl::ReadText(std::uint64_t n) noexcept
{
    return mockReadWriteAccessorImplptr->ReadText(n);
}

Result<Vector<Byte>>
ReadWriteAccessorImpl::ReadBinary() noexcept
{
    return mockReadWriteAccessorImplptr->ReadBinary();
}

Result<Vector<Byte>>
ReadWriteAccessorImpl::ReadBinary(std::uint64_t n) noexcept
{
    return mockReadWriteAccessorImplptr->ReadBinary(n);
}

Result<ara::core::String>
ReadWriteAccessorImpl::ReadLine(char delimiter) noexcept
{
    return mockReadWriteAccessorImplptr->ReadLine(delimiter);
}

std::uint64_t
ReadWriteAccessorImpl::GetPosition() const noexcept
{
    return mockReadWriteAccessorImplptr->GetPosition();
}

Result<void>
ReadWriteAccessorImpl::SetPosition(std::uint64_t position) noexcept
{
    return mockReadWriteAccessorImplptr->SetPosition(position);
}

Result<std::uint64_t>
ReadWriteAccessorImpl::MovePosition(Origin origin, std::int64_t offset) noexcept
{
    return mockReadWriteAccessorImplptr->MovePosition(origin, offset);
}

bool
ReadWriteAccessorImpl::IsEof() const noexcept
{
    return mockReadWriteAccessorImplptr->IsEof();
}

std::uint64_t
ReadWriteAccessorImpl::GetSize() const noexcept
{
    return mockReadWriteAccessorImplptr->GetSize();
}

}  // namespace per
}  // namespace ara

#endif  // MOCK_READ_WRITE_ACCESSOR_IMPL_H
