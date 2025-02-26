/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"
#include "ara/core/span.h"

#include "tests/common/RandomData.h"
#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

using namespace ara::per;
using namespace ara::core;

// Path to the location of the FileStorage on the storage
const std::string locationFs1UserData { "/opt/vrte/apps/BtWriteBinary/var/fs1/user_data/" };
const std::string initLocation { "/opt/vrte/apps/BtWriteBinary/per/initFiles/" };

class BtWriteBinary : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite() noexcept
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtWriteBinary");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtWriteBinary");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtWriteBinary");

        // Create init files
        Filesystem::CreateFolderRecursive(initLocation);
        Filesystem::CreateFile(initLocation + "init1");
        Filesystem::WriteToFile(initLocation + "init2", "0123456789");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifiers
        Result<InstanceSpecifier> insFs1Res = InstanceSpecifier::Create("FileStorage1");
        ASSERT_RESULT_SUCCESS(insFs1Res);

        // Open FileStorages (Install manifest)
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

        TestUtils::deleteExistingBtData("BtWriteBinary");
    }

    static SharedHandle<FileStorage> fs1;
};

SharedHandle<FileStorage> BtWriteBinary::fs1;

/// @brief WriteBinary() called on an empty file
TEST_F(BtWriteBinary, S1_CallOnEmptyFile)
{
    const std::string strToWrite = RandomData::GenerateRandomData(100);
    Byte buffer[strToWrite.length()];
    memcpy(&buffer[0], strToWrite.c_str(), strToWrite.length());

    {
        // Open File1 for read and write
        Result<UniqueHandle<ReadWriteAccessor>> readWriteAccessorRes = fs1->OpenFileReadWrite("File1");
        ASSERT_RESULT_SUCCESS(readWriteAccessorRes);
        UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(readWriteAccessorRes).Value();

        // Call WriteBinary()
        EXPECT_RESULT_SUCCESS(readWriteAccessor->WriteBinary(Span<Byte>(buffer, sizeof(buffer))));
    }  // Close the file

    // Read File1 and check the value is the same as what was written
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File1/master", strToWrite);
}

/// @brief WriteBinary() called on file with pre-existing content
TEST_F(BtWriteBinary, S2_CallOnFileWithPreExistingContent)
{
    const std::string strToWrite = RandomData::GenerateRandomData(300);
    Byte buffer[strToWrite.length()];
    memcpy(&buffer[0], strToWrite.c_str(), strToWrite.length());

    {
        // Open File2 for read and write
        Result<UniqueHandle<ReadWriteAccessor>> readWriteAccessorRes = fs1->OpenFileReadWrite("File2");
        ASSERT_RESULT_SUCCESS(readWriteAccessorRes);
        UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(readWriteAccessorRes).Value();

        // Call WriteBinary()
        EXPECT_RESULT_SUCCESS(readWriteAccessor->WriteBinary(Span<Byte>(buffer, sizeof(buffer))));
    }  // Close the file

    // Read File2 and check the value is the same as what was written
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File2/master", strToWrite);
}

