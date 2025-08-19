//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2021 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_SA_PIMP_NOTIFIER_HPP
#define PIPC_SA_PIMP_NOTIFIER_HPP

#include "pipc_sa/e2e/IntegralWrapper.hpp"
#include "pipc_sa/utils/ErrorHandler.hpp"
#include "pipc_sa/utils/TimeSpec.hpp"

#include <semaphore.h>
#include <sys/stat.h>

namespace pipc_sa
{
namespace pimp
{
/**
 * @brief Notifier class for PIMP sockets.
 *
 * The Notifier is used as a signalling mechanism to inform readers about available data.
 *
 * It consists of a posix unnamed semaphore and an internal count value, which is used
 * for a user-space optimization in case a kernel call can be omitted.
 * The Notifier additionally provides plausibilization mechanisms to ensure correct
 * functionality of the semaphore, in case an untrusted process has corrupted it.
 *
 * @todo
 * Just a skeleton, implement me.
 */
template<e2e::E2EProtection CountValueProtection>
class Notifier
{
    /** @brief IntegralWrapper used for internal count value. */
    using IntegralWrapper = typename IntegralWrapper<int, QueueStateProtection>::type;

public:
    /**
     * @brief Construct a Notifier.
     */
    Notifier()
    {
        if (sem_init(&sem_, 1, 0) != 0)
        {
            ErrorHandler::CriticalError(ErrorType::kPosix, "sem_init");
        }
    }

    /**
     * @brief Destructor.
     *
     * Destroys the underlying posix semaphore.
     */
    ~Notifier()
    {
        int ret = sem_destroy(&sem_);
        if (ret == -1)
        {
            ErrorHandler::CriticalError(ErrorType::kPosix, "sem_destroy");
        }
    }

    /** @brief Check the integrity of the notifier. */
    inline ReturnCode check()
    {
    }

    /** @brief Send a notification. */
    inline ReturnCode notify()
    {
    }

    /** @brief Wait for a notification. */
    inline ReturnCode wait()
    {
    }

private:
    /** @brief The internal count value. */
    std::atomic<IntegralWrapper> count_;
    /** @brief The posix semaphore struct. */
    sem_t sem_;
    /** @brief Abort flag to cancel threads waiting on corrupted semaphores. */
    bool abort_;
};

} // namespace pimp
} // namespace pipc_sa

#endif // PIPC_SA_PIMP_NOTIFIER_HPP
