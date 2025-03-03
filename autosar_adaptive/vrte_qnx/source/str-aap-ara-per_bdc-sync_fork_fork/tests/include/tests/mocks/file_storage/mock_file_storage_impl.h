/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_FILE_STORAGE_IMPL_H
#define MOCK_FILE_STORAGE_IMPL_H

#include "file_storage/file_storage_impl.h"

#include <gmock/gmock.h>

using ara::core::Byte;
using ara::core::Result;
using ara::core::Span;
using ara::core::String;
using ara::core::StringView;
using ara::core::Vector;

using ara::per::FileInfo;
using ara::per::OpenMode;
using ara::per::ReadAccessor;
using ara::per::ReadWriteAccessor;
using ara::per::UniqueHandle;

using file_storage::FileStateInfo;

using resource_management::SizeObserver;

class MockFileStorage
{
public:
    MOCK_METHOD(Result<void>, valid, (), (const));
    MOCK_METHOD(std::shared_ptr<SizeObserver>, getSizeObserver, (), (const noexcept));

    MOCK_METHOD(Result<bool>, FileExistsImpl, (StringView), (const, noexcept));
    MOCK_METHOD(Result<bool>, FileExists, (StringView), (const, noexcept));
    MOCK_METHOD(Result<FileInfo>, GetFileInfo, (StringView), (const, noexcept));
    MOCK_METHOD(Result<Vector<String>>, GetAllFileNamesImpl, (), (const, noexcept));
    MOCK_METHOD(Result<Vector<String>>, GetAllFileNames, (), (const, noexcept));
    MOCK_METHOD(Result<std::uint64_t>, GetCurrentFileSize, (StringView), (const noexcept));
    MOCK_METHOD(Result<std::uint64_t>, GetCurrentFileStorageSize, (), (const, noexcept));

    MOCK_METHOD(Result<void>, DeleteFile, (StringView), (noexcept));
    MOCK_METHOD(Result<void>, DeleteFileImpl, (StringView, bool), (noexcept));
    MOCK_METHOD(Result<void>, RecoverFile, (StringView), (noexcept));
    MOCK_METHOD(Result<void>, RecoverFileImpl, (StringView), (noexcept));
    MOCK_METHOD(Result<void>, ResetFile, (StringView), (noexcept));
    MOCK_METHOD(Result<void>, ResetFileImpl, (StringView), (noexcept));

    MOCK_METHOD(Result<UniqueHandle<ReadAccessor>>, OpenFileReadOnly, (StringView), (noexcept));
    MOCK_METHOD(Result<UniqueHandle<ReadAccessor>>, OpenFileReadOnly, (StringView, OpenMode), (noexcept));
    MOCK_METHOD(Result<UniqueHandle<ReadAccessor>>, OpenFileReadOnly, (StringView, OpenMode, Span<Byte>), (noexcept));

    MOCK_METHOD(Result<UniqueHandle<ReadWriteAccessor>>, OpenFileWriteOnly, (StringView), (noexcept));
    MOCK_METHOD(Result<UniqueHandle<ReadWriteAccessor>>, OpenFileWriteOnly, (StringView, OpenMode), (noexcept));
    MOCK_METHOD(Result<UniqueHandle<ReadWriteAccessor>>, OpenFileWriteOnly, (StringView, OpenMode, Span<Byte>), (noexcept));

    MOCK_METHOD(Result<UniqueHandle<ReadWriteAccessor>>, OpenFileReadWrite, (StringView), (noexcept));
    MOCK_METHOD(Result<UniqueHandle<ReadWriteAccessor>>, OpenFileReadWrite, (StringView, OpenMode), (noexcept));
    MOCK_METHOD(Result<UniqueHandle<ReadWriteAccessor>>, OpenFileReadWrite, (StringView, OpenMode, Span<Byte>), (noexcept));
};

static MockFileStorage* mockFileStoragePtr = nullptr;

