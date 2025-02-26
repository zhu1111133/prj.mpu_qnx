/// @copyright : 2022 Robert Bosch GmbH. All rights reserved.

// Mockins
#include "mockins/pipc/utils/ErrorHandler.hpp"

// Units Under Test
#define private public
#include "pipc/utils/NamedSemaphore.hpp"
#undef private

// Other includes
#include "pipc/psx/AccessControlList.hpp"

#include <gtest/gtest.h>
#include <iostream>
#include <process.h> // gettid
#include <thread>

using namespace testing;
using namespace pipc;
using namespace pipc::utils;
using namespace utils;
using namespace std::chrono_literals;

namespace test
{
namespace utils_ut
{
/**
 * @brief Function tests for semaphores on QNX.
 *
 * Runs a couple of assumptions as prerequisites of how the semaphores work
 * on QNX (as this could change in later versions).
 */
class Semaphores_Qnx_UT : public ::testing::Test
{
public:
    Semaphores_Qnx_UT()
    {
        // Redirect the mocks for static functions
        mock::ErrorHandler = &errorHandler;
        Mock::AllowLeak(&errorHandler);
        mock::CallExitInCriticalError = false;
    }

    /**
     * @brief Helper function to print the sem_t's content.
     *
     * Can print the content byte-wise. Useful for debugging.
     */
    static void printSemaphore(sem_t& sem)
    {
        std::stringstream ss;
        uint8_t* tmp = reinterpret_cast<uint8_t*>(&sem);
        for (size_t i = 0; i < sizeof(sem); i++)
        {
            if ((i > 0) && (i % 4 == 0))
            {
                ss << std::endl;
            }
            ss << std::hex << (int)*tmp++ << " ";
        }
        std::cout << ss.str() << std::endl;
    }

    /** @brief Mocked error callback. */
    utils::mock::Mock_ErrorHandler errorHandler;
};

/**
 * @test Validation of named semaphores for mixed criticality usage.
 *
 * The following test checks whether certain assumptions about QNX
 * semaphores are valid. In particular named semaphores return independent
 * sem_t structures when opening the same path twice.
 */
TEST_F(Semaphores_Qnx_UT, Named_BasicAssumptions)
{
    NamedSemaphore semaphore{0, "my_sem"};

    // The first param reflects only the fd and not count
    auto fd = semaphore.sem_->__u.__fd;
    semaphore.post();
    ASSERT_EQ(semaphore.sem_->__u.__fd, fd);
    semaphore.wait();
    ASSERT_EQ(semaphore.sem_->__u.__fd, fd);

    // A second semaphore under the same path gives an independent sem_t structure
    NamedSemaphore semaphore2{0, "my_sem"};
    ASSERT_NE(semaphore.sem_, semaphore2.sem_);
    semaphore.sem_->__owner++;
    ASSERT_NE(semaphore.sem_->__u.__fd, semaphore2.sem_->__u.__fd);
    ASSERT_NE(semaphore.sem_->__owner, semaphore2.sem_->__owner);
    semaphore.sem_->__owner--;

    // The second parameter doesn't hold any information
    // about a semaphore's id
    NamedSemaphore semaphore3{0, "my_sem_2"};
    ASSERT_EQ(semaphore.sem_->__owner, semaphore2.sem_->__owner);
    ASSERT_EQ(semaphore2.sem_->__owner, semaphore3.sem_->__owner);
}

/**
 * @test Validation of named semaphores for mixed criticality usage.
 *
 * The following test checks whether we can apply access permissions via ACLs
 * to named semaphores.
 *
 * This would probably be working on Linux, unfortunately it doesn't work on QNX :-(
 */
TEST_F(Semaphores_Qnx_UT, Named_AccessControl)
{
    // Create the semaphore in /dev/sem/my_sem
    auto sem = sem_open("/my_sem", O_CREAT, 0700, 0);
    ASSERT_NE(sem, SEM_FAILED);
    // Set the ACL for it and assert that it fails
    psx::AccessControlList acl(sem->__u.__fd);
    EXPECT_TRUE(acl.addPermissionEntry(ACL_USER_OBJ, Permission::kRead | Permission::kWrite));
    EXPECT_TRUE(acl.addPermissionEntry(ACL_GROUP_OBJ, Permission::kNone));
    EXPECT_TRUE(acl.addPermissionEntry(ACL_OTHER, Permission::kNone));
    EXPECT_TRUE(acl.addPermissionEntry(ACL_USER, Permission::kRead | Permission::kWrite, 42));
    EXPECT_FALSE(acl.writePermissionsToFile());

    // UID 42 shall not have access, since setting the ACL has failed
    {
        ASSERT_EQ(seteuid(43), 0);
        auto sem2 = sem_open("/my_sem", 0);
        ASSERT_EQ(sem2, SEM_FAILED);
        ASSERT_EQ(seteuid(getuid()), 0);
    }

    // UID 43 shall not have access
    {
        ASSERT_EQ(seteuid(43), 0);
        auto sem2 = sem_open("/my_sem", 0);
        ASSERT_EQ(sem2, SEM_FAILED);
        ASSERT_EQ(seteuid(getuid()), 0);
    }
}

} // namespace utils_ut
} // namespace test
