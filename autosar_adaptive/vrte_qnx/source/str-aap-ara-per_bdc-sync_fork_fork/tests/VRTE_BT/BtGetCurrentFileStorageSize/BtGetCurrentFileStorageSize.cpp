/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

// ----------------------------------------------------------------------------
// IMPORTANT:
// - This test comprises of multiple parts that cannot be run together!
//   - The Non-parameterized- and the parameterized-part both run (de)init
//   - Multiple manifests are needed which require an init to be loaded
//   this is not allowed and leads to erroneous tests
// - The order of the tests has to be obeyed as some tests must not run
//   after other have run (also due to the (de)init problem)
// ----------------------------------------------------------------------------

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

const std::string initLocation { "/opt/vrte/apps/BtGetCurrentFileStorageSize/per/initFiles/" };
const std::string baseLocationFs { "/opt/vrte/apps/BtGetCurrentFileStorageSize/var/" };

struct testParameters
{
    std::string scenarioName;
    ara::core::String fsName;
    std::string fsShort;
    uint64_t sizeInitial;
    uint64_t sizeAfterOpen;
    uint64_t sizeAfter512;
    uint64_t sizeAfter2000;

    friend ostream&
    operator<<(ostream& os, const testParameters& tp)
    {
        os << tp.scenarioName << ": Sizes: Init: " << tp.sizeInitial << "; Open: " << tp.sizeAfterOpen
           << "; 512b: " << tp.sizeAfter512 << "; 2000b: " << tp.sizeAfter2000;
        return os;
    }
};

// Define a parameterized class derived from the normal test class we use for the other tests
class BtGetCurrentFileStorageSizeParam
    : public ::testing::Test
    , public testing::WithParamInterface<testParameters>
{ };

// Gets the size of the file_state_info.csv file on the filesystem
uint64_t
GetFileStateInfoSize(const std::string& fileStorageName)
{
    std::string path = baseLocationFs;
    path += fileStorageName;
    path += "/file_state_info.csv";

    intmax_t result = Filesystem::FileSize(path);
    return ((result == -1) ? 0ULL : static_cast<uint64_t>(result));
};

/// @brief ``GetCurrentFileStorageSize()`` is called on a not existing FileStorage that is not defined in manifest
TEST(BtGetCurrentFileStorageSize, S1_NotExistingFs)
{
    Result<InstanceSpecifier> insFsRes = InstanceSpecifier::Create("FileStorageNotThere");
    ASSERT_RESULT_SUCCESS(insFsRes);
    InstanceSpecifier insFsNotThere = insFsRes.Value();

    EXPECT_RESULT_ERRORCODE_EQ(GetCurrentFileStorageSize(insFsNotThere), PerErrc::kStorageNotFound);
}

/// @brief ``GetCurrentFileStorageSize()`` is called on a not existing FileStorage that is defined in manifest
TEST(BtGetCurrentFileStorageSize, S2_NotExistingButDefinedFs)
{
    Result<InstanceSpecifier> insFsRes = InstanceSpecifier::Create("FileStorage2");
    ASSERT_RESULT_SUCCESS(insFsRes);
    InstanceSpecifier insFs = insFsRes.Value();

    // Make sure the FS does not exist
    ASSERT_FALSE(Filesystem::PathExists(baseLocationFs + "/fs2/user_data/"));

    EXPECT_RESULT_VALUE_EQ(GetCurrentFileStorageSize(insFs), 0ULL);
}

