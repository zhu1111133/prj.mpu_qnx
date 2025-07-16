//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2024 ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file mutex.cpp
//==============================================================================

#include "ara/core/extension/mutex.h"

#include <cstring>

#include "ara/core/abort.h"

namespace ara {
namespace core {
namespace extension {

void Mutex::lock() {
    SuccessOrAbort(pthread_mutex_lock(&mutex_));
}

bool Mutex::try_lock() {
    return (pthread_mutex_trylock(&mutex_) == 0);
}

void Mutex::unlock() {
    SuccessOrAbort(pthread_mutex_unlock(&mutex_));
}

Mutex::native_handle_type Mutex::native_handle() {
    return &mutex_;
}

Mutex::~Mutex() noexcept {
  //  SuccessOrAbort(pthread_mutex_destroy(&mutex_));
        // Not checking the return of the 
    // pthread_mutex_destroy call to
    // unblock the QNX 8 Rollout. 
    // Undefined behavior, LLVM does the same.
    (void)pthread_mutex_destroy(&mutex_);
}

void Mutex::SuccessOrAbort(int ret) {
    if (ret != 0) {
        ara::core::Abort(std::strerror(ret));
    } else {
        // Success
    }
}

}  // namespace extension
}  // namespace core
}  // namespace ara