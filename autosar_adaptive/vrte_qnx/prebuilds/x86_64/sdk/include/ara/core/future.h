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

/// @file future.h
/// @brief Interface to class ara::core::Future
///
/// ara::core::Future is a composition of basic features of std::future
/// and methods borrowed from the C++ proposal N3857.
//==============================================================================================

#ifndef ARA_CORE_FUTURE_H_
#define ARA_CORE_FUTURE_H_

#include <cassert>
#include <chrono>
#include <future>
#include <memory>
#include <system_error>
#include <utility>

#include "ara/core/abort.h"
#include "ara/core/core_error_domain.h"
#include "ara/core/error_code.h"
#include "ara/core/exception.h"
#include "ara/core/extension/mutex.h"
#include "ara/core/future_error_domain.h"
#include "ara/core/internal/state.h"
#include "ara/core/result.h"
#include "ara/core/pmr/memory_resource.h"

namespace ara {
namespace core {

/* Forward declaration */
template <typename, typename>
class Promise;

/// @brief Specifies the state of a Future as returned by wait_for() and wait_until().
///
/// These definitions are equivalent to the ones from std::future_status. However, no
/// item equivalent to std::future_status::deferred is available here.
///
/// The numerical values of the enum items are implementation-defined.
///
/// @traceid{SWS_CORE_00361}
enum class future_status : uint8_t {
    kReady = 1,  ///< the shared state is ready
    kTimeout,    ///< the shared state did not become ready before the specified timeout has passed
};

/// @brief out streaming operator overloaded for future exception
///
/// @tparam out the object of ostream
/// @tparam ex the FutureException to be outstreamed
///
/// @returns outstreams the buffered message with type of exception and kind of exception.
inline std::ostream& operator<<(std::ostream& out, FutureException const& ex) {
    return (out << "FutureException: " << ex.Error() << " (" << ex.what() << ")");
}

/// @brief Provides ara::core specific Future operations to collect the results of an asynchronous call.
///
/// @tparam T  the type of values
/// @tparam E  the type of errors
/// @tparam Alloc the type of memory allocator
///
/// Much of its functionality is delegated to std::future and all methods that resemble std::future are guaranteed to
/// behave the same.
///
/// If the valid() member function of an instance returns true, all other methods are guaranteed to work on that
/// instance. Otherwise, they may fail with or without an exception. A thrown exception will be of type
/// std::future_error.
///
/// Having an invalid future will usually happen when the future was moved from using the move constructor or move
/// assignment.
///
/// A custom memory allocator can be used to avoid dynamic memory allocation. This allocator is propagated to all
/// new futures created by calls to then().
///
/// @traceid{SWS_CORE_00321}
template <typename T, typename E = ErrorCode>
class Future final {
    using R = Result<T, E>;
    using Lock = std::unique_lock<extension::Mutex>;

   public:
    /// Alias type for T
    using ValueType = T;
    /// Alias type for the Promise type collaborating with this Future type
    using PromiseType = Promise<T, E>;
    /// Alias type for the future_status type
    using Status = future_status;

    /// @brief Default constructor
    ///
    /// @traceid{SWS_CORE_00322}
    Future() noexcept
        : mutex_{},
          lock_{},
          delegate_future_{},
          extra_state_{} {
    }

    /// @brief Move construct from another instance.
    ///
    /// @param other  the other instance
    ///
    /// @traceid{SWS_CORE_00323}
    Future(Future&& other) noexcept
        : mutex_{},
          lock_{other.mutex_},
          delegate_future_{std::move(other.delegate_future_)},
          extra_state_{std::move(other.extra_state_)} {
        lock_.unlock();
    }

    /// @brief Move assign from another instance.
    ///
    /// @param other  the other instance
    /// @returns *this
    ///
    /// @traceid{SWS_CORE_00325}
    Future& operator=(Future&& other) noexcept {
        if (this != &other) {
            Lock lhsLock(mutex_, std::defer_lock);
            Lock rhsLock(other.mutex_, std::defer_lock);
            std::lock(lhsLock, rhsLock);

            delegate_future_ = std::move(other.delegate_future_);
            extra_state_ = std::move(other.extra_state_);
        }
        return *this;
    }

    /// @brief Destructor for Future objects
    ///
    /// @traceid{SWS_CORE_00333}
    ~Future() noexcept = default;

    /// @brief Copy constructor shall be disabled.
    ///
    /// @traceid{SWS_CORE_00334}
    Future(Future const&) = delete;

    /// @brief Copy assignment operator shall be disabled.
    ///
    /// @traceid{SWS_CORE_00335}
    Future& operator=(Future const&) = delete;
 
    /// @brief Retrieve a Result object containing the output of the asynchronous task stored in the Promise, via the Future.
    ///
    /// Similar to get(), this call blocks until the value or an error is available.
    ///
    /// @note If the underlying std::future call throws an exception - it is handled internally here, to return a Result
    ///       object to the caller - this can lead to heap allocation. However, this call will never throw an exception.
    ///
    /// @returns Result<T, E> containing either a value or an error
    /// @tparam E: ErrorCode: The error that has been put into the corresponding Promise via Promise::SetError()
    ///
    /// @note Adding [[nodiscard]] to issue complier warnings if the return value of this function is ignored
    ///       is not supported by c++14
    ///
    /// @traceid{SWS_CORE_00336}
    Result<T, E> GetResult() noexcept {
#if defined(__QNX__)
        if (!delegate_future_.valid()) {
            return R::FromError(future_errc::no_state);
        }
#endif
#if defined(__cpp_exceptions)
        try {
            return delegate_future_.get();
        } catch (std::future_error const& ex) {
            std::error_code const& ec = ex.code();
            future_errc err;
            if (ec == std::future_errc::broken_promise) {
                err = future_errc::broken_promise;
            } else if (ec == std::future_errc::future_already_retrieved) {
                err = future_errc::future_already_retrieved;
            } else if (ec == std::future_errc::promise_already_satisfied) {
                err = future_errc::promise_already_satisfied;
            } else if (ec == std::future_errc::no_state) {
                err = future_errc::no_state;
            } else {
                // Should rather use a vendor/demonstrator-specific ErrorDomain here?
                return R::FromError(CoreErrc::kInvalidArgument);
            }
            return R::FromError(err);
        } catch (std::exception& e) {
            // catching exception from delegate_future_.get()
            std::cerr << "Exception in ara::core::Future<T,E>::GetResult(): " << e.what() << '\n';
            future_errc err = future_errc::broken_promise;
            return R::FromError(err);
        }
#else
        // TODO: Somehow query the future object whether it contains an exception,
        // and if so, translate it into a Result<...>
        // This does not seem possible with C++14's std::future, because it lacks boost::future's
        // has_exception() method. Unfortunately, boost::future cannot be compiled with
        // -fno-exceptions, so that one is out as well.
        return delegate_future_.get();
#endif
    }

#if defined(__cpp_exceptions)

    /// @brief Get the value.
    ///
    /// This call blocks until the result or an exception is available.
    ///
    /// This function does not participate in overload resolution when the compiler toolchain
    /// does not support C++ exceptions.
    ///
    /// @returns value of type T
    /// @error Domain:error  the error that has been put into the corresponding Promise via Promise::SetError
    ///
    /// @throws Will throw with ara::core::future_errc::no_state if the future instance is not in a valid state.
    /// @throws Will throw if the result contains an error.
    ///
    /// @traceid{SWS_CORE_00326}
    T get() {
        if (valid()) {
            extra_state_ = nullptr;
        } else {
            ErrorCode(ara::core::future_errc::no_state).ThrowAsException();
        }
        return GetResult().ValueOrThrow();
    }
#endif

    /// @brief Checks if the Future is valid, i.e. if it has a shared state.
    ///
    /// @returns true if the Future is usable, false otherwise
    ///
    /// @traceid{SWS_CORE_00327}
    bool valid() const noexcept {
        return extra_state_ && delegate_future_.valid();
    }