/// @brief ``GetCurrentFileStorageSize()`` is called on an empty FileStorage
TEST(BtGetCurrentFileStorageSize, S3_EmptyFs)
{
    // Install the storages and checks if the installation was successful
    auto insFs1 = InstanceSpecifier("FileStorage1");
    auto insFs2 = InstanceSpecifier("FileStorage2");
    auto insFs3 = InstanceSpecifier("FileStorage3");
    auto insFs4 = InstanceSpecifier("FileStorage4");
    auto insFs5 = InstanceSpecifier("FileStorage5");

    // Check the size of FileStorage1 before installing it
    EXPECT_RESULT_VALUE_EQ(GetCurrentFileStorageSize(insFs1), 0ULL);

    // Install the storages by opening one storage
    ASSERT_RESULT_SUCCESS(OpenFileStorage(insFs1));
    ASSERT_RESULT_SUCCESS(OpenFileStorage(insFs2));
    ASSERT_RESULT_SUCCESS(OpenFileStorage(insFs3));
    ASSERT_RESULT_SUCCESS(OpenFileStorage(insFs4));
    ASSERT_RESULT_SUCCESS(OpenFileStorage(insFs5));

    // Check that the storages do exist now.
    ASSERT_TRUE(Filesystem::PathExists(baseLocationFs + "fs1"));
    ASSERT_TRUE(Filesystem::PathExists(baseLocationFs + "fs2"));
    ASSERT_TRUE(Filesystem::PathExists(baseLocationFs + "fs3"));
    ASSERT_TRUE(Filesystem::PathExists(baseLocationFs + "fs4"));
    ASSERT_TRUE(Filesystem::PathExists(baseLocationFs + "fs5"));

    // Check that the files were created correctly
    ASSERT_EQ(Filesystem::FileSize(baseLocationFs + "fs2/user_data/File1/master"), 24u);
    ASSERT_EQ(Filesystem::FileSize(baseLocationFs + "fs2/user_data/File2/master"), 24u);
    ASSERT_EQ(Filesystem::FileSize(baseLocationFs + "fs2/user_data/File3/master"), 24u);
    ASSERT_EQ(Filesystem::FileSize(baseLocationFs + "fs3/user_data/File1/master"), 24u);
    ASSERT_EQ(Filesystem::FileSize(baseLocationFs + "fs3/user_data/File2/master"), 24u);
    ASSERT_EQ(Filesystem::FileSize(baseLocationFs + "fs3/user_data/File3/master"), 24u);
    ASSERT_EQ(Filesystem::FileSize(baseLocationFs + "fs4/user_data/File1/master"), 24u);
    ASSERT_EQ(Filesystem::FileSize(baseLocationFs + "fs4/user_data/File2/master"), 24u);
    ASSERT_EQ(Filesystem::FileSize(baseLocationFs + "fs4/user_data/File3/master"), 24u);
    ASSERT_EQ(Filesystem::FileSize(baseLocationFs + "fs5/user_data/File1/master"), 24u);
    ASSERT_EQ(Filesystem::FileSize(baseLocationFs + "fs5/user_data/File2/master"), 24u);
    ASSERT_EQ(Filesystem::FileSize(baseLocationFs + "fs5/user_data/File3/master"), 24u);

    // Check the size of FileStorage1 after installation
    EXPECT_RESULT_VALUE_EQ(GetCurrentFileStorageSize(insFs1), 8192UL);
}

/// @brief ``GetCurrentFileStorageSize()`` is called on a filled FileStorage with an existing backup:
///        Part1: Install manifest1
TEST(BtGetCurrentFileStorageSize, S8P1_FilledFsWBackup_Prepare)
{
    Result<InstanceSpecifier> insFsRes = InstanceSpecifier::Create("FileStorage2");
    ASSERT_RESULT_SUCCESS(insFsRes);
    InstanceSpecifier insFs = insFsRes.Value();

    // Check that FileeStorage2 is not yet installed
    EXPECT_RESULT_VALUE_EQ(GetCurrentFileStorageSize(insFs), 0ULL);

    // Install the manifest
    Result<SharedHandle<FileStorage>> fsResult = OpenFileStorage(insFs);
    ASSERT_RESULT_SUCCESS(fsResult);

    // Remaining stuff has to be done in run.sh which also has to call Part2
}

/// @brief ``GetCurrentFileStorageSize()`` is called on a filled FileStorage with an existing backup:
///        Part2: Install manifest2 and check size
TEST(BtGetCurrentFileStorageSize, S8P2_FilledFsWBackup_CheckBackupCreated)
{
    Result<InstanceSpecifier> insFsRes = InstanceSpecifier::Create("FileStorage2");
    ASSERT_RESULT_SUCCESS(insFsRes);
    InstanceSpecifier insFs = insFsRes.Value();

    // Verify the size of FileStorage2 before opening it again
    EXPECT_RESULT_VALUE_EQ(GetCurrentFileStorageSize(insFs), (20552ULL + GetFileStateInfoSize("fs2")));

    // Install the new manifest, creating the backup
    Result<SharedHandle<FileStorage>> fsResult = OpenFileStorage(insFs);
    ASSERT_RESULT_SUCCESS(fsResult);

    // Check that the backup directory exists
    ASSERT_TRUE(Filesystem::PathExists(baseLocationFs + "fs2/backup"));

    // Check that the files were created correctly
    ASSERT_EQ(Filesystem::FileSize(baseLocationFs + "fs2/user_data/File1/master"), 24u);
    ASSERT_EQ(Filesystem::FileSize(baseLocationFs + "fs2/user_data/File2/master"), 24u);
    ASSERT_EQ(Filesystem::FileSize(baseLocationFs + "fs2/user_data/File3/master"), 24u);
    ASSERT_EQ(Filesystem::FileSize(baseLocationFs + "fs2/user_data/File1a/master"), 24u);
    ASSERT_EQ(Filesystem::FileSize(baseLocationFs + "fs2/user_data/File2a/master"), 24u);
    ASSERT_EQ(Filesystem::FileSize(baseLocationFs + "fs2/user_data/File3a/master"), 24u);

    // Check the size of FileStorage2 after the backup has been created
    EXPECT_RESULT_VALUE_EQ(GetCurrentFileStorageSize(insFs), (49368ULL + GetFileStateInfoSize("fs2")));
}

/// @brief ``GetCurrentFileStorageSize()`` is called on a filled KeyValueStorage with a removed backup
///        Part3: Reopen with manifest2
TEST(BtGetCurrentFileStorageSize, S8P3_FilledFsWBackup_CheckBackupRemoved)
{
    // Create instance specifier
    Result<InstanceSpecifier> insFsRes = InstanceSpecifier::Create("FileStorage2");
    ASSERT_RESULT_SUCCESS(insFsRes);
    InstanceSpecifier insFs = insFsRes.Value();

    // Verify the size of FileStorage2 before opening it again
    EXPECT_RESULT_VALUE_EQ(GetCurrentFileStorageSize(insFs), (49368ULL + GetFileStateInfoSize("fs2")));

    // Reopen FileStorage2, removing the backup
    ASSERT_RESULT_SUCCESS(OpenFileStorage(insFs));

    // Check the size of FileStorage2 after the backup has been removed
    EXPECT_RESULT_VALUE_EQ(GetCurrentFileStorageSize(insFs), (32912ULL + GetFileStateInfoSize("fs2")));
}

/// @brief Parameterized Test for S4 to S7
TEST_P(BtGetCurrentFileStorageSizeParam, paramTest01)
{
    const testParameters config = GetParam();

    Result<InstanceSpecifier> insFsRes = InstanceSpecifier::Create(config.fsName);
    ASSERT_RESULT_SUCCESS(insFsRes);
    InstanceSpecifier insFs = insFsRes.Value();

    // Get the size of the FileStorage
    EXPECT_RESULT_VALUE_EQ(GetCurrentFileStorageSize(insFs), config.sizeInitial + GetFileStateInfoSize(config.fsShort));

    // Open FileStorage
    Result<SharedHandle<FileStorage>> fsResult = OpenFileStorage(insFs);
    ASSERT_RESULT_SUCCESS(fsResult);

    SharedHandle<FileStorage> fs = fsResult.Value();

    // Get the size of the opened FileStorage
    EXPECT_RESULT_VALUE_EQ(GetCurrentFileStorageSize(insFs), config.sizeAfterOpen + GetFileStateInfoSize(config.fsShort));

    // Write 512 byte to "File1"
    Result<UniqueHandle<ReadWriteAccessor>> fileRes1 = fs->OpenFileWriteOnly("File1");
    ASSERT_RESULT_SUCCESS(fileRes1);
    UniqueHandle<ReadWriteAccessor> file1 = std::move(fileRes1).Value();
    ASSERT_RESULT_SUCCESS(file1->WriteText(String(512, 't')));
    ASSERT_RESULT_SUCCESS(file1->SyncToFile());
    ASSERT_EQ(Filesystem::FileSize(baseLocationFs + config.fsShort + "/user_data/File1/master"), 512u)
        << "Path: " << (baseLocationFs + config.fsShort + "/user_data/File1/master");

    // Get the size of FileStorage
    EXPECT_RESULT_VALUE_EQ(GetCurrentFileStorageSize(insFs), config.sizeAfter512 + GetFileStateInfoSize(config.fsShort));

    // Write 2000 byte to "File2"
    Result<UniqueHandle<ReadWriteAccessor>> fileRes2 = fs->OpenFileWriteOnly("File2");
    ASSERT_RESULT_SUCCESS(fileRes2);
    UniqueHandle<ReadWriteAccessor> file2 = std::move(fileRes2).Value();
    ASSERT_RESULT_SUCCESS(file2->WriteText(String(2000, '2')));
    ASSERT_RESULT_SUCCESS(file2->SyncToFile());
    ASSERT_EQ(Filesystem::FileSize(baseLocationFs + config.fsShort + "/user_data/File2/master"), 2000u)
        << "Path: " << (baseLocationFs + config.fsShort + "/user_data/File2/master");

    // Get the size of FileStorage
    EXPECT_RESULT_VALUE_EQ(GetCurrentFileStorageSize(insFs), config.sizeAfter2000 + GetFileStateInfoSize(config.fsShort));
}

