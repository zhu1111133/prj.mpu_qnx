#ifndef PIPC_UTILS_NAMEDSEMAPHORE_HPP
#define PIPC_UTILS_NAMEDSEMAPHORE_HPP

#include "ErrorHandler.hpp"

#include <errno.h>
#include <fcntl.h>
#include <semaphore.h>
#include <stdio.h>
#include <sys/stat.h>

namespace pipc
{
namespace utils
{
/**
 * @brief Posix named semaphore.
 *
 * @todo
 * Proper error reporting, if we use this class at the end.
 */
class NamedSemaphore
{
public:
    NamedSemaphore(unsigned int value, const char* name, mode_t mode = 0666)
    {
        name_ = name;
        sem_  = sem_open(name, O_CREAT, mode, value);
        if (sem_ == SEM_FAILED)
        {
            ErrorHandler::CriticalError(ErrorType::kPosix, "sem_open");
        }
    }

    ~NamedSemaphore()
    {
        if (sem_ != SEM_FAILED)
        {
            if (sem_close(sem_) != 0)
            {
                ErrorHandler::CriticalError(ErrorType::kPosix, "sem_close");
            }
            if (sem_unlink(name_) != 0)
            {
                ErrorHandler::CriticalError(ErrorType::kPosix, "sem_unlink");
            }
            sem_ = nullptr;
        }
    }

    void wait()
    {
        int ret;
        do
        {
            ret = sem_wait(sem_);
        } while ((ret == -1) && (errno == EINTR));
    }

    void post()
    {
        sem_post(sem_);
    }

private:
    sem_t* sem_{SEM_FAILED};
    const char* name_;
};
} // namespace utils
} // namespace pipc

#endif // PIPC_UTILS_NAMEDSEMAPHORE_HPP