    /// @brief Wait for a value or an error to be available.
    ///
    /// After this method returns, get() is guaranteed to not block and is_ready() will return true.
    ///
    /// @throws Will throw with ara::core::future_errc::no_state if the future instance is not in a valid state.
    ///
    /// @traceid{SWS_CORE_00328}
    void wait() const {
        check_shared_state();
        delegate_future_.wait();
    }

    /// @brief Wait for the given period, or until a value or an error is available.
    ///
    /// If the Future becomes ready or the timeout is reached, the method returns.
    ///
    /// @param timeoutDuration  maximal duration to wait for
    /// @returns status that indicates whether the timeout hit or if a value is available.
    ///
    /// @throws Will throw with ara::core::future_errc::no_state if the future instance is not in a valid state.
    ///
    /// @traceid{SWS_CORE_00329}
    template <typename Rep, typename Period>
    future_status wait_for(std::chrono::duration<Rep, Period> const& timeout_duration) const {
        check_shared_state();
        if (delegate_future_.wait_for(timeout_duration) == std::future_status::ready) {
            return future_status::kReady;
        } else {
            return future_status::kTimeout;
        }
    }

    /// @brief Wait until the given time, or until a value or an error is available.
    ///
    /// If the Future becomes ready or the time is reached, the method returns.
    ///
    /// @param deadline latest point in time to wait
    /// @returns status that indicates whether the time was reached or if a value is available.
    ///
    /// @throws Will throw with ara::core::future_errc::no_state if the future instance is not in a valid state.
    ///
    /// @traceid{SWS_CORE_00330}
    template <typename Clock, typename Duration>
    future_status wait_until(std::chrono::time_point<Clock, Duration> const& deadline) const {
        check_shared_state();
        if (delegate_future_.wait_until(deadline) == std::future_status::ready) {
            return future_status::kReady;
        } else {
            return future_status::kTimeout;
        }
    }

    /// @brief Trait that detects whether a type is a Future<...>
    template <typename U>
    struct is_future : std::false_type {};

    template <typename U, typename G>
    struct is_future<Future<U, G>> : std::true_type {};

    /// @brief Trait that detects whether a type is a Result<...>
    template <typename U>
    struct is_result : std::false_type {};

    template <typename U, typename G>
    struct is_result<Result<U, G>> : std::true_type {};

    /// @brief Trait that enables functions that take a Future object as input
    ///and return a compatible Future object as output for a Result<...>
    template <typename F>
    using CallableReturnsResult = std::enable_if_t<is_result<std::result_of_t<std::decay_t<F>(Future<T, E>)>>::value>;

    /// @brief Trait that enables functions that take a Future object as input
    ///and return a compatible Future object as output for a Future<...>
    template <typename F>
    using CallableReturnsFuture = std::enable_if_t<is_future<std::result_of_t<std::decay_t<F>(Future<T, E>)>>::value>;

    /// @brief Trait that enables functions that take a Future object as input
    ///and return a compatible T or E value as output.
    template <typename F>
    using CallableReturnsValueType =
        std::enable_if_t<!is_future<std::result_of_t<std::decay_t<F>(Future<T, E>)>>::value &&
                         !is_result<std::result_of_t<std::decay_t<F>(Future<T, E>)>>::value &&
                         !std::is_void<std::result_of_t<std::decay_t<F>(Future<T, E>)>>::value>;

    /// @brief Trait that enables functions that takes a Future object as input
    //and return nothing when called.
    template <typename F>
    using CallableReturnsVoid = std::enable_if_t<std::is_void<std::result_of_t<std::decay_t<F>(Future<T, E>)>>::value>;

    /// Alias type for T
    using value_type = T;
    /// Alias type for E
    using error_type = E;

   private:
    /// @brief Used to check and set error in the promise object.
    ///
    /// Checks if the Future is not satisfied, already been retrived or its a broken promise.
    ///
    /// @param successor_promise successor promise object to set the future error state.
    /// @param ex future error object to check the state
    template <class Successor>
    void handle_future_error(Successor& successor_promise, const std::future_error& ex) {
        std::error_code const& ec = ex.code();
        future_errc err;
        switch (ec.value()) {
            case static_cast<int>(std::future_errc::broken_promise):
                err = future_errc::broken_promise;
                break;
            case static_cast<int>(std::future_errc::future_already_retrieved):
                err = future_errc::future_already_retrieved;
                break;
            case static_cast<int>(std::future_errc::promise_already_satisfied):
                err = future_errc::promise_already_satisfied;
                break;
            case static_cast<int>(std::future_errc::no_state):
                err = future_errc::no_state;
                break;
            default:
                successor_promise.SetError(CoreErrc::kInvalidArgument);
                return;
        }
        successor_promise.SetError(std::move(err));
    }

    /// @brief Used to handle exception in the promise object.
    ///
    /// Sets the promise object to broken promise.
    ///
    /// @param successor_promise successor promise object to set the future error state.
    /// @param ex standard exception object
    template <class Successor>
    void handle_exception(Successor& successor_promise, const std::exception& ex) {
        std::cerr << "Exception in continuation attached to then(): " << ex.what() << '\n';
        future_errc err = future_errc::broken_promise;
        successor_promise.SetError(std::move(err));
    }

    /// @brief Used to set the value or error in the promise object for a promise type
    ///
    /// Checks that the future object is not void & also checks the predecessor future and
    /// sets the value in promise if it is a valid future otherwise error if its an invalid object.
    ///
    ///
    /// @param func a callable
    /// @param successor_promise successor promise object to set the future value/error state.
    /// @param predecessor_future predecessor promise object to retrieve value from it.
    /// @param alloc memory allocator used to store continuation
    // RULECHECKER_comment(4, 1, check_max_parameters, "It's intentional because modifying all callers to reduce the number of parameters would increase the amount of duplicate code and worsen readability.", true)
    template <typename F, class Successor, class Predecessor, typename Alloc,
              typename std::enable_if_t<!std::is_void<
                  typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type>::value>* = nullptr>
    void fulfill_promise_future(F&& func, Successor& successor_promise, Future<Predecessor, E>& predecessor_future,
                                const Alloc& alloc) {
        try {
            using U = std::result_of_t<std::decay_t<F>(Future<T, E>)>;

            using T3 = typename U::value_type;
            using E3 = typename U::error_type;

            // callback returns another future: inner_future, when inner_future is done, next_future can be done
            Future<T3, E3> inner_future;
            inner_future = std::forward<F>(func)(std::move(predecessor_future));

            if (!inner_future.valid()) {
                successor_promise.SetError(ara::core::future_errc::broken_promise);
                return;
            }

            Lock inner_lock(inner_future.mutex_);

            auto inner_continuation = [outer_promise =
                                           std::move(successor_promise)](Future<T3, E3> inner_future) mutable {
                auto result = inner_future.GetResult();
                if (result.HasValue()) {
                    outer_promise.set_value(std::move(result.Value()));
                } else {
                    outer_promise.SetError(std::move(result.Error()));
                }
            };

            if (inner_future.is_ready()) {
                inner_lock.unlock();
                inner_continuation(std::move(inner_future));
            } else {
                inner_future.extra_state_->SetContinuation(std::move(inner_continuation), inner_future, alloc);
            }
        } catch (std::future_error const& ex) {
            handle_future_error(successor_promise, ex);
        } catch (std::exception const& e) {
            handle_exception(successor_promise, e);
        }
    }

