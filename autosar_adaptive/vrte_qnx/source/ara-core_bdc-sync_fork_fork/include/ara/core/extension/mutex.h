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

/// @file mutex.h
//==============================================================================

#ifndef ARA_CORE_EXTENSION_MUTEX_H
#define ARA_CORE_EXTENSION_MUTEX_H

#include <pthread.h>

namespace ara {
namespace core {
namespace extension {

/// @brief Synchronization primitive that can be used to protect shared data from simultaneous access by multiple threads.
/// @note *Type* is set to PTHREAD_MUTEX_ERRORCHECK
///       *Protocol* is set to PTHREAD_PRIO_INHERIT
class Mutex {
   public:
    /// @brief Constructs the mutex.
    /// @note Once the construction is complete, the mutex is in the unlocked state.
    constexpr Mutex() noexcept = default;

    /// @brief Destroys the mutex.
    /// @warning Destroying a locked mutex can lead to undefined behavior.
    ~Mutex() noexcept;

    /// @brief Copy constructor is deleted.
    Mutex(const Mutex&) = delete;

    /// @brief Copy assignment operator is deleted.
    Mutex& operator=(const Mutex&) = delete;

    /// @brief Locks the mutex.
    /// @note If another thread has already locked the mutex,
    ///       a call to lock will block execution until the lock
    ///       is acquired.
    /// @attention Aborts the program in case of an error.
    void lock();

    /// @brief Tries to lock the mutex.
    /// @return  true if the lock was acquired successfully, otherwise false.
    bool try_lock();

    /// @brief Unlocks the mutex.
    /// @attention Aborts the program in case of an error.
    void unlock();

    /// @brief Mutex handle type.
    using native_handle_type = pthread_mutex_t*;

    /// @brief Returns the underlying implementation-defined native handle object.
    native_handle_type native_handle();

   private:
    /// @brief Mutex member
    /// @note To make it safe to lock a mutex in a constructor of any static object,
    ///       platform specific initializer are used so that static mutexes
    ///       are initialized as part of static non-local initialization.
    /// @note The default mutex attributes defined by PTHREAD_MUTEX_INITIALIZER
    ///       vary between implementations, so it is not used.
    /// @attention proof of correctness for aarch64 is pending TBC in WI - 66748
#if defined(__x86_64__) && !defined(__QNX__)
    // RULECHECKER_comment(1, 1, check_union_object, "No alternative possible. The pthread_mutex_t struct uses a union.", true)
    pthread_mutex_t mutex_ = {{0, 0U, 0, 0U, 34, 0, 0, {0, 0}}};
#elif defined(__x86_64__) && defined(__QNX__)
    // RULECHECKER_comment(1, 1, check_union_object, "No alternative possible. The pthread_mutex_t struct uses a union.", true)
    pthread_mutex_t mutex_ = PTHREAD_MUTEX_INITIALIZER;
#elif defined(__aarch64__) && !defined(__QNX__)
    // RULECHECKER_comment(1, 1, check_union_object, "No alternative possible. The pthread_mutex_t struct uses a union.", true)
    pthread_mutex_t mutex_ = {{0, 0U, 0, 0U, 34, 0, {0, 0}}};
#elif defined(__aarch64__) && defined(__QNX__)
    // RULECHECKER_comment(1, 1, check_union_object, "No alternative possible. The pthread_mutex_t struct uses a union.", true)
    pthread_mutex_t mutex_ = PTHREAD_MUTEX_INITIALIZER;
#else
    static_assert(false, "ara::core::extension::Mutex - being compiled for an unsupported target platform");
#endif
    /// @brief Does nothing, or prints the textual description of the system
    ///        error code errnum and aborts the program.
    /// @param ret return value pthread API function call.
    void SuccessOrAbort(int ret);
};

}  // namespace extension
}  // namespace core
}  // namespace ara

#endif  // ARA_CORE_EXTENSION_MUTEX_H
