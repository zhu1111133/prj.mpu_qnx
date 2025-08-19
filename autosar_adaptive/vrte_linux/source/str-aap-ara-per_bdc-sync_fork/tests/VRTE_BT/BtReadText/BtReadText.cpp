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
const std::string locationFs1 { "/opt/vrte/apps/BtReadText/var/fs1/user_data/" };
const std::string initLocation { "/opt/vrte/apps/BtReadText/per/initFiles/" };

const std::string stringWithNull { "null\0character", 14 };  // total length of string with the null character is 14

class BtReadText : public ::testing::Test
{
protected:
    static void
    SetUpTestCase() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtReadText");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtReadText");

        // Create init files
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::CreateFile(initLocation + "init1");
        Filesystem::WriteToFile(initLocation + "init2", "First line\nSecond line");
        Filesystem::WriteToFile(initLocation + "init3", "Test content for reading");
        Filesystem::WriteToFile(initLocation + "init4", "Validation failed test content");
        Filesystem::WriteToFile(initLocation + "init5", "init content");
        Filesystem::WriteToFile(initLocation + "init6", stringWithNull);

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
    TearDownTestCase() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());

        TestUtils::deleteExistingBtData("BtReadText");
    }

    static SharedHandle<FileStorage> fs1;
};

SharedHandle<FileStorage> BtReadText::fs1;

/// @brief ReadText() is called on an empty file
TEST_F(BtReadText, S1_CallOnEmptyFile)
{
    // Open File1 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File1");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call ReadText
    EXPECT_RESULT_ERRORCODE_EQ(fileReadAccessor->ReadText(), PerErrc::kIsEof);
}

/// @brief ReadText() is called on a file with multiple lines of text
TEST_F(BtReadText, S2_CallOnFileWithMultipleLinesOfText)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call ReadText
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->ReadText(), String("First line\nSecond line"));
}

/// @brief ReadText() is called on a valid text file, starting from position 0
TEST_F(BtReadText, S3_CallOnValidTextFileFromBeginning)
{
    // Open File3 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File3");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call ReadText
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->ReadText(), String("Test content for reading"));
}

/// @brief ReadText() is called on a valid text file, not starting from position 0
TEST_F(BtReadText, S4_CallOnValidTextFileNotFromBeginning)
{
    // Open File3 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File3");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Move the position
    ASSERT_RESULT_SUCCESS(fileReadAccessor->SetPosition(5));

    // Call ReadText
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->ReadText(), String("content for reading"));
}

/// @brief ReadText() is called when position is EOF
TEST_F(BtReadText, S5_CallWhenPositionIsEof)
{
    // Open File3 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File3");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Move the position to EOF
    ASSERT_RESULT_SUCCESS(fileReadAccessor->ReadText(24));

    // Call ReadText
    EXPECT_RESULT_ERRORCODE_EQ(fileReadAccessor->ReadText(), PerErrc::kIsEof);
}

/// @brief ReadText() is called on a file where there is a CRC mismatch
TEST_F(BtReadText, S6_CallOnFileWithIncorrectCRC)
{
    // Open File4 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File4");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Corrupt File4 by writing into it with non-ara::per functionality
    Filesystem::CorruptFile(locationFs1 + "File4/master");

    // Call ReadText
    EXPECT_RESULT_ERRORCODE_EQ(fileReadAccessor->ReadText(), PerErrc::kValidationFailed);
}

/// @brief ReadText() is called after WriteText() call
TEST_F(BtReadText, S7_CallAfterWriteText)
{
    constexpr auto fileName = "File5";

    // reset file to initial content
    ASSERT_RESULT_SUCCESS(fs1->ResetFile(fileName));

    // at end of scope, file is closed
    {
        // open file for reading (get read accessor)
        auto raRes = fs1->OpenFileReadOnly(fileName);
        ASSERT_RESULT_SUCCESS(raRes);
        auto ra = std::move(raRes).Value();

        // check contents matches expected initial contents ("init content")
        auto contentRes = ra->ReadText();
        ASSERT_RESULT_VALUE_EQ(contentRes, "init content");
    }

    // open file for reading and writing  (get read-write accessor)
    auto rwaRes = fs1->OpenFileReadWrite(fileName);
    ASSERT_RESULT_SUCCESS(rwaRes);
    auto rwa = std::move(rwaRes).Value();

    // write data to file from the start of file
    // overwrite "init content" with "some text" -> "some textent", with position at "ent"
    ASSERT_RESULT_SUCCESS(rwa->WriteText("some text"));
    ASSERT_RESULT_SUCCESS(rwa->SyncToFile());

    // we should NOT be at end of file, since "some text" is shorter than "init content"
    EXPECT_FALSE(rwa->IsEof());
    // "ent" is tail part of "init content", not affected by the overwriting
    EXPECT_RESULT_VALUE_EQ(rwa->ReadText(), "ent");
}