    /// @brief Used to set the value or error in the promise object for a promise type
    ///
    /// Checks that the future object is void & also checks the predecessor future and sets
    /// the value in promise if it is a valid future otherwise error if its an invalid object.
    /// Sets the Continuation when the inner future is not ready.
    ///
    /// @param func a callable
    /// @param successor_promise successor promise object to set the future value/error state.
    /// @param predecessor_future predecessor promise object to retrieve value from it.
    /// @param alloc memory allocator used to store continuation
    // RULECHECKER_comment(4, 1, check_max_parameters, "It's intentional because modifying all callers to reduce the number of parameters would increase the amount of duplicate code and worsen readability.", true)
    template <typename F, class Successor, class Predecessor, typename Alloc,
              typename std::enable_if_t<
                  std::is_void<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type>::value>* = nullptr>
    void fulfill_promise_future(F&& func, Successor& successor_promise, Future<Predecessor, E>& predecessor_future,
                                const Alloc& alloc) {
        try {
            using U = std::result_of_t<std::decay_t<F>(Future<T, E>)>;

            using T3 = typename U::value_type;
            using E3 = typename U::error_type;

            // callback returns another future: inner_future, when inner_future is done, next_future can be done
            Future<T3, E3> inner_future;
            inner_future = std::forward<F>(func)(std::move(predecessor_future));

            if (!inner_future.valid()) {
                successor_promise.SetError(ara::core::future_errc::broken_promise);
                return;
            }

            Lock inner_lock(inner_future.mutex_);

            auto inner_continuation = [outer_promise =
                                           std::move(successor_promise)](Future<T3, E3> inner_future) mutable {
                auto result = inner_future.GetResult();
                if (result.HasValue()) {
                    outer_promise.set_value();
                } else {
                    outer_promise.SetError(std::move(result.Error()));
                }
            };

            if (inner_future.is_ready()) {
                inner_lock.unlock();
                inner_continuation(std::move(inner_future));
            } else {
                inner_future.extra_state_->SetContinuation(std::move(inner_continuation), inner_future, alloc);
            }
        } catch (std::future_error const& ex) {
            handle_future_error(successor_promise, ex);
        } catch (std::exception const& e) {
            handle_exception(successor_promise, e);
        }
    }

    /// @brief Used to set the value or error in the promise object for a result type.
    ///
    /// Checks the predecessor future and sets the value in promise if it is a valid future
    /// otherwise error if its an invalid object when the inner future is ready. Sets exception
    /// if raised.Ensures that result type of F(callable object)is not void
    ///
    /// @param func a callable 
    /// @param successor_promise successor promise object to set the future value/error state.
    /// @param predecessor_future predecessor promise object to retrieve value from it.
    template <typename F, class Successor, class Predecessor,
              typename std::enable_if_t<!std::is_void<
                  typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type>::value>* = nullptr>
    void fulfill_promise_result(F&& func, Successor& successor_promise, Future<Predecessor, E>& predecessor_future) {
        try {
            auto result = std::forward<F>(func)(std::move(predecessor_future));
            if (result.HasValue()) {
                successor_promise.set_value(std::move(result.Value()));
            } else {
                successor_promise.SetError(std::move(result.Error()));
            }
        } catch (std::future_error const& ex) {
            handle_future_error(successor_promise, ex);
        } catch (std::exception const& e) {
            handle_exception(successor_promise, e);
        }
    }

    /// @brief Used to set the value or error in the promise object for a result type.
    ///
    /// Checks the predecessor future and sets the value in promise if it is a valid future
    /// otherwise error if its an invalid object when the inner future is ready. Sets exception
    /// if raised. Ensures that result type of F(callable object)is void.
    ///
    /// @param func a callable 
    /// @param successor_promise successor promise object to set the future value/error state.
    /// @param predecessor_future predecessor promise object to retrieve value from it.
    template <typename F, class Successor, class Predecessor,
              typename std::enable_if_t<
                  std::is_void<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type>::value>* = nullptr>
    void fulfill_promise_result(F&& func, Successor& successor_promise, Future<Predecessor, E>& predecessor_future) {
        try {
            auto result = std::forward<F>(func)(std::move(predecessor_future));
            if (result.HasValue()) {
                successor_promise.set_value();
            } else {
                successor_promise.SetError(std::move(result.Error()));
            }
        } catch (std::future_error const& ex) {
            handle_future_error(successor_promise, ex);
        } catch (std::exception const& e) {
            handle_exception(successor_promise, e);
        }
    }

    /// @brief Used to set the value type in the promise object.
    ///
    /// Checks the predecessor future and sets the value in promise if it is a valid future.
    /// Sets exception if raised.
    ///
    /// @param func a callable 
    /// @param successor_promise successor promise object to set the future value/error state.
    /// @param predecessor_future predecessor promise object to retrieve value from it.
    template <typename F, class Successor, class Predecessor>
    void fulfill_promise_valuetype(F&& func, Successor& successor_promise, Future<Predecessor, E>& predecessor_future) {
        try {
            auto result = std::forward<F>(func)(std::move(predecessor_future));
            successor_promise.set_value(std::move(result));
        } catch (std::future_error const& ex) {
            handle_future_error(successor_promise, ex);
        } catch (std::exception const& e) {
            handle_exception(successor_promise, e);
        }
    }

    /// @brief Used to set the void value in the promise object.
    ///
    /// Checks the predecessor future and sets the void value in promise if it is a valid future.
    /// Sets exception if raised.
    ///
    /// @param func a callable 
    /// @param successor_promise successor promise object to set the future value/error state.
    /// @param predecessor_future predecessor promise object to retrieve value from it.
    template <typename F, class Successor, class Predecessor>
    void fulfill_promise_void(F&& func, Successor& successor_promise, Future<Predecessor, E>& predecessor_future) {
        try {
            std::forward<F>(func)(std::move(predecessor_future));
            successor_promise.set_value();
        } catch (std::future_error const& ex) {
            handle_future_error(successor_promise, ex);
        } catch (std::exception const& e) {
            handle_exception(successor_promise, e);
        }
    }

   public:
    /// @brief Register a callable that gets called when the Future becomes ready.
    ///
    /// When @a func is called, it is guaranteed that get() will not block.
    ///
    /// @a func may be called in the context of this call or in the context of Promise::set_value()
    /// or Promise::SetError() or somewhere else.
    ///
    /// The return type of @a then depends on the return type of @a func (aka continuation).
    ///
    /// @attention valid() == false on the original future object immediately after the @a then function returns.
    ///
    /// The continuation is executed before @a then returns, when the future that @a then calls is ready.
    /// The continuation is executed after SetResult, SetError, set_value or set_exception is called if the
    /// future that @a then calls is not ready.
    ///
    /// @note When using this specialization of the @a then function, memory will be allocated on the heap
    ///
    /// @param func  a callable to register to get the Future result or an exception
    /// @returns a new Future instance for the result of the continuation
    ///
    /// @traceid{SWS_CORE_00331}
    template <typename F, typename = CallableReturnsFuture<F>>
    auto then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<T, E>)> {
        return then(std::allocator<T>{}, std::forward<F>(func));
    }

    /// @brief Register a callable that gets called when the Future becomes ready.
    /// Behaves identically to @a then(F&& func), but uses the given allocator to allocate memory for the continuation.
    ///
    /// @param alloc Allocator used to allocate memory for the continuation
    /// @param func  a callable to register to get the Future result or an exception
    ///
    /// @returns a new Future instance for the result of the continuation
    template <typename Alloc, typename F, typename = CallableReturnsFuture<F>>
    auto then(const Alloc& alloc, F&& func) -> std::result_of_t<std::decay_t<F>(Future<T, E>)> {
        Lock lock(mutex_);

        if (!valid()) {
            Abort("[core-types][Future<T>][FATAL] then() returning a Future<T> called on an invalid Future instance");
        }
        using U = std::result_of_t<std::decay_t<F>(Future<T, E>)>;

        using T2 = typename U::value_type;
        using E2 = typename U::error_type;

        Promise<T2, E2> next_promise(std::allocator_arg, alloc);
        auto next_future = next_promise.get_future();

        Future<T, E>& predecessor_future = *this;

        // creates a continuation which fulfills the promise
        auto continuation = [promise = std::move(next_promise), func(std::forward<F>(func)),
                             &alloc](Future<T, E> predecessor_future) mutable {
            predecessor_future.fulfill_promise_future(func, promise, predecessor_future, alloc);
        };

        // continuation is saved in the internal shared state
        // continuation is invoked in this call or in the context of Promise::set_value() or Promise::SetError()
        extra_state_->SetContinuation(std::move(continuation), predecessor_future, alloc);

        return next_future;
    }

