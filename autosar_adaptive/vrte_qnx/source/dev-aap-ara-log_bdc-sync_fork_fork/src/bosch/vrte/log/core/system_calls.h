// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_SYSTEM_CALLS_H_
#define BOSCH_VRTE_LOG_CORE_SYSTEM_CALLS_H_

#include <sys/stat.h>
#include <sys/types.h>
#include <sys/uio.h>
#include <atomic>

namespace bosch {
namespace vrte {
namespace log {

using sighandler_t = void (*)(int);
sighandler_t OsSignal(int signum, sighandler_t sighandler);
mode_t OsUmask(mode_t mask);
int OsUnlink(const char *pathname);
int OsMkfifo(const char *pathname, mode_t mode);
int OsMkdir(const char *pathname, mode_t mode);
int OsStat(const char *pathname, struct stat *buf);
int OsChown(const char *pathname, uid_t owner, gid_t group);
int OsOpen(const char *pathname, int flags);
int OsClose(int fd);
ssize_t OsRead(int fd, void *buf, size_t count);
ssize_t OsWritev(int fd, const struct iovec *iov, int iovcnt);
bool OsCompare_exchange_strong(std::atomic_size_t &index, size_t current_index, size_t new_index, std::memory_order order);

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_SYSTEM_CALLS_H_
