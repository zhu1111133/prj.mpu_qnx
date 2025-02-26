/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef MOCK_FILE_SYSTEM_HELPER
#define MOCK_FILE_SYSTEM_HELPER

#include "utils/file_system_helper.h"

#include <gmock/gmock.h>

using ara::core::Result;

using utils::FileSystemHelper;

class MockFileSystemHelper
{
public:
    MOCK_METHOD(bool, checkSamePath, (const char*, const char*), (noexcept));
    MOCK_METHOD(FileSystemHelper::FileType, getFileType, (const char*), (noexcept));
    MOCK_METHOD(Result<std::uint64_t>, getFileSize, (const char*));
    MOCK_METHOD(Result<std::uint64_t>, getOccupiedSize, (const char*, FileSystemHelper::SizeKind));
    MOCK_METHOD(Result<std::uint64_t>, getOccupiedSizeSingleObject, (const char*));
    MOCK_METHOD(Result<std::uint64_t>, getTotalFileGroupSize, (const uint64_t, const uint32_t, const bool));

    MOCK_METHOD(bool, createRecursive, (const char*, FileSystemHelper::FileType, bool), (noexcept));
    MOCK_METHOD(bool, copyRecursive, (const char*, const char*), (noexcept));
    MOCK_METHOD(bool, removeRecursive, (const char*), (noexcept));
    MOCK_METHOD(bool, move, (const char*, const char*), (noexcept));
    MOCK_METHOD(bool, synchronize, (), (noexcept));
    MOCK_METHOD(Result<void>, forceAtimeUpdate, (const char*), (noexcept));

    MOCK_METHOD(struct dirent*, readdirWrapper, (DIR*));
};

static MockFileSystemHelper* mockFileSystemHelperPtr = nullptr;

namespace utils
{

bool
FileSystemHelper::checkSamePath(const char* path1, const char* path2) noexcept
{
    return mockFileSystemHelperPtr->checkSamePath(path1, path2);
}

FileSystemHelper::FileType
FileSystemHelper::getFileType(const char* path) noexcept
{
    return mockFileSystemHelperPtr->getFileType(path);
}

Result<std::uint64_t>
FileSystemHelper::getFileSize(const char* path)
{
    return mockFileSystemHelperPtr->getFileSize(path);
}

Result<std::uint64_t>
FileSystemHelper::getOccupiedSize(const char* path, SizeKind sizeKind)
{
    return mockFileSystemHelperPtr->getOccupiedSize(path, sizeKind);
}

Result<std::uint64_t>
FileSystemHelper::getOccupiedSizeSingleObject(const char* path)
{
    return mockFileSystemHelperPtr->getOccupiedSizeSingleObject(path);
}

Result<std::uint64_t>
FileSystemHelper::getTotalFileGroupSize(const uint64_t fileSize, const uint32_t nCopies, const bool isCrcEnabled)
{
    return mockFileSystemHelperPtr->getTotalFileGroupSize(fileSize, nCopies, isCrcEnabled);
}

bool
FileSystemHelper::createRecursive(const char* create_path, FileType create_type, bool check_existing) noexcept
{
    return mockFileSystemHelperPtr->createRecursive(create_path, create_type, check_existing);
}

bool
FileSystemHelper::copyRecursive(const char* src_path, const char* dest_path) noexcept
{
    return mockFileSystemHelperPtr->copyRecursive(src_path, dest_path);
}

bool
FileSystemHelper::removeRecursive(const char* path) noexcept
{
    return mockFileSystemHelperPtr->removeRecursive(path);
}

bool
FileSystemHelper::move(const char* src, const char* dest) noexcept
{
    return mockFileSystemHelperPtr->move(src, dest);
}

bool
FileSystemHelper::synchronize() noexcept
{
    return mockFileSystemHelperPtr->synchronize();
}

struct dirent*
FileSystemHelper::readdirWrapper(DIR* dirp) noexcept
{
    return mockFileSystemHelperPtr->readdirWrapper(dirp);
}

Result<void>
FileSystemHelper::forceAtimeUpdate(const char *path) noexcept
{
    return mockFileSystemHelperPtr->forceAtimeUpdate(path);
}

}  // namespace utils

#endif  // MOCK_FILE_SYSTEM_HELPER
