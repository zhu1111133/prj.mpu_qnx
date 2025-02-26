/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_READ_ACCESSOR_IMPL_H
#define MOCK_READ_ACCESSOR_IMPL_H

#include "ara/per/read_accessor_impl.h"

#include <gmock/gmock.h>

#include "utils/pmr.h"
#include "ara/core/string.h"

using ara::core::Byte;
using ara::core::Result;
using ara::core::Vector;

using ara::per::Origin;

using utils::ExtnOpenMode;

class MockReadAccessorImpl
{
public:
    MOCK_METHOD(Result<void>,
                Init,
                (const utils::pmr::String&,
                 const ExtnOpenMode&,
                 const config::FileStorage&,
                 std::shared_ptr<file_storage::FileStateInfo>,
                 CheckValidity,
                 bool));

    MOCK_METHOD(Result<char>, GetChar, (), (noexcept));
    MOCK_METHOD(Result<Byte>, GetByte, (), (noexcept));
    MOCK_METHOD(Result<char>, PeekChar, (), (const, noexcept));
    MOCK_METHOD(Result<Byte>, PeekByte, (), (const, noexcept));

    MOCK_METHOD(Result<ara::core::String>, ReadText, (), (noexcept));
    MOCK_METHOD(Result<ara::core::String>, ReadText, (std::uint64_t), (noexcept));
    MOCK_METHOD(Result<Vector<Byte>>, ReadBinary, (), (noexcept));
    MOCK_METHOD(Result<Vector<Byte>>, ReadBinary, (std::uint64_t), (noexcept));
    MOCK_METHOD(Result<ara::core::String>, ReadLine, (char), (noexcept));
    MOCK_METHOD(Result<ara::core::String>, RecoverData, (), (const, noexcept));

    MOCK_METHOD(std::uint64_t, GetPosition, (), (const, noexcept));
    MOCK_METHOD(Result<void>, SetPosition, (std::uint64_t), (noexcept));
    MOCK_METHOD(Result<std::uint64_t>, MovePosition, (Origin, std::int64_t), (noexcept));

    MOCK_METHOD(bool, IsEof, (), (const, noexcept));
    MOCK_METHOD(std::uint64_t, GetSize, (), (const, noexcept));
};

static MockReadAccessorImpl* mockReadAccessorImplptr = nullptr;

namespace ara
{
namespace per
{

ReadAccessorImpl::~ReadAccessorImpl()
{ }

Result<void>
ReadAccessorImpl::Init(const utils::pmr::String& filename,
                       const ExtnOpenMode& openMode,
                       const config::FileStorage& fsConfig,
                       std::shared_ptr<file_storage::FileStateInfo> fileStateInfo,
                       CheckValidity checkValidity,
                       bool isAlreadyLocked)
{
    return mockReadAccessorImplptr->Init(filename, openMode, fsConfig, fileStateInfo, checkValidity, isAlreadyLocked);
}

Result<char>
ReadAccessorImpl::GetChar() noexcept
{
    return mockReadAccessorImplptr->GetChar();
}

Result<Byte>
ReadAccessorImpl::GetByte() noexcept
{
    return mockReadAccessorImplptr->GetByte();
}

Result<char>
ReadAccessorImpl::PeekChar() const noexcept
{
    return mockReadAccessorImplptr->PeekChar();
}

Result<Byte>
ReadAccessorImpl::PeekByte() const noexcept
{
    return mockReadAccessorImplptr->PeekByte();
}

Result<ara::core::String>
ReadAccessorImpl::ReadText() noexcept
{
    return mockReadAccessorImplptr->ReadText();
}

Result<ara::core::String>
ReadAccessorImpl::ReadText(std::uint64_t n) noexcept
{
    return mockReadAccessorImplptr->ReadText(n);
}

Result<Vector<Byte>>
ReadAccessorImpl::ReadBinary() noexcept
{
    return mockReadAccessorImplptr->ReadBinary();
}

Result<Vector<Byte>>
ReadAccessorImpl::ReadBinary(std::uint64_t n) noexcept
{
    return mockReadAccessorImplptr->ReadBinary(n);
}

Result<ara::core::String>
ReadAccessorImpl::ReadLine(char delimiter) noexcept
{
    return mockReadAccessorImplptr->ReadLine(delimiter);
}

Result<ara::core::String>
ReadAccessorImpl::RecoverData() const noexcept
{
    return mockReadAccessorImplptr->RecoverData();
}

std::uint64_t
ReadAccessorImpl::GetPosition() const noexcept
{
    return mockReadAccessorImplptr->GetPosition();
}

Result<void>
ReadAccessorImpl::SetPosition(std::uint64_t position) noexcept
{
    return mockReadAccessorImplptr->SetPosition(position);
}

Result<std::uint64_t>
ReadAccessorImpl::MovePosition(Origin origin, std::int64_t offset) noexcept
{
    return mockReadAccessorImplptr->MovePosition(origin, offset);
}

bool
ReadAccessorImpl::IsEof() const noexcept
{
    return mockReadAccessorImplptr->IsEof();
}

std::uint64_t
ReadAccessorImpl::GetSize() const noexcept
{
    return mockReadAccessorImplptr->GetSize();
}

}  // namespace per
}  // namespace ara

#endif  // MOCK_READ_ACCESSOR_IMPL_H
