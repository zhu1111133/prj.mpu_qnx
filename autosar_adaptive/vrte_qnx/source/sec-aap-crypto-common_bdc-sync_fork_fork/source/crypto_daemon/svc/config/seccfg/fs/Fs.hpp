/// @copyright  2017-2024 DENSO CORPORATION. All rights reserved.

#ifndef CRYPTO_DAEMON_SVC_CONFIG_SECCFG_FS_HPP
#define CRYPTO_DAEMON_SVC_CONFIG_SECCFG_FS_HPP

#include <sys/stat.h>
#include <sys/types.h>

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

/// Proxy Interface for File system
class Fs
{
public:
    /// Constructor
    Fs() = default;

    /// Destructor
    virtual ~Fs() = default;

    /// See stat syscall
    virtual int Stat(const char* path, struct stat* statbuf) const noexcept = 0;

    /// See open syscall
    virtual int Open(const char* pathname, int flags) const noexcept = 0;

    /// See open syscall
    virtual int Open(const char* pathname, int flags, mode_t mode) const noexcept = 0;

    /// See close syscall
    virtual int Close(int fd) const noexcept = 0;

    /// See read syscall
    virtual ssize_t Read(int fd, void* buf, size_t count) const noexcept = 0;

    /// See write syscall
    virtual ssize_t Write(int fd, const void* buf, size_t count) const noexcept = 0;

    /// See fsync syscall
    virtual int Fsync(int fd) const noexcept = 0;

    /// See rename syscall
    virtual int Rename(const char* oldpath, const char* newpath) const noexcept = 0;

protected:
    /// Copy-constructor
    Fs(const Fs&) = default;

    /// Assignment operator
    Fs& operator=(const Fs&) = default;

    /// Move-constructor
    Fs(Fs&&) = default;

    /// Move assignment operator
    Fs& operator=(Fs&&) = default;
};

} // namespace fs
} // namespace seccfg
} // namespace config
} // namespace daemon
} // namespace crypto
} // namespace ara

#endif
