// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================
#include "internal/TsyncNamedSemaphore.h"

#include <fcntl.h>    /* For O_* constants */
#include <sys/stat.h> /* For mode constants */

#include <sstream>

#include "ara/core/abort.h"
#include "internal/SysCalls.h"

namespace ara {
namespace tsync {

TsyncNamedSemaphore::TsyncNamedSemaphore(const ara::core::String& name, OpenMode openMode) : name_(name) {
    int oFlags = O_CREAT;
    int mode = S_IRUSR | S_IWUSR | S_IROTH | S_IWOTH | S_IRGRP | S_IWGRP;
    sem_ = OsSemOpen(name.data(), oFlags, mode, (openMode == OpenMode::Signaled ? 1 : 0));
    if (sem_ == SEM_FAILED) {
        std::stringstream ss;
        ss << "TsyncNamedSemaphore::TsyncNamedSemaphore - failed to create semaphore " << name << " with error "
           << errno << "\n";

        ara::core::Abort(ss.str().c_str());
    }
}

TsyncNamedSemaphore::~TsyncNamedSemaphore() {
    OsSemClose(sem_);
    OsSemUnlink(name_.data());
}

void TsyncNamedSemaphore::lock() noexcept {
    if (OsSemWait(sem_) != 0) {
        std::stringstream ss;
        ss << "TsyncNamedSemaphore::lock() - sem_wait failed for semaphore " << name_ << " with error " << errno
           << "\n";

        ara::core::Abort(ss.str().c_str());
    }
}

void TsyncNamedSemaphore::unlock() noexcept {
    if (OsSemPost(sem_) != 0) {
        std::stringstream ss;
        ss << "TsyncNamedSemaphore::unlock() - sem_post failed for semaphore " << name_ << " with error " << errno
           << "\n";

        ara::core::Abort(ss.str().c_str());
    }
}

bool TsyncNamedSemaphore::try_lock() noexcept {
    return (OsSemTryWait(sem_) == 0);
}

int TsyncNamedSemaphore::get_value() const noexcept {
    int val;
    int result = OsSemGetValue(sem_, &val);
    if (result != 0) {
        // since we currently do not care for blocked processes,
        // only for pending signals, indicating errors with -1
        // is acceptable
        val = -1;
    }

    return val;
}

}  // namespace tsync
}  // namespace ara
