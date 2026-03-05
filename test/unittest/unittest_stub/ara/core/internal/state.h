//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) [2021-2025] Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file state.h
/// @brief Contains the shared-state between Future/Promise & maintains the action on callback invocation
//========================================================================================================

#ifndef ARA_CORE_INTERNAL_STATE_H_
#define ARA_CORE_INTERNAL_STATE_H_

#include <future>
#include <memory>
#include <utility>

#include "ara/core/extension/mutex.h"
#include "ara/core/internal/unique_function.h"
#include "ara/core/result.h"

namespace ara {
namespace core {

/* Forward declaration */
template <typename, typename>
class Future;

namespace internal {
/**
 * @brief Class State maintains the action (Set, Fire or Execute) on callback
 *
 * @private
 */

template <typename T, typename E = ara::core::ErrorCode>
class State : public std::enable_shared_from_this<State<T, E>> {
   public:
    State()
        : std::enable_shared_from_this<State<T, E>>(),
          unique_continuation_{},
          std_future_{},
          mutex_{},
          continuation_invoked_{false} {
    }

    ~State() = default;

    /**
     * @brief Executes the stored continuation.
     */
    void FireContinuation() {
        std::unique_lock<extension::Mutex> lock(mutex_);
        if (HasContinuation() && !IsContinuationInvoked()) {
            unique_continuation_(get_future());
            continuation_invoked_ = true;
        }
    }

    /**
     * @brief Sets the continuation.
     *
     * @param func The continuation to be set.
     * @param predecessor_future The Future object to be passed as argument to continuation.
     */
    template <typename Func, class Predecessor, typename Alloc>
    void SetContinuation(Func&& func, Predecessor& predecessor_future, const Alloc& alloc) {
        std::unique_lock<extension::Mutex> lock(mutex_);
        unique_continuation_.StoreFunction(std::forward<Func>(func), alloc);
        // the following will invalidate the predecessor_future 
        std_future_ = std::move(predecessor_future.delegate_future_);

        if ((std::future_status::ready == std_future_.wait_for(std::chrono::seconds::zero()))) {
            // the state is ready, invoke the continuation immediately
            FireContinuationNoLock();
        }
    }

   private:
    /**
     * @brief Executes the stored continuation.
     *
     * @note A mutex lock should be set before calling this function
     */
    void FireContinuationNoLock() {
        if (HasContinuation() && !IsContinuationInvoked()) {
            unique_continuation_(get_future());
            continuation_invoked_ = true;
        }
    }

    /**
     * @brief Returns if a continuation exists.
     *
     * @note A mutex lock should be set before calling this function
     * @return true if a continuation exists, false otherwise.
     */
    bool HasContinuation() const {
        return static_cast<bool>(unique_continuation_);
    }

    /**
     * @brief Returns if a continuation is invoked already or not.
     *
     * @note A mutex lock should be set before calling this function
     * @return true if a continuation is invoked, false otherwise.
     */
    bool IsContinuationInvoked() const {
        return continuation_invoked_;
    }

    ara::core::Future<T, E> get_future() {
        return ara::core::Future<T, E>(std::move(std_future_), this->shared_from_this());
    }

    AllocatorAwareFunction<void(ara::core::Future<T, E>)> unique_continuation_;
    std::future<ara::core::Result<T, E>> std_future_;
    extension::Mutex mutex_;
    bool continuation_invoked_;
};

}  // namespace internal
}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_INTERNAL_STATE_H_
