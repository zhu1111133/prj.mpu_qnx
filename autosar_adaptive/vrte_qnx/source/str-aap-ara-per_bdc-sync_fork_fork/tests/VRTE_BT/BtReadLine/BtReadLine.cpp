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
const std::string locationFs1 { "/opt/vrte/apps/BtReadLine/var/fs1/user_data/" };
const std::string initLocation { "/opt/vrte/apps/BtReadLine/per/initFiles/" };

class BtReadLine : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtReadLine");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtReadLine");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtReadLine");

        // Create init files
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::CreateFile(initLocation + "init1");
        Filesystem::WriteToFile(initLocation + "init2", "First line\nSecond line");
        Filesystem::WriteToFile(initLocation + "init3", "Test content for reading");
        Filesystem::WriteToFile(initLocation + "init4", "Validation failed test content");
        Filesystem::WriteToFile(initLocation + "init5", "Before delimiter|after delimiter");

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

        TestUtils::deleteExistingBtData("BtReadLine");
    }

    static SharedHandle<FileStorage> fs1;
};

SharedHandle<FileStorage> BtReadLine::fs1;

/// @brief ReadLine() is called on an empty file
TEST_F(BtReadLine, S1_CallOnEmptyFile)
{
    // Open File1 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File1");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call ReadLine
    EXPECT_RESULT_ERRORCODE_EQ(fileReadAccessor->ReadLine(), PerErrc::kIsEof);
}

/// @brief ReadLine() is called on a file with multiple lines of text
TEST_F(BtReadLine, S2_CallOnFileWithMultipleLinesOfText)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call ReadLine
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->ReadLine(), String("First line"));

    // Check position
    EXPECT_EQ(fileReadAccessor->GetPosition(), 11);
}

/// @brief ReadLine() is called on a single-line text file
TEST_F(BtReadLine, S3_CallOnValidSingleLineTextFile)
{
    // Open File3 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File3");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call ReadLine
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->ReadLine(), String("Test content for reading"));
}

/// @brief ReadLine() is called when position is EOF
TEST_F(BtReadLine, S4_CallWhenPositionIsEof)
{
    // Open File3 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File3");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Move the position to EOF
    ASSERT_RESULT_SUCCESS(fileReadAccessor->SetPosition(23));
    ASSERT_RESULT_SUCCESS(fileReadAccessor->GetChar());

    // Call ReadLine
    EXPECT_RESULT_ERRORCODE_EQ(fileReadAccessor->ReadLine(), PerErrc::kIsEof);
}

/// @brief ReadLine() is called on a file where there is a CRC mismatch
TEST_F(BtReadLine, S5_CallOnFileWithIncorrectCRC)
{
    // Open File4 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File4");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Corrupt File4 by writing into it with non-ara::per functionality
    Filesystem::CorruptFile(locationFs1 + "File4/master");

    // Call ReadLine
    EXPECT_RESULT_ERRORCODE_EQ(fileReadAccessor->ReadLine(), PerErrc::kValidationFailed);
}

/// @brief ReadLine() is called with a custom delimiter
TEST_F(BtReadLine, S6_CallWithCustomDelimiter)
{
    // Open File5 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File5");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call ReadLine with custom delimiter '|'
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->ReadLine('|'), String("Before delimiter"));

    // Check position
    EXPECT_EQ(fileReadAccessor->GetPosition(), 17);

    // Call ReadLine with custom delimiter '|' again
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->ReadLine('|'), String("after delimiter"));
}

// @brief SyncToFile() is called after a ReadLine() call without the delimiter
// in the file to check implicit recovery is performed
TEST_F(BtReadLine, S7_SyncToFileAfterCallOnSingleTextFile)
{
    // Open File3 for read and write
    Result<UniqueHandle<ReadWriteAccessor>> fileReadAccessorRes = fs1->OpenFileReadWrite("File3");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadWriteAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call ReadLine
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->ReadLine(), String("Test content for reading"));

    // Check Sync to file is successful
    ASSERT_RESULT_SUCCESS(fileReadAccessor->SyncToFile());
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
