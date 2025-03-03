/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#ifndef SOURCE_CRYPTO_IPC_SRC_UDS_SHM_SYSCALLER_HPP
#define SOURCE_CRYPTO_IPC_SRC_UDS_SHM_SYSCALLER_HPP

#include <memory>

#include <sys/poll.h>
#include <sys/socket.h>
#include <sys/types.h>

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{
// Interface for system calls
class Syscaller
{
public:
    using Uptr = std::unique_ptr<Syscaller>;

    Syscaller() = default;

    virtual ~Syscaller() = default;

    virtual int ShmOpen(const char* name, int oflag, mode_t mode) const noexcept = 0;
    virtual int ShmUnlink(const char* name) const noexcept = 0;

    virtual int Fchown(int fd, uid_t owner, gid_t group) const noexcept = 0;
    virtual int Ftruncate(int fd, off_t length) const noexcept = 0;
    virtual int Close(int fd) const noexcept = 0;

    virtual void*
    Mmap(void* addr, size_t length, int prot, int flags, int fd, off_t offset) const noexcept = 0;

    virtual int Munmap(void* addr, size_t length) const noexcept = 0;

    virtual int Getsockopt(int sockfd,
                           int level,
                           int optname,
                           void* optval,
                           socklen_t* optlen) const noexcept = 0;

    virtual int Setsockopt(int sockfd,
                           int level,
                           int optname,
                           const void* optval,
                           socklen_t optlen) const noexcept = 0;

    virtual ssize_t Send(int sockfd, const void* buf, size_t len, int flags) const noexcept = 0;
    virtual ssize_t Recv(int sockfd, void* buf, size_t len, int flags) const noexcept = 0;

    virtual int Socket(int domain, int type, int protocol) const noexcept = 0;

    virtual int
    Connect(int sockfd, const struct sockaddr* addr, socklen_t addrlen) const noexcept = 0;

    virtual int Poll(struct pollfd* fds, nfds_t nfds, int timeout) const noexcept = 0;

    virtual ssize_t Write(int fd, const void* buf, size_t n) const noexcept = 0;

    virtual int Pipe(int pipedes[2]) const noexcept = 0;

    virtual int Unlink(const char* name) const noexcept = 0;

    virtual int Bind(int fd, const struct sockaddr* addr, socklen_t len) const noexcept = 0;

    virtual int Listen(int fd, int n) const noexcept = 0;

    virtual int Socketpair(int domain, int type, int protocol, int fds[2]) const noexcept = 0;

    virtual int Accept(int sockfd, struct sockaddr* addr, socklen_t* addrlen) const noexcept = 0;

    virtual ssize_t Read(int fd, void* buf, size_t count) const noexcept = 0;
    virtual int Chmod(const char* file, mode_t mode) const noexcept = 0;

protected:
    Syscaller(const Syscaller&) = default;
    Syscaller& operator=(const Syscaller&) = default;
    Syscaller(Syscaller&&) = default;
    Syscaller& operator=(Syscaller&&) = default;
};

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