    /// @brief Register a callable that gets called when the Future becomes ready.
    ///
    /// When @a func is called, it is guaranteed that get() will not block.
    ///
    /// @a func may be called in the context of this call or in the context of Promise::set_value()
    /// or Promise::SetError() or somewhere else.
    ///
    /// The return type of @a then depends on the return type of @a func (aka continuation).
    ///
    /// @attention valid() == false on the original future object immediately after the @a then function returns.
    ///
    /// The continuation is executed before @a then returns, when the future that @a then calls is ready.
    /// The continuation is executed after SetResult, SetError, set_value or set_exception is called if the
    /// future that @a then calls is not ready.
    ///
    /// @note When using this specialization of the @a then function, memory will be allocated on the heap
    ///
    /// @param func  a callable to register to get the Future result or an exception
    /// @returns a new Future instance for the result of the continuation
    ///
    /// @traceid{SWS_CORE_00331}
    template <typename F, typename = CallableReturnsResult<F>>
    auto then(F&& func) -> Future<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type,
                                  typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::error_type> {
        return then(std::allocator<T>{}, std::forward<F>(func));
    }

    /// @brief Register a callable that gets called when the Future becomes ready.
    /// Behaves identically to @a then(F&& func), but uses the given allocator to allocate memory for the continuation.
    ///
    /// @param alloc Allocator used to allocate memory for the continuation
    /// @param func  a callable to register to get the Future result or an exception
    ///
    /// @returns a new Future instance for the result of the continuation
    template <typename Alloc, typename F, typename = CallableReturnsResult<F>>
    auto then(const Alloc& alloc, F&& func)
        -> Future<typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::value_type,
                  typename std::result_of_t<std::decay_t<F>(Future<T, E>)>::error_type> {
        Lock lock(mutex_);

        if (!valid()) {
            Abort("[core-types][Future<T>][FATAL] then() returning a Result called on an invalid Future instance");
        }
        using U = std::result_of_t<std::decay_t<F>(Future<T, E>)>;

        using T2 = typename U::value_type;
        using E2 = typename U::error_type;

        Promise<T2, E2> next_promise(std::allocator_arg, alloc);
        auto next_future = next_promise.get_future();

        Future<T, E>& predecessor_future = *this;

        // creates a continuation which fulfills the promise
        auto continuation = [promise = std::move(next_promise), func(std::forward<F>(func))](
                                Future<T, E> predecessor_future) mutable {
            predecessor_future.fulfill_promise_result(func, promise, predecessor_future);
        };

        // continuation is saved in the internal shared state
        // continuation is invoked in this call or in the context of Promise::set_value() or Promise::SetError()
        extra_state_->SetContinuation(std::move(continuation), predecessor_future, alloc);

        return next_future;
    }

    /// @brief Register a callable that gets called when the Future becomes ready.
    ///
    /// When @a func is called, it is guaranteed that get() will not block.
    ///
    /// @a func may be called in the context of this call or in the context of Promise::set_value()
    /// or Promise::SetError() or somewhere else.
    ///
    /// The return type of @a then depends on the return type of @a func (aka continuation).
    ///
    /// @attention valid() == false on the original future object immediately after the @a then function returns.
    ///
    /// The continuation is executed before @a then returns, when the future that @a then calls is ready.
    /// The continuation is executed after SetResult, SetError, set_value or set_exception is called if the
    /// future that @a then calls is not ready.
    ///
    /// @note When using this specialization of the @a then function, memory will be allocated on the heap
    ///
    /// @param func  a callable to register to get the Future result or an exception
    /// @returns a new Future instance for the result of the continuation
    ///
    /// @traceid{SWS_CORE_00331}
    template <typename F, typename = CallableReturnsValueType<F>>
    auto then(F&& func) -> Future<std::result_of_t<std::decay_t<F>(Future<T, E>)>> {
        return then(std::allocator<T>{}, std::forward<F>(func));
    }

    /// @brief Register a callable that gets called when the Future becomes ready.
    /// Behaves identically to @a then(F&& func), but uses the given allocator to allocate memory for the continuation.
    ///
    /// @param alloc Allocator used to allocate memory for the continuation
    /// @param func  a callable to register to get the Future result or an exception
    ///
    /// @returns a new Future instance for the result of the continuation
    template <typename Alloc, typename F, typename = CallableReturnsValueType<F>>
    auto then(const Alloc& alloc, F&& func) -> Future<std::result_of_t<std::decay_t<F>(Future<T, E>)>> {
        Lock lock(mutex_);

        if (!valid()) {
            Abort("[core-types][Future<T>][FATAL] then() returning a Value called on an invalid Future instance");
        }
        using U = std::result_of_t<std::decay_t<F>(Future<T, E>)>;

        Promise<U, E> next_promise(std::allocator_arg, alloc);
        auto next_future = next_promise.get_future();

        Future<T, E>& predecessor_future = *this;

        // creates a continuation which fulfills the promise
        auto continuation = [promise = std::move(next_promise), func(std::forward<F>(func))](
                                Future<T, E> predecessor_future) mutable {
            predecessor_future.fulfill_promise_valuetype(func, promise, predecessor_future);
        };

        // continuation is saved in the internal shared state
        // continuation is invoked in this call or in the context of Promise::set_value() or Promise::SetError()
        extra_state_->SetContinuation(std::move(continuation), predecessor_future, alloc);

        return next_future;
    }

    /// @brief Register a callable that gets called when the Future becomes ready.
    ///
    /// When @a func is called, it is guaranteed that get() will not block.
    ///
    /// @a func may be called in the context of this call or in the context of Promise::set_value()
    /// or Promise::SetError() or somewhere else.
    ///
    /// The return type of @a then depends on the return type of @a func (aka continuation).
    ///
    /// @attention valid() == false on the original future object immediately after the @a then function returns.
    ///
    /// The continuation is executed before @a then returns, when the future that @a then calls is ready.
    /// The continuation is executed after SetResult, SetError, set_value or set_exception is called if the
    /// future that @a then calls is not ready.
    ///
    /// @note When using this specialization of the @a then function, memory will be allocated on the heap
    ///
    /// @param func  a callable to register to get the Future result or an exception
    /// @returns a new Future instance for the result of the continuation
    ///
    /// @traceid{SWS_CORE_00331}
    template <typename F, typename = CallableReturnsVoid<F>>
    auto then(F&& func) -> Future<void, E> {
        return then(std::allocator<T>{}, std::forward<F>(func));
    }

    /// @brief Register a callable that gets called when the Future becomes ready.
    /// Behaves identically to @a then(F&& func), but uses the given allocator to allocate memory for the continuation.
    ///
    /// @param alloc Allocator used to allocate memory for the continuation
    /// @param func  a callable to register to get the Future result or an exception
    ///
    /// @returns a new Future instance for the result of the continuation
    template <typename Alloc, typename F, typename = CallableReturnsVoid<F>>
    auto then(const Alloc& alloc, F&& func) -> Future<void, E> {
        Lock lock(mutex_);

        if (!valid()) {
            Abort("[core-types][Future<T>][FATAL] then() returning a Future<void> called on an invalid Future instance");
        }

        Promise<void, E> next_promise(std::allocator_arg, alloc);
        auto next_future = next_promise.get_future();

        Future<T, E>& predecessor_future = *this;

        // creates a continuation which fulfills the promise
        auto continuation = [promise = std::move(next_promise), func(std::forward<F>(func))](
                                Future<T, E> predecessor_future) mutable {
            predecessor_future.fulfill_promise_void(func, promise, predecessor_future);
        };

        // continuation is saved in the internal shared state
        // continuation is invoked in this call or in the context of Promise::set_value() or Promise::SetError()
        extra_state_->SetContinuation(std::move(continuation), predecessor_future, alloc);

        return next_future;
    }

    /// @brief Return whether the asynchronous operation has finished.
    ///
    /// If is_ready() returns true, get() and the wait calls are guaranteed to not block.
    ///
    /// @returns true if the Future contains a value or an error, false otherwise
    ///
    /// @traceid{SWS_CORE_00332}
    bool is_ready() const {
        if (!valid()) {
            return false;
        }
        return std::future_status::ready == delegate_future_.wait_for(std::chrono::seconds::zero());
    }

