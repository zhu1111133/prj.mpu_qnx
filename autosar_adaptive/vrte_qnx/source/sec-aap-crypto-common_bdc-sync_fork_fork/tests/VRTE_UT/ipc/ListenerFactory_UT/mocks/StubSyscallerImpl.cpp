/// @copyright 2022 DENSO CORPORATION. All rights reserved.

#include "SyscallerImpl.hpp"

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
    return 0;
}

int SyscallerImpl::ShmUnlink(const char* name) const noexcept
{
    return 0;
}

int SyscallerImpl::Fchown(int fd, uid_t owner, gid_t group) const noexcept
{
    return 0;
}

int SyscallerImpl::Ftruncate(int fd, off_t length) const noexcept
{
    return 0;
}

int SyscallerImpl::Close(int fd) const noexcept
{
    return 0;
}

void* SyscallerImpl::Mmap(void* addr, size_t length, int prot, int flags, int fd, off_t offset)
    const noexcept
{
    return nullptr;
}

int SyscallerImpl::Munmap(void* addr, size_t length) const noexcept
{
    return 0;
}

#ifdef QNX
int SyscallerImpl::Getpeereid(int s, uid_t* euid, gid_t* egid) const noexcept
{
    return 0;
}
#else
int SyscallerImpl::Getsockopt(int sockfd,
                              int level,
                              int optname,
                              void* optval,
                              socklen_t* optlen) const noexcept
{
    return 0;
}

int SyscallerImpl::Setsockopt(int sockfd,
                              int level,
                              int optname,
                              const void* optval,
                              socklen_t optlen) const noexcept
{
    return 0;
}
#endif

ssize_t SyscallerImpl::Send(int sockfd, const void* buf, size_t len, int flags) const noexcept
{
    return 0;
}

ssize_t SyscallerImpl::Recv(int sockfd, void* buf, size_t len, int flags) const noexcept
{
    return 0;
}

int SyscallerImpl::Socket(int domain, int type, int protocol) const noexcept
{
    return 0;
}

int SyscallerImpl::Connect(int sockfd,
                           const struct sockaddr* addr,
                           socklen_t addrlen) const noexcept
{
    return 0;
}

int SyscallerImpl::Poll(struct pollfd* fds, nfds_t nfds, int timeout) const noexcept
{
    return 0;
}

ssize_t SyscallerImpl::Write(int fd, const void* buf, size_t n) const noexcept
{
    return 0;
}

int SyscallerImpl::Pipe(int pipedes[2]) const noexcept
{
    return 0;
}

int SyscallerImpl::Unlink(const char* name) const noexcept
{
    return 0;
}

int SyscallerImpl::Bind(int fd, const struct sockaddr* addr, socklen_t len) const noexcept
{
    return 0;
}

int SyscallerImpl::Listen(int fd, int n) const noexcept
{
    return 0;
}

int SyscallerImpl::Socketpair(int domain, int type, int protocol, int fds[2]) const noexcept
{
    return 0;
}

int SyscallerImpl::Accept(int sockfd, struct sockaddr* addr, socklen_t* addrlen) const noexcept
{
    return 0;
}

ssize_t SyscallerImpl::Read(int fd, void* buf, size_t count) const noexcept
{
    return 0;
}
int SyscallerImpl::Chmod(const char* file, mode_t mode) const noexcept
{
    return 0;
}

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara
