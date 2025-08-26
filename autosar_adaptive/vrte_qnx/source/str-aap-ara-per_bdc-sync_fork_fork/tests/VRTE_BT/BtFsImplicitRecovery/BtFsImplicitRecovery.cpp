/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"
#include "tests/common/redundancy_helper.h"

#include <gtest/gtest.h>

#include <iostream>

using namespace ara::per;
using namespace ara::core;

const std::string insFs1Path { "/opt/vrte/apps/BtFsImplicitRecovery/var/fs1/user_data/" };
const std::string insFs2Path { "/opt/vrte/apps/BtFsImplicitRecovery/var/fs2/user_data/" };
const std::string initPath { "/opt/vrte/apps/BtFsImplicitRecovery/per/initFiles/" };

class BtFsImplicitRecovery : public ::testing::Test
{
protected:
    static void
    SetUpTestSuite()
    {
        // Delete application data
        TestUtils::deleteExistingBtData("BtFsImplicitRecovery");

        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtFsImplicitRecovery");

        // Set env variables for identifier, rootfolder, and version
        TestUtils::setBtEnvVar("BtFsImplicitRecovery");

        // Create init files
        Filesystem::CreateFolderRecursive(initPath);
        Filesystem::WriteToFile(initPath + "init1", "Initial content");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifies
        Result<InstanceSpecifier> insFs1Res = InstanceSpecifier::Create("FileStorage1");
        ASSERT_RESULT_SUCCESS(insFs1Res);
        insFs1 = std::make_unique<InstanceSpecifier>(insFs1Res.Value());
        Result<InstanceSpecifier> insFs2Res = InstanceSpecifier::Create("FileStorage2");
        ASSERT_RESULT_SUCCESS(insFs2Res);
        insFs2 = std::make_unique<InstanceSpecifier>(insFs2Res.Value());

        // Install FileStorage1
        auto fs1Res = OpenFileStorage(*insFs1);
        ASSERT_RESULT_SUCCESS(fs1Res);

        // Install FileStorage2
        auto fs2Res = OpenFileStorage(*insFs2);
        ASSERT_RESULT_SUCCESS(fs2Res);
    }

    static void
    TearDownTestSuite()
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());

        // Delete application data
        TestUtils::deleteExistingBtData("BtFsImplicitRecovery");
    }

    static std::unique_ptr<InstanceSpecifier> insFs1;
    static std::unique_ptr<InstanceSpecifier> insFs2;
};

std::unique_ptr<InstanceSpecifier> BtFsImplicitRecovery::insFs1;
std::unique_ptr<InstanceSpecifier> BtFsImplicitRecovery::insFs2;

/// @brief Corrupt the master file and two redundant copis with the same data and trigger implicit recovery on a storage with both M-out-of-N and CRC redundancy
TEST_F(BtFsImplicitRecovery, S1_CorruptMasterAndTwoRedundantCopiesWithSameData)
{
    // Corrupt File1 master and 2 redundant copies by writing into it with non-ara::per functionality
    Filesystem::AppendToFile(insFs1Path + "File1/master", "Corrupted data");
    Filesystem::AppendToFile(insFs1Path + "File1/1", "Corrupted data");
    Filesystem::AppendToFile(insFs1Path + "File1/2", "Corrupted data");

    // Open FileStorage1
    auto fs1Res = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fs1Res);
    auto fs1 = fs1Res.Value();

    // Open File1
    auto fileReadWriteAccessorRes = fs1->OpenFileReadWrite("File1");
    ASSERT_RESULT_SUCCESS(fileReadWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> fileReadWriteAccessor = std::move(fileReadWriteAccessorRes).Value();

    // Check that implicit recovery successfully recovers the file
    auto readRes = fileReadWriteAccessor->ReadText();
    ASSERT_TRUE(readRes);
    ASSERT_EQ(readRes.Value(), "Initial content");
}

