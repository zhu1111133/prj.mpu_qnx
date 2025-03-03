
// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#include "mocks/include/SysCallsNamedSemMock.h"

#include <fcntl.h>
#include <stdarg.h>
#include <sys/mman.h>
#include <unistd.h>

using namespace bosch::vrte::tsync;
namespace bosch {
namespace vrte {
namespace tsync {

sem_t* OsSemOpen(const char* name, int oflag) {
    return named_semaphore_mock->OsSemOpen(name, oflag);
}
sem_t* OsSemOpen(const char* name, int oflag, mode_t mode, unsigned int value) {
    return named_semaphore_mock->OsSemOpen(name, oflag, mode, value);
}

int OsSemClose(sem_t* sem) {
    return named_semaphore_mock->OsSemClose(sem);
}

int OsSemUnlink(const char* name) {
    return named_semaphore_mock->OsSemUnlink(name);
}

int OsSemWait(sem_t* sem) {
    return named_semaphore_mock->OsSemWait(sem);
}

int OsSemPost(sem_t* sem) {
    return named_semaphore_mock->OsSemPost(sem);
}

int OsSemTryWait(sem_t* sem) {
    return named_semaphore_mock->OsSemTryWait(sem);
}

int OsSemGetValue(sem_t* sem, int* value) {
    return named_semaphore_mock->OsSemGetValue(sem, value);
}

}  // namespace tsync
}  // namespace vrte
}  // namespace bosch