   private:
    /// @brief Constructs a Future from a given std::future and a pointer to the extra state.
    ///
    /// @param delegate_future std::future instance
    /// @param extra_state state that is shared with the Promise
    Future(std::future<R>&& delegate_future, std::shared_ptr<internal::State<T, E>> extra_state)
        : mutex_{},
          lock_{},
          delegate_future_{std::move(delegate_future)},
          extra_state_{extra_state} {
    }

    void check_shared_state() const {
        if (!valid()) {
            ErrorCode(ara::core::future_errc::no_state).ThrowAsException();
        }
    }

    extension::Mutex mutex_;
    Lock lock_;
    std::future<R> delegate_future_;
    std::shared_ptr<internal::State<T, E>> extra_state_;
    template <typename, typename>
    // RULECHECKER_comment(1, 1, check_friend_declaration, "The Promise class requires access to Future class in order to call get_future().", true)
    friend class Promise;
    template <typename, typename>
    // RULECHECKER_comment(1, 1, check_friend_declaration, "Future class requires access to private functions of other Future specializations.", true)
    friend class Future;
    // RULECHECKER_comment(1, 1, check_friend_declaration, "internal::State class requires access to Future class in order to call get_future().", true)
    friend class internal::State<T, E>;
};

/// @brief Specialization of class Future for "void" values
/// @tparam E  the type of error
/// @tparam Alloc the type of memory allocator
///
/// @traceid{SWS_CORE_06221}
template <typename E>
class Future<void, E> final {
    using R = Result<void, E>;

    using Lock = std::unique_lock<extension::Mutex>;

   public:
    /// Alias type for T
    using ValueType = void;
    /// Alias type for the Promise type collaborating with this Future type
    using PromiseType = Promise<void, E>;
    /// Alias type for the future_status type
    using Status = future_status;

    /// @brief Default constructor
    ///
    /// @traceid{SWS_CORE_06222}
    Future() noexcept
        : mutex_{},
          lock_{},
          delegate_future_{},
          extra_state_{} {
    }

    /// @brief Destructor for Future objects
    ///
    /// @traceid{SWS_CORE_06233}
    ~Future() noexcept = default;

    /// @brief Copy constructor shall be disabled.
    ///
    /// @traceid{SWS_CORE_06234}
    Future(Future const& other) = delete;

    /// @brief Copy assignment operator shall be disabled.
    ///
    /// @traceid{SWS_CORE_06235}
    Future& operator=(Future const&) = delete;

    /// @brief Move construct from another instance.
    ///
    /// @param other  the other instance
    ///
    /// @traceid{SWS_CORE_06223}
    Future(Future&& other) noexcept
        : mutex_{},
          lock_{other.mutex_},
          delegate_future_{std::move(other.delegate_future_)},
          extra_state_{std::move(other.extra_state_)} {
        lock_.unlock();
    }

    /// @brief Move assign from another instance.
    ///
    /// @param other  the other instance
    /// @returns *this
    ///
    /// @traceid{SWS_CORE_06225}
    Future& operator=(Future&& other) noexcept {
        if (this != &other) {
            Lock lhsLock(mutex_, std::defer_lock);
            Lock rhsLock(other.mutex_, std::defer_lock);
            std::lock(lhsLock, rhsLock);

            delegate_future_ = std::move(other.delegate_future_);
            extra_state_ = std::move(other.extra_state_);
        }
        return *this;
    }

#if defined(__cpp_exceptions)
    /// @brief Get the value.
    ///
    /// This call blocks until the result or an exception is available.
    ///
    /// This function does not participate in overload resolution when the compiler toolchain
    /// does not support C++ exceptions.
    ///
    /// @returns value of type T
    /// @error Domain:error  the error that has been put into the corresponding Promise via Promise::SetError
    ///
    /// @throws Will throw with ara::core::future_errc::no_state if the future instance is not in a valid state.
    /// @throws Will throw if the result contains an error.
    ///
    /// @traceid{SWS_CORE_06226}
    void get() {
        if (valid()) {
            extra_state_ = nullptr;
        } else {
            ErrorCode(ara::core::future_errc::no_state).ThrowAsException();
        }
        return GetResult().ValueOrThrow();
    }
#endif

 
    /// @brief Retrieve a Result object containing the output of the asynchronous task stored in the Promise, via the Future.
    ///
    /// Similar to get(), this call blocks until the value or an error is available.
    ///
    /// @note If the underlying std::future call throws an exception - it is handled internally here, to return a Result
    ///       object to the caller - this can lead to heap allocation. However, this call will never throw an exception.
    ///
    /// @returns Result<void, E> with an error
    /// @tparam E: ErrorCode: The error that has been put into the corresponding Promise via Promise::SetError()
    ///
    /// @note Adding [[nodiscard]] to issue complier warnings if the return value of this function is ignored
    ///       is not supported by c++14
    ///
    /// @traceid{SWS_CORE_06236}
    Result<void, E> GetResult() noexcept {
#if defined(__QNX__)
        if (!delegate_future_.valid()) {
             return R::FromError(future_errc::no_state);
        }
#endif
#if defined(__cpp_exceptions)
        try {
            return delegate_future_.get();
        } catch (std::future_error const& ex) {
            std::error_code const& ec = ex.code();
            future_errc err;
            if (ec == std::future_errc::broken_promise) {
                err = future_errc::broken_promise;
            } else if (ec == std::future_errc::future_already_retrieved) {
                err = future_errc::future_already_retrieved;
            } else if (ec == std::future_errc::promise_already_satisfied) {
                err = future_errc::promise_already_satisfied;
            } else if (ec == std::future_errc::no_state) {
                err = future_errc::no_state;
            } else {
                // Should rather use a vendor/demonstrator-specific ErrorDomain here?
                return R::FromError(CoreErrc::kInvalidArgument);
            }
            return R::FromError(err);
        } catch (std::exception& e) {
            // catching exception from delegate_future_.get()
            std::cerr << "Exception in ara::core::Future<void,E>::GetResult(): " << e.what() << '\n';
            future_errc err = future_errc::broken_promise;
            return R::FromError(err);
        }
#else
        return delegate_future_.get();
#endif
    }

    /// @brief Checks if the Future is valid, i.e. if it has a shared state.
    ///
    /// @returns true if the Future is usable, false otherwise
    ///
    /// @traceid{SWS_CORE_06227}
    bool valid() const noexcept {
        return extra_state_ && delegate_future_.valid();
    }

    /// @brief Wait for a value or an error to be available.
    ///
    /// After this method returns, get() is guaranteed to not block and is_ready() will return true.
    ///
    /// @throws Will throw with ara::core::future_errc::no_state if the future instance is not in a valid state.
    ///
    /// @traceid{SWS_CORE_06228}
    void wait() const {
        check_shared_state();
        delegate_future_.wait();
    }

    /// @brief Wait for the given period, or until a value or an error is available.
    ///
    /// If the Future becomes ready or the timeout is reached, the method returns.
    ///
    /// @param timeoutDuration  maximal duration to wait for
    /// @returns status that indicates whether the timeout hit or if a value is available.
    ///
    /// @throws Will throw with ara::core::future_errc::no_state if the future instance is not in a valid state.
    ///
    /// @traceid{SWS_CORE_06229}
    template <typename Rep, typename Period>
    future_status wait_for(std::chrono::duration<Rep, Period> const& timeout_duration) const {
        check_shared_state();
        if (delegate_future_.wait_for(timeout_duration) == std::future_status::ready) {
            return future_status::kReady;
        } else {
            return future_status::kTimeout;
        }
    }

