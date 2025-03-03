#ifndef GET_PID_FILE_OPERATION_HELPER_HPP_
#define GET_PID_FILE_OPERATION_HELPER_HPP_

#include "get_pid/IFileOperationHelper.hpp"

namespace prd
{
namespace fileop
{
class FileOperationHelper : public IFileOperationHelper
{
public:
    FileOperationHelper() = default;
    ~FileOperationHelper() noexcept override
    {
        uint32_t unused = 0;
        static_cast<void>(unused);
    }
    FileOperationHelper(const FileOperationHelper&) = delete;
    FileOperationHelper& operator=(const FileOperationHelper&) = delete;     
    int32_t open(const char *pathname, int32_t flags) override;
    ssize_t read(int32_t fd, void *buf, size_t count) override;
    int32_t close(int32_t fd) override;
    DIR *opendir(const char *name) override;
    int32_t closedir(DIR *dirp) override;
    struct dirent *readdir(DIR *dirp) override;
    int32_t sync_stat(const char *path, struct dirent *ent, struct stat *statp) override;
};

}  // namespace fileop
}  // namespace prd

#endif /* GET_PID_FILE_OPERATION_HELPER_HPP_ */
