//==============================================================================================
// C O P Y R I G H T
//----------------------------------------------------------------------------------------------
// (c) 2021-2024 Robert Bosch GmbH and ETAS GmbH and DENSO CORPORATION. All rights reserved.
//
// The reproduction, distribution and utilization of this file as well as the communication of
// its contents to others without express authorization is prohibited. Offenders will be held
// liable for the payment of damages. All rights reserved in the event of the grant of a patent,
// utility model or design.
//==============================================================================================

/// @file promise.h
///
/// ara::core::Future is a composition of basic features of std::future
/// and methods borrowed from the C++ proposal N3857.
/// ara::core::Promise is the corresponding promise that returns an ara::core::Future.
//====================================================================================

#ifndef ARA_CORE_PROMISE_H_
#define ARA_CORE_PROMISE_H_

#include <exception>
#include <future>
#include <memory>
#include <system_error>
#include <utility>

#include "ara/core/error_code.h"
#include "ara/core/extension/mutex.h"
#include "ara/core/future.h"
#include "ara/core/internal/state.h"
#include "ara/core/result.h"

namespace ara {
namespace core {

///@brief ara::core specific variant of std::promise class
///
/// @tparam T  the type of value
/// @tparam E  the type of error
/// @tparam Alloc the type of memory allocator
///
/// @traceid{SWS_CORE_00340}
template <typename T, typename E = ErrorCode>
class Promise final {
    using R = Result<T, E>;
    using Lock = std::unique_lock<extension::Mutex>;

   public:
    /// Alias type for T
    using ValueType = T;

    /// @brief Default constructor
    ///
    /// This function behaves the same as the corresponding std::promise function.
    ///
    /// @traceid{SWS_CORE_00341}
    Promise()
        : mutex_{},
          lock_{},
          delegate_promise_{},
          extra_state_{std::make_shared<internal::State<T, E>>()},
          is_promise_satisfied{},
          is_future_retrieved{} {
    }

    /// @brief Constructs a Promise object with a custom allocator.
    ///
    /// This constructor creates a Promise object with an empty shared state, using the provided allocator.
    /// @tparam Alloc the type of the allocator passed to this constructor
    /// @param alloc  The allocator instance to use for allocation.
    template <typename Alloc>
    Promise(std::allocator_arg_t, const Alloc& alloc)
        : mutex_{},
          lock_{},
          delegate_promise_{std::allocator_arg, alloc},
          extra_state_{std::allocate_shared<internal::State<T, E>>(alloc)},
          is_promise_satisfied{},
          is_future_retrieved{} {
    }

    /// @brief Destructor for Promise objects
    ///
    /// This function behaves the same as the corresponding std::promise function.
    ///
    /// @traceid{SWS_CORE_00349}
    ~Promise() {
    }

    /// @brief Copy constructor shall be disabled.
    ///
    /// @traceid{SWS_CORE_00350}
    ///
    Promise(Promise const&) = delete;

    /// @brief Copy assignment operator shall be disabled.
    ///
    /// @traceid{SWS_CORE_00351}
    Promise& operator=(Promise const&) = delete;

    /// @brief Move constructor
    ///
    /// This function shall behave the same as the corresponding std::promise function.
    ///
    /// @param other  the other instance
    ///
    /// @traceid{SWS_CORE_00342}
    Promise(Promise&& other) noexcept
        : mutex_{}, 
          lock_{other.mutex_},
          delegate_promise_{std::move(other.delegate_promise_)},
          extra_state_{std::move(other.extra_state_)},
          is_promise_satisfied{other.is_promise_satisfied},
          is_future_retrieved{other.is_future_retrieved} {
        lock_.unlock();
    }

    /// @brief Move assignment
    ///
    /// This function shall behave the same as the corresponding std::promise function.
    ///
    /// @param other  the other instance
    ///
    /// @returns *this
    ///
    /// @traceid{SWS_CORE_00343}
    Promise& operator=(Promise&& other) noexcept {
        if (this != &other) {
            Lock lhsLock(mutex_, std::defer_lock);
            Lock rhsLock(other.mutex_, std::defer_lock);
            std::lock(lhsLock, rhsLock);
            delegate_promise_ = std::move(other.delegate_promise_);
            extra_state_ = std::move(other.extra_state_);
            is_promise_satisfied = other.is_promise_satisfied;
            is_future_retrieved = other.is_future_retrieved;
        }
        return *this;
    }

