/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "tests/mocks/mock_lock_guard.h"
#include "tests/mocks/mock_logging.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

using ::testing::_;
using ::testing::Invoke;
using ::testing::Mock;
using ::testing::Return;

#include "file_storage/file_lock.cpp"

class FileLockUT : public ::testing::Test
{
protected:
    ///
    /// @brief Test case init.
    ///
    /// This method is called before start of the tests. It allocates all needed
    /// mocks.
    ///
    static void
    SetUpTestSuite()
    { }

    ///
    /// @brief Test case exit.
    ///
    /// This method is called after all tests. It deallocates all mocks.
    ///
    static void
    TearDownTestSuite()
    { }

    ///
    /// @brief Test function setup.
    ///
    /// This method is called before each test function.
    ///
    virtual void
    SetUp() override
    { }

    ///
    /// @brief Test function finish method.
    ///
    /// This method is called after each test function.
    ///  It checks if all Mock expectations are triggered.
    ///
    virtual void
    TearDown() override
    {
        file_storage::releaseFileNameLock("test");
    }
};

namespace file_lock_ut
{

/// @brief Unit tests for file lock
///
/// @page FileLockUnitTests
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FileLock_UT
///      :id: TS_UT_FILE_LOCK
///      :status: accepted
///      :tags: test_equi_class
///
///  **Test Goal:**
///
///  FileLock implementation together with its functions are tested.
///
/// @endverbatim
/// @}

/// @brief call "acquireFileNameLock" on a new lock
TEST_F(FileLockUT, acquireFileNameLock_NewLock)
{
    EXPECT_TRUE(file_storage::acquireFileNameLock("test"));
}

/// @brief call "acquireFileNameLock" on a already aquired lock
TEST_F(FileLockUT, acquireFileNameLock_ALreadyAcquiredLock)
{
    EXPECT_TRUE(file_storage::acquireFileNameLock("test"));
    EXPECT_FALSE(file_storage::acquireFileNameLock("test"));
}

/// @brief call "acquireFileNameLock" after releasing an already aquired Lock
TEST_F(FileLockUT, acquireFileNameLock_AfterReleasingLock)
{
    EXPECT_TRUE(file_storage::acquireFileNameLock("test"));

    EXPECT_FALSE(file_storage::acquireFileNameLock("test"));

    file_storage::releaseFileNameLock("test");

    EXPECT_TRUE(file_storage::acquireFileNameLock("test"));
}

}  //namespace file_lock_ut

///
/// @brief generic main for tests
///
/// @param[in] argc number of arguments
/// @param[in] argv argument list
/// @return 0 if all tests run successfully
///

int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