    /// @brief Wait until the given time, or until a value or an error is available.
    ///
    /// If the Future becomes ready or the time is reached, the method returns.
    ///
    /// @param deadline latest point in time to wait
    /// @returns status that indicates whether the time was reached or if a value is available.
    ///
    /// @throws Will throw with ara::core::future_errc::no_state if the future instance is not in a valid state.
    ///
    /// @traceid{SWS_CORE_06230}
    template <typename Clock, typename Duration>
    future_status wait_until(std::chrono::time_point<Clock, Duration> const& deadline) const {
        check_shared_state();
        if (delegate_future_.wait_until(deadline) == std::future_status::ready) {
            return future_status::kReady;
        } else {
            return future_status::kTimeout;
        }
    }

    /// @brief Trait that detects whether a type is a Future<...>
    template <typename U>
    struct is_future : std::false_type {};

    template <typename U, typename G>
    struct is_future<Future<U, G>> : std::true_type {};

    /// @brief Trait that detects whether a type is a Result<...>
    template <typename U>
    struct is_result : std::false_type {};

    template <typename U, typename G>
    struct is_result<Result<U, G>> : std::true_type {};

    template <typename F>
    using CallableReturnsResult =
        std::enable_if_t<is_result<std::result_of_t<std::decay_t<F>(Future<void, E>)>>::value>;

    template <typename F>
    using CallableReturnsFuture =
        std::enable_if_t<is_future<std::result_of_t<std::decay_t<F>(Future<void, E>)>>::value>;

    template <typename F>
    using CallableReturnsValueType =
        std::enable_if_t<!is_future<std::result_of_t<std::decay_t<F>(Future<void, E>)>>::value &&
                         !is_result<std::result_of_t<std::decay_t<F>(Future<void, E>)>>::value &&
                         !std::is_void<std::result_of_t<std::decay_t<F>(Future<void, E>)>>::value>;

    template <typename F>
    using CallableReturnsVoid =
        std::enable_if_t<std::is_void<std::result_of_t<std::decay_t<F>(Future<void, E>)>>::value>;

    /// Alias type for void
    using value_type = void;
    /// Alias type for E
    using error_type = E;

   private:
    /// @brief Used to check and update the error type in the promise object.
    ///
    /// Checks if the Future is not satisfied, already been retrieved or its a broken promise.
    ///
    /// @param successor_promise successor promise object to set the future value/error state.
    /// @param ex future error object to check the state
    template <class Successor>
    void handle_future_error(Successor& successor_promise, const std::future_error& ex) {
        std::error_code const& ec = ex.code();
        future_errc err;
        switch (ec.value()) {
            case static_cast<int>(std::future_errc::broken_promise):
                err = future_errc::broken_promise;
                break;
            case static_cast<int>(std::future_errc::future_already_retrieved):
                err = future_errc::future_already_retrieved;
                break;
            case static_cast<int>(std::future_errc::promise_already_satisfied):
                err = future_errc::promise_already_satisfied;
                break;
            case static_cast<int>(std::future_errc::no_state):
                err = future_errc::no_state;
                break;
            default:
                successor_promise.SetError(CoreErrc::kInvalidArgument);
                return;
        }
        successor_promise.SetError(std::move(err));
    }

    /// @brief used to set the exception in the promise object for successor class.
    ///
    /// Sets the promise object to broken promise.
    ///
    /// @param successor_promise successor promise object to set the future value/error state.
    /// @param ex future error object to check the state
    template <class Successor>
    void handle_exception(Successor& successor_promise, const std::exception& ex) {
        std::cerr << "Exception in continuation attached to then(): " << ex.what() << '\n';
        future_errc err = future_errc::broken_promise;
        successor_promise.SetError(std::move(err));
    }

    /// @brief Used to set the value or error in the promise object for a promise type
    ///
    /// Checks the predecessor future and sets the value in promise if it is a valid future
    /// otherwise error if its an invalid object .
    ///
    /// @param func a callable
    /// @param successor_promise successor promise object to set the future value/error state.
    /// @param predecessor_future predecessor promise object to retrieve value from it.
    /// @param alloc memory allocator used to store continuation
    // RULECHECKER_comment(4, 1, check_max_parameters, "It's intentional because modifying all callers to reduce the number of parameters would increase the amount of duplicate code and worsen readability.", true)
    template <typename F, class Successor, class Predecessor, typename Alloc,
              typename std::enable_if_t<!std::is_void<
                  typename std::result_of_t<std::decay_t<F>(Future<void, E>)>::value_type>::value>* = nullptr>
    void fulfill_promise_future(F&& func, Successor& successor_promise, Future<Predecessor, E>& predecessor_future,
                                const Alloc& alloc) {
        try {
            using U = std::result_of_t<std::decay_t<F>(Future<void, E>)>;

            using T3 = typename U::value_type;
            using E3 = typename U::error_type;

            // callback returns another future: inner_future, when inner_future is done, next_future can be done
            Future<T3, E3> inner_future;
            inner_future = std::forward<F>(func)(std::move(predecessor_future));

            if (!inner_future.valid()) {
                successor_promise.SetError(ara::core::future_errc::broken_promise);
                return;
            }

            Lock inner_lock(inner_future.mutex_);

            auto inner_continuation = [outer_promise =
                                           std::move(successor_promise)](Future<T3, E3> inner_future) mutable {
                auto result = inner_future.GetResult();
                if (result.HasValue()) {
                    outer_promise.set_value(std::move(result.Value()));
                } else {
                    outer_promise.SetError(std::move(result.Error()));
                }
            };

            if (inner_future.is_ready()) {
                inner_lock.unlock();
                inner_continuation(std::move(inner_future));
            } else {
                inner_future.extra_state_->SetContinuation(std::move(inner_continuation), inner_future, alloc);
            }
        } catch (std::future_error const& ex) {
            handle_future_error(successor_promise, ex);
        } catch (std::exception const& e) {
            handle_exception(successor_promise, e);
        }
    }

    /// @brief Used to set the value or error in the promise object for a promise type
    ///
    /// Checks that the future object is void & sets the value in promise if it is a valid
    /// future otherwise error if its an invalid object.
    ///
    ///
    /// @param func a callable
    /// @param successor_promise successor promise object to set the future value/error state.
    /// @param predecessor_future predecessor promise object to retrieve value from it.
    /// @param alloc memory allocator used to store continuation
    // RULECHECKER_comment(4, 1, check_max_parameters, "It's intentional because modifying all callers to reduce the number of parameters would increase the amount of duplicate code and worsen readability.", true)
    template <typename F, class Successor, class Predecessor, typename Alloc,
              typename std::enable_if_t<std::is_void<
                  typename std::result_of_t<std::decay_t<F>(Future<void, E>)>::value_type>::value>* = nullptr>
    void fulfill_promise_future(F&& func, Successor& successor_promise, Future<Predecessor, E>& predecessor_future,
                                const Alloc& alloc) {
        try {
            using U = std::result_of_t<std::decay_t<F>(Future<void, E>)>;

            using T3 = typename U::value_type;
            using E3 = typename U::error_type;

            // callback returns another future: inner_future, when inner_future is done, next_future can be done
            Future<T3, E3> inner_future;
            inner_future = std::forward<F>(func)(std::move(predecessor_future));

            if (!inner_future.valid()) {
                successor_promise.SetError(ara::core::future_errc::broken_promise);
                return;
            }

            Lock inner_lock(inner_future.mutex_);

            auto inner_continuation = [outer_promise =
                                           std::move(successor_promise)](Future<T3, E3> inner_future) mutable {
                auto result = inner_future.GetResult();
                if (result.HasValue()) {
                    outer_promise.set_value();
                } else {
                    outer_promise.SetError(std::move(result.Error()));
                }
            };

            if (inner_future.is_ready()) {
                inner_lock.unlock();
                inner_continuation(std::move(inner_future));
            } else {
                inner_future.extra_state_->SetContinuation(std::move(inner_continuation), inner_future, alloc);
            }
        } catch (std::future_error const& ex) {
            handle_future_error(successor_promise, ex);
        } catch (std::exception const& e) {
            handle_exception(successor_promise, e);
        }
    }

