//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2022-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SA_PSX_PSX_HPP
#define PIPC_SA_PSX_PSX_HPP

#include <cstdio>
#include <cstdlib>
#include <fcntl.h>
#include <grp.h>
#include <iostream>
#include <pwd.h>
#include <semaphore.h>
#if defined(__linux__)
#    include <sys/epoll.h>
#endif // __linux__
#include <sys/mman.h>
#include <sys/resource.h>
#include <sys/socket.h>
#include <sys/stat.h> /* For mode constants */
#include <sys/types.h>
#include <unistd.h>

#if defined(PIPC_SA_USE_ARA_DEPS)
#    include "ara/core/abort.h"
#endif

namespace pipc_sa
{
/**
 * @brief Namespace for posix wrapper functions and functionality abstractions.
 *
 * Contains wrapper for posix functions and functionality abstractions like ACL.
 */
namespace psx
{
/**
 * @brief Get the oflag depending on a template parameter.
 *
 * Checks if the template parameter T is a const type and chooses the appropriate oflag for the memory mapping.
 *
 * @return constexpr int O_RDONLY for const types, O_RDWR otherwise.
 */
template<typename T>
constexpr int GetOflag()
{
    return (std::is_const<T>::value ? O_RDONLY : O_RDWR);
}

/** @brief Redirection to errno. */
static inline int get_errno()
{
    return errno;
}

#if defined(__linux__)
/** @brief Redirection to socket. */
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
static inline int socket(int domain, int type, int protocol)
{
    return ::socket(domain, type, protocol);
}

/** @brief Redirection to connect. */
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
static inline int connect(int fd, const struct sockaddr* addr, socklen_t addrlen)
{
    return ::connect(fd, addr, addrlen);
}

/** @brief Redirection to getsockopt. */
// RULECHECKER_comment(2, 1, check_max_parameters, "Wrapper to posix call", true_no_defect)
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
static inline int getsockopt(int fd, int level, int optname, void* optval, socklen_t* optlen)
{
    return ::getsockopt(fd, level, optname, optval, optlen);
}

/** @brief Redirection to setsockopt. */
// RULECHECKER_comment(2, 1, check_max_parameters, "Wrapper to posix call", true_no_defect)
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
static inline int setsockopt(int fd, int level, int optname, const void* optval, socklen_t optlen)
{
    return ::setsockopt(fd, level, optname, optval, optlen);
}

/** @brief Redirection to bind. */
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
static inline int bind(int fd, const struct sockaddr* addr, socklen_t addrlen)
{
    return ::bind(fd, addr, addrlen);
}

/** @brief Redirection to listen. */
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
static inline int listen(int fd, int backlog)
{
    return ::listen(fd, backlog);
}
#endif // __linux__

/** @brief Redirection to close. */
static inline int close(int fd)
{
    return ::close(fd);
}

/** @brief Redirection to unlink. */
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
static inline int unlink(const char* path)
{
    return ::unlink(path);
}

/** @brief Redirection to open. */
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
static inline int open(const char* path, int flags, mode_t mode)
{
    return ::open(path, flags, mode);
}

/** @brief Redirection to ftruncate. */
static inline int ftruncate(int fd, off_t length)
{
    return ::ftruncate(fd, length);
}

#if defined(__linux__)
/** @brief Redirection to socket accept. */
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
static inline int accept(int fd, struct sockaddr* addr, socklen_t* addr_len)
{
    return ::accept(fd, addr, addr_len);
}
#endif // __linux__

#if defined(__linux__)
/** @brief Redirection to socket recv. */
// RULECHECKER_comment(2, 1, check_max_parameters, "Wrapper to posix call", true_no_defect)
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
static inline ssize_t recv(int fd, void* buf, size_t n, int flags)
{
    return ::recv(fd, buf, n, flags);
}
#endif // __linux__

#if defined(__linux__)
/** @brief Redirection to socket send. */
// RULECHECKER_comment(2, 1, check_max_parameters, "Wrapper to posix call", true_no_defect)
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
static inline ssize_t send(int fd, const void* buf, size_t n, int flags)
{
    return ::send(fd, buf, n, flags);
}
#endif // __linux__

#if defined(__linux__)
/** @brief Redirection to socket shutdown. */
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
static inline int shutdown(int fd, int how)
{
    return ::shutdown(fd, how);
}
#endif // __linux__

/** @brief Redirection to sem_init. */
static inline int sem_init(sem_t* sem, int pshared, unsigned int value)
{
    return ::sem_init(sem, pshared, value);
}

/** @brief Redirection to sem_destroy. */
static inline int sem_destroy(sem_t* sem)
{
    return ::sem_destroy(sem);
}

/** @brief Redirection to sem_wait. */
static inline int sem_wait(sem_t* sem)
{
    return ::sem_wait(sem);
}

/** @brief Redirection to sem_clockwait. */
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
static inline int sem_clockwait(sem_t* sem, const struct timespec* abstime)
{
#if defined(__linux__)
    return ::sem_clockwait(sem, CLOCK_MONOTONIC, abstime);
#else
    return ::sem_timedwait_monotonic(sem, abstime);
#endif
}

/** @brief Redirection to sem_post. */
static inline int sem_post(sem_t* sem)
{
    return ::sem_post(sem);
}

/** @brief Redirection to sem_getvalue. */
static inline int sem_getvalue(sem_t* sem, int* sval)
{
    return ::sem_getvalue(sem, sval);
}

/** @brief Redirection to std::abort. */
[[noreturn]] static inline void abort()
{
#if defined(PIPC_SA_USE_ARA_DEPS)
    ara::core::Abort(nullptr);
#else
    // keyword-check-suppress
    std::abort();
#endif
}

/** @brief Redirection to std::shm_open. */
static inline int shm_open(const char* name, int oflag, mode_t mode)
{
    return ::shm_open(name, oflag, mode);
}

/** @brief Redirection to std::mmap. */
// RULECHECKER_comment(1, 1, check_max_parameters, "Wrapper to posix call", true_no_defect)
static inline void* mmap(void* addr, size_t len, int prot, int flags, int fd, off_t offset)
{
    return ::mmap(addr, len, prot, flags, fd, offset);
}

/** @brief Redirection to std::munmap. */
static inline int munmap(void* addr, size_t len)
{
    return ::munmap(addr, len);
}

/** @brief Redirection to std::mlock. */
static inline int mlock(const void* addr, size_t len)
{
    return ::mlock(addr, len);
}

/** @brief Redirection to std::shm_unlink. */
static inline int shm_unlink(const char* name)
{
    return ::shm_unlink(name);
}

/** @brief Redirection to umask. */
static inline mode_t umask(mode_t mask)
{
    return ::umask(mask);
}

/** @brief Redirection to std::getpwuid. */
static inline struct passwd* getpwuid(uid_t uid)
{
    return ::getpwuid(uid);
}

/** @brief Redirection to std::getgrgid. */
static inline struct group* getgrgid(gid_t gid)
{
    return ::getgrgid(gid);
}

/** @brief Redirection to std::getrlimit. */
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
static inline int getrlimit(int resource, struct rlimit* rlim)
{
    return ::getrlimit(resource, rlim);
}

/** @brief Redirection to std::setrlimit. */
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
static inline int setrlimit(int resource, const struct rlimit* rlim)
{
    return ::setrlimit(resource, rlim);
}

#if defined(__linux__)
/** @brief Redirection to epoll_ctl. */
// RULECHECKER_comment(2, 1, check_max_parameters, "Wrapper to posix call", true_no_defect)
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
static inline int epoll_ctl(int epfd, int op, int fd, struct epoll_event* event)
{
    return ::epoll_ctl(epfd, op, fd, event);
}

/** @brief Redirection to epoll_wait. */
// RULECHECKER_comment(2, 1, check_max_parameters, "Wrapper to posix call", true_no_defect)
// coverity[autosar_cpp14_a0_1_3_violation:FALSE] This function is used.
static inline int epoll_wait(int epfd, struct epoll_event* events, int maxevents, int timeout)
{
    return ::epoll_wait(epfd, events, maxevents, timeout);
}
#endif // __linux__

} // namespace psx
} // namespace pipc_sa

#endif // PIPC_SA_PSX_PSX_HPP
