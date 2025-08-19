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
const std::string locationFs1 { "/opt/vrte/apps/BtReadBinary/var/fs1/user_data/" };
const std::string initLocation { "/opt/vrte/apps/BtReadBinary/per/initFiles/" };

class BtReadBinary : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtReadBinary");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtReadBinary");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtReadBinary");

        // Create init files
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::CreateFile(initLocation + "init1");
        Filesystem::WriteToFile(initLocation + "init2", "First line\nSecond line");
        Filesystem::WriteToFile(initLocation + "init3", "Test content for reading");
        Filesystem::WriteToFile(initLocation + "init4", "Validation failed test content");
        Filesystem::WriteToFile(initLocation + "init5", "content");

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

        TestUtils::deleteExistingBtData("BtReadBinary");
    }

    static SharedHandle<FileStorage> fs1;
};

SharedHandle<FileStorage> BtReadBinary::fs1;

/// @brief ReadBinary() is called on an empty file
TEST_F(BtReadBinary, S1_CallOnEmptyFile)
{
    // Open File1 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File1");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call ReadBinary
    EXPECT_RESULT_ERRORCODE_EQ(fileReadAccessor->ReadBinary(), PerErrc::kIsEof);
}

/// @brief ReadBinary() is called on a file with multiple lines of text
TEST_F(BtReadBinary, S2_CallOnFileWithMultipleLinesOfText)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call ReadBinary
    Result<Vector<Byte>> readBinaryResult = fileReadAccessor->ReadBinary();
    ASSERT_RESULT_SUCCESS(readBinaryResult);
    ASSERT_BYTE_VECTOR_AND_STRING_EQ(readBinaryResult.Value(), "First line\nSecond line");
}

/// @brief ReadBinary() is called on a valid text file, starting from position 0
TEST_F(BtReadBinary, S3_CallOnValidTextFileFromBeginning)
{
    // Open File3 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File3");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call ReadBinary
    Result<Vector<Byte>> readBinaryResult = fileReadAccessor->ReadBinary();
    ASSERT_RESULT_SUCCESS(readBinaryResult);
    ASSERT_BYTE_VECTOR_AND_STRING_EQ(readBinaryResult.Value(), "Test content for reading");
}

/// @brief ReadBinary() is called on a valid text file, not starting from position 0
TEST_F(BtReadBinary, S4_CallOnValidTextFileNotFromBeginning)
{
    // Open File3 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File3");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Move the position
    ASSERT_RESULT_SUCCESS(fileReadAccessor->SetPosition(5));

    // Call ReadBinary
    Result<Vector<Byte>> readBinaryResult = fileReadAccessor->ReadBinary();
    ASSERT_RESULT_SUCCESS(readBinaryResult);
    ASSERT_BYTE_VECTOR_AND_STRING_EQ(readBinaryResult.Value(), "content for reading");
}

/// @brief ReadBinary() is called when position is EOF
TEST_F(BtReadBinary, S5_CallWhenPositionIsEof)
{
    // Open File3 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File3");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Move the position to EOF
    ASSERT_RESULT_SUCCESS(fileReadAccessor->ReadBinary(24));

    // Call ReadBinary
    EXPECT_RESULT_ERRORCODE_EQ(fileReadAccessor->ReadBinary(), PerErrc::kIsEof);
}

/// @brief ReadBinary() is called on a file where there is a CRC mismatch
TEST_F(BtReadBinary, S6_CallOnFileWithIncorrectCRC)
{
    // Open File4 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File4");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Corrupt File4 by writing into it with non-ara::per functionality
    Filesystem::CorruptFile(locationFs1 + "File4/master");

    // Call ReadBinary
    EXPECT_RESULT_ERRORCODE_EQ(fileReadAccessor->ReadBinary(), PerErrc::kValidationFailed);
}

/// @brief ReadBinary(n) is called on an empty file
TEST_F(BtReadBinary, S7_NumberedCallOnEmptyFile)
{
    // Open File1 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File1");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call ReadBinary(n)
    EXPECT_RESULT_ERRORCODE_EQ(fileReadAccessor->ReadBinary(5), PerErrc::kIsEof);
}

/// @brief ReadBinary(n) is called on a file with multiple lines of text
TEST_F(BtReadBinary, S8_NumberedCallOnFileWithMultipleLinesOfText)
{
    // Open File2 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File2");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call ReadBinary(n)
    Result<Vector<Byte>> readBinaryResult = fileReadAccessor->ReadBinary(17);
    ASSERT_RESULT_SUCCESS(readBinaryResult);
    ASSERT_BYTE_VECTOR_AND_STRING_EQ(readBinaryResult.Value(), "First line\nSecond");
}

/// @brief ReadBinary(n) is called on a valid text file, starting from position 0, where n does not exceed the file size
TEST_F(BtReadBinary, S9_NumberedCallOnValidTextFileFromBeginningAndNotExceedingFileSize)
{
    // Open File3 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File3");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call ReadBinary(n)
    Result<Vector<Byte>> readBinaryResult = fileReadAccessor->ReadBinary(12);
    ASSERT_RESULT_SUCCESS(readBinaryResult);
    ASSERT_BYTE_VECTOR_AND_STRING_EQ(readBinaryResult.Value(), "Test content");
}

