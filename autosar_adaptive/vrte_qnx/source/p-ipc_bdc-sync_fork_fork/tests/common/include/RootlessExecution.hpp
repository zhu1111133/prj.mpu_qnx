//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// @copyright (c) 2023-2024 Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

#ifndef PIPC_TESTS_COMMON_ROOTLESSEXECUTION_HPP
#define PIPC_TESTS_COMMON_ROOTLESSEXECUTION_HPP

#include "pipc/logger/Logger.hpp"

#include <grp.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#ifdef __QNX__
#    include <sys/procmgr.h>
#else
#    include <sys/resource.h>
#endif

#include "gtest/gtest.h"

/**
 * @brief Helper function to switch from root to non-root user and group.
 *
 * This function is used to change a test to a non-root effective uid and gid and apply all required abilities
 * to the binary prior to the switch.
 *
 * If gid is set to a valid value (> -1), the effective gid is changed accordingly,
 * furthermore also the supplemental group list is replaced with the given value.
 *
 * @remark
 * Only executed if the caller has root privileges, to not break linux native tests.
 *
 * @param uid The desired effective uid.
 * @param gid The desired gid.
 */
static inline void SwitchToNonRoot(int uid, int gid = -1)
{
    if (getuid() == 0)
    {
#ifdef __QNX__
        // Allow calls to mlock for non-root processes
        auto err = procmgr_ability(0, PROCMGR_ADN_NONROOT | PROCMGR_AOP_ALLOW | PROCMGR_AID_MEM_LOCK, PROCMGR_AID_EOL);
        if (err != 0)
        {
            PIPC_LOG_ERROR() << "Couldn't grant ability to use mlock: " << err << ", " << strerror(err);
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
            PIPC_LOG_ERROR() << "Couldn't grant ability to use mlock: " << err << ", " << strerror(err);
            std::abort();
        }
#endif
        const gid_t gid2{static_cast<gid_t>(gid)};
        if ((gid > -1) && ((setegid(gid) != 0) || (setgroups(1, &gid2) != 0)))
        {
            PIPC_LOG_FATAL() << "Couldn't change effective gid to " << gid << "!";
            std::abort();
        }

        if (seteuid(uid) != 0)
        {
            PIPC_LOG_FATAL() << "Couldn't change effective uid to " << uid << "!";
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
static void SwitchToRootUser()
{
    if (getuid() == 0)
    {
        if (seteuid(0) != 0)
        {
            PIPC_LOG_FATAL() << "Couldn't change effective uid to 0!";
            std::abort();
        }
    }
}

/**
 * @brief Helper function to switch from non-root to root group.
 *
 * @remark
 * Only executed if the caller has root privileges, to not break linux native tests.
 */
static inline void SwitchToRootGroup()
{
    if (getuid() == 0)
    {
        if (setegid(0) != 0)
        {
            PIPC_LOG_FATAL() << "Couldn't change effective gid to 0!";
            std::abort();
        }
    }
}

/**
 * @brief Helper fixture which restores root effective user, effective group and whole group list in tear down
 *
 * @remark
 * This fixture fails if executed in a non-privileged process (getuid() != 0).
 *
 */
class TestFixture_RestoreUserAndGroupsInTearDown : public ::testing::Test
{
public:

    static void SetUpTestSuite()
    {
        if (getuid() != 0)
        {
            PIPC_LOG_FATAL() << "Fixture is executed as non-root user, this is not supported!";
            FAIL();
        }
    }
    void SetUp() override
    {
        backupSupplementalGroups();
    }
    void TearDown() override
    {
        SwitchToRootUser();
        SwitchToRootGroup();
        restoreSupplementalGroups();
    }

protected:
    /**
     * @brief Helper around static functions to switch uid and gid easily
     * @details To be called in test itself to switch to non-root user and group
     *
     * @param uid The desired effective uid.
     * @param gid The desired gid.
     */
    void setEffectiveUidAndGid(uid_t uid, gid_t gid)
    {
        if ((uid != 0) || (gid != 0))
        {
            SwitchToNonRoot(uid, gid);
        }
        else
        {
            if (uid == 0)
            {
                SwitchToRootUser();
            }

            if (gid == 0)
            {
                SwitchToRootGroup();
            }
        }
        ASSERT_EQ(geteuid(), uid);
        ASSERT_EQ(getegid(), gid);
    }

private:
    std::vector<gid_t> supplementalGroups_;

    /**
     * @brief Backup the supplemental groups of the current process
     */
    void backupSupplementalGroups()
    {
        // NOTE: The supplemental group list could be also retrieved by non-root users, however not meaningful here
        if (getuid() == 0)
        {
            const int ngroups = getgroups(0, nullptr);
            if (ngroups < 0)
            {
                PIPC_LOG_FATAL() << "Couldn't get count of supplemental groups!";
                std::abort();
            }

            supplementalGroups_.resize(ngroups);
            if (getgroups(ngroups, supplementalGroups_.data()) < 0)
            {
                PIPC_LOG_FATAL() << "Couldn't get list of supplemental groups!";
                std::abort();
            }

            std::string output("Backup supplemental groups: ");

            for (auto i : supplementalGroups_)
            {
                output += std::to_string(i) + " ";
            }
            PIPC_LOG_DEBUG() << output;
        }
    }

    /**
     * @brief Restore the supplemental groups of the current process
     */
    void restoreSupplementalGroups()
    {
        // The supplemental group list could be also set by non-root users using CAP_SETGID capability.
        // However, currently we are assuming that test executable is always started by root user and user / groups are
        // switched during test execution
        if (getuid() == 0)
        {
            std::string output("Restoring supplemental groups: ");

            for (auto i : supplementalGroups_)
            {
                output += std::to_string(i) + " ";
            }
            PIPC_LOG_DEBUG() << output;

            if (setgroups(static_cast<int>(supplementalGroups_.size()), supplementalGroups_.data()) != 0)
            {
                PIPC_LOG_FATAL() << "Couldn't set list of supplemental groups!";
                std::abort();
            }
        }
    }
};

#endif // PIPC_TESTS_COMMON_ROOTLESSEXECUTION_HPP
