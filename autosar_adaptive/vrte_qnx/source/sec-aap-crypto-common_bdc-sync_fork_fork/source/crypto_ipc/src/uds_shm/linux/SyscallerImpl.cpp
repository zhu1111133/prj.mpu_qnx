/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#include "SyscallerImpl.hpp"
#include "CryptoLog.hpp"

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{
int SyscallerImpl::ShmOpen(const char* name, int oflag, mode_t mode) const noexcept
{
    return shm_open(name, oflag, mode);
}

int SyscallerImpl::ShmUnlink(const char* name) const noexcept
{
    return shm_unlink(name);
}

int SyscallerImpl::Fchown(int fd, uid_t owner, gid_t group) const noexcept
{
    return fchown(fd, owner, group);
}

int SyscallerImpl::Ftruncate(int fd, off_t length) const noexcept
{
    return ftruncate(fd, length);
}

int SyscallerImpl::Close(int fd) const noexcept
{
    return close(fd);
}

// clang-format off
// RULECHECKER_comment(2, 1, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
void* SyscallerImpl::Mmap(void* addr, size_t length, int prot, int flags, int fd, off_t offset)
    const noexcept
{
    return mmap(addr, length, prot, flags, fd, offset);
}

int SyscallerImpl::Munmap(void* addr, size_t length) const noexcept
{
    return munmap(addr, length);
}
int SyscallerImpl::Chmod(const char* file, mode_t mode) const noexcept
{
    return (chmod(file, mode));
}

// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
int SyscallerImpl::Getsockopt(int sockfd,
                              int level,
                              int optname,
                              void* optval,
                              socklen_t* optlen) const noexcept
{
    return getsockopt(sockfd, level, optname, optval, optlen);
}

// clang-format off
// RULECHECKER_comment(2, 5, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
int SyscallerImpl::Setsockopt(int sockfd,
                              int level,
                              int optname,
                              const void* optval,
                              socklen_t optlen) const noexcept
{
    return setsockopt(sockfd, level, optname, optval, optlen);
}

// clang-format off
// RULECHECKER_comment(2, 1, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ssize_t SyscallerImpl::Send(int sockfd, const void* buf, size_t len, int flags) const noexcept
{
    return send(sockfd, buf, len, flags);
}

// clang-format off
// RULECHECKER_comment(2, 1, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
ssize_t SyscallerImpl::Recv(int sockfd, void* buf, size_t len, int flags) const noexcept
{
    return recv(sockfd, buf, len, flags);
}

int SyscallerImpl::Socket(int domain, int type, int protocol) const noexcept
{
    return socket(domain, type, protocol);
}

int SyscallerImpl::Connect(int sockfd,
                           const struct sockaddr* addr,
                           socklen_t addrlen) const noexcept
{
    return connect(sockfd, addr, addrlen);
}

int SyscallerImpl::Poll(struct pollfd* fds, nfds_t nfds, int timeout) const noexcept
{
    return poll(fds, nfds, timeout);
}

ssize_t SyscallerImpl::Write(int fd, const void* buf, size_t n) const noexcept
{
    return write(fd, buf, n);
}

int SyscallerImpl::Pipe(int pipedes[2]) const noexcept
{
    return pipe(pipedes);
}

int SyscallerImpl::Unlink(const char* name) const noexcept
{
    return unlink(name);
}

int SyscallerImpl::Bind(int fd, const struct sockaddr* addr, socklen_t len) const noexcept
{
    return bind(fd, addr, len);
}

int SyscallerImpl::Listen(int fd, int n) const noexcept
{
    return listen(fd, n);
}

// clang-format off
// RULECHECKER_comment(2, 1, check_max_parameters, "Cannot reduce the number any further", true)
// clang-format on
int SyscallerImpl::Socketpair(int domain, int type, int protocol, int fds[2]) const noexcept
{
    return socketpair(domain, type, protocol, fds);
}

int SyscallerImpl::Accept(int sockfd, struct sockaddr* addr, socklen_t* addrlen) const noexcept
{
    return accept(sockfd, addr, addrlen);
}

ssize_t SyscallerImpl::Read(int fd, void* buf, size_t count) const noexcept
{
    return read(fd, buf, count);
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
