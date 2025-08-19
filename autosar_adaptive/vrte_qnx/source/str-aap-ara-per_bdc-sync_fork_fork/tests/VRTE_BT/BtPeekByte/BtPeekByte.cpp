/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"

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
const std::string locationFs1 { "/opt/vrte/apps/BtPeekByte/var/fs1/user_data/" };
const std::string initLocation { "/opt/vrte/apps/BtPeekByte/per/initFiles/" };

class BtPeekByte : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtPeekByte");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtPeekByte");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtPeekByte");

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

        TestUtils::deleteExistingBtData("BtPeekByte");
    }

    static SharedHandle<FileStorage> fs1;
};

SharedHandle<FileStorage> BtPeekByte::fs1;

/// @brief PeekByte() called on an empty file
TEST_F(BtPeekByte, S1_CallOnEmptyFile)
{
    // Open File1 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File1");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call PeekByte
    EXPECT_RESULT_ERRORCODE_EQ(fileReadAccessor->PeekByte(), PerErrc::kIsEof);
}

/// @brief PeekByte() called called at position 0
TEST_F(BtPeekByte, S2_CallAtPositionZero)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call PeekByte
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->PeekByte(), Byte('0'));
}

/// @brief PeekByte() called at end of file position
TEST_F(BtPeekByte, S3_CallAtEndOfFile)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Move position to EOF
    ASSERT_RESULT_SUCCESS(fileReadAccessor->ReadText(10));

    // Call PeekByte
    EXPECT_RESULT_ERRORCODE_EQ(fileReadAccessor->PeekByte(), PerErrc::kIsEof);
}

/// @brief PeekByte() called on a file with a single character content
TEST_F(BtPeekByte, S4_CallOnSingleCharacterFile)
{
    // Open File3 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File3");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call PeekByte
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->PeekByte(), Byte('x'));
}

/// @brief PeekByte() called after moving position with SetPosition()
TEST_F(BtPeekByte, S5_CallAfterSetPosition)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Move position with SetPosition
    ASSERT_RESULT_SUCCESS(fileReadAccessor->SetPosition(5));

    // Call PeekByte
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->PeekByte(), Byte('5'));
}

/// @brief PeekByte() called after moving position with MovePosition()
TEST_F(BtPeekByte, S6_CallAfterMovePosition)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Move position with MovePosition
    ASSERT_RESULT_SUCCESS(fileReadAccessor->MovePosition(Origin::kBeginning, 2));

    // Call PeekByte
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->PeekByte(), Byte('2'));
}

/// @brief PeekByte() is called on a file where there is a CRC mismatch
TEST_F(BtPeekByte, S7_CallOnFileWithIncorrectCRC)
{
    // Open File4 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File4");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Corrupt File4 by writing into it with non-ara::per functionality
    Filesystem::CorruptFile(locationFs1 + "File4/master");

    // Call PeekByte
    EXPECT_RESULT_ERRORCODE_EQ(fileReadAccessor->PeekByte(), PerErrc::kValidationFailed);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
