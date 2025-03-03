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
const std::string locationFs1 { "/opt/vrte/apps/BtGetChar/var/fs1/user_data/" };
const std::string initLocation { "/opt/vrte/apps/BtGetChar/per/initFiles/" };

class BtGetChar : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtGetChar");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtGetChar");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtGetChar");

        // Create init files
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::CreateFile(initLocation + "init1");
        Filesystem::WriteToFile(initLocation + "init2", "0123456789");
        Filesystem::WriteToFile(initLocation + "init3", "x");
        Filesystem::WriteToFile(initLocation + "init4", "Uncorrupted data");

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

        TestUtils::deleteExistingBtData("BtGetChar");
    }

    static SharedHandle<FileStorage> fs1;
};

SharedHandle<FileStorage> BtGetChar::fs1;

/// @brief GetChar() called on an empty file
TEST_F(BtGetChar, S1_CallOnEmptyFile)
{
    // Open File1 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File1");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call GetChar
    EXPECT_RESULT_ERRORCODE_EQ(fileReadAccessor->GetChar(), PerErrc::kIsEof);

    // Check that the position has not advanced
    EXPECT_EQ(fileReadAccessor->GetPosition(), 0);
}

/// @brief GetChar() called called at position 0
TEST_F(BtGetChar, S2_CallAtPositionZero)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call GetChar
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->GetChar(), '0');

    // Check that the position has advanced
    EXPECT_EQ(fileReadAccessor->GetPosition(), 1);
}

/// @brief GetChar() called at end of file position
TEST_F(BtGetChar, S3_CallAtEndOfFile)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Move position to EOF
    ASSERT_RESULT_SUCCESS(fileReadAccessor->ReadText(10));

    // Call GetChar
    EXPECT_RESULT_ERRORCODE_EQ(fileReadAccessor->GetChar(), PerErrc::kIsEof);

    // Check that the position has not advanced
    EXPECT_EQ(fileReadAccessor->GetPosition(), 10);
}

/// @brief GetChar() called on a file with a single character content
TEST_F(BtGetChar, S4_CallOnSingleCharacterFile)
{
    // Open File3 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File3");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call GetChar
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->GetChar(), 'x');

    // Check that the position has advanced
    EXPECT_EQ(fileReadAccessor->GetPosition(), 1);
}

/// @brief GetChar() called after moving position with SetPosition()
TEST_F(BtGetChar, S5_CallAfterSetPosition)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Move position with SetPosition
    ASSERT_RESULT_SUCCESS(fileReadAccessor->SetPosition(5));

    // Call GetChar
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->GetChar(), '5');

    // Check that the position has advanced
    EXPECT_EQ(fileReadAccessor->GetPosition(), 6);
}

/// @brief GetChar() called after moving position with MovePosition()
TEST_F(BtGetChar, S6_CallAfterMovePosition)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Move position with MovePosition
    ASSERT_RESULT_SUCCESS(fileReadAccessor->MovePosition(Origin::kBeginning, 2));

    // Call GetChar
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->GetChar(), '2');

    // Check that the position has advanced
    EXPECT_EQ(fileReadAccessor->GetPosition(), 3);
}

/// @brief GetChar() is called on a file where there is a CRC mismatch
TEST_F(BtGetChar, S7_CallOnFileWithIncorrectCRC)
{
    // Open File4 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File4");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Corrupt File4 by writing into it with non-ara::per functionality
    Filesystem::CorruptFile(locationFs1 + "File4/master");

    // Call GetChar
    EXPECT_RESULT_ERRORCODE_EQ(fileReadAccessor->GetChar(), PerErrc::kValidationFailed);

    // Check that the position has not advanced
    EXPECT_EQ(fileReadAccessor->GetPosition(), 0);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
