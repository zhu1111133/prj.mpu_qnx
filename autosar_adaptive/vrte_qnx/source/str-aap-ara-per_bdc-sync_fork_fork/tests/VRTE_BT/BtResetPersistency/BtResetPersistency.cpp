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

const std::string applicationContent { "/opt/vrte/apps/BtResetPersistency/var" };
const std::string locationFs1 { "/opt/vrte/apps/BtResetPersistency/var/fs1/" };
const std::string locationFs1UserData { "/opt/vrte/apps/BtResetPersistency/var/fs1/user_data/" };
const std::string locationKvs1 { "/opt/vrte/apps/BtResetPersistency/var/kvs1/" };
const std::string locationKvs1UserData { "/opt/vrte/apps/BtResetPersistency/var/kvs1/user_data/" };

class BtResetPersistency : public testing::Test
{
public:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtResetPersistency");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtResetPersistency");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtResetPersistency");

        // Create init file
        std::string initLocation { "/opt/vrte/apps/BtResetPersistency/per/initFiles" };
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::WriteToFile(initLocation + "/init1", "Initial content in file1");
        Filesystem::WriteToFile(initLocation + "/init2", "Initial content in file2");
        Filesystem::WriteToFile(initLocation + "/init3", "Initial content in file3");
        Filesystem::WriteToFile(initLocation + "/init4", "Initial content in file4");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifiers
        Result<InstanceSpecifier> insKvs1Res = InstanceSpecifier::Create("KeyValueStorage1");
        Result<InstanceSpecifier> insFs1Res = InstanceSpecifier::Create("FileStorage1");
        ASSERT_RESULT_SUCCESS(insKvs1Res);
        ASSERT_RESULT_SUCCESS(insFs1Res);
        insKvs1 = std::make_unique<InstanceSpecifier>(insKvs1Res.Value());
        insFs1 = std::make_unique<InstanceSpecifier>(insFs1Res.Value());
    }

    static void
    TearDownTestSuite() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());

        TestUtils::deleteExistingBtData("BtResetPersistency");
    }

    void
    SetUp()
    {
        // Install the storages by opening one storage

        // Open the storages to trigger installation
        ASSERT_RESULT_SUCCESS(OpenKeyValueStorage(*insKvs1));

        // Check that the storages do exist now.
        ASSERT_TRUE(Filesystem::PathExists(locationKvs1));
        ASSERT_TRUE(Filesystem::PathExists(locationFs1));

        // Hint: The content of the storages is not checked as it does not matter for this test!
    }

    static std::unique_ptr<InstanceSpecifier> insKvs1;
    static std::unique_ptr<InstanceSpecifier> insFs1;
};

std::unique_ptr<InstanceSpecifier> BtResetPersistency::insKvs1;
std::unique_ptr<InstanceSpecifier> BtResetPersistency::insFs1;

/// @brief Call ``ResetPersistency()`` while KVS is already open
TEST_F(BtResetPersistency, S1_OpenKVS)
{
    // Open FS
    Result<SharedHandle<KeyValueStorage>> kvsRes = OpenKeyValueStorage(*insKvs1);
    ASSERT_RESULT_SUCCESS(kvsRes);

    // Call ResetPersistency
    EXPECT_RESULT_ERRORCODE_EQ(ResetPersistency(), PerErrc::kResourceBusy);

    EXPECT_TRUE(Filesystem::PathExists(locationKvs1));
    EXPECT_TRUE(Filesystem::PathExists(locationFs1));
}

/// @brief Call ``ResetPersistency()`` while FS is already open
TEST_F(BtResetPersistency, S2_OpenFS)
{
    // Open FS
    Result<SharedHandle<FileStorage>> fsRes = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fsRes);

    // Call ResetPersistency
    EXPECT_RESULT_ERRORCODE_EQ(ResetPersistency(), PerErrc::kResourceBusy);

    EXPECT_TRUE(Filesystem::PathExists(locationKvs1));
    EXPECT_TRUE(Filesystem::PathExists(locationFs1));
}

/// @brief Call ``ResetPersistency`` with existing data
TEST_F(BtResetPersistency, S3_ExistingData)
{
    EXPECT_TRUE(Filesystem::PathExists(locationKvs1));
    EXPECT_TRUE(Filesystem::PathExists(locationFs1UserData + "File2"));
    EXPECT_TRUE(Filesystem::PathExists(locationFs1UserData + "File3"));

    // Call ResetPersistency
    ASSERT_RESULT_SUCCESS(ResetPersistency());
    EXPECT_FALSE(Filesystem::PathExists(locationKvs1));
    EXPECT_FALSE(Filesystem::PathExists(locationFs1));
}

/// @brief Call ``ResetPersistency`` with no existing data
TEST_F(BtResetPersistency, S4_NoData)
{
    // Check that the storages exist
    ASSERT_TRUE(Filesystem::PathExists(locationKvs1));
    ASSERT_TRUE(Filesystem::PathExists(locationFs1));

    // Delete application data
    Filesystem::DeleteFolder(applicationContent);
    ASSERT_FALSE(Filesystem::PathExists(locationKvs1));
    ASSERT_FALSE(Filesystem::PathExists(locationFs1));

    // Call ResetPersistency
    ASSERT_RESULT_SUCCESS(ResetPersistency());
    EXPECT_FALSE(Filesystem::PathExists(locationKvs1));
    EXPECT_FALSE(Filesystem::PathExists(locationFs1));
}

/// @brief Call ``ResetPersistency`` with existing data, open FS after reset
TEST_F(BtResetPersistency, S5_ExistingDataOpenFs)
{
    // Call ResetPersistency
    ASSERT_RESULT_SUCCESS(ResetPersistency());
    EXPECT_FALSE(Filesystem::PathExists(locationFs1));

    // Open FS
    EXPECT_RESULT_SUCCESS(OpenFileStorage(*insFs1));
    EXPECT_TRUE(Filesystem::PathExists(locationFs1UserData + "File2"));
    EXPECT_TRUE(Filesystem::PathExists(locationFs1UserData + "File3"));
}

/// @brief Call ``ResetPersistency`` with existing data, open KVS after reset
TEST_F(BtResetPersistency, S6_ExistingDataOpenKvs)
{
    // Call ResetPersistency
    ASSERT_RESULT_SUCCESS(ResetPersistency());
    EXPECT_FALSE(Filesystem::PathExists(locationKvs1));

    // Open KVS
    EXPECT_RESULT_SUCCESS(OpenKeyValueStorage(*insKvs1));
    EXPECT_TRUE(Filesystem::PathExists(locationKvs1UserData));
}

// Test execution
int
main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
