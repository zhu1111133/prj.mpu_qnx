
// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "mocks/include/SysCallsThreadMock.h"

#include <fcntl.h>
#include <stdarg.h>
#include <sys/mman.h>
#include <unistd.h>

using namespace bosch::vrte::tsync;
namespace bosch {
namespace vrte {
namespace tsync {

int OsThreadCreate(pthread_t* thread,
                    const pthread_attr_t* attr,
                    void *(*start_routine)(void *),
                    void* arg) {
    return thread_mock->OsThreadCreate(thread, attr, start_routine, arg);
}

int OsThreadJoin(pthread_t thread, void** retval) {
    return thread_mock->OsThreadJoin(thread, retval);
}

}  // namespace tsync
}  // namespace vrte
}  // namespace bosch
