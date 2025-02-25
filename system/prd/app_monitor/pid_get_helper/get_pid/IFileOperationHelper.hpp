#ifndef GET_PID_IFILE_OPERATION_HELPER_HPP_
#define GET_PID_IFILE_OPERATION_HELPER_HPP_
#include <sys/types.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <cstdint>


namespace prd
{

class IFileOperationHelper
{
public:
    virtual ~IFileOperationHelper() noexcept = default;
    virtual int32_t open(const char *pathname, int32_t flags) = 0;
    virtual ssize_t read(int32_t fd, void *buf, size_t count) = 0;
    virtual int32_t close(int32_t fd) = 0;
    virtual DIR *opendir(const char *name) = 0;
    virtual int32_t closedir(DIR *dirp) = 0;
    virtual struct dirent *readdir(DIR *dirp) = 0;
    virtual int32_t sync_stat(const char *path, struct dirent *ent, struct stat *statp) = 0;
};

}  // namespace prd

#endif /* GET_PID_IFILE_OPERATION_HELPER_HPP_ */