    /// @brief Swap the contents of this instance with another one's.
    ///
    /// This function shall behave the same as the corresponding std::promise function.
    ///
    /// @param other  the other instance
    ///
    /// @traceid{SWS_CORE_00352}
    void swap(Promise& other) noexcept {
        Lock lhsLock(mutex_, std::defer_lock);
        Lock rhsLock(other.mutex_, std::defer_lock);
        std::lock(lhsLock, rhsLock);

        using std::swap;
        swap(delegate_promise_, other.delegate_promise_);
        swap(extra_state_, other.extra_state_);
        swap(is_promise_satisfied, other.is_promise_satisfied);
        swap(is_future_retrieved, other.is_future_retrieved);
    }

    /// @brief Returns an associated Future for type T.
    ///
    /// The returned Future is set as soon as this Promise receives the result or an exception. This method must only be
    /// called once as it is not allowed to have multiple Futures per Promise.
    ///
    /// @throws Throws with ara::core::future_errc::no_state if the shared state has not been initialized.
    /// @throws Throws with ara::core::future_errc::future_already_retrieved if the futrure has already been retrieved.
    ///
    /// @returns a Future for type T
    ///
    /// @traceid{SWS_CORE_00344}
    Future<T, E> get_future() {
        check_shared_state();
        if (is_future_retrieved) {
            ErrorCode(ara::core::future_errc::future_already_retrieved).ThrowAsException();
        }
        is_future_retrieved = true;
        return Future<T, E>(delegate_promise_.get_future(), extra_state_);
    }

    /// @brief Copy a Result into the shared state and make the state ready.
    ///
    /// @param result the result to store
    ///
    /// @throws Throws with ara::core::future_errc::no_state if the shared state has not been initialized.
    /// @throws Throws with ara::core::future_errc::promise_already_satisfied if a value or error has already been set.
    ///
    /// @traceid{SWS_CORE_00355}
    void SetResult(const Result<T, E>& result) {
        Lock lock(mutex_);
        check_shared_state();
        if (is_promise_satisfied) {
            ErrorCode(ara::core::future_errc::promise_already_satisfied).ThrowAsException();
        }
        delegate_promise_.set_value(result);
        is_promise_satisfied = true;
        extra_state_->FireContinuation();
    }

    /// @brief Move a Result into the shared state and make the state ready.
    ///
    /// @param result the result to store
    ///
    /// @throws Throws with ara::core::future_errc::no_state if the shared state has not been initialized.
    /// @throws Throws with ara::core::future_errc::promise_already_satisfied if a value or error has already been set.
    ///
    /// @traceid{SWS_CORE_00356}
    void SetResult(Result<T, E>&& result) {
        Lock lock(mutex_);
        check_shared_state();
        if (is_promise_satisfied) {
            ErrorCode(ara::core::future_errc::promise_already_satisfied).ThrowAsException();
        }
        delegate_promise_.set_value(std::move(result));
        is_promise_satisfied = true;
        extra_state_->FireContinuation();
    }

    /// @brief Move an error into the shared state and make the state ready.
    ///
    /// @param error  the error to store
    ///
    /// @throws Throws with ara::core::future_errc::no_state if the shared state has not been initialized.
    /// @throws Throws with ara::core::future_errc::promise_already_satisfied if a value or error has already been set.
    ///
    /// @traceid{SWS_CORE_00353}
    void SetError(E&& error) {
        R r = R::FromError(std::move(error));
        SetResult(std::move(r));
    }

    /// @brief Copy an error into the shared state and make the state ready.
    ///
    /// @param error  the error to store
    ///
    /// @throws Throws with ara::core::future_errc::no_state if the shared state has not been initialized.
    /// @throws Throws with ara::core::future_errc::promise_already_satisfied if a value or error has already been set.
    ///
    /// @traceid{SWS_CORE_00354}
    /// on one promise, SetError after set_exception will throw exception
    void SetError(E const& error) {
        R r = R::FromError(error);
        SetResult(r);
    }

    /// @brief Sets an exception.
    ///
    /// Calling Get() on the associated Future will rethrow the exception in the context the Future's method was called in.
    ///
    /// @param p exception_ptr to set
    ///
    /// @note This method is DEPRECATED. The exception is defined by the error code.
    void set_exception(std::exception_ptr p) {
        Lock lock(mutex_);
        delegate_promise_.set_exception(p);
        extra_state_->FireContinuation();
    }

    /// @brief Move a value into the shared state and make the state ready.
    ///
    /// @param value the value to store
    ///
    /// @throws Throws with ara::core::future_errc::no_state if the shared state has not been initialized.
    /// @throws Throws with ara::core::future_errc::promise_already_satisfied if a value or error has already been set.
    ///
    /// @traceid{SWS_CORE_00346}
    void set_value(T&& value) {
        R r = std::move(value);
        SetResult(std::move(r));
    }

