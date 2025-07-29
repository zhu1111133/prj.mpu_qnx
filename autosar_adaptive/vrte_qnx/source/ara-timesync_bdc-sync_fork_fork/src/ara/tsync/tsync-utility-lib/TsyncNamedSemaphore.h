// =============================================================================
//  C O P Y R I G H T
// -----------------------------------------------------------------------------
//  Copyright (c) 2021-2022 by Robert Bosch GmbH. All rights reserved.
//
//  This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
//  distribution is an offensive act against international law and may be
//  prosecuted under federal law. Its content is company confidential.
// =============================================================================

#ifndef ARA_TSYNC_INTERNAL_TSYNCNAMEDSEMAPHORE_H_
#define ARA_TSYNC_INTERNAL_TSYNCNAMEDSEMAPHORE_H_

#include <ara/core/string.h>
#include <semaphore.h>

namespace ara {
namespace tsync {

class TsyncNamedSemaphore final {
   public:
    enum class OpenMode { Signaled, Unsignaled };

    TsyncNamedSemaphore(const ara::core::String& name, OpenMode openMode);
    TsyncNamedSemaphore() = delete;
    TsyncNamedSemaphore(const TsyncNamedSemaphore&) = delete;
    TsyncNamedSemaphore& operator=(const TsyncNamedSemaphore&) = delete;
    ~TsyncNamedSemaphore();

    bool try_lock() noexcept;
    int get_value() const noexcept;
    // std::BasicLockable requirements
    void lock(void) noexcept;
    void unlock(void) noexcept;

   private:
    ara::core::String name_;
    sem_t* sem_;
};

}  // namespace tsync
}  // namespace ara

#endif  // ARA_TSYNC_INTERNAL_TSYNCNAMEDSEMAPHORE_H_
