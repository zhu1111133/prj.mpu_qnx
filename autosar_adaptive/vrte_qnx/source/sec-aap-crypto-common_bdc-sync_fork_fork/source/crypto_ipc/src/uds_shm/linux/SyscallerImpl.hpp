/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#ifndef SOURCE_CRYPTO_IPC_SRC_UDS_SHM_SYSCALLERIMPL_HPP
#define SOURCE_CRYPTO_IPC_SRC_UDS_SHM_SYSCALLERIMPL_HPP

#include "Syscaller.hpp"
#include <sys/stat.h>

#include <sys/mman.h>
#include <unistd.h>

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{
class SyscallerImpl final : public Syscaller
{
public:
    int ShmOpen(const char* name, int oflag, mode_t mode) const noexcept override;
    int ShmUnlink(const char* name) const noexcept override;

    int Fchown(int fd, uid_t owner, gid_t group) const noexcept override;

    int Ftruncate(int fd, off_t length) const noexcept override;

    int Close(int fd) const noexcept override;

    void* Mmap(void* addr, size_t length, int prot, int flags, int fd, off_t offset)
        const noexcept override;

    int Munmap(void* addr, size_t length) const noexcept override;

    int Getsockopt(int sockfd,
                   int level,
                   int optname,
                   void* optval,
                   socklen_t* optlen) const noexcept override;

    int Setsockopt(int sockfd,
                   int level,
                   int optname,
                   const void* optval,
                   socklen_t optlen) const noexcept override;

    ssize_t Send(int sockfd, const void* buf, size_t len, int flags) const noexcept override;

    ssize_t Recv(int sockfd, void* buf, size_t len, int flags) const noexcept override;

    int Socket(int domain, int type, int protocol) const noexcept override;

    int Connect(int sockfd, const struct sockaddr* addr, socklen_t addrlen) const noexcept override;

    int Poll(struct pollfd* fds, nfds_t nfds, int timeout) const noexcept override;

    ssize_t Write(int fd, const void* buf, size_t n) const noexcept override;

    int Pipe(int pipedes[2]) const noexcept override;

    int Unlink(const char* name) const noexcept override;

    int Bind(int fd, const struct sockaddr* addr, socklen_t len) const noexcept override;

    int Listen(int fd, int n) const noexcept override;

    int Socketpair(int domain, int type, int protocol, int fds[2]) const noexcept override;

    int Accept(int sockfd, struct sockaddr* addr, socklen_t* addrlen) const noexcept override;
    int Chmod(const char* file, mode_t mode) const noexcept override;

    ssize_t Read(int fd, void* buf, size_t count) const noexcept override;
};

} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