    /// @brief Used to set the value or error in the promise object for a result type.
    ///
    /// Ensures that result type of F(callable object)is not void.Checks the predecessor future 
    /// and sets the value in promise if it is a valid future otherwise error if its an invalid
    /// object. Sets exception if raised.
    ///
    /// @param func a callable 
    /// @param successor_promise successor promise object to set the future value/error state.
    /// @param predecessor_future predecessor promise object to retrieve value from it.
    template <typename F, class Successor, class Predecessor,
              typename std::enable_if_t<!std::is_void<
                  typename std::result_of_t<std::decay_t<F>(Future<void, E>)>::value_type>::value>* = nullptr>
    void fulfill_promise_result(F&& func, Successor& successor_promise, Future<Predecessor, E>& predecessor_future) {
        try {
            auto result = std::forward<F>(func)(std::move(predecessor_future));
            if (result.HasValue()) {
                successor_promise.set_value(std::move(result.Value()));
            } else {
                successor_promise.SetError(std::move(result.Error()));
            }
        } catch (std::future_error const& ex) {
            handle_future_error(successor_promise, ex);
        } catch (std::exception const& e) {
            handle_exception(successor_promise, e);
        }
    }

    /// @brief Used to set the value or error in the promise object for a result type.
    ///
    /// Ensures that result type of F(callable object)is void.Checks the predecessor future 
    /// and sets the value in promise if it is a valid future otherwise error if its an invalid
    /// object. Sets exception if raised.
    ///
    /// @param func a callable 
    /// @param successor_promise successor promise object to set the future value/error state.
    /// @param predecessor_future predecessor promise object to retrieve value from it.
    template <typename F, class Successor, class Predecessor,
              typename std::enable_if_t<std::is_void<
                  typename std::result_of_t<std::decay_t<F>(Future<void, E>)>::value_type>::value>* = nullptr>
    void fulfill_promise_result(F&& func, Successor& successor_promise, Future<Predecessor, E>& predecessor_future) {
        try {
            auto result = std::forward<F>(func)(std::move(predecessor_future));
            if (result.HasValue()) {
                successor_promise.set_value();
            } else {
                successor_promise.SetError(std::move(result.Error()));
            }
        } catch (std::future_error const& ex) {
            handle_future_error(successor_promise, ex);
        } catch (std::exception const& e) {
            handle_exception(successor_promise, e);
        }
    }

    /// @brief Used to set the value type in the promise object.
    ///
    /// Checks the predecessor future and sets the value in promise if it is a valid future.
    /// Sets exception when raised.
    ///
    /// @param func a callable 
    /// @param successor_promise successor promise object to set the future value/error state.
    /// @param predecessor_future predecessor promise object to retrieve value from it.
    template <typename F, class Successor, class Predecessor>
    void fulfill_promise_valuetype(F&& func, Successor& successor_promise, Future<Predecessor, E>& predecessor_future) {
        try {
            auto result = std::forward<F>(func)(std::move(predecessor_future));
            successor_promise.set_value(std::move(result));
        } catch (std::future_error const& ex) {
            handle_future_error(successor_promise, ex);
        } catch (std::exception const& e) {
            handle_exception(successor_promise, e);
        }
    }

    /// @brief Used to set the void value in the promise object.
    ///
    /// Checks the predecessor future and sets the void value in promise if it is a valid future.
    /// Sets exception when raised.
    ///
    /// @param func a callable 
    /// @param successor_promise successor promise object to set the future value/error state.
    /// @param predecessor_future predecessor promise object to retrieve value from it.
    template <typename F, class Successor, class Predecessor>
    void fulfill_promise_void(F&& func, Successor& successor_promise, Future<Predecessor, E>& predecessor_future) {
        try {
            std::forward<F>(func)(std::move(predecessor_future));
            successor_promise.set_value();
        } catch (std::future_error const& ex) {
            handle_future_error(successor_promise, ex);
        } catch (std::exception const& e) {
            handle_exception(successor_promise, e);
        }
    }

   public:
    /// @brief Register a callable that gets called when the Future becomes ready.
    ///
    /// When @a func is called, it is guaranteed that get() will not block.
    ///
    /// @a func may be called in the context of this call or in the context of Promise::set_value()
    /// or Promise::SetError() or somewhere else.
    ///
    /// The return type of @a then depends on the return type of @a func (aka continuation).
    ///
    /// @attention valid() == false on the original future object immediately after the @a then function returns.
    ///
    /// The continuation is executed before @a then returns, when the future that @a then calls is ready.
    /// The continuation is executed after SetResult, SetError, set_value or set_exception is called if the
    /// future that @a then calls is not ready.
    ///
    /// @note When using this specialization of the @a then function, memory will be allocated on the heap
    ///
    /// @param func  a callable to register to get the Future result or an exception
    /// @returns a new Future instance for the result of the continuation
    ///
    /// @traceid{SWS_CORE_06231}
    template <typename F, typename = CallableReturnsFuture<F>>
    auto then(F&& func) -> std::result_of_t<std::decay_t<F>(Future<void, E>)> {
        return then(std::allocator<void>{}, std::forward<F>(func));
    }

    /// @brief Register a callable that gets called when the Future becomes ready.
    /// Behaves identically to @a then(F&& func), but uses the given allocator to allocate memory for the continuation.
    ///
    /// @param alloc Allocator used to allocate memory for the continuation
    /// @param func  a callable to register to get the Future result or an exception
    ///
    /// @returns a new Future instance for the result of the continuation
    template <typename Alloc, typename F, typename = CallableReturnsFuture<F>>
    auto then(const Alloc& alloc, F&& func) -> std::result_of_t<std::decay_t<F>(Future<void, E>)> {
        Lock lock(mutex_);

        if (!valid()) {
            Abort("[core-types][Future<void>][FATAL] then() returning a Future<void> called on an invalid Future instance");
        }
        using U = std::result_of_t<std::decay_t<F>(Future<void, E>)>;

        using T2 = typename U::value_type;
        using E2 = typename U::error_type;

        Promise<T2, E2> next_promise(std::allocator_arg, alloc);
        auto next_future = next_promise.get_future();

        Future<void, E>& predecessor_future = *this;

        // creates a continuation which fulfills the promise
        auto continuation = [promise = std::move(next_promise), func(std::forward<F>(func)),
                             &alloc](Future<void, E> predecessor_future) mutable {
            predecessor_future.fulfill_promise_future(func, promise, predecessor_future, alloc);
        };

        // continuation is saved in the internal shared state
        // continuation is invoked in this call or in the context of Promise::set_value() or Promise::SetError()
        extra_state_->SetContinuation(std::move(continuation), predecessor_future, alloc);

        return next_future;
    }

    /// @brief Register a callable that gets called when the Future becomes ready.
    ///
    /// When @a func is called, it is guaranteed that get() will not block.
    ///
    /// @a func may be called in the context of this call or in the context of Promise::set_value()
    /// or Promise::SetError() or somewhere else.
    ///
    /// The return type of @a then depends on the return type of @a func (aka continuation).
    ///
    /// @attention valid() == false on the original future object immediately after the @a then function returns.
    ///
    /// The continuation is executed before @a then returns, when the future that @a then calls is ready.
    /// The continuation is executed after SetResult, SetError, set_value or set_exception is called if the
    /// future that @a then calls is not ready.
    ///
    /// @note When using this specialization of the @a then function, memory will be allocated on the heap
    ///
    /// @param func  a callable to register to get the Future result or an exception
    /// @returns a new Future instance for the result of the continuation
    ///
    /// @traceid{SWS_CORE_06231}
    template <typename F, typename = CallableReturnsResult<F>>
    auto then(F&& func) -> Future<typename std::result_of_t<std::decay_t<F>(Future<void, E>)>::value_type,
                                  typename std::result_of_t<std::decay_t<F>(Future<void, E>)>::error_type> {
        return then(std::allocator<void>{}, std::forward<F>(func));
    }

