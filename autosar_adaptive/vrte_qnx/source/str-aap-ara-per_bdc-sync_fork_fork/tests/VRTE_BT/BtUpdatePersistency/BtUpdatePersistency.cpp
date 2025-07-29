/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"
#include "ara/per/key_value_storage.h"
#include "ara/per/update.h"

#include "ara/core/initialization.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

#include <iostream>

using namespace ara::per;
using namespace ara::core;

const std::string locationFs1Backup { "/opt/vrte/apps/BtUpdatePersistency/var/fs1/backup/" };
const std::string locationKvs1Backup { "/opt/vrte/apps/BtUpdatePersistency/var/kvs1/backup/" };
const std::string initLocation { "/opt/vrte/apps/BtUpdatePersistency/per/initFiles/" };

class BtUpdatePersistency : public testing::Test
{
public:
    static void
    SetUpTestSuite() noexcept
    {
        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtUpdatePersistency");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());
    }

    static void
    TearDownTestSuite() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());
    }

    void
    createInitialFiles()
    {
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::WriteToFile(initLocation + "/init1", "0123456789");
    }
};

// @brief Call UpdatePersistency() after Persistency is initialised, with the original manifest (Part 1 - preparation)
TEST_F(BtUpdatePersistency, S1_CallAfterInitWithOriginalManifest_Preparation)
{
    // Create the initial files for the FS
    createInitialFiles();

    // Initialise Persistency
    ASSERT_RESULT_SUCCESS(UpdatePersistency());

    // Test scenario continues in Part 2...
}

// @brief Call UpdatePersistency() after Persistency is initialised, with the original manifest (Part 2 - check)
TEST_F(BtUpdatePersistency, S1_CallAfterInitWithOriginalManifest_Check)
{
    // Call UpdatePersistency
    ASSERT_RESULT_SUCCESS(UpdatePersistency());

    // Check that backups for KeyValueStorage1 and FileStorage1 do not exist
    ASSERT_FALSE(Filesystem::PathExists(locationKvs1Backup));
    ASSERT_FALSE(Filesystem::PathExists(locationFs1Backup));
}

// @brief Call UpdatePersistency() after Persistency is initialised, with a new manifest (Part 1 - preparation)
TEST_F(BtUpdatePersistency, S2_CallAfterInitWithNewManifest_Preparation)
{
    // Create the initial files for the FS
    createInitialFiles();

    // Initialise Persistency
    ASSERT_RESULT_SUCCESS(UpdatePersistency());

    // Test scenario continues in Part 2...
}

// @brief Call UpdatePersistency() after Persistency is initialised, with a new manifest (Part 2 - check)
TEST_F(BtUpdatePersistency, S2_CallAfterInitWithNewManifest_Check)
{
    // Call UpdatePersistency
    ASSERT_RESULT_SUCCESS(UpdatePersistency());

    // Check that backups for KeyValueStorage1 and FileStorage1 exist
    EXPECT_TRUE(Filesystem::PathExists(locationKvs1Backup));
    EXPECT_TRUE(Filesystem::PathExists(locationFs1Backup));
}

// Test execution
int
main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
