
// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "mocks/include/SysCallsShMemMock.h"

namespace bosch {
namespace vrte {
namespace tsync {

int OsShmOpen(const char* __name, int __oflag, mode_t __mode) {
    return shared_mem_mock->OsShmOpen(__name, __oflag, __mode);
}

int OsShmUnlink(const char* name) {
    return shared_mem_mock->OsShmUnlink(name);
}

int OsFtruncate(int __fd, off_t __length) {
    return shared_mem_mock->OsFtruncate(__fd, __length);
}

void* OsMmap(void* __addr, size_t __len, int __prot, int __flags, int __fd, off_t __offset) {
    return shared_mem_mock->OsMmap(__addr, __len, __prot, __flags, __fd, __offset);
}

int OsMunmap(void* addr, size_t len) {
    return shared_mem_mock->OsMunmap(addr, len);
}

int OsClose(int __fd) {
    if (shared_mem_mock) {
        return shared_mem_mock->OsClose(__fd);
    } else {
        return 0;
    }
}

}  // namespace tsync
}  // namespace vrte
}  // namespace bosch
