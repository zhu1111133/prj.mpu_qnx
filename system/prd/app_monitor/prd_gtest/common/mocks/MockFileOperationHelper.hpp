#ifndef COMMON_MOCKS_MOCK_FILE_OPERATION_HELPER_HPP_
#define COMMON_MOCKS_MOCK_FILE_OPERATION_HELPER_HPP_

#include "gmock/gmock.h"

#include "get_pid/IFileOperationHelper.hpp"

namespace prd
{
namespace testing
{

class MockFileOperationHelper : public IFileOperationHelper {
public:
    MOCK_METHOD2(open, int(const char* pathname, int flags));
    MOCK_METHOD3(read, ssize_t(int fd, void* buf, size_t count));
    MOCK_METHOD(int, close, (int fd), (override));
    MOCK_METHOD1(opendir, DIR*(const char* name));
    MOCK_METHOD1(closedir, int(DIR *dirp));
    MOCK_METHOD1(readdir, struct dirent*(DIR* dirp));
    MOCK_METHOD3(sync_stat, int(const char* path, struct dirent* ent, struct stat* statp));
};
}
}

#endif /* COMMON_MOCKS_MOCK_FILE_OPERATION_HELPER_HPP_ */
