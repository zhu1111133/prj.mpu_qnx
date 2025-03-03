/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"
#include <ara/per/key_value_storage.h>

#include "ara/core/initialization.h"
#include "ara/core/result.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

#include <iostream>

using namespace ara::per;
using namespace ara::core;

// Path to the location of the FileStorage on the storage
const std::string locationFs1 { "/opt/vrte/apps/BtFileExists/var/fs1/user_data/" };
const std::string initLocation { "/opt/vrte/apps/BtFileExists/per/initFiles/" };

class BtFileExists : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtFileExists");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtFileExists");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtFileExists");

        // Create init files
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::CreateFile(initLocation + "init1");
        Filesystem::WriteToFile(initLocation + "init2", "0123456789");
        Filesystem::WriteToFile(initLocation + "init3", "Uncorrupted data");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifier
        Result<InstanceSpecifier> insFs1Res = InstanceSpecifier::Create("FileStorage1");
        ASSERT_RESULT_SUCCESS(insFs1Res);

        // Open FileStorage (Install manifest)
        Result<SharedHandle<FileStorage>> fs1Result = OpenFileStorage(insFs1Res.Value());
        ASSERT_RESULT_SUCCESS(fs1Result);
        fs1 = fs1Result.Value();
    }

    static void
    TearDownTestSuite() noexcept
    {
        // Clean up SharedHandle
        fs1 = SharedHandle<FileStorage>(nullptr);

        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());

        TestUtils::deleteExistingBtData("BtFileExists");
    }

    static SharedHandle<FileStorage> fs1;
};

SharedHandle<FileStorage> BtFileExists::fs1;

/// @brief FileExists() called on an empty file
TEST_F(BtFileExists, S1_CallOnEmptyFile)
{
    // Call FileExists on "File1"
    EXPECT_RESULT_VALUE_EQ(fs1->FileExists("File1"), true);
}

/// @brief FileExists() called on an non-empty file
TEST_F(BtFileExists, S2_CallOnNonEmptyFile)
{
    // Call FileExists on "File2"
    EXPECT_RESULT_VALUE_EQ(fs1->FileExists("File2"), true);
}

/// @brief FileExists() called on an non-empty file
TEST_F(BtFileExists, S3_CallOnNonExistentFile)
{
    // Call FileExists on non-existent file "FileX"
    EXPECT_RESULT_VALUE_EQ(fs1->FileExists("FileX"), false);
}

/// @brief FileExists() called on a file where there is a CRC mismatch
TEST_F(BtFileExists, S4_CallOnFileWithIncorrectCRC)
{
    // Corrupt File3 by writing into it with non-ara::per functionality
    Filesystem::CorruptFile(locationFs1 + "File3/master");

    // Call FileExists on file "File3" with missing CRC file - validation check is ignored
    EXPECT_RESULT_VALUE_EQ(fs1->FileExists("File3"), true);
}

/// @brief FileExists() called on a file of an incorrect structure
TEST_F(BtFileExists, S5_CallOnFileWithIncorrectStructure)
{
    // Delete the file directory and replace it with a regular file
    Filesystem::DeleteFolder(locationFs1 + "File4");
    Filesystem::CreateFile(locationFs1 + "File4");

    // Call FileExists on file "File3" with missing CRC file - validation check is ignored
    EXPECT_RESULT_ERRORCODE_EQ(fs1->FileExists("File4"), PerErrc::kPhysicalStorageFailure);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
