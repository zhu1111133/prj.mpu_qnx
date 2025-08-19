/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <iostream>

using namespace ara::per;
using namespace ara::core;
using testing::IsEmpty;
using testing::UnorderedElementsAre;

// Path to the location of the FileStorage on the storage
const std::string initLocation { "/opt/vrte/apps/BtGetAllFileNames/per/initFiles/" };

class BtGetAllFileNames : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtGetAllFileNames");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtGetAllFileNames");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtGetAllFileNames");

        // Create init files
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::CreateFile(initLocation + "init");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());
    }

    static void
    TearDownTestSuite() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());

        TestUtils::deleteExistingBtData("BtGetAllFileNames");
    }
};

/// @brief GetAllFileNames() called on an empty FileStorage
TEST_F(BtGetAllFileNames, S1_CallOnEmptyFs)
{
    // Create instance specifier
    Result<InstanceSpecifier> insFsRes = InstanceSpecifier::Create("FileStorage1");
    ASSERT_RESULT_SUCCESS(insFsRes);

    // Open FileStorage1 (Install manifest)
    Result<SharedHandle<FileStorage>> fsResult = OpenFileStorage(insFsRes.Value());
    ASSERT_RESULT_SUCCESS(fsResult);
    SharedHandle<FileStorage> fs = fsResult.Value();

    // Call GetAllFileNames
    Result<Vector<String>> res = fs->GetAllFileNames();
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_THAT(res.Value(), IsEmpty());
}

/// @brief GetAllFileNames() called on a FileStorage with one file
TEST_F(BtGetAllFileNames, S2_CallOnFsWithOneFile)
{
    // Create instance specifier
    Result<InstanceSpecifier> insFsRes = InstanceSpecifier::Create("FileStorage2");
    ASSERT_RESULT_SUCCESS(insFsRes);

    // Open FileStorage2 (Install manifest)
    Result<SharedHandle<FileStorage>> fsResult = OpenFileStorage(insFsRes.Value());
    ASSERT_RESULT_SUCCESS(fsResult);
    SharedHandle<FileStorage> fs = fsResult.Value();

    // Call GetAllFileNames
    Result<Vector<String>> res = fs->GetAllFileNames();
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_THAT(res.Value(), UnorderedElementsAre("File1"));
}

/// @brief GetAllFileNames() called on a FileStorage with multiple files
TEST_F(BtGetAllFileNames, S3_CallOnFsWithMultipleFiles)
{
    // Create instance specifier
    Result<InstanceSpecifier> insFsRes = InstanceSpecifier::Create("FileStorage3");
    ASSERT_RESULT_SUCCESS(insFsRes);

    // Open FileStorage3 (Install manifest)
    Result<SharedHandle<FileStorage>> fsResult = OpenFileStorage(insFsRes.Value());
    ASSERT_RESULT_SUCCESS(fsResult);
    SharedHandle<FileStorage> fs = fsResult.Value();

    // Call GetAllFileNames
    Result<Vector<String>> res = fs->GetAllFileNames();
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_THAT(res.Value(), UnorderedElementsAre("File1", "File2", "File3"));
}

/// @brief GetAllFileNames() called on a FileStorage with multiple files, after deleting some of them
TEST_F(BtGetAllFileNames, S4_CallOnFsWithMultipleFilesAfterDeletingSome)
{
    // Create instance specifier
    Result<InstanceSpecifier> insFsRes = InstanceSpecifier::Create("FileStorage4");
    ASSERT_RESULT_SUCCESS(insFsRes);

    // Open FileStorage4 (Install manifest)
    Result<SharedHandle<FileStorage>> fsResult = OpenFileStorage(insFsRes.Value());
    ASSERT_RESULT_SUCCESS(fsResult);
    SharedHandle<FileStorage> fs = fsResult.Value();

    // Delete files File2 and File4
    ASSERT_RESULT_SUCCESS(fs->DeleteFile("File2"));
    ASSERT_RESULT_SUCCESS(fs->DeleteFile("File4"));

    // Call GetAllFileNames
    Result<Vector<String>> res = fs->GetAllFileNames();
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_THAT(res.Value(), UnorderedElementsAre("File1", "File3"));
}

/// @brief GetAllFileNames() called on a FileStorage with multiple files, after creating more post-installation
TEST_F(BtGetAllFileNames, S5_CallOnFsWithMultipleFilesAfterCreatingMore)
{
    // Create instance specifier
    Result<InstanceSpecifier> insFsRes = InstanceSpecifier::Create("FileStorage5");
    ASSERT_RESULT_SUCCESS(insFsRes);

    // Open FileStorage5 (Install manifest)
    Result<SharedHandle<FileStorage>> fsResult = OpenFileStorage(insFsRes.Value());
    ASSERT_RESULT_SUCCESS(fsResult);
    SharedHandle<FileStorage> fs = fsResult.Value();

    // Create files File3 and File4
    ASSERT_RESULT_SUCCESS(fs->OpenFileWriteOnly("File3"));
    ASSERT_RESULT_SUCCESS(fs->OpenFileWriteOnly("File4"));

    // Call GetAllFileNames
    Result<Vector<String>> res = fs->GetAllFileNames();
    ASSERT_RESULT_SUCCESS(res);
    EXPECT_THAT(res.Value(), UnorderedElementsAre("File1", "File2", "File3", "File4"));
}

/// @brief GetAllFileNames() called on a FileStorage after replacing the storage directory with a regular file
TEST_F(BtGetAllFileNames, S6_CallOnFsAfterDeleting)
{
    // Create instance specifier
    Result<InstanceSpecifier> insFsRes = InstanceSpecifier::Create("FileStorage6");
    ASSERT_RESULT_SUCCESS(insFsRes);

    // Open FileStorage6 (Install manifest)
    Result<SharedHandle<FileStorage>> fsResult = OpenFileStorage(insFsRes.Value());
    ASSERT_RESULT_SUCCESS(fsResult);
    SharedHandle<FileStorage> fs = fsResult.Value();

    // Delete the storage directory and replace it with a regular file
    Filesystem::DeleteFolder("/opt/vrte/apps/BtGetAllFileNames/var/fs6");
    Filesystem::CreateFile("/opt/vrte/apps/BtGetAllFileNames/var/fs6");

    // Call GetAllFileNames
    EXPECT_RESULT_ERRORCODE_EQ(fs->GetAllFileNames(), PerErrc::kPhysicalStorageFailure);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
