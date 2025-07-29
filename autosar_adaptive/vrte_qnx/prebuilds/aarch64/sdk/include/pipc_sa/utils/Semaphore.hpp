//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SA_UTILS_SEMAPHORE_HPP
#define PIPC_SA_UTILS_SEMAPHORE_HPP

#include "ErrorHandler.hpp"
#include "TimeSpec.hpp"
#include "pipc_sa/psx/Psx.hpp"

namespace pipc_sa
{
namespace utils
{
/**
 * @brief Posix unnamed semaphore.
 *
 * @todo
 * Proper error reporting, if we use this class at the end.
 */
class Semaphore final
{
public:
    /**
     * @brief Construct a semaphore.
     *
     * @param value Initialized value
     * @param shared Flag whether the semaphore shall be shared among processes
     */
    Semaphore(unsigned int value, bool shared = false)
    {
        pshared_ = static_cast<int>(shared);
        if (psx::sem_init(&sem_, pshared_, value) != 0)
        {
            ErrorHandler::CriticalError(ErrorType::kPosix, "sem_init");
        }
    }

    /** @brief Copy constructor not allowed. */
    Semaphore(const Semaphore&) = delete;

    /** @brief Move constructor not allowed. */
    Semaphore(Semaphore&&) = delete;

    /**
     * @brief Destructor.
     *
     * Destroys the underlying posix semaphore.
     */
    ~Semaphore()
    {
        int ret = psx::sem_destroy(&sem_);
        if (ret == -1)
        {
            ErrorHandler::CriticalError(ErrorType::kPosix, "sem_destroy");
        }
    }

    /** @brief Copy assignment operator not allowed. */
    Semaphore& operator=(const Semaphore&) = delete;

    /** @brief Move assignment operator not allowed. */
    Semaphore& operator=(Semaphore&&) = delete;

    /**
     * @brief Wait on the semaphore.
     */
    void wait()
    {
        int ret;
        do
        {
            ret = psx::sem_wait(&sem_);
        } while ((ret == -1) && (psx::get_errno() == EINTR));
        if (ret == -1)
        {
            ErrorHandler::CriticalError(ErrorType::kPosix, "sem_wait");
        }
    }

    /**
     * @brief Wait on the semaphore with a time limit.
     *
     * The function is templated so it can take any way to express time.
     * Usually a std::chrono object is expected here.
     *
     * @param time : The maximum time to wait.
     */
    template<typename T>
    bool waitFor(T time)
    {
        TimeSpec tm;
        tm.incr(time);
        int ret;
        do
        {
            ret = psx::sem_clockwait(&sem_, &tm.get());
        } while ((ret == -1) && (psx::get_errno() == EINTR));
        if (ret == 0)
        {
            return true;
        }
        else
        {
            if (psx::get_errno() != ETIMEDOUT)
            {
                ErrorHandler::CriticalError(ErrorType::kPosix, "sem_clockwait");
            }
            return false;
        }
    }

    /**
     * @brief Post on the semaphore.
     */
    void post()
    {
        int ret = psx::sem_post(&sem_);
        if (ret == -1)
        {
            ErrorHandler::CriticalError(ErrorType::kPosix, "sem_post");
        }
    }

    /**
     * @brief Post on the semaphore without checking the return code.
     */
    void postNoErrorCheck()
    {
        static_cast<void>(psx::sem_post(&sem_));
    }

    /**
     * @brief Get the value semaphore.
     *
     * @note Only used in tests to make them more robust.
     *
     * @return The value of the underlying semaphore
     */
    int getValue()
    {
        int value{0};
        int ret = psx::sem_getvalue(&sem_, &value);
        if (ret == -1)
        {
            ErrorHandler::CriticalError(ErrorType::kPosix, "sem_getvalue");
        }
        return value;
    }

    /**
     * @brief Resets the semaphore.
     */
    void reset()
    {
        if (psx::sem_destroy(&sem_) != 0)
        {
            ErrorHandler::CriticalError(ErrorType::kPosix, "sem_destroy");
        }

        if (psx::sem_init(&sem_, pshared_, 0U) != 0)
        {
            ErrorHandler::CriticalError(ErrorType::kPosix, "sem_init");
        }
    }

private:
    /** @brief The POSIX Semaphore. */
    // RULECHECKER_comment(1, 1, check_union_object, "SCA warning triggered by standard library implementation.", true)
    sem_t sem_{};
    /** @brief Flag if the semaphore is shared between processes. */
    int pshared_{0};
};

} // namespace utils
} // namespace pipc_sa

#endif // PIPC_SA_UTILS_SEMAPHORE_HPP
