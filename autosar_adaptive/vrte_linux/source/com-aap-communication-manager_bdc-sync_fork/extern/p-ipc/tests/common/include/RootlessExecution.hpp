/// @copyright : 2023 Robert Bosch GmbH. All rights reserved.

#ifndef PIPC_TESTS_COMMON_ROOTLESSEXECUTION_HPP
#define PIPC_TESTS_COMMON_ROOTLESSEXECUTION_HPP

#include "pipc/Logger.hpp"

#include <string.h>
#include <unistd.h>
#ifdef __QNX__
#    include <sys/procmgr.h>
#else
#    include <sys/resource.h>
#endif

/**
 * @brief Helper function to switch from root to non-root.
 *
 * This function is used to change a test to a non-root effective uid and apply all required abilities
 * to the binary prior to the switch.
 *
 * @remark
 * Only executed if the caller has root privileges, to not break linux native tests.
 *
 * @param uid The desired effective uid.
 */
static inline void SwitchToNonRoot(int uid)
{
    if (getuid() == 0)
    {
#ifdef __QNX__
        // Allow calls to mlock for non-root processes
        auto err = procmgr_ability(0, PROCMGR_ADN_NONROOT | PROCMGR_AOP_ALLOW | PROCMGR_AID_MEM_LOCK, PROCMGR_AID_EOL);
        if (err != 0)
        {
            PIPC_LOG_FATAL() << "Couldn't grant ability to use mlock: " << err << ", " << strerror(err) << std::endl;
            std::abort();
        }
#else
        // Raise rlimit for locking memory pages.
        // HINT: This can also be done in the shell with 'ulimit -l unlimited'
        struct rlimit limit
        {
            RLIM_INFINITY, RLIM_INFINITY
        };
        if (setrlimit(RLIMIT_MEMLOCK, &limit) != 0)
        {
            auto err = errno;
            PIPC_LOG_FATAL() << "Couldn't grant ability to use mlock: " << err << ", " << strerror(err) << std::endl;
            std::abort();
        }
#endif
        if (seteuid(uid) != 0)
        {
            std::cerr << "Couldn't change effective uid to " << uid << "!" << std::endl;
            std::abort();
        }
    }
}

/**
 * @brief Helper function to switch from non-root to root.
 *
 * @remark
 * Only executed if the caller has root privileges, to not break linux native tests.
 */
static void SwitchToRoot()
{
    if (getuid() == 0)
    {
        if (seteuid(0) != 0)
        {
            PIPC_LOG_FATAL() << "Couldn't change effective uid to 0!" << std::endl;
            std::abort();
        }
    }
}

#endif // PIPC_TESTS_COMMON_ROOTLESSEXECUTION_HPP
