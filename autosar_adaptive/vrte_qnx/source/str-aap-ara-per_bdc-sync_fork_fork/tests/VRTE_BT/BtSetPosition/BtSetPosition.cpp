/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"
#include <ara/per/key_value_storage.h>

#include "ara/core/initialization.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

#include <iostream>

using namespace std;
using namespace ara::per;
using namespace ara::core;

// Path to the location of the FileStorage on the storage
const std::string initLocation { "/opt/vrte/apps/BtSetPosition/per/initFiles/" };

class BtSetPosition : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtSetPosition");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtSetPosition");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtSetPosition");

        // Create test files
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::CreateFile(initLocation + "init1");
        Filesystem::WriteToFile(initLocation + "init2", "0123456789");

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

        TestUtils::deleteExistingBtData("BtSetPosition");
    }

    static SharedHandle<FileStorage> fs1;
};

SharedHandle<FileStorage> BtSetPosition::fs1;

/// @brief SetPosition() called on an empty file
TEST_F(BtSetPosition, S1_CallOnEmptyFile)
{
    // Open File1 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File1");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call SetPosition(n)
    EXPECT_RESULT_ERRORCODE_EQ(fileReadAccessor->SetPosition(1), PerErrc::kInvalidPosition);
}

/// @brief SetPosition() called with n set to the current position
TEST_F(BtSetPosition, S2_CallWithCurrentPosition)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call SetPosition(n) at the current position
    EXPECT_RESULT_SUCCESS(fileReadAccessor->SetPosition(0));
}

/// @brief SetPosition() called with n equal to the file size
TEST_F(BtSetPosition, S3_CallWithPositionEqualToFileSize)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call SetPosition(n)
    EXPECT_RESULT_SUCCESS(fileReadAccessor->SetPosition(10));
}

/// @brief SetPosition() called with n exceeding the file size
TEST_F(BtSetPosition, S4_CallWithPositionExceedingFileSize)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call SetPosition(n)
    EXPECT_RESULT_ERRORCODE_EQ(fileReadAccessor->SetPosition(64), PerErrc::kInvalidPosition);

    // Check that position has not been modified
    EXPECT_EQ(fileReadAccessor->GetPosition(), 0);
}

/// @brief SetPosition() move position to the middle of the file and read contents
TEST_F(BtSetPosition, S5_MoveToTheMiddleThenRead)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call SetPosition(5) to move to the middle of the file
    ASSERT_RESULT_SUCCESS(fileReadAccessor->SetPosition(5));

    // Check if file contents can still be read
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->ReadText(), String("56789"));
}

/// @brief SetPosition() move position to the middle of the file, then move back to the beginning for reading
TEST_F(BtSetPosition, S6_MoveBackAndForthThenRead)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call SetPosition(5) to move to the middle of the file
    ASSERT_RESULT_SUCCESS(fileReadAccessor->SetPosition(5));

    // Call SetPosition(0) to move to the beginning of the file
    ASSERT_RESULT_SUCCESS(fileReadAccessor->SetPosition(0));

    // Check if file contents can still be read
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->ReadText(), String("0123456789"));
}

/// @brief SetPosition() called with an invalid position then with a valid position
TEST_F(BtSetPosition, S7_CallWithInvalidPositionThenValidPosition)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call SetPosition(64)
    EXPECT_RESULT_ERRORCODE_EQ(fileReadAccessor->SetPosition(64), PerErrc::kInvalidPosition);

    // Check that position has not been modified
    EXPECT_EQ(fileReadAccessor->GetPosition(), 0);

    // Call SetPosition(5) to move to the middle of the file
    ASSERT_RESULT_SUCCESS(fileReadAccessor->SetPosition(5));

    // Check that position has been modified
    EXPECT_EQ(fileReadAccessor->GetPosition(), 5);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
