// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "system_calls_mock.h"

namespace bosch {
namespace vrte {
namespace log {

sighandler_t OsSignal(int signum, sighandler_t sighandler) {
    return system_call_mock->OsSignal(signum, sighandler);
}

mode_t OsUmask(mode_t mask) {
    return system_call_mock->OsUmask(mask);
}

int OsUnlink(const char *pathname) {
    return system_call_mock->OsUnlink(pathname);
}
int OsMkfifo(const char *pathname, mode_t mode) {
    return system_call_mock->OsMkfifo(pathname, mode);
}

int OsMkdir(const char *pathname, mode_t mode) {
    return system_call_mock->OsMkdir(pathname, mode);
}

int OsStat(const char *pathname, struct stat *buf) {
    return system_call_mock->OsStat(pathname, buf);
}

int OsChown(const char *pathname, uid_t owner, gid_t group) {
    return system_call_mock->OsChown(pathname, owner, group);
}

int OsOpen(const char *pathname, int flags) {
    return system_call_mock->OsOpen(pathname, flags);
}

int OsClose(int fd) {
    return system_call_mock->OsClose(fd);
}

ssize_t OsRead(int fd, void *buf, size_t count) {
    return system_call_mock->OsRead(fd, buf, count);
}

ssize_t OsWritev(int fd, const struct iovec *iov, int iovcnt) {
    return system_call_mock->OsWritev(fd, iov, iovcnt);
}

bool OsCompare_exchange_strong(std::atomic_size_t &index, size_t current_index, size_t new_index, std::memory_order order) {
    return system_call_mock->OsCompare_exchange_strong(index, current_index, new_index, order);
}
}  // namespace log
}  // namespace vrte
}  // namespace bosch
