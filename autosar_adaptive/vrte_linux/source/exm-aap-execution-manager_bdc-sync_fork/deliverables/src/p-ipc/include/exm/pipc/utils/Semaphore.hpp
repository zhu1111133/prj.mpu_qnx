/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

#ifndef EXM_PIPC_UTILS_SEMAPHORE_HPP
#define EXM_PIPC_UTILS_SEMAPHORE_HPP

#include "ErrorHandler.hpp"
#include "TimeSpec.hpp"
#include "exm/pipc/psx/Psx.hpp"

namespace exmpipc
{
namespace utils
{
/**
 * @brief Posix unnamed semaphore.
 *
 * @todo
 * Proper error reporting, if we use this class at the end.
 */
class Semaphore
{
public:
    /**
     * @brief Construct a semaphore.
     *
     * @param value Initialized value
     * @param shared Flag whether the semaphore shall be shared among processes
     */
    explicit Semaphore(unsigned int value, bool shared = false)
    {
        int pshared = (shared) ? 1 : 0;
        if (psx::sem_init(&sem_, pshared, value) != 0)
        {
            ErrorHandler::CriticalError(ErrorType::kPosix, "sem_init");
        }
    }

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

    // rule of five
    /* RULECHECKER_comment(1, 1, check_incomplete_data_member_construction, "The default constructor member initialization is not required.", false) */
    Semaphore(const Semaphore&) = default;
    Semaphore(Semaphore&&) = delete;
    Semaphore& operator=(const Semaphore&) = delete;
    Semaphore& operator=(Semaphore&&) = delete;

    /** @brief Wait on the semaphore. */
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
    template <typename T>
    bool waitFor(T time)
    {
        TimeSpec tm;
        tm.incr(time);
        int ret;
        do
        {
            ret = psx::sem_timedwait(&sem_, &tm.get());
        } while ((ret == -1) && (psx::get_errno() == EINTR));
        if (ret == 0)
        {
            return true;
        }
        else
        {
            if (psx::get_errno() != ETIMEDOUT)
            {
                ErrorHandler::CriticalError(ErrorType::kPosix, "sem_timedwait");
            }
            return false;
        }
    }

    void post()
    {
        int ret = psx::sem_post(&sem_);
        if (ret == -1)
        {
            ErrorHandler::CriticalError(ErrorType::kPosix, "sem_post");
        }
    }

private:
    sem_t sem_;
};

} // namespace utils
} // namespace exmpipc

#endif // PIPC_UTILS_SEMAPHORE_HPP