/// @brief ReadBinary(n) is called on a valid text file, not starting from position 0, where n does not exceed the file
/// size
TEST_F(BtReadBinary, S10_NumberedCallOnValidTextFileNotFromBeginningAndNotExceedingFileSize)
{
    // Open File3 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File3");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Move the position
    fileReadAccessor->SetPosition(5);

    // Call ReadBinary(n)
    Result<Vector<Byte>> readBinaryResult = fileReadAccessor->ReadBinary(7);
    ASSERT_RESULT_SUCCESS(readBinaryResult);
    ASSERT_BYTE_VECTOR_AND_STRING_EQ(readBinaryResult.Value(), "content");
}

/// @brief ReadBinary(n) is called on a valid text file, where n exceeds the file size
TEST_F(BtReadBinary, S11_NumberedCallOnValidTextFileExceedingFileSize)
{
    // Open File3 for read only
    Result<UniqueHandle<ReadAccessor>> fileReadAccessorRes = fs1->OpenFileReadOnly("File3");
    ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
    UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

    // Call ReadBinary(n)
    Result<Vector<Byte>> readBinaryResult = fileReadAccessor->ReadBinary(25);
    ASSERT_RESULT_SUCCESS(readBinaryResult);
    ASSERT_BYTE_VECTOR_AND_STRING_EQ(readBinaryResult.Value(), "Test content for reading");

    // Check that current position is EOF
    EXPECT_EQ(fileReadAccessor->IsEof(), true);
}

/// @brief Check position after writing to a file with existing content and reading it from the beginning
TEST_F(BtReadBinary, S12_CheckPositionAfterWritingToFileWithContentAndReadingFromBeginning)
{
    // Open File5
    Result<UniqueHandle<ReadWriteAccessor>> fileAccessorRes = fs1->OpenFileReadWrite("File5");
    ASSERT_RESULT_SUCCESS(fileAccessorRes);
    UniqueHandle<ReadWriteAccessor> fileAccessor = std::move(fileAccessorRes).Value();

    // Call WriteBinary to write something to the file
    constexpr auto contentSize = 10;
    ara::core::Byte content[contentSize];
    std::memset(content, 0x4, contentSize);
    ASSERT_RESULT_SUCCESS(fileAccessor->WriteBinary(Span<Byte>(content, sizeof(content))));

    // Call MovePosition to return the cursor to the beginning of the file
    ASSERT_RESULT_SUCCESS(fileAccessor->MovePosition(Origin::kBeginning, 0));

    // Call ReadBinary to read the full contents of the file
    ASSERT_RESULT_SUCCESS(fileAccessor->ReadBinary());

    // Check that the position returned by GetPosition() is equal to the length of the written bytes
    EXPECT_EQ(fileAccessor->GetPosition(), contentSize);
}

/// @brief Check position after writing to an empty file and reading it from the beginning
TEST_F(BtReadBinary, S13_CheckPositionAfterWritingToEmptyFileAndReadingFromBeginning)
{
    // Open a new file that has no content
    Result<UniqueHandle<ReadWriteAccessor>> fileAccessorRes = fs1->OpenFileReadWrite("Newfile");
    ASSERT_RESULT_SUCCESS(fileAccessorRes);
    UniqueHandle<ReadWriteAccessor> fileAccessor = std::move(fileAccessorRes).Value();

    // Call WriteBinary to write something to the file
    constexpr auto contentSize = 10;
    ara::core::Byte content[contentSize];
    std::memset(content, 0x4, contentSize);
    ASSERT_RESULT_SUCCESS(fileAccessor->WriteBinary(Span<Byte>(content, sizeof(content))));

    // Call MovePosition to return the cursor to the beginning of the file
    ASSERT_RESULT_SUCCESS(fileAccessor->MovePosition(Origin::kBeginning, 0));

    // Call ReadBinary to read the full contents of the file
    ASSERT_RESULT_SUCCESS(fileAccessor->ReadBinary());

    // Check that the position returned by GetPosition() is equal to the length of the written bytes
    EXPECT_EQ(fileAccessor->GetPosition(), contentSize);
}

/// @brief WriteBinary() is called on empty file, then the file is read with ReadBinary() from the beginning,
/// then GetPosition is called
TEST_F(BtReadBinary, S14_WriteToEmptyFileReadFromBeginningGetPosition)
{
    const std::string strToWrite = "newcontent";
    Byte buffer[strToWrite.length()];
    memcpy(&buffer[0], strToWrite.c_str(), strToWrite.length());

    // Open File6 for read and write
    Result<UniqueHandle<ReadWriteAccessor>> readWriteAccessorRes = fs1->OpenFileReadWrite("File6");
    ASSERT_RESULT_SUCCESS(readWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(readWriteAccessorRes).Value();

    // Call WriteBinary()
    EXPECT_RESULT_SUCCESS(readWriteAccessor->WriteBinary(Span<Byte>(buffer, sizeof(buffer))));

    // Call SyncToFile()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->SyncToFile());

    // Read File11 and check the value is the same as what was written
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1 + "File6/master", strToWrite);

    // Move the cursor position to the beginning
    ASSERT_RESULT_SUCCESS(readWriteAccessor->MovePosition(Origin::kBeginning, 0));

    // Call GetPosition()
    EXPECT_EQ(readWriteAccessor->GetPosition(), 0);

    // Call ReadBinary() to move the cursor to the end
    ASSERT_RESULT_SUCCESS(readWriteAccessor->ReadBinary());

    // Call GetPosition()
    EXPECT_EQ(readWriteAccessor->GetPosition(), 10);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