/// @brief WriteBinary() called when there is no more storage space
TEST_F(BtWriteBinary, S3_CallWhenStorageSpaceExhausted)
{
    const std::string strToWrite = RandomData::GenerateRandomData(114688);
    Byte buffer[strToWrite.length()];
    memcpy(&buffer[0], strToWrite.c_str(), strToWrite.length());

    // Open File3 for read and write
    Result<UniqueHandle<ReadWriteAccessor>> readWriteAccessorRes = fs1->OpenFileReadWrite("File3");
    ASSERT_RESULT_SUCCESS(readWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(readWriteAccessorRes).Value();

    // Call WriteBinary() with too large input string
    EXPECT_RESULT_ERRORCODE_EQ(
        readWriteAccessor->WriteBinary(Span<Byte>(buffer, sizeof(buffer))), PerErrc::kOutOfStorageSpace);

    // This is needed as all files in this test suite use the safe file system.
    // If this test exhausts the storage space then none of the other tests can run.
    fs1->ResetFile("File3");
}

/// @brief WriteBinary() called, then SyncToFile() is called to flush the file content
TEST_F(BtWriteBinary, S4_CallThenCallSyncToFile)
{
    const std::string strToWrite = RandomData::GenerateRandomData(500);
    Byte buffer[strToWrite.length()];
    memcpy(&buffer[0], strToWrite.c_str(), strToWrite.length());

    // Open File2 for read and write
    Result<UniqueHandle<ReadWriteAccessor>> readWriteAccessorRes = fs1->OpenFileReadWrite("File2");
    ASSERT_RESULT_SUCCESS(readWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(readWriteAccessorRes).Value();

    // Call WriteBinary() on File2
    EXPECT_RESULT_SUCCESS(readWriteAccessor->WriteBinary(Span<Byte>(buffer, sizeof(buffer))));

    // Call SyncToFile()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->SyncToFile());

    // Read File2 and check the value is the same as what was written
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File2/master", strToWrite);
}

/// @brief WriteBinary() called on file opened with OpenMode::kAppend
TEST_F(BtWriteBinary, S5_WriteWithAppendMode)
{
    const std::string strToWrite = RandomData::GenerateRandomData(100);
    Byte buffer[strToWrite.length()];
    memcpy(&buffer[0], strToWrite.c_str(), strToWrite.length());

    // Open File4 for read and write with OpenMode::kAppend
    auto fileWriteAccessorRes = fs1->OpenFileReadWrite("File4", OpenMode::kAppend);
    ASSERT_RESULT_SUCCESS(fileWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(fileWriteAccessorRes).Value();

    // Call WriteBinary()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->WriteBinary(Span<Byte>(buffer, sizeof(buffer))));

    // Call SyncToFile()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->SyncToFile());

    // Check that the contents of the file are as expected
    const std::string expectedContent = "0123456789" + strToWrite;
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File4/master", expectedContent);
}

/// @brief WriteBinary() called on file opened with OpenMode::kAppend after moving position to the end
TEST_F(BtWriteBinary, S6_WriteWithAppendModeAfterMovingToEnd)
{
    const std::string strToWrite = RandomData::GenerateRandomData(100);
    Byte buffer[strToWrite.length()];
    memcpy(&buffer[0], strToWrite.c_str(), strToWrite.length());

    // Open File5 for read and write with OpenMode::kAppend
    auto fileWriteAccessorRes = fs1->OpenFileReadWrite("File5", OpenMode::kAppend);
    ASSERT_RESULT_SUCCESS(fileWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(fileWriteAccessorRes).Value();

    // Move the cursor position to the end
    ASSERT_RESULT_SUCCESS(readWriteAccessor->MovePosition(ara::per::Origin::kEnd, 0));

    // Call WriteBinary()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->WriteBinary(Span<Byte>(buffer, sizeof(buffer))));

    // Call SyncToFile()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->SyncToFile());

    // Check that the contents of the file are as expected
    const std::string expectedContent = "0123456789" + strToWrite;
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File5/master", expectedContent);
}

/// @brief WriteBinary() called on file opened with OpenMode::kAppend after reading and moving position to the end
TEST_F(BtWriteBinary, S7_WriteWithAppendAfterReadingAndMovingToEnd)
{
    const std::string strToWrite = RandomData::GenerateRandomData(100);
    Byte buffer[strToWrite.length()];
    memcpy(&buffer[0], strToWrite.c_str(), strToWrite.length());

    // Open File6 for read and write with OpenMode::kAppend
    auto fileWriteAccessorRes = fs1->OpenFileReadWrite("File6", OpenMode::kAppend);
    ASSERT_RESULT_SUCCESS(fileWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(fileWriteAccessorRes).Value();

    // Call ReadBinary() to move the cursor to the end
    ASSERT_RESULT_SUCCESS(readWriteAccessor->ReadBinary());

    // Move the cursor position to the end with MovePosition()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->MovePosition(ara::per::Origin::kEnd, 0));

    // Call WriteBinary()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->WriteBinary(Span<Byte>(buffer, sizeof(buffer))));

    // Call SyncToFile()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->SyncToFile());

    // Check that the contents of the file are as expected
    const std::string expectedContent = "0123456789" + strToWrite;
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File6/master", expectedContent);
}

/// @brief WriteBinary() called on file opened with OpenMode::kAppend after reading and moving position to the beginning
TEST_F(BtWriteBinary, S8_WriteWithAppendAfterReadingAndMovingToBeginning)
{
    const std::string strToWrite = RandomData::GenerateRandomData(100);
    Byte buffer[strToWrite.length()];
    memcpy(&buffer[0], strToWrite.c_str(), strToWrite.length());

    // Open File7 for read and write with OpenMode::kAppend
    auto fileWriteAccessorRes = fs1->OpenFileReadWrite("File7", OpenMode::kAppend);
    ASSERT_RESULT_SUCCESS(fileWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(fileWriteAccessorRes).Value();

    // Call ReadBinary() to move the cursor to the end
    ASSERT_RESULT_SUCCESS(readWriteAccessor->ReadBinary());

    // Move the cursor position to the beginning
    ASSERT_RESULT_SUCCESS(readWriteAccessor->MovePosition(ara::per::Origin::kBeginning, 0));

    // Call WriteBinary()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->WriteBinary(Span<Byte>(buffer, sizeof(buffer))));

    // Call SyncToFile()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->SyncToFile());

    // Check that the contents of the file are as expected
    const std::string expectedContent = "0123456789" + strToWrite;
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File7/master", expectedContent);
}

/// @brief WriteBinary() called on file opened with OpenMode::kAppend with content exceeding the internal buffer size
TEST_F(BtWriteBinary, S9_WriteWithAppendWithLargeContent)
{
    // Construct a string of size 4090B (internal buffer size is 4096B)
    const std::string strToWrite = RandomData::GenerateRandomData(4090);
    Byte buffer[strToWrite.length()];
    memcpy(&buffer[0], strToWrite.c_str(), strToWrite.length());

    // Open File8 for read and write with OpenMode::kAppend
    auto fileWriteAccessorRes = fs1->OpenFileReadWrite("File8", OpenMode::kAppend);
    ASSERT_RESULT_SUCCESS(fileWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(fileWriteAccessorRes).Value();

    // Call ReadBinary() to move the cursor to the end
    ASSERT_RESULT_SUCCESS(readWriteAccessor->ReadBinary());

    // Move the cursor position to the beginning
    ASSERT_RESULT_SUCCESS(readWriteAccessor->MovePosition(ara::per::Origin::kBeginning, 0));

    // Call WriteBinary() with string content of lenth 4090B
    ASSERT_RESULT_SUCCESS(readWriteAccessor->WriteBinary(Span<Byte>(buffer, sizeof(buffer))));

    // Call SyncToFile()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->SyncToFile());

    // Check that the contents of the file are as expected
    const std::string expectedContent = "0123456789" + strToWrite;
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File8/master", expectedContent);
}

/// @brief WriteBinary() called on file opened with OpenMode::kAppend with content exceeding the internal buffer size twice
TEST_F(BtWriteBinary, S10_WriteWithAppendWithExtraLargeContent)
{
    // Construct a string of size 9000B (internal buffer size is 4096B)
    const std::string strToWrite = RandomData::GenerateRandomData(9000);
    Byte buffer[strToWrite.length()];
    memcpy(&buffer[0], strToWrite.c_str(), strToWrite.length());

    // Open File9 for read and write with OpenMode::kAppend
    auto fileWriteAccessorRes = fs1->OpenFileReadWrite("File9", OpenMode::kAppend);
    ASSERT_RESULT_SUCCESS(fileWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(fileWriteAccessorRes).Value();

    // Call ReadBinary() to move the cursor to the end
    ASSERT_RESULT_SUCCESS(readWriteAccessor->ReadBinary());

    // Move the cursor position to the beginning
    ASSERT_RESULT_SUCCESS(readWriteAccessor->MovePosition(ara::per::Origin::kBeginning, 0));

    // Call WriteBinary() with string content of lenth 9000B
    ASSERT_RESULT_SUCCESS(readWriteAccessor->WriteBinary(Span<Byte>(buffer, sizeof(buffer))));

    // Call SyncToFile()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->SyncToFile());

    // Check that the contents of the file are as expected
    const std::string expectedContent = "0123456789" + strToWrite;
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File9/master", expectedContent);
}

/// @brief WriteBinary() called on file opened with OpenMode::kAppend twice, with position moved to the beginning in between
TEST_F(BtWriteBinary, S11_WriteTwiceWithAppendAndMovingPositionToBeginningBetweenWrites)
{
    const std::string strToWrite = RandomData::GenerateRandomData(23);
    Byte buffer[strToWrite.length()];
    memcpy(&buffer[0], strToWrite.c_str(), strToWrite.length());

    // Open File10 for read and write with OpenMode::kAppend
    auto fileWriteAccessorRes = fs1->OpenFileReadWrite("File10", OpenMode::kAppend);
    ASSERT_RESULT_SUCCESS(fileWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(fileWriteAccessorRes).Value();

    // Call WriteBinary()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->WriteBinary(Span<Byte>(buffer, sizeof(buffer))));

    // Move the cursor position to the beginning
    ASSERT_RESULT_SUCCESS(readWriteAccessor->MovePosition(ara::per::Origin::kBeginning, 0));

    // Call WriteBinary() again
    ASSERT_RESULT_SUCCESS(readWriteAccessor->WriteBinary(Span<Byte>(buffer, sizeof(buffer))));

    // Call SyncToFile()
    ASSERT_RESULT_SUCCESS(readWriteAccessor->SyncToFile());

    // Check that the contents of the file are as expected
    const std::string expectedContent = strToWrite + strToWrite;
    EXPECT_FILE_CONTENT_AND_STRING_EQ(locationFs1UserData + "File10/master", expectedContent);
}

/// @brief WriteBinary() with a block < BLOCK_SIZE of binary data (0-255)
TEST_F(BtWriteBinary, S12a_WriteSmallData)
{
    // Open File12 (non-existent) for read and write - should create the file
    auto fileWriteAccessorRes = fs1->OpenFileReadWrite("File12");
    ASSERT_RESULT_SUCCESS(fileWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(fileWriteAccessorRes).Value();

    // THIS 4096 SHOULD BE THE SAME AS THE BLOCK_SIZE IN THE FILE STORAGE
    // DO WE HAVE A CONSTANT THAT WE CAN REFER TO?
    constexpr size_t bufferSize = 4096;

    // write all possible Byte values; Problem WI 78342 is triggered when d >127
    for (auto d = 0; d < 256; d++)
    {
        Vector<Byte> bufferToWrite(bufferSize, (Byte)d);

        // set file position to the start of the file so that we don't overflow the available disk space
        ASSERT_RESULT_SUCCESS(readWriteAccessor->SetPosition(0));

        // Call WriteBinary()
        ASSERT_RESULT_SUCCESS(readWriteAccessor->WriteBinary(bufferToWrite));

        // Call SyncToFile()
        ASSERT_RESULT_SUCCESS(readWriteAccessor->SyncToFile());

        // Verify that the data on disk is the same as written
        ASSERT_FILE_CONTENT_AND_BYTEVEC_EQ(locationFs1UserData + "File12/master", bufferToWrite);
    }
}

/// @brief WriteBinary() with a block > BLOCK_SIZE of binary data (0-255)
TEST_F(BtWriteBinary, S12b_WriteBigData)
{
    // Open File12 (non-existent) for read and write - should create the file
    auto fileWriteAccessorRes = fs1->OpenFileReadWrite("File12");
    ASSERT_RESULT_SUCCESS(fileWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> readWriteAccessor = std::move(fileWriteAccessorRes).Value();

    // THIS 4096 MUST BE BIGGER THAN THE BLOCK_SIZE IN THE FILE STORAGE
    // DO WE HAVE A CONSTANT THAT WE CAN REFER TO?
    // E.G. THIS SIZE MUST BE > BLOCK_SIZE (so should be related to block size, not a 'magic number')
    constexpr size_t bufferSize = 4096 + 128;

    // write all possible Byte values; Problem WI 78342 is triggered when d >127
    for(auto d = 0; d<256;d++)
    {
        Vector<Byte>bufferToWrite(bufferSize, (Byte)d);

        //prepare a verify buffer to check it contain the expected number which triggers the defect #79007
        ara::core::Byte verifyBuffer[3];
        std::memset(verifyBuffer, d, sizeof(verifyBuffer));

        // Check that the buffer does actually contain the expected number which would trigger
        // defect #79007 ;)
        ASSERT_EQ(std::memcmp(&bufferToWrite[4095], verifyBuffer, 3), 0) 
        << "Write buffer does not contain the expected number :" << verifyBuffer[0] << "," << verifyBuffer[1] << "," 
        << verifyBuffer[2];

        // fill test buffer with identical values
        // set file position to the start of the file so that we don't overflow the available disk space
        ASSERT_RESULT_SUCCESS(readWriteAccessor->SetPosition(0));

        // Call WriteBinary()
        ASSERT_RESULT_SUCCESS(readWriteAccessor->WriteBinary(bufferToWrite));

        // Call SyncToFile()
        ASSERT_RESULT_SUCCESS(readWriteAccessor->SyncToFile());

        // Verify that the data on disk is the same as written
        ASSERT_FILE_CONTENT_AND_BYTEVEC_EQ(locationFs1UserData + "File12/master", bufferToWrite);
    }
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
