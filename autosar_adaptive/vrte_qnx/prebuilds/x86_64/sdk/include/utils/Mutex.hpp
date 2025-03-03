//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================

///  @file      Mutex.hpp
///  @brief     Mutex Header
///  @author    Christopher Schwager

#ifndef MUTEX_HPP_INCLUDED
#define MUTEX_HPP_INCLUDED

#include "utils/IMutex.hpp"
#include <pthread.h>
#include <cstdint>

namespace exm
{
namespace utils
{
/// @class    Mutex
/// @brief    Wrapper class for pthread mutexes
///
/// @details  This class wraparound pthread mutex and ensures that it is initialized to a valid type.
///           Explicit initialization of the mutex object ensures correct behaviour across different OSs.
///           Please note that the static PTHREAD_MUTEX_INITIALIZER will not be used as is not portable across OSs.
///           This is due to the fact that POSIX says:
///           1) PTHREAD_MUTEX_INITIALIZER is equivalent to pthread_mutex_init(&mutex_name, NULL)
///             - http://pubs.opengroup.org/onlinepubs/9699919799/functions/pthread_mutex_init.html
///           2) If pthread_mutex_init() gets NULL attr then the default mutex attributes are used
///             - http://pubs.opengroup.org/onlinepubs/9699919799/functions/pthread_mutex_init.html
///           3) The default value of the type attribute is PTHREAD_MUTEX_DEFAULT
///             - http://pubs.opengroup.org/onlinepubs/9699919799/functions/pthread_mutexattr_settype.html
///           4) An implementation may map PTHREAD_MUTEX_DEFAULT to one of the other mutex types --> i.e. it is not specified
///              what this is!
///             - http://pubs.opengroup.org/onlinepubs/9699919799/functions/pthread_mutexattr_settype.html
class Mutex : public IMutex
{
public:
    enum class MutexVariant : uint8_t
    {
        SINGLE_LOCK = PTHREAD_MUTEX_NORMAL, ///< No support for recursive locking.
                                            ///< The behavior is undefined when a thread attempts to lock a mutex that it has already locked
        RECURSIVE_LOCK = PTHREAD_MUTEX_RECURSIVE ///< Recursive locking supported.
                                                 ///< If a thread that already holds the mutex attempts to lock it again,
                                                 ///< the lock is granted, and a counter is incremented to track the number of lock
    };

    /// @brief Default Constructor initializes mutex to PTHREAD_MUTEX_NORMAL type, but other types can be specified.
    Mutex();

    /// @brief Specialized Constructor initializes mutex to a specific type.
    /// @param[in] f_variant Specify the variant to use
    Mutex(MutexVariant f_variant);

    /// @brief Destructor destroys mutex.
    ~Mutex() override;

    /// @brief copy constructor not needed
    Mutex(const Mutex&) = delete;

    /// @brief copy assignment operator not needed
    Mutex& operator=(const Mutex&) = delete;

    /// @brief Lock the Mutex
    ///
    /// @return StdReturnType
    /// @retval  OK = success
    /// @retval  GENERAL_ERROR = failed
    virtual StdReturnType Lock() override;

    /// @brief Try to lock the Mutex
    /// @details Returns an error if mutex is already locked.
    ///
    /// @return StdReturnType
    /// @retval  OK = success
    /// @retval  GENERAL_ERROR = failed
    /// @retval  INVALID_STATE = mutex is already locked
    virtual StdReturnType TryLock() override;

    /// @brief Unlock the Mutex
    ///
    /// @return StdReturnType
    /// @retval  OK = success
    /// @retval  GENERAL_ERROR = failed
    virtual StdReturnType Unlock() override;

protected:
    /// @brief   Pthread mutex
    /* RULECHECKER_comment(1, 1, check_union_object, "Union type defined in external library is used.", true) */
    pthread_mutex_t pmutex;

private:
    /// @brief Internal function to create a mutex
    /// @param[in] f_variant The variant to use
    void Create(MutexVariant f_variant);

    bool working_object; ///< flag that marks if mutex is operational
};

} // namespace utils
} /* namespace exm */

#endif
