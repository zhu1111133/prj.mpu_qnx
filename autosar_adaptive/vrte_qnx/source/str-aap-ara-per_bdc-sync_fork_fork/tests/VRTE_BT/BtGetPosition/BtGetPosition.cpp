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
const std::string initLocation { "/opt/vrte/apps/BtGetPosition/per/initFiles/" };

class BtGetPosition : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtGetPosition");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtGetPosition");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtGetPosition");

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

        TestUtils::deleteExistingBtData("BtGetPosition");
    }

    static SharedHandle<FileStorage> fs1;
};

SharedHandle<FileStorage> BtGetPosition::fs1;

/// @brief GetPosition() called on an empty file
TEST_F(BtGetPosition, S1_CallOnEmptyFile)
{
    // Open File1 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File1");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);

    // Call GetPosition
    EXPECT_EQ(fileReadAccessorRes.Value()->GetPosition(), 0);
}

/// @brief GetPosition() called on file opened at position 0
TEST_F(BtGetPosition, S2_CallAtBeginningOfFile)
{
    // Open File2 for read only at the beginning of the file
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2", OpenMode::kAtTheBeginning);
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);

    // Call GetPosition
    EXPECT_EQ(fileReadAccessorRes.Value()->GetPosition(), 0);
}

/// @brief GetPosition() called at end of file position
TEST_F(BtGetPosition, S3_CallAtEndOfFile)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Move position to EOF
    ASSERT_RESULT_SUCCESS(fileReadAccessor->ReadText(10));

    // Call GetPosition
    EXPECT_EQ(fileReadAccessor->GetPosition(), 10);
}

/// @brief GetPosition() called after moving position with SetPosition()
TEST_F(BtGetPosition, S4_CallAfterMovingWithSetPosition)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Move position with SetPosition()
    ASSERT_RESULT_SUCCESS(fileReadAccessor->SetPosition(5));

    // Call GetPosition
    EXPECT_EQ(fileReadAccessor->GetPosition(), 5);
}

/// @brief GetPosition() called after moving position with MovePosition()
TEST_F(BtGetPosition, S5_CallAfterMovingWithMovePosition)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Move position with MovePosition()
    ASSERT_RESULT_SUCCESS(fileReadAccessor->MovePosition(Origin::kBeginning, 2));

    // Call GetPosition
    EXPECT_EQ(fileReadAccessor->GetPosition(), 2);
}

/// @brief GetPosition() called after moving position to the beginning with MovePosition()
TEST_F(BtGetPosition, S6_CallAfterMovingToBeginning)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call MovePosition to move the cursor to the beginning
    ASSERT_RESULT_SUCCESS(fileReadAccessor->MovePosition(Origin::kBeginning, 0));

    // Call GetPosition
    EXPECT_EQ(fileReadAccessor->GetPosition(), 0);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
