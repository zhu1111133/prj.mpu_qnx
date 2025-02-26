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
/// @file      Mutex.cpp
/// @brief
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author

#include "utils/Mutex.hpp"

#include "utils/c/errno.hpp" //wrapper to prevent direct inclusion of libc headers

#include "utils/Types.hpp"

namespace exm
{
namespace utils
{

Mutex::Mutex() : IMutex(), pmutex(), working_object(false) // let's be pessimistic by default...
{
    Create(MutexVariant::SINGLE_LOCK);
}

Mutex::Mutex(MutexVariant f_variant) : IMutex(), pmutex(), working_object(false) // let's be pessimistic by default...
{
    Create(f_variant);
}

void Mutex::Create(MutexVariant f_variant)
{
    /* RULECHECKER_comment(1, 1, check_union_object, "Union type defined in external library is used.", true) */
    pthread_mutexattr_t mutex_attribute;

    // Convert the variant
    int variantToUse = 0;
    switch (f_variant)
    {
        case MutexVariant::SINGLE_LOCK:
            variantToUse = PTHREAD_MUTEX_NORMAL;
            break;
        case MutexVariant::RECURSIVE_LOCK:
            variantToUse = PTHREAD_MUTEX_RECURSIVE;
            break;
        default:
            variantToUse = PTHREAD_MUTEX_DEFAULT;
            break;
    }

    if (0 == pthread_mutexattr_init(&mutex_attribute))
    { // PRQA S 4127 # This is how you check for
        // an error with pthreads.
        if (0 == pthread_mutexattr_settype(&mutex_attribute, variantToUse))
        { // PRQA S 4127
            // # This is
            // how you
            // check for
            // an error
            // with
            // pthreads.
            if (0 == pthread_mutex_init(&pmutex, &mutex_attribute))
            { // PRQA S 4127 # This is how
                // you check for an error with
                // pthreads.
                // now we have working object
                working_object = true;
            } // else --> working_object is already false
        }     // else --> working_object is already false

        // according to POSIX it's safe to destroy attributes object once we used it
        // http://pubs.opengroup.org/onlinepubs/9699919799/functions/pthread_mutexattr_destroy.html
        // After a mutex attributes object has been used to initialize one or more mutexes,
        // any function affecting the attributes object (including destruction)
        // shall not affect any previously initialized mutexes.

        // error checking not performed here as error doesn't affect functionality of the class
        // why shall we invalidate a potentially working mutex?
        if (0 != pthread_mutexattr_destroy(&mutex_attribute)) // PRQA S 4127 # This is how you check
        {                                                     // for an error with pthreads.
                                                              // error
                                                              // do nothing
        }
    } // else --> working_object is already false
    static_cast<void>(pmutex);
}

Mutex::~Mutex()
{
    if (working_object)
    {
        // error checking not performed
        // even if you get an error, then what you can do???
        if (0 != pthread_mutex_destroy(&pmutex)) // PRQA S 4127 # This is how you check for an error
        {                                        // with pthreads.
                                                 // error
                                                 // do nothing
        }
    }
} // Not covered: Only the deleting destructor is not covered. We don't use the heap.

StdReturnType Mutex::Lock()
{
    if (working_object)
    {
        if (0 == pthread_mutex_lock(&pmutex)) // PRQA S 4127 # This is how you check for an error
        {                                     // with pthreads.
            return StdReturnType::OK;
        }
    }
    working_object = false;
    return StdReturnType::GENERAL_ERROR;
}

StdReturnType exm::utils::Mutex::TryLock()
{
    if (working_object)
    {

        const int32_t result = pthread_mutex_trylock(&pmutex);
        (void)pmutex; // Unused output parameter

        if (0 == result) // PRQA S 4127 # This is how you check for an error
        {                // with pthreads.
            return StdReturnType::OK;
        }
        else
        {
            if (EBUSY == result)
            {
                // Locking failed, but due to mutex being already taken.
                return StdReturnType::INVALID_STATE;
            }
            else
            {
                // Locking failed, so set mutex to non-operational
                working_object = false;
                return StdReturnType::GENERAL_ERROR;
            }
        }
    }
    (void)pmutex;
    return StdReturnType::GENERAL_ERROR;
}

StdReturnType Mutex::Unlock()
{
    if (working_object)
    {
        if (0 == pthread_mutex_unlock(&pmutex)) // PRQA S 4127 # This is how you check for an error
        {                                       // with pthreads.
            return StdReturnType::OK;
        }
        else
        {
            // Unlocking failed, so set mutex to non-operational
            working_object = false;
        }
    }

    return StdReturnType::GENERAL_ERROR;
}

} // namespace utils
} /* namespace exm */
