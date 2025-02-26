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

#ifndef PIPC_PSX_PSX_HPP
#define PIPC_PSX_PSX_HPP

// For avoiding a redefinition of the posix-interface it is necessary to make it uniq.
// Here used the renaming of namespace from pipc->orgpipc.
#undef PIPC_PSX_PSX_HPP
#define pipc orgpipc
#include "pipc/psx/Psx.hpp"
#undef pipc
#include "mocks/pipc/psx/Mock_Psx.hpp"

namespace pipc
{
namespace psx
{
namespace mock
{
/** @brief Pointer for redirection to the actual mock object. */
extern Mock_Psx* MockPsx;
static bool posixMockActive = true;
} // namespace mock

inline namespace mockin
{
/** @brief Return value of errno. */
static int errno_val = 0;

/** @brief Wrapper functions to call the static object's functions. */

#if defined(__linux__)
static inline int socket(int domain, int type, int protocol)
{
    return mock::posixMockActive ? mock::MockPsx->socket(domain, type, protocol)
                                 : ::orgpipc::psx::socket(domain, type, protocol);
}

static inline int connect(int fd, const struct sockaddr* addr, socklen_t addrlen)
{
    return mock::posixMockActive ? mock::MockPsx->connect(fd, addr, addrlen)
                                 : ::orgpipc::psx::connect(fd, addr, addrlen);
}

static inline int getsockopt(int fd, int level, int optname, void* optval, socklen_t* optlen)
{
    return mock::posixMockActive ? mock::MockPsx->getsockopt(fd, level, optname, optval, optlen)
                                 : ::orgpipc::psx::getsockopt(fd, level, optname, optval, optlen);
}

static inline int setsockopt(int fd, int level, int optname, const void* optval, socklen_t optlen)
{
    return mock::posixMockActive ? mock::MockPsx->setsockopt(fd, level, optname, optval, optlen)
                                 : ::orgpipc::psx::setsockopt(fd, level, optname, optval, optlen);
}

static inline int bind(int fd, const struct sockaddr* addr, socklen_t addrlen)
{
    return mock::posixMockActive ? mock::MockPsx->bind(fd, addr, addrlen) : ::orgpipc::psx::bind(fd, addr, addrlen);
}

static inline int listen(int fd, int backlog)
{
    return mock::posixMockActive ? mock::MockPsx->listen(fd, backlog) : ::orgpipc::psx::listen(fd, backlog);
}

static inline int accept(int fd, struct sockaddr* addr, socklen_t* addrlen)
{
    return mock::posixMockActive ? mock::MockPsx->accept(fd, addr, addrlen) : ::orgpipc::psx::accept(fd, addr, addrlen);
}

static inline int shutdown(int fd, int how)
{
    return mock::posixMockActive ? mock::MockPsx->shutdown(fd, how) : ::orgpipc::psx::shutdown(fd, how);
}

static inline ssize_t recv(int fd, void* buf, size_t n, int flags)
{
    return mock::posixMockActive ? mock::MockPsx->recv(fd, buf, n, flags) : ::orgpipc::psx::recv(fd, buf, n, flags);
}

static inline ssize_t send(int fd, const void* buf, size_t n, int flags)
{
    return mock::posixMockActive ? mock::MockPsx->send(fd, buf, n, flags) : ::orgpipc::psx::send(fd, buf, n, flags);
}
#endif // __linux__

static inline int close(int fd)
{
    return mock::posixMockActive ? mock::MockPsx->close(fd) : ::orgpipc::psx::close(fd);
}

static inline int unlink(const char* path)
{
    return mock::posixMockActive ? mock::MockPsx->unlink(path) : ::orgpipc::psx::unlink(path);
}

static inline int open(const char* path, int flags, mode_t mode)
{
    return mock::posixMockActive ? mock::MockPsx->open(path, flags, mode) : ::orgpipc::psx::open(path, flags, mode);
}

static inline int ftruncate(int fd, off_t length)
{
    return mock::posixMockActive ? mock::MockPsx->ftruncate(fd, length) : ::orgpipc::psx::ftruncate(fd, length);
}

static inline int sem_init(sem_t* sem, int pshared, unsigned int value)
{
    return mock::posixMockActive ? mock::MockPsx->sem_init(sem, pshared, value)
                                 : ::orgpipc::psx::sem_init(sem, pshared, value);
}

static inline int sem_destroy(sem_t* sem)
{
    return mock::posixMockActive ? mock::MockPsx->sem_destroy(sem) : ::orgpipc::psx::sem_destroy(sem);
}

static inline int sem_wait(sem_t* sem)
{
    return mock::posixMockActive ? mock::MockPsx->sem_wait(sem) : ::orgpipc::psx::sem_wait(sem);
}

static inline int sem_timedwait(sem_t* sem, const struct timespec* abstime)
{
    return mock::posixMockActive ? mock::MockPsx->sem_timedwait(sem, abstime)
                                 : ::orgpipc::psx::sem_timedwait(sem, abstime);
}

static inline int sem_post(sem_t* sem)
{
    return mock::posixMockActive ? mock::MockPsx->sem_post(sem) : ::orgpipc::psx::sem_post(sem);
}

static inline int sem_getvalue(sem_t* sem, int* sval)
{
    return mock::posixMockActive ? mock::MockPsx->sem_getvalue(sem, sval) : ::orgpipc::psx::sem_getvalue(sem, sval);
}

static inline int get_errno()
{
    return mock::posixMockActive ? errno_val : ::orgpipc::psx::get_errno();
}

// This ifdef it necessary for supporting the expected mock-behavior.
// In the mocking situation it is not possible to work with a noreturn function.
// Every mocked function return something.
#ifdef POSIX_MOCK_ORGINAL_ABORT
[[noreturn]] static inline void abort()
{
    ::orgpipc::psx::abort();
}
#else
static inline void abort()
{
    mock::MockPsx->abort();
}
#endif

static inline void perror(const char* s)
{
    mock::MockPsx->perror(s);
}

static inline int shm_open(const char* name, int oflag, mode_t mode)
{
    return mock::posixMockActive ? mock::MockPsx->shm_open(name, oflag, mode)
                                 : ::orgpipc::psx::shm_open(name, oflag, mode);
}

static inline void* mmap(void* addr, size_t len, int prot, int flags, int fd, off_t offset)
{
    return mock::posixMockActive ? mock::MockPsx->mmap(addr, len, prot, flags, fd, offset)
                                 : ::orgpipc::psx::mmap(addr, len, prot, flags, fd, offset);
}

static inline int munmap(void* addr, size_t len)
{
    return mock::posixMockActive ? mock::MockPsx->munmap(addr, len) : ::orgpipc::psx::munmap(addr, len);
}

static inline int mlock(const void* addr, size_t len)
{
    return mock::posixMockActive ? mock::MockPsx->mlock(addr, len) : ::orgpipc::psx::mlock(addr, len);
}

static inline int shm_unlink(const char* name)
{
    return mock::posixMockActive ? mock::MockPsx->shm_unlink(name) : ::orgpipc::psx::shm_unlink(name);
}

static inline mode_t umask(mode_t mask)
{
    return mock::posixMockActive ? mock::MockPsx->umask(mask) : ::orgpipc::psx::umask(mask);
}

template<typename T>
static constexpr int GetOflag()
{
    return (std::is_const<T>::value ? O_RDONLY : O_RDWR);
}

static inline struct mock::passwd* getpwuid(uint32_t uid)
{
    return mock::posixMockActive ? mock::MockPsx->getpwuid(uid)
                                 : reinterpret_cast<mock::passwd*>(::orgpipc::psx::getpwuid(uid));
}

static inline struct mock::group* getgrgid(uint32_t gid)
{
    return mock::posixMockActive ? mock::MockPsx->getgrgid(gid)
                                 : reinterpret_cast<mock::group*>(::orgpipc::psx::getgrgid(gid));
}

static inline int getrlimit(int resource, struct rlimit* rlim)
{
    return mock::posixMockActive ? mock::MockPsx->getrlimit(resource, rlim) : ::orgpipc::psx::getrlimit(resource, rlim);
}

static inline int setrlimit(int resource, const struct rlimit* rlim)
{
    return mock::posixMockActive ? mock::MockPsx->setrlimit(resource, rlim) : ::orgpipc::psx::setrlimit(resource, rlim);
}

#if defined(__linux__)
static inline int epoll_ctl(int epfd, int op, int fd, struct epoll_event* event)
{
    return mock::posixMockActive ? mock::MockPsx->epoll_ctl(epfd, op, fd, event)
                                 : ::orgpipc::psx::epoll_ctl(epfd, op, fd, event);
}

static inline int epoll_wait(int epfd, struct epoll_event* events, int maxevents, int timeout)
{
    return mock::posixMockActive ? mock::MockPsx->epoll_wait(epfd, events, maxevents, timeout)
                                 : ::orgpipc::psx::epoll_wait(epfd, events, maxevents, timeout);
}
#endif // __linux__

} // namespace mockin
} // namespace psx
} // namespace pipc

#endif // PIPC_PSX_PSX_HPP
