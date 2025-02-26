/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#include <ara/per/file_storage.h>
#include <ara/per/key_value_storage.h>

#include <ara/core/initialization.h>

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

#include <string>

/// @brief Test suite fixture.
class BtCentralStorageUri : public ::testing::Test
{
protected:
    /// @brief Run once before first test case in suite.
    static void
    SetUpTestSuite() noexcept
    {
        // initialize persistency
        ASSERT_RESULT_SUCCESS(ara::core::Initialize());
    }

    /// @brief Run once after last test case in suite.
    static void
    TearDownTestSuite() noexcept
    {
        // de-initialize persistency
        EXPECT_RESULT_SUCCESS(ara::core::Deinitialize());

        // delete application data
        TestUtils::deleteExistingBtData("BtCentralStorageUri");
    }
};

/// @brief OpenFileStorage(...) stores manifest version and installed file storages in centralStorageUri from configuration.
TEST_F(BtCentralStorageUri, S1_InstalledFileStorages)
{
    // path of file we expect
    std::string path = "/opt/vrte/str-aap-ara-per/var/uri-1";  // manifest value for centralStorageUri
    path += "/BtCentralStorageUri";                            // process name
    path += "/storages.csv";                                   // csv file

    // check file does not already exist
    ASSERT_FALSE(Filesystem::PathExists(path));

    // at end of scope, storage is closed
    {
        // open (and install) storage
        auto fsRes = ara::per::OpenFileStorage(ara::core::InstanceSpecifier("FileStorage1"));
        ASSERT_RESULT_SUCCESS(fsRes);
    }

    // check csv file exists in centralStorageUri location
    ASSERT_TRUE(Filesystem::PathExists(path));

    // check version has expected value
    std::string fileContents = Filesystem::ReadFromFile(path);
    auto excVersionPosBegin = fileContents.find(',') + 1U;
    auto excVersionPosEnd = fileContents.find(',', excVersionPosBegin);
    EXPECT_EQ("1.0.0-0", fileContents.substr(excVersionPosBegin, excVersionPosEnd - excVersionPosBegin));
    auto storageVersionPosBegin = excVersionPosEnd + 1U;
    auto storageVersionPosEnd = fileContents.find(',', storageVersionPosBegin);
    EXPECT_EQ("1.0.0-0", fileContents.substr(storageVersionPosBegin, storageVersionPosEnd - storageVersionPosBegin));
}

/// @brief OpenKeyValueStorage(...) stores manifest version and installed file storages in centralStorageUri from configuration.
TEST_F(BtCentralStorageUri, S2_InstalledKeyValueStorages)
{
    // path of file we expect
    std::string path = "/opt/vrte/str-aap-ara-per/var/uri-2";  // manifest value for centralStorageUri
    path += "/BtCentralStorageUri";                            // process name
    path += "/storages.csv";                                   // csv file

    // check file does not already exist
    ASSERT_FALSE(Filesystem::PathExists(path));

    // at end of scope, storage is closed
    {
        // open (and install) storage
        auto kvsRes = ara::per::OpenKeyValueStorage(ara::core::InstanceSpecifier("KeyValueStorage1"));
        ASSERT_RESULT_SUCCESS(kvsRes);
    }

    // check csv file exists in centralStorageUri location
    ASSERT_TRUE(Filesystem::PathExists(path));

    // check version has expected value
    std::string fileContents = Filesystem::ReadFromFile(path);
    auto excVersionPosBegin = fileContents.find(',') + 1U;
    auto excVersionPosEnd = fileContents.find(',', excVersionPosBegin);
    EXPECT_EQ("1.0.0-0", fileContents.substr(excVersionPosBegin, excVersionPosEnd - excVersionPosBegin));
    auto storageVersionPosBegin = excVersionPosEnd + 1U;
    auto storageVersionPosEnd = fileContents.find(',', storageVersionPosBegin);
    EXPECT_EQ("1.0.0-0", fileContents.substr(storageVersionPosBegin, storageVersionPosEnd - storageVersionPosBegin));
}

/// @brief Generic main for tests, returns 0 if all tests run successfully.
int
main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