    /// @brief Register a callable that gets called when the Future becomes ready.
    /// Behaves identically to @a then(F&& func), but uses the given allocator to allocate memory for the continuation.
    ///
    /// @param alloc Allocator used to allocate memory for the continuation
    /// @param func  a callable to register to get the Future result or an exception
    ///
    /// @returns a new Future instance for the result of the continuation
    template <typename Alloc, typename F, typename = CallableReturnsResult<F>>
    auto then(const Alloc& alloc, F&& func)
        -> Future<typename std::result_of_t<std::decay_t<F>(Future<void, E>)>::value_type,
                  typename std::result_of_t<std::decay_t<F>(Future<void, E>)>::error_type> {
        Lock lock(mutex_);

        if (!valid()) {
            Abort("[core-types][Future<void>][FATAL] then() returning a Result called on an invalid Future instance");
        }
        using U = std::result_of_t<std::decay_t<F>(Future<void, E>)>;

        using T2 = typename U::value_type;
        using E2 = typename U::error_type;

        Promise<T2, E2> next_promise(std::allocator_arg, alloc);
        auto next_future = next_promise.get_future();

        Future<void, E>& predecessor_future = *this;

        // creates a continuation which fulfills the promise
        auto continuation =
            [promise = std::move(next_promise), func(std::forward<F>(func))](
                Future<void, E> predecessor_future) mutable {
                predecessor_future.fulfill_promise_result(func, promise, predecessor_future);
            };

        // continuation is saved in the internal shared state
        // continuation is invoked in this call or in the context of Promise::set_value() or Promise::SetError()
        extra_state_->SetContinuation(std::move(continuation), predecessor_future, alloc);

        return next_future;
    }

    /// @brief Register a callable that gets called when the Future becomes ready.
    ///
    /// When @a func is called, it is guaranteed that get() will not block.
    ///
    /// @a func may be called in the context of this call or in the context of Promise::set_value()
    /// or Promise::SetError() or somewhere else.
    ///
    /// The return type of @a then depends on the return type of @a func (aka continuation).
    ///
    /// @attention valid() == false on the original future object immediately after the @a then function returns.
    ///
    /// The continuation is executed before @a then returns, when the future that @a then calls is ready.
    /// The continuation is executed after SetResult, SetError, set_value or set_exception is called if the
    /// future that @a then calls is not ready.
    ///
    /// @note When using this specialization of the @a then function, memory will be allocated on the heap
    ///
    /// @param func  a callable to register to get the Future result or an exception
    /// @returns a new Future instance for the result of the continuation
    ///
    /// @traceid{SWS_CORE_06231}
    template <typename F, typename = CallableReturnsValueType<F>>
    auto then(F&& func) -> Future<std::result_of_t<std::decay_t<F>(Future<void, E>)>, E> {
        return then(std::allocator<void>{}, std::forward<F>(func));
    }

    /// @brief Register a callable that gets called when the Future becomes ready.
    /// Behaves identically to @a then(F&& func), but uses the given allocator to allocate memory for the continuation.
    ///
    /// @param alloc Allocator used to allocate memory for the continuation
    /// @param func  a callable to register to get the Future result or an exception
    ///
    /// @returns a new Future instance for the result of the continuation
    template <typename Alloc, typename F, typename = CallableReturnsValueType<F>>
    auto then(const Alloc& alloc, F&& func) -> Future<std::result_of_t<std::decay_t<F>(Future<void, E>)>, E> {
        Lock lock(mutex_);

        if (!valid()) {
            Abort("[core-types][Future<void>][FATAL] then() returning a ValueType called on an invalid Future instance");
        }
        using U = std::result_of_t<std::decay_t<F>(Future<void, E>)>;

        Promise<U, E> next_promise(std::allocator_arg, alloc);
        auto next_future = next_promise.get_future();

        Future<void, E>& predecessor_future = *this;

        // creates a continuation which fulfills the promise
        auto continuation =
            [promise = std::move(next_promise), func(std::forward<F>(func))](
                Future<void, E> predecessor_future) mutable {
                predecessor_future.fulfill_promise_valuetype(func, promise, predecessor_future);
            };

        // continuation is saved in the internal shared state
        // continuation is invoked in this call or in the context of Promise::set_value() or Promise::SetError()
        extra_state_->SetContinuation(std::move(continuation), predecessor_future, alloc);

        return next_future;
    }

    /// @brief Register a callable that gets called when the Future becomes ready.
    ///
    /// When @a func is called, it is guaranteed that get() will not block.
    ///
    /// @a func may be called in the context of this call or in the context of Promise::set_value()
    /// or Promise::SetError() or somewhere else.
    ///
    /// The return type of @a then depends on the return type of @a func (aka continuation).
    ///
    /// @attention valid() == false on the original future object immediately after the @a then function returns.
    ///
    /// The continuation is executed before @a then returns, when the future that @a then calls is ready.
    /// The continuation is executed after SetResult, SetError, set_value or set_exception is called if the
    /// future that @a then calls is not ready.
    ///
    /// @note When using this specialization of the @a then function, memory will be allocated on the heap
    ///
    /// @param func  a callable to register to get the Future result or an exception
    /// @returns a new Future instance for the result of the continuation
    ///
    /// @traceid{SWS_CORE_06231}
    template <typename F, typename = CallableReturnsVoid<F>>
    auto then(F&& func) -> Future<void, E> {
        return then(std::allocator<void>{}, std::forward<F>(func));
    }

    /// @brief Register a callable that gets called when the Future becomes ready.
    /// Behaves identically to @a then(F&& func), but uses the given allocator to allocate memory for the continuation.
    ///
    /// @param alloc Allocator used to allocate memory for the continuation
    /// @param func  a callable to register to get the Future result or an exception
    ///
    /// @returns a new Future instance for the result of the continuation
    template <typename Alloc, typename F, typename = CallableReturnsVoid<F>>
    auto then(const Alloc& alloc, F&& func) -> Future<void, E> {
        Lock lock(mutex_);

        if (!valid()) {
            Abort("[core-types][Future<void>][FATAL] then() called on an invalid Future instance");
        }
        Promise<void, E> next_promise(std::allocator_arg, alloc);
        auto next_future = next_promise.get_future();

        Future<void, E>& predecessor_future = *this;

        // creates a continuation which fulfills the promise
        auto continuation =
            [promise = std::move(next_promise), func(std::forward<F>(func))](
                Future<void, E> predecessor_future) mutable {
                predecessor_future.fulfill_promise_void(func, promise, predecessor_future);
            };

        // continuation is saved in the internal shared state
        // continuation is invoked in this call or in the context of Promise::set_value() or Promise::SetError()
        extra_state_->SetContinuation(std::move(continuation), predecessor_future, alloc);

        return next_future;
    }

    /// @brief Return whether the asynchronous operation has finished.
    ///
    /// If is_ready() returns true, get() and the wait calls are guaranteed to not block.
    ///
    /// @returns true if the Future contains a value or an error, false otherwise
    ///
    /// @traceid{SWS_CORE_06232}
    bool is_ready() const {
        if (!valid()) {
            return false;
        }
        return std::future_status::ready == delegate_future_.wait_for(std::chrono::seconds::zero());
    }

   private:
    Future(std::future<R>&& delegate_future, std::shared_ptr<internal::State<void, E>> extra_state)
        : mutex_{},
          lock_{},
          delegate_future_{std::move(delegate_future)},
          extra_state_{extra_state} {
    }

    void check_shared_state() const {
        if (!valid()) {
            ErrorCode(ara::core::future_errc::no_state).ThrowAsException();
        }
    }

    extension::Mutex mutex_;
    Lock lock_;  // this Lock is only necessary for the move constructor
    std::future<R> delegate_future_;
    std::shared_ptr<internal::State<void, E>> extra_state_;
    template <typename, typename>
    // RULECHECKER_comment(1, 1, check_friend_declaration, "Promise class requires access to Future class in order to call get_future().", true)
    friend class Promise;
    template <typename, typename>
    // RULECHECKER_comment(1, 1, check_friend_declaration, "Future class requires access to private functions of other Future specializations.", true)
    friend class Future;
    // RULECHECKER_comment(1, 1, check_friend_declaration, "internal::State class requires access to Future class in order to call get_future().", true)
    friend class internal::State<void, E>;
};
}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_FUTURE_H_
