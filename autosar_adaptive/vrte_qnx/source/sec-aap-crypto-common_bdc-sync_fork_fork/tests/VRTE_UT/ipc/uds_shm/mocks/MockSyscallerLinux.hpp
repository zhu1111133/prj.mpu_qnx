/// @copyright 2023 DENSO CORPORATION. All rights reserved.

#ifndef TESTS_UT_IPC_UDSSHM_MOCKS_MOCKSYSCALLERLINUX_HPP
#define TESTS_UT_IPC_UDSSHM_MOCKS_MOCKSYSCALLERLINUX_HPP

#include "linux/Syscaller.hpp"

#include <gmock/gmock.h>

namespace ara
{
namespace crypto
{
namespace ipc
{
namespace udsshm
{
namespace ut
{
using namespace ::testing;

class MockSyscaller : public Syscaller
{
public:
    MockSyscaller()
    {
        ON_CALL(*this, Recv).WillByDefault(Return(42)); // something > 0

        ON_CALL(*this, Socketpair)
            .WillByDefault(Invoke([](int domain, int type, int protocol, int fds[2]) -> int {
                fds[0] = 42;
                fds[1] = 23;
                return 0;
            }));
    }

    MOCK_METHOD(int,
                ShmOpen,
                (const char* name, int oflag, mode_t mode),
                (const, noexcept, override));

    MOCK_METHOD(int, ShmUnlink, (const char* name), (const, noexcept, override));

    MOCK_METHOD(int, Fchown, (int fd, uid_t owner, gid_t group), (const, noexcept, override));
    MOCK_METHOD(int, Ftruncate, (int fd, off_t length), (const, noexcept, override));
    MOCK_METHOD(int, Close, (int fd), (const, noexcept, override));

    MOCK_METHOD(void*,
                Mmap,
                (void* addr, size_t length, int prot, int flags, int fd, off_t offset),
                (const, noexcept, override));

    MOCK_METHOD(int, Munmap, (void* addr, size_t length), (const, noexcept, override));

    MOCK_METHOD(int,
                Getsockopt,
                (int sockfd, int level, int optname, void* optval, socklen_t* optlen),
                (const, noexcept, override));

    MOCK_METHOD(int,
                Setsockopt,
                (int sockfd, int level, int optname, const void* optval, socklen_t optlen),
                (const, noexcept, override));

    MOCK_METHOD(ssize_t,
                Send,
                (int sockfd, const void* buf, size_t len, int flags),
                (const, noexcept, override));

    MOCK_METHOD(ssize_t,
                Recv,
                (int sockfd, void* buf, size_t len, int flags),
                (const, noexcept, override));

    MOCK_METHOD(int, Socket, (int domain, int type, int protocol), (const, noexcept, override));

    MOCK_METHOD(int,
                Connect,
                (int sockfd, const struct sockaddr* addr, socklen_t addrlen),
                (const, noexcept, override));

    MOCK_METHOD(int,
                Poll,
                (struct pollfd * fds, nfds_t nfds, int timeout),
                (const, noexcept, override));

    MOCK_METHOD(ssize_t, Write, (int fd, const void* buf, size_t n), (const, noexcept, override));

    MOCK_METHOD(int, Pipe, (int pipedes[2]), (const, noexcept, override));

    MOCK_METHOD(int, Unlink, (const char* name), (const, noexcept, override));

    MOCK_METHOD(int,
                Bind,
                (int fd, const struct sockaddr* addr, socklen_t len),
                (const, noexcept, override));

    MOCK_METHOD(int, Listen, (int fd, int n), (const, noexcept, override));

    MOCK_METHOD(int,
                Socketpair,
                (int domain, int type, int protocol, int fds[2]),
                (const, noexcept, override));

    MOCK_METHOD(int,
                Accept,
                (int sockfd, struct sockaddr* addr, socklen_t* addrlen),
                (const, noexcept, override));

    MOCK_METHOD(ssize_t, Read, (int fd, void* buf, size_t count), (const, noexcept, override));
    MOCK_METHOD(int, Chmod, (const char* file, mode_t mode), (const, noexcept, override));
};

} // namespace ut
} // namespace udsshm
} // namespace ipc
} // namespace crypto
} // namespace ara

#endif