/// @brief ReadText(n) is called on an empty file
TEST_F(BtReadText, S8_NumberedCallOnEmptyFile)
{
    // Open File1 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File1");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call ReadText(n)
    EXPECT_RESULT_ERRORCODE_EQ(fileReadAccessor->ReadText(5), PerErrc::kIsEof);
}

/// @brief ReadText(n) is called on a file with multiple lines of text
TEST_F(BtReadText, S9_NumberedCallOnFileWithMultipleLinesOfText)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call ReadText(n)
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->ReadText(17), String("First line\nSecond"));
}

/// @brief ReadText(n) is called on a valid text file, starting from position 0, where n does not exceed the file size
TEST_F(BtReadText, S10_NumberedCallOnValidTextFileFromBeginningAndNotExceedingFileSize)
{
    // Open File3 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File3");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call ReadText(n)
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->ReadText(12), String("Test content"));
}

/// @brief ReadText(n) is called on a valid text file, not starting from position 0, where n does not exceed the file
/// size
TEST_F(BtReadText, S11_NumberedCallOnValidTextFileNotFromBeginningAndNotExceedingFileSize)
{
    // Open File3 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File3");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Move the position
    fileReadAccessor->SetPosition(5);

    // Call ReadText(n)
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->ReadText(7), String("content"));
}

/// @brief ReadText(n) is called on a valid text file, where n exceeds the file size
TEST_F(BtReadText, S12_NumberedCallOnValidTextFileExceedingFileSize)
{
    // Open File3 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File3");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call ReadText(n)
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->ReadText(25), String("Test content for reading"));

    // Check that current position is EOF
    EXPECT_EQ(fileReadAccessor->IsEof(), true);
}

/// @brief ReadText(n) is called after WriteText() call
TEST_F(BtReadText, S13_NumberedCallAfterWriteText)
{
    constexpr auto fileName = "File5";

    // reset file to initial content
    ASSERT_RESULT_SUCCESS(fs1->ResetFile(fileName));

    // at end of scope, file is closed
    {
        // open file for reading (get read accessor)
        auto raRes = fs1->OpenFileReadOnly(fileName);
        ASSERT_RESULT_SUCCESS(raRes);
        auto ra = std::move(raRes).Value();

        // check contents matches expected initial contents ("init content")
        auto contentRes = ra->ReadText();
        ASSERT_RESULT_VALUE_EQ(contentRes, "init content");
    }

    // open file for reading and writing  (get read-write accessor)
    auto rwaRes = fs1->OpenFileReadWrite(fileName);
    ASSERT_RESULT_SUCCESS(rwaRes);
    auto rwa = std::move(rwaRes).Value();

    // write data to file from the start of file
    // overwrite "init content" with "some text" -> "some textent", with position at "ent"
    ASSERT_RESULT_SUCCESS(rwa->WriteText("some text"));
    ASSERT_RESULT_SUCCESS(rwa->SyncToFile());

    // we should NOT be at end of file, since "some text" is shorter than "init content"
    EXPECT_FALSE(rwa->IsEof());
    // "ent" is tail part of "init content", not affected by the overwriting
    EXPECT_RESULT_VALUE_EQ(rwa->ReadText(ULLONG_MAX), "ent");
}

/// @brief ReadText() is called on a valid text file that contains a null character
TEST_F(BtReadText, S14_CallOnFileWithNullCharacter)
{
    // Open File3 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File6");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call ReadText
    EXPECT_RESULT_VALUE_EQ(fileReadAccessor->ReadText(), stringWithNull);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