    /// @brief Copy a value into the shared state and make the state ready.
    ///
    /// @param value the value to store
    ///
    /// @throws Throws with ara::core::future_errc::no_state if the shared state has not been initialized.
    /// @throws Throws with ara::core::future_errc::promise_already_satisfied if a value or error has already been set.
    ///
    /// @traceid{SWS_CORE_00345}
    void set_value(T const& value) {
        R r = value;
        SetResult(r);
    }

   private:
    void check_shared_state() {
        if (!extra_state_) {
            ErrorCode(ara::core::future_errc::no_state).ThrowAsException();
        }
    }

    extension::Mutex mutex_;
    Lock lock_;
    std::promise<R> delegate_promise_;
    std::shared_ptr<internal::State<T, E>> extra_state_;
    bool is_promise_satisfied = false;
    bool is_future_retrieved = false;
};

/// @brief Explicit specialization of Promise for void
///
/// @tparam E  the type of error
/// @traceid{SWS_CORE_06340}
template <typename E>
class Promise<void, E> final {
    using R = Result<void, E>;

    using Lock = std::unique_lock<extension::Mutex>;

   public:    
    /// Alias type for T = void
    using ValueType = void;

    /// @brief Default constructor
    ///
    /// This function behaves the same as the corresponding std::promise function.
    ///
    /// @traceid{SWS_CORE_06341}
    Promise()
        : mutex_{},
          lock_{},
          delegate_promise_{},
          extra_state_{std::make_shared<internal::State<void, E>>()},
          is_promise_satisfied{},
          is_future_retrieved{} {
    }

    /// @brief Constructs a Promise object with a custom allocator.
    ///
    /// This constructor creates a Promise object with an empty shared state, using the provided allocator.
    /// @tparam Alloc the type of the allocator passed to this constructor
    /// @param alloc  The polymorphic allocator instance to use for allocation.
    template <typename Alloc>
    Promise(std::allocator_arg_t, const Alloc& alloc)
        : mutex_{},
          lock_{},
          delegate_promise_{std::allocator_arg, alloc},
          extra_state_{std::allocate_shared<internal::State<void, E>>(alloc)},
          is_promise_satisfied{},
          is_future_retrieved{} {
    }

    /// @brief Destructor for Promise objects
    ///
    /// This function behaves the same as the corresponding std::promise function.
    ///
    /// @traceid{SWS_CORE_06349}
    ~Promise() {
    }

    /// @brief Copy constructor shall be disabled.
    ///
    /// @traceid{SWS_CORE_06350}
    Promise(Promise const&) = delete;

    /// @brief Copy assignment operator shall be disabled.
    ///
    /// @traceid{SWS_CORE_06351}
    Promise& operator=(Promise const&) = delete;

    /// @brief Move constructor
    ///
    /// This function shall behave the same as the corresponding std::promise function.
    ///
    /// @param other  the other instance
    ///
    /// @traceid{SWS_CORE_06342}
    Promise(Promise&& other) noexcept
        : mutex_{},
          lock_{other.mutex_},
          delegate_promise_{std::move(other.delegate_promise_)},
          extra_state_{std::move(other.extra_state_)},
          is_promise_satisfied{other.is_promise_satisfied},
          is_future_retrieved{other.is_future_retrieved} {
        lock_.unlock();
    }

    /// @brief Move assignment
    ///
    /// This function shall behave the same as the corresponding std::promise function.
    ///
    /// @param other  the other instance
    ///
    /// @returns *this
    ///
    /// @traceid{SWS_CORE_06343}
    Promise& operator=(Promise&& other) noexcept {
        if (this != &other) {
            Lock lhsLock(mutex_, std::defer_lock);
            Lock rhsLock(other.mutex_, std::defer_lock);
            std::lock(lhsLock, rhsLock);

            delegate_promise_ = std::move(other.delegate_promise_);
            extra_state_ = std::move(other.extra_state_);
            is_promise_satisfied = other.is_promise_satisfied;
            is_future_retrieved = other.is_future_retrieved;
        }
        return *this;
    }

    /// @brief Swap the contents of this instance with another one's.
    ///
    /// This function shall behave the same as the corresponding std::promise function.
    ///
    /// @param other  the other instance
    ///
    /// @traceid{SWS_CORE_06352}
    void swap(Promise& other) noexcept {
        Lock lhsLock(mutex_, std::defer_lock);
        Lock rhsLock(other.mutex_, std::defer_lock);
        std::lock(lhsLock, rhsLock);

        using std::swap;
        swap(delegate_promise_, other.delegate_promise_);
        swap(extra_state_, other.extra_state_);
        swap(is_promise_satisfied, other.is_promise_satisfied);
        swap(is_future_retrieved, other.is_future_retrieved);
    }

