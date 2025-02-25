#include <cstring>

#include "get_pid/FileOperationHelper.hpp"

namespace prd
{
namespace fileop
{

int32_t FileOperationHelper::open(const char *pathname, int32_t flags)
{
    return ::open(pathname, flags);
}

ssize_t FileOperationHelper::read(int32_t fd, void *buf, size_t count)
{
    return ::read(fd, buf, count);
}

int32_t FileOperationHelper::close(int32_t fd)
{
    return ::close(fd);
}

DIR* FileOperationHelper::opendir(const char *name)
{
    return ::opendir(name);
}

int32_t FileOperationHelper::closedir(DIR *dirp)
{
    return ::closedir(dirp); /*PRQA S 4741 ++ #RB_DEVIATION_PJ-W3_qacpp_4741*/
}
struct dirent* FileOperationHelper::readdir(DIR *dirp)
{
    return ::readdir(dirp); /*PRQA S 4741 ++ #RB_DEVIATION_PJ-W3_qacpp_4741*/
}

int32_t FileOperationHelper::sync_stat(const char *path, struct dirent *ent, struct stat *statp)
{
#ifdef __QNX__
    struct dirent_extra        *dex;
    struct dirent_extra_stat    *dex_stat;

    // Get the dirent stat
    for (dex = _DEXTRA_FIRST(ent); _DEXTRA_VALID(dex, ent); dex = _DEXTRA_NEXT(dex)) { /*PRQA S 3000 ++ #RB_DEVIATION_PJ-W3_qacpp_3000*/ /*PRQA S 3044 ++ #RB_DEVIATION_PJ-W3_qacpp_3044*/ /*PRQA S 3045 ++ #RB_DEVIATION_PJ-W3_qacpp_3045*/ /*PRQA S 3080 ++ #RB_DEVIATION_PJ-W3_qacpp_3080*/ /*PRQA S 3135 ++ #RB_DEVIATION_PJ-W3_qacpp_3135*/ /*PRQA S 4295 ++ #RB_DEVIATION_PJ-W3_qacpp_4295*/
        if (dex->d_type == _DTYPE_STAT || dex->d_type == _DTYPE_LSTAT) {
            dex_stat = reinterpret_cast<struct dirent_extra_stat *>(dex); /*PRQA S 3030 ++ #RB_DEVIATION_PJ-W3_qacpp_3030*/
            auto ignored = memcpy(statp, &(dex_stat->d_stat), sizeof(struct stat)); /*PRQA S 5017 ++ #RB_DEVIATION_PJ-W3_certcppcm_5017*/
            static_cast<void>(ignored);
            return 0;
        }
    }
#endif

    // We failed the dirent stat.  Return the normal one.
    return ::stat(path, statp);
}


}  // namespace fileop

}  // namespace prd