/// @brief Corrupt three redundant copies with the same data and trigger implicit recovery on a storage with both M-out-of-N and CRC redundancy
TEST_F(BtFsImplicitRecovery, S2_CorruptThreeRedundantCopiesWithSameData)
{
    // Corrupt three redundant copies of File2 by writing into it with non-ara::per functionality
    Filesystem::AppendToFile(insFs1Path + "File2/1", "Corrupted data");
    Filesystem::AppendToFile(insFs1Path + "File2/2", "Corrupted data");
    Filesystem::AppendToFile(insFs1Path + "File2/3", "Corrupted data");

    // Open FileStorage1
    auto fs1Res = OpenFileStorage(*insFs1);
    ASSERT_RESULT_SUCCESS(fs1Res);
    auto fs1 = fs1Res.Value();

    // Open File2
    auto fileReadWriteAccessorRes = fs1->OpenFileReadWrite("File2");
    ASSERT_RESULT_SUCCESS(fileReadWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> fileReadWriteAccessor = std::move(fileReadWriteAccessorRes).Value();

    // Check that implicit recovery successfully recovers the file
    auto readRes = fileReadWriteAccessor->ReadText();
    ASSERT_TRUE(readRes);
    ASSERT_EQ(readRes.Value(), "Initial content");
}

/// @brief Corrupt master and all but one redundant file after opening with OpenFileReadOnly on a storage with no CRC redundancy
TEST_F(BtFsImplicitRecovery, S3_NoCrcStorageCorruptAllButOneRedundantFileWithReadOnly)
{
    // Corrupt the master file and two redundant copies of File1 by writing random data into it with non-ara::per functionality
    Filesystem::CorruptFile(insFs2Path + "File1/master");
    Filesystem::CorruptFile(insFs2Path + "File1/1");
    Filesystem::CorruptFile(insFs2Path + "File1/2");

    // Open FileStorage2
    auto fs2Res = OpenFileStorage(*insFs2);
    ASSERT_RESULT_SUCCESS(fs2Res);
    auto fs2 = fs2Res.Value();

    // Open File1 with OpenFileReadOnly
    auto fileReadAccessorRes = fs2->OpenFileReadOnly("File1");
    ASSERT_FALSE(fileReadAccessorRes);
    ASSERT_EQ(fileReadAccessorRes.Error(), PerErrc::kValidationFailed);
}

/// @brief Corrupt master and all but one redundant file after opening with OpenFileReadWrite on a storage with no CRC redundancy
TEST_F(BtFsImplicitRecovery, S4_NoCrcStorageCorruptAllButOneRedundantFileWithReadWrite)
{
    // Corrupt the master file and two redundant copies of File2 by writing random data into it with non-ara::per functionality
    Filesystem::CorruptFile(insFs2Path + "File2/master");
    Filesystem::CorruptFile(insFs2Path + "File2/1");
    Filesystem::CorruptFile(insFs2Path + "File2/2");

    // Open FileStorage2
    auto fs2Res = OpenFileStorage(*insFs2);
    ASSERT_RESULT_SUCCESS(fs2Res);
    auto fs2 = fs2Res.Value();

    // Open File2 with OpenFileReadWrite
    auto fileReadWriteAccessorRes = fs2->OpenFileReadWrite("File2");
    ASSERT_FALSE(fileReadWriteAccessorRes);
    ASSERT_EQ(fileReadWriteAccessorRes.Error(), PerErrc::kValidationFailed);
}

/// @brief Corrupt all redundant files after opening with OpenFileReadOnly on a storage with no CRC redundancy
TEST_F(BtFsImplicitRecovery, S5_NoCrcStorageCorruptAllRedundantFilesWithReadWrite)
{
    // Corrupt the redundant copies of File3 by writing random data into it with non-ara::per functionality
    Filesystem::CorruptFile(insFs2Path + "File3/1");
    Filesystem::CorruptFile(insFs2Path + "File3/2");
    Filesystem::CorruptFile(insFs2Path + "File3/3");

    // Open FileStorage2
    auto fs2Res = OpenFileStorage(*insFs2);
    ASSERT_RESULT_SUCCESS(fs2Res);
    auto fs2 = fs2Res.Value();

    // Open File3 with OpenFileReadOnly
    auto fileReadAccessorRes = fs2->OpenFileReadOnly("File3");
    ASSERT_FALSE(fileReadAccessorRes);
    ASSERT_EQ(fileReadAccessorRes.Error(), PerErrc::kValidationFailed);
}

/// @brief Corrupt all redundant files after opening with OpenFileReadWrite on a storage with no CRC redundancy
TEST_F(BtFsImplicitRecovery, S6_NoCrcStorageCorruptAllRedundantFilesWithReadWrite)
{
    // Corrupt the redundant copies of File4 by writing random data into it with non-ara::per functionality
    Filesystem::CorruptFile(insFs2Path + "File4/1");
    Filesystem::CorruptFile(insFs2Path + "File4/2");
    Filesystem::CorruptFile(insFs2Path + "File4/3");

    // Open FileStorage2
    auto fs2Res = OpenFileStorage(*insFs2);
    ASSERT_RESULT_SUCCESS(fs2Res);
    auto fs2 = fs2Res.Value();

    // Open File4 with OpenFileReadWrite
    auto fileReadWriteAccessorRes = fs2->OpenFileReadWrite("File4");
    ASSERT_FALSE(fileReadWriteAccessorRes);
    ASSERT_EQ(fileReadWriteAccessorRes.Error(), PerErrc::kValidationFailed);
}

/// @brief Corrupt one redundant file, call SyncToFile and check if implicitly recovered files were persisted with OpenFileReadWrite
TEST_F(BtFsImplicitRecovery, S7_CheckImplicitlyRecoveredDataAfterSyncToFileWithReadWriteAccessor)
{
    // Corrupt one redundant copy of File5 by writing random data into it with non-ara::per functionality
    Filesystem::CorruptFile(insFs2Path + "File5/1");

    // Open FileStorage2
    auto fs2Res = OpenFileStorage(*insFs2);
    ASSERT_RESULT_SUCCESS(fs2Res);
    auto fs2 = fs2Res.Value();

    // Open File5 with OpenFileReadWrite
    auto fileReadWriteAccessorRes = fs2->OpenFileReadWrite("File5");
    ASSERT_RESULT_SUCCESS(fileReadWriteAccessorRes);
    UniqueHandle<ReadWriteAccessor> fileReadWriteAccessor = std::move(fileReadWriteAccessorRes).Value();

    // Call ReadText to trigger implicit recovery
    auto readRes = fileReadWriteAccessor->ReadText();
    ASSERT_TRUE(readRes);
    ASSERT_EQ(readRes.Value(), "Initial content");

    // Call SyncToFile to persist the file contents to physical storage
    auto syncRes = fileReadWriteAccessor->SyncToFile();
    ASSERT_TRUE(syncRes);

    // Check that all of the files have the expected content
    EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File5/master"), "Initial content");
    EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File5/1"), "Initial content");
    EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File5/2"), "Initial content");
    EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File5/3"), "Initial content");
}

/// @brief Corrupt one redundant file, call OpenFileReadWrite, close the accessor and check if implicitly recovered files were persisted
TEST_F(BtFsImplicitRecovery, S8_CheckImplicitlyRecoveredDataAfterClosingReadWriteAccessor)
{
    // Corrupt one redundant copy of File6 by writing random data into it with non-ara::per functionality
    Filesystem::CorruptFile(insFs2Path + "File6/2");

    // Open FileStorage2
    auto fs2Res = OpenFileStorage(*insFs2);
    ASSERT_RESULT_SUCCESS(fs2Res);
    auto fs2 = fs2Res.Value();

    {
        // Open File6 with OpenFileReadWrite
        auto fileReadWriteAccessorRes = fs2->OpenFileReadWrite("File6");
        ASSERT_RESULT_SUCCESS(fileReadWriteAccessorRes);
        UniqueHandle<ReadWriteAccessor> fileReadWriteAccessor = std::move(fileReadWriteAccessorRes).Value();

        // Call ReadText to trigger implicit recovery
        auto readRes = fileReadWriteAccessor->ReadText();
        ASSERT_TRUE(readRes);
        ASSERT_EQ(readRes.Value(), "Initial content");
    }  // Close the file accessor

    // Check that all of the files have the expected content
    EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File6/master"), "Initial content");
    EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File6/1"), "Initial content");
    EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File6/2"), "Initial content");
    EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File6/3"), "Initial content");
}

/// @brief Corrupt one redundant file, call OpenFileReadOnly, close the accessor and check if implicitly recovered files were persisted
TEST_F(BtFsImplicitRecovery, S9_CheckImplicitlyRecoveredDataAfterClosingReadOnlyAccessor)
{
    // Corrupt one redundant copy of File7 by writing random data into it with non-ara::per functionality
    Filesystem::CorruptFile(insFs2Path + "File7/2");

    // Open FileStorage2
    auto fs2Res = OpenFileStorage(*insFs2);
    ASSERT_RESULT_SUCCESS(fs2Res);
    auto fs2 = fs2Res.Value();

    {
        // Open File7 with OpenFileReadOnly
        auto fileReadAccessorRes = fs2->OpenFileReadOnly("File7");
        ASSERT_RESULT_SUCCESS(fileReadAccessorRes);
        UniqueHandle<ReadAccessor> fileReadAccessor = std::move(fileReadAccessorRes).Value();

        // Call ReadText to trigger implicit recovery
        auto readRes = fileReadAccessor->ReadText();
        ASSERT_TRUE(readRes);
        ASSERT_EQ(readRes.Value(), "Initial content");
    }  // Close the file accessor

    // Check that all of the files have the expected content
    EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File7/master"), "Initial content");
    EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File7/1"), "Initial content");
    EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File7/2"), "Initial content");
    EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File7/3"), "Initial content");
}

/// @brief Corrupt one redundant copy and check implicit recovery is performed by ReadLine() when the file contains the delimiter
TEST_F(BtFsImplicitRecovery, S10_CheckImplicitRecoveryAfterReadLineWithDelimiter)
{
    // Corrupt one redundant copy of File7 by writing random data into it with non-ara::per functionality
    Filesystem::CorruptFile(insFs2Path + "File7/2");
    EXPECT_NE(Filesystem::ReadFromFile(insFs2Path + "File7/2"), "Initial content");

    // Open FileStorage2
    auto fs2Res = OpenFileStorage(*insFs2);
    ASSERT_RESULT_SUCCESS(fs2Res);
    auto fs2 = fs2Res.Value();

    {
        auto fileReadWriteAccessorRes = fs2->OpenFileReadWrite("File7");
        ASSERT_RESULT_SUCCESS(fileReadWriteAccessorRes);
        UniqueHandle<ReadWriteAccessor> fileReadWriteAccessor = std::move(fileReadWriteAccessorRes).Value();

        // trigger implicit recovery
        Result<String> readtextres = fileReadWriteAccessor->ReadLine(' ');
        ASSERT_RESULT_VALUE_EQ(readtextres, "Initial");

        EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File7/master"), "Initial content");
        EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File7/1"), "Initial content");
        //File should still be corrupted, recovery is done on SyncToFile
        EXPECT_NE(Filesystem::ReadFromFile(insFs2Path + "File7/2"), "Initial content");
        EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File7/3"), "Initial content");

        fileReadWriteAccessor->SyncToFile();
    }  // Close the file accessor

    // check implicitly recovered files are on disk
    EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File7/master"), "Initial content");
    EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File7/1"), "Initial content");
    EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File7/2"), "Initial content");
    EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File7/3"), "Initial content");
}

/// @brief Corrupt one redundant copy and check implicit recovery is performed by ReadLine() when the file doesn't contain the delimiter
TEST_F(BtFsImplicitRecovery, S11_CheckImplicitRecoveryAfterReadLineNoDelimiter)
{
    // Corrupt one redundant copy of File7 by writing random data into it with non-ara::per functionality
    Filesystem::CorruptFile(insFs2Path + "File7/2");
    EXPECT_NE(Filesystem::ReadFromFile(insFs2Path + "File7/2"), "Initial content");

    // Open FileStorage2
    auto fs2Res = OpenFileStorage(*insFs2);
    ASSERT_RESULT_SUCCESS(fs2Res);
    auto fs2 = fs2Res.Value();

    {
        auto fileReadWriteAccessorRes = fs2->OpenFileReadWrite("File7");
        ASSERT_RESULT_SUCCESS(fileReadWriteAccessorRes);
        UniqueHandle<ReadWriteAccessor> fileReadWriteAccessor = std::move(fileReadWriteAccessorRes).Value();

        // trigger implicit recovery
        Result<String> readlineres = fileReadWriteAccessor->ReadLine();
        ASSERT_RESULT_VALUE_EQ(readlineres, "Initial content");

        EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File7/master"), "Initial content");
        EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File7/1"), "Initial content");
        //File should still be corrupted, recovery is done on SyncToFile
        EXPECT_NE(Filesystem::ReadFromFile(insFs2Path + "File7/2"), "Initial content");
        EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File7/3"), "Initial content");

        fileReadWriteAccessor->SyncToFile();
    }  // Close the file accessor

    // check implicitly recovered files are on disk
    EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File7/master"), "Initial content");
    EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File7/1"), "Initial content");
    EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File7/2"), "Initial content");
    EXPECT_EQ(Filesystem::ReadFromFile(insFs2Path + "File7/3"), "Initial content");
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
