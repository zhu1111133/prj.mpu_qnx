//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_PSX_MOCK_MOCK_PSX_HPP
#define PIPC_PSX_MOCK_MOCK_PSX_HPP

#include <fcntl.h>
#include <gmock/gmock.h>
#include <semaphore.h>
#if defined(__linux__)
#include <sys/epoll.h>
#endif // __linux__
#include <sys/acl.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/socket.h>
#include <sys/types.h>

namespace pipc
{
namespace psx
{
namespace mock
{
struct passwd
{
};

struct group
{
};

class Mock_Psx
{
public:
    Mock_Psx()
    {
        setDefaultExpectations();
    }

    void setDefaultExpectations()
    {
        // By default all functions return ok
        EXPECT_CALL(*this, sem_init).Times(testing::AnyNumber()).WillRepeatedly(testing::Return(0));
        EXPECT_CALL(*this, sem_destroy).Times(testing::AnyNumber()).WillRepeatedly(testing::Return(0));
        EXPECT_CALL(*this, sem_wait).Times(testing::AnyNumber()).WillRepeatedly(testing::Return(0));
        EXPECT_CALL(*this, sem_timedwait).Times(testing::AnyNumber()).WillRepeatedly(testing::Return(0));
        EXPECT_CALL(*this, sem_post).Times(testing::AnyNumber()).WillRepeatedly(testing::Return(0));
        EXPECT_CALL(*this, sem_getvalue).Times(testing::AnyNumber()).WillRepeatedly(testing::Return(0));
    }

#if defined(__linux__)
    MOCK_METHOD(int, socket, (int, int, int));
    MOCK_METHOD(int, connect, (int, const struct sockaddr*, socklen_t));
    MOCK_METHOD(int, getsockopt, (int, int, int, void*, socklen_t*));
    MOCK_METHOD(int, setsockopt, (int, int, int, const void*, socklen_t));
    MOCK_METHOD(int, bind, (int, const struct sockaddr*, socklen_t));
    MOCK_METHOD(int, listen, (int, int));
#endif // __linux__
    MOCK_METHOD(int, accept, (int, struct sockaddr*, socklen_t*));
    MOCK_METHOD(int, close, (int));
    MOCK_METHOD(int, shutdown, (int, int));
    MOCK_METHOD(ssize_t, recv, (int, void*, size_t, int));
    MOCK_METHOD(ssize_t, send, (int, const void*, size_t, int));
    MOCK_METHOD(int, unlink, (const char*));
    MOCK_METHOD(int, open, (const char*, int, mode_t));
    MOCK_METHOD(int, ftruncate, (int, off_t));

    MOCK_METHOD(int, sem_init, (sem_t*, int, unsigned int));
    MOCK_METHOD(int, sem_destroy, (sem_t*));
    MOCK_METHOD(int, sem_wait, (sem_t*));
    MOCK_METHOD(int, sem_timedwait, (sem_t*, const struct timespec*));
    MOCK_METHOD(int, sem_post, (sem_t*));
    MOCK_METHOD(int, sem_getvalue, (sem_t*, int*));
    MOCK_METHOD(void, abort, ());
    MOCK_METHOD(void, perror, (const char* s));
    MOCK_METHOD(int, shm_open, (const char* name, int oflag, mode_t mode));
    MOCK_METHOD(void*, mmap, (void* addr, size_t len, int prot, int flags, int fd, off_t offset));
    MOCK_METHOD(int, munmap, (void* addr, size_t len));
    MOCK_METHOD(int, mlock, (const void* addr, size_t len));
    MOCK_METHOD(int, shm_unlink, (const char* name));
    MOCK_METHOD(mode_t, umask, (mode_t mask));
    MOCK_METHOD(passwd*, getpwuid, (uint32_t uid));
    MOCK_METHOD(group*, getgrgid, (uint32_t gid));
    MOCK_METHOD(int, getrlimit, (int resource, struct rlimit* rlim));
    MOCK_METHOD(int, setrlimit, (int resource, const struct rlimit* rlim));

#if defined(__linux__)
    MOCK_METHOD(int, epoll_ctl, (int, int, int, struct epoll_event*));
    MOCK_METHOD(int, epoll_wait, (int, struct epoll_event*, int, int));
#endif // __linux__
};

} // namespace mock
} // namespace psx
} // namespace pipc

#endif // PIPC_PSX_MOCK_MOCK_PSX_HPP
