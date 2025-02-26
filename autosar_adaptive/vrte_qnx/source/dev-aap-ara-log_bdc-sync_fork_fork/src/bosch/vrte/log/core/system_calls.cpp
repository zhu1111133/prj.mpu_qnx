// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "system_calls.h"

#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/uio.h>
#include <unistd.h>

#include <csignal>
#include <atomic>

namespace bosch {
namespace vrte {
namespace log {

sighandler_t OsSignal(int signum, sighandler_t sighandler) {
    return signal(signum, sighandler);
}

mode_t OsUmask(mode_t mask) {
    return umask(mask);
}

int OsUnlink(const char *pathname) {
    return unlink(pathname);
}
int OsMkfifo(const char *pathname, mode_t mode) {
    return mkfifo(pathname, mode);
}

int OsMkdir(const char *pathname, mode_t mode) {
    return mkdir(pathname, mode);
}

int OsStat(const char *pathname, struct stat *buf) {
    return stat(pathname, buf);
}

int OsChown(const char *pathname, uid_t owner, gid_t group) {
    return chown(pathname, owner, group);
}

int OsOpen(const char *pathname, int flags) {
    return open(pathname, flags);
}

int OsClose(int fd) {
    return close(fd);
}

ssize_t OsRead(int fd, void *buf, size_t count) {
    return read(fd, buf, count);
}

ssize_t OsWritev(int fd, const struct iovec *iov, int iovcnt) {
    return writev(fd, iov, iovcnt);
}
// RULECHECKER_comment(1, 1, check_max_parameters, "It's intentional, the number and type of the parameters is modelled after the equivalent POSIX function.", true)
bool OsCompare_exchange_strong(std::atomic_size_t &index, size_t current_index, size_t new_index, std::memory_order order) {
    return index.compare_exchange_strong(current_index, new_index, order);
}
}  // namespace log
}  // namespace vrte
}  // namespace bosch
