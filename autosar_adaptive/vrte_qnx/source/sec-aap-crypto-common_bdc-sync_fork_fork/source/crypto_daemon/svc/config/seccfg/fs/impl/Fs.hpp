/// @copyright  2017-2024 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_DAEMON_SVC_CONFIG_SECCFG_IMPL_FS_HPP
#define CRYPTO_DAEMON_SVC_CONFIG_SECCFG_IMPL_FS_HPP

#include "config/seccfg/fs/Fs.hpp"

#include <fcntl.h>
#include <iostream>
#include <fstream>
#include <sys/stat.h>
#include <unistd.h>

namespace ara
{
namespace crypto
{
namespace daemon
{
namespace config
{
namespace seccfg
{

namespace fs
{
namespace impl
{

// coverity[autosar_cpp14_m3_4_1_violation:FALSE] used in multiple files
class Fs final : public fs::Fs
{
public:
    int Stat(const char* path, struct stat* statbuf) const noexcept override
    {
        return ::stat(path, statbuf);
    }

    int Open(const char* pathname, int flags) const noexcept override
    {
        return ::open(pathname, flags);
    }

    int Open(const char* pathname, int flags, mode_t mode) const noexcept override
    {
        return ::open(pathname, flags, mode);
    }

    int Close(int fd) const noexcept override
    {
        return ::close(fd);
    }

    ssize_t Read(int fd, void* buf, size_t count) const noexcept override
    {
        return ::read(fd, buf, count);
    }

    ssize_t Write(int fd, const void* buf, size_t count) const noexcept override
    {
        return ::write(fd, buf, count);
    }

    int Fsync(int fd) const noexcept override
    {
        return ::fsync(fd);
    }

    int Rename(const char* oldpath, const char* newpath) const noexcept override
    {
        return ::rename(oldpath, newpath);
    }
};

} // namespace impl
} // namespace fs
} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