// Run the parameterized test with the given values
INSTANTIATE_TEST_SUITE_P(Parameterized,
                         BtGetCurrentFileStorageSizeParam,
                         ::testing::Values(testParameters { .scenarioName = "Scenario4",
                                                            .fsName = "FileStorage2",
                                                            .fsShort = "fs2",
                                                            .sizeInitial = 20552,
                                                            .sizeAfterOpen = 20552,
                                                            .sizeAfter512 = 21040,
                                                            .sizeAfter2000 = 23016 },
                                           testParameters { .scenarioName = "Scenario5",
                                                            .fsName = "FileStorage3",
                                                            .fsShort = "fs3",
                                                            .sizeInitial = 20576,
                                                            .sizeAfterOpen = 20576,
                                                            .sizeAfter512 = 21064,
                                                            .sizeAfter2000 = 23040 },
                                           testParameters { .scenarioName = "Scenario6",
                                                            .fsName = "FileStorage4",
                                                            .fsShort = "fs4",
                                                            .sizeInitial = 20792,
                                                            .sizeAfterOpen = 20792,
                                                            .sizeAfter512 = 22744,
                                                            .sizeAfter2000 = 30648 },
                                           testParameters { .scenarioName = "Scenario7",
                                                            .fsName = "FileStorage5",
                                                            .fsShort = "fs5",
                                                            .sizeInitial = 20768,
                                                            .sizeAfterOpen = 20768,
                                                            .sizeAfter512 = 22720,
                                                            .sizeAfter2000 = 30624 }),
                         [](const ::testing::TestParamInfo<BtGetCurrentFileStorageSizeParam::ParamType>& info) {
                             return info.param.scenarioName;
                         });

int
main(int argc, char** argv)
{
    // As we use multiple test classes this cannot go to SetUpTestSuite and TearDownTestSuite
    // (would be done for each test class which is not possible due to init/deinit)

    // Create init file
    Filesystem::CreateFolderRecursive(initLocation);
    Filesystem::WriteToFile(initLocation + "init1", "Initial content in file1");
    Filesystem::WriteToFile(initLocation + "init2", "Initial content in file2");
    Filesystem::WriteToFile(initLocation + "init3", "Initial content in file3");

    // Set env variables for logging parameters
    TestUtils::setBtLoggingParameters("BtGetCurrentFileStorageSize");

    // Initialize
    if (testing::AssertionFailure() == TestUtils::isResultSuccess(Initialize()))
    {
        return -1;
    }

    // Run the tests
    ::testing::InitGoogleTest(&argc, argv);
    auto retVal = RUN_ALL_TESTS();

    // Deinitialize
    if (testing::AssertionFailure() == TestUtils::isResultSuccess(Deinitialize()))
    {
        return -1;
    }

    return retVal;
}