namespace file_storage
{

FileStorageImpl::FileStorageImpl(const config::FileStorage& fsConfig,
                                 std::shared_ptr<FileStateInfo>,
                                 std::shared_ptr<resource_management::SizeObserver>) noexcept
    : m_fsConfig(fsConfig)
{ }

Result<void>
FileStorageImpl::valid() const
{
    return mockFileStoragePtr->valid();
}

std::shared_ptr<SizeObserver>
FileStorageImpl::getSizeObserver() const noexcept
{
    return mockFileStoragePtr->getSizeObserver();
}

Result<bool>
FileStorageImpl::FileExistsImpl(StringView fileName) const noexcept
{
    return mockFileStoragePtr->FileExistsImpl(fileName);
}

Result<bool>
FileStorageImpl::FileExists(StringView fileName) const noexcept
{
    return mockFileStoragePtr->FileExists(fileName);
}

Result<FileInfo>
FileStorageImpl::GetFileInfo(StringView fileName) const noexcept
{
    return mockFileStoragePtr->GetFileInfo(fileName);
}

Result<Vector<String>>
FileStorageImpl::GetAllFileNamesImpl() const noexcept
{
    return mockFileStoragePtr->GetAllFileNamesImpl();
}

Result<Vector<String>>
FileStorageImpl::GetAllFileNames() const noexcept
{
    return mockFileStoragePtr->GetAllFileNames();
}

Result<std::uint64_t>
FileStorageImpl::GetCurrentFileSize(StringView fileName) const noexcept
{
    return mockFileStoragePtr->GetCurrentFileSize(fileName);
}

Result<std::uint64_t>
FileStorageImpl::GetCurrentFileStorageSize() const noexcept
{
    return mockFileStoragePtr->GetCurrentFileStorageSize();
}

Result<void>
FileStorageImpl::DeleteFile(StringView fileName) noexcept
{
    return mockFileStoragePtr->DeleteFile(fileName);
}

Result<void>
FileStorageImpl::DeleteFileImpl(StringView fileName, bool checkWritable) noexcept
{
    return mockFileStoragePtr->DeleteFileImpl(fileName, checkWritable);
}

Result<void>
FileStorageImpl::RecoverFileImpl(StringView fileName) noexcept
{
    return mockFileStoragePtr->RecoverFileImpl(fileName);
}

Result<void>
FileStorageImpl::RecoverFile(StringView fileName) noexcept
{
    return mockFileStoragePtr->RecoverFile(fileName);
}

Result<void>
FileStorageImpl::ResetFileImpl(StringView fileName) noexcept
{
    return mockFileStoragePtr->ResetFileImpl(fileName);
}

Result<void>
FileStorageImpl::ResetFile(StringView fileName) noexcept
{
    return mockFileStoragePtr->ResetFile(fileName);
}

Result<UniqueHandle<ReadAccessor>>
FileStorageImpl::OpenFileReadOnly(StringView fileName) noexcept
{
    return mockFileStoragePtr->OpenFileReadOnly(fileName);
}

Result<UniqueHandle<ReadAccessor>>
FileStorageImpl::OpenFileReadOnly(StringView fileName, OpenMode mode) noexcept
{
    return mockFileStoragePtr->OpenFileReadOnly(fileName, mode);
}

Result<UniqueHandle<ReadAccessor>>
FileStorageImpl::OpenFileReadOnly(StringView fileName, OpenMode mode, Span<Byte> buffer) noexcept
{
    return mockFileStoragePtr->OpenFileReadOnly(fileName, mode, buffer);
}

Result<UniqueHandle<ReadWriteAccessor>>
FileStorageImpl::OpenFileWriteOnly(StringView fileName) noexcept
{
    return mockFileStoragePtr->OpenFileWriteOnly(fileName);
}

Result<UniqueHandle<ReadWriteAccessor>>
FileStorageImpl::OpenFileWriteOnly(StringView fileName, OpenMode mode) noexcept
{
    return mockFileStoragePtr->OpenFileWriteOnly(fileName, mode);
}

Result<UniqueHandle<ReadWriteAccessor>>
FileStorageImpl::OpenFileWriteOnly(StringView fileName, OpenMode mode, Span<Byte> buffer) noexcept
{
    return mockFileStoragePtr->OpenFileWriteOnly(fileName, mode, buffer);
}

Result<UniqueHandle<ReadWriteAccessor>>
FileStorageImpl::OpenFileReadWrite(StringView fileName) noexcept
{
    return mockFileStoragePtr->OpenFileReadWrite(fileName);
}

Result<UniqueHandle<ReadWriteAccessor>>
FileStorageImpl::OpenFileReadWrite(StringView fileName, OpenMode mode) noexcept
{
    return mockFileStoragePtr->OpenFileReadWrite(fileName, mode);
}

Result<UniqueHandle<ReadWriteAccessor>>
FileStorageImpl::OpenFileReadWrite(StringView fileName, OpenMode mode, Span<Byte> buffer) noexcept
{
    return mockFileStoragePtr->OpenFileReadWrite(fileName, mode, buffer);
}

}  // namespace file_storage

#endif  // MOCK_FILE_STORAGE_IMPL_H