    /// @brief Returns an associated Future for type T.
    ///
    /// The returned Future is set as soon as this Promise receives the result or an exception. This method must only be
    /// called once as it is not allowed to have multiple Futures per Promise.
    ///
    /// @throws Throws with ara::core::future_errc::no_state if the shared state has not been initialized.
    /// @throws Throws with ara::core::future_errc::future_already_retrieved if the futrure has already been retrieved.
    ///
    /// @returns a Future for type T
    ///
    /// @traceid{SWS_CORE_06344}
    Future<void, E> get_future() {
        check_shared_state();
        if (is_future_retrieved) {
            ErrorCode(ara::core::future_errc::future_already_retrieved).ThrowAsException();
        }
        is_future_retrieved = true;
        return Future<void, E>(delegate_promise_.get_future(), extra_state_);
    }

    /// @brief Copy a Result into the shared state and make the state ready.
    ///
    /// @param result the result to store
    ///
    /// @throws Throws with ara::core::future_errc::no_state if the shared state has not been initialized.
    /// @throws Throws with ara::core::future_errc::promise_already_satisfied if a value or error has already been set.
    ///
    /// @traceid{SWS_CORE_06355}
    void SetResult(const Result<void, E>& result) {
        Lock lock(mutex_);
        check_shared_state();
        if (is_promise_satisfied) {
            ErrorCode(ara::core::future_errc::promise_already_satisfied).ThrowAsException();
        }
        delegate_promise_.set_value(result);
        is_promise_satisfied = true;
        extra_state_->FireContinuation();
    }

    /// @brief Move a Result into the shared state and make the state ready.
    ///
    /// @param result the result to store
    ///
    /// @throws Throws with ara::core::future_errc::no_state if the shared state has not been initialized.
    /// @throws Throws with ara::core::future_errc::promise_already_satisfied if a value or error has already been set.
    ///
    /// @traceid{SWS_CORE_06356}
    void SetResult(Result<void, E>&& result) {
        Lock lock(mutex_);
        check_shared_state();
        if (is_promise_satisfied) {
            ErrorCode(ara::core::future_errc::promise_already_satisfied).ThrowAsException();
        }
        delegate_promise_.set_value(std::move(result));
        is_promise_satisfied = true;
        extra_state_->FireContinuation();
    }

    /// @brief Make the shared state ready.
    ///
    /// @traceid{SWS_CORE_06345}
    void set_value() {
        R r = R::FromValue();
        SetResult(std::move(r));
    }

    /// @brief Move an error into the shared state and make the state ready.
    ///
    /// @param error  the error to store
    ///
    /// @throws Throws with ara::core::future_errc::no_state if the shared state has not been initialized.
    /// @throws Throws with ara::core::future_errc::promise_already_satisfied if a value or error has alrteady been set.
    ///
    /// @traceid{SWS_CORE_06353}
    void SetError(E&& err) {
        R r = R::FromError(std::move(err));
        SetResult(std::move(r));
    }

    /// @brief Copy an error into the shared state and make the state ready.
    ///
    /// @param error  the error to store
    ///
    /// @throws Throws with ara::core::future_errc::no_state if the shared state has not been initialized.
    /// @throws Throws with ara::core::future_errc::promise_already_satisfied if a value or error has alrteady been set.
    ///
    /// @traceid{SWS_CORE_06354}
    void SetError(E const& err) {
        R r = R::FromError(err);
        SetResult(r);
    }

    /// @brief Sets an exception.
    ///
    /// Calling Get() on the associated Future will rethrow the exception in the context the Future's method was called in.
    ///
    /// @param p exception_ptr to set
    ///
    /// @note This method is DEPRECATED. The exception is defined by the error code.
    void set_exception(std::exception_ptr p) {
        Lock lock(mutex_);
        delegate_promise_.set_exception(p);
        extra_state_->FireContinuation();
    }

   private:
   /// @brief Used to check extra state is a valid pointer or not.
    void check_shared_state() {
        if (!extra_state_) {
            ErrorCode(ara::core::future_errc::no_state).ThrowAsException();
        }
    }

    extension::Mutex mutex_;
    Lock lock_;
    std::promise<R> delegate_promise_;
    std::shared_ptr<internal::State<void, E>> extra_state_;
    bool is_promise_satisfied = false;
    bool is_future_retrieved = false;
};

}  // namespace core
}  // namespace ara

namespace std {

template <typename T, typename Alloc>
// RULECHECKER_comment(1, 1, check_template_specialization_location, "Template struct cannot be defined in the same file with the initial uses_allocator struct. uses_allocator is defined initially in memory header.", true)
struct uses_allocator<ara::core::Promise<T>, Alloc> : public true_type {};

}  // namespace std

#endif  // ARA_CORE_PROMISE_H_
