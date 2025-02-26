// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2023 by Robert Bosch GmbH and DENSO CORPORATION. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef BOSCH_VRTE_LOG_CORE_SYSTEM_CALLS_MOCKH_
#define BOSCH_VRTE_LOG_CORE_SYSTEM_CALLS_MOCKH_

#include <gmock/gmock.h>
#include <sys/uio.h>
#include <atomic>

namespace bosch {
namespace vrte {
namespace log {

typedef void (*sighandler_t)(int);

class SysCallsMock final {
   public:
    MOCK_METHOD2(OsSignal, sighandler_t(int, sighandler_t));
    MOCK_METHOD1(OsUmask, mode_t(mode_t));
    MOCK_METHOD1(OsUnlink, int(const char *));
    MOCK_METHOD2(OsMkfifo, int(const char *, mode_t));
    MOCK_METHOD2(OsMkdir, int(const char *, mode_t));
    MOCK_METHOD2(OsStat, int(const char *, struct stat *t));
    MOCK_METHOD3(OsChown, int(const char *, uid_t, gid_t));
    MOCK_METHOD2(OsOpen, int(const char *, int));
    MOCK_METHOD1(OsClose, int(int));
    MOCK_METHOD3(OsRead, ssize_t(int, void *, size_t));
    MOCK_METHOD3(OsWritev, ssize_t(int, const struct iovec *, int));
    MOCK_METHOD4(OsCompare_exchange_strong, bool(std::atomic_size_t&, size_t, size_t, std::memory_order));

    ~SysCallsMock() = default;
};

// Declare the mock object and initialize it in the test module
extern std::unique_ptr<SysCallsMock> system_call_mock;

}  // namespace log
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_LOG_CORE_SYSTEM_CALLS_MOCKH_
