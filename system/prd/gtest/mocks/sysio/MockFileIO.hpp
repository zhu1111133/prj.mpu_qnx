#ifndef GTEST_MOCKS_SYSIO_MOCK_FILEIO_HPP_
#define GTEST_MOCKS_SYSIO_MOCK_FILEIO_HPP_

#include <gmock/gmock.h>
#include "IFileIO.hpp"

namespace sysio
{
class MockFileIO : public IFileIO
{
public:
    MOCK_METHOD(void, RemoveFile, (const char *path), (override));
    MOCK_METHOD(bool, CopyFile, (const char *src, const char *dst), (override));
    MOCK_METHOD(bool, HashFile, (const char *path, hash_data &data), (override));
    MOCK_METHOD(bool, MkDirs, (const char *path), (override));
};
}

#endif

