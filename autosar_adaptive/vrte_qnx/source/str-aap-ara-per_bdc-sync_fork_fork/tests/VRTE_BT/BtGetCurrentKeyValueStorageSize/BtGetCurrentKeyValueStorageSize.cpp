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

#include "ara/per/key_value_storage.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"
#include "ara/core/string.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

#include <iostream>

using namespace std;
using namespace ara::per;
using namespace ara::core;

const std::string baseLocationKvs { "/opt/vrte/apps/BtGetCurrentKeyValueStorageSize/var" };

struct testParameters
{
    std::string scenarioName;
    String kvsName;
    uint64_t sizeInitial;
    uint64_t sizeAfterOpen;
    uint64_t sizeAfterModifiedKVP;
    uint64_t sizeAfterNewKVPs;

    friend ostream&
    operator<<(ostream& os, const testParameters& tp)
    {
        os << tp.scenarioName << ": Sizes: Init: " << tp.sizeInitial << "; Open: " << tp.sizeAfterOpen
           << "; modified KVP: " << tp.sizeAfterModifiedKVP << "; added KVPs: " << tp.sizeAfterNewKVPs;
        return os;
    }
};

// Define a parameterized class derived from the normal test class we use for the other tests
class BtGetCurrentKeyValueStorageSizeParam
    : public ::testing::Test
    , public testing::WithParamInterface<testParameters>
{ };

/// @brief ``GetCurrentKeyValueStorageSize()`` is called on a not existing KeyValueStorage that is not defined in
/// manifest
TEST(BtGetCurrentKeyValueStorageSize, S1_NotExistingKvs)
{
    Result<InstanceSpecifier> insKvsRes = InstanceSpecifier::Create("KeyValueStorageNotThere");
    ASSERT_RESULT_SUCCESS(insKvsRes);
    InstanceSpecifier insKvsNotThere = insKvsRes.Value();

    EXPECT_RESULT_ERRORCODE_EQ(GetCurrentKeyValueStorageSize(insKvsNotThere), PerErrc::kStorageNotFound);
}

/// @brief ``GetCurrentKeyValueStorageSize()`` is called on a not existing KeyValueStorage that is defined in manifest
TEST(BtGetCurrentKeyValueStorageSize, S2_NotExistingButDefinedKvs)
{
    Result<InstanceSpecifier> insKvsRes = InstanceSpecifier::Create("KeyValueStorage2");
    ASSERT_RESULT_SUCCESS(insKvsRes);
    InstanceSpecifier insKvs = insKvsRes.Value();

    // Make sure the KVS does not exist
    ASSERT_FALSE(Filesystem::PathExists(baseLocationKvs + "/kvs2"));

    EXPECT_RESULT_VALUE_EQ(GetCurrentKeyValueStorageSize(insKvs), 0ul);
}

/// @brief ``GetCurrentKeyValueStorageSize()`` is called on an empty KeyValueStorage
TEST(BtGetCurrentKeyValueStorageSize, S3_EmptyKvs)
{
    auto insKvs1 = InstanceSpecifier("KeyValueStorage1");
    auto insKvs2 = InstanceSpecifier("KeyValueStorage2");
    auto insKvs3 = InstanceSpecifier("KeyValueStorage3");
    auto insKvs4 = InstanceSpecifier("KeyValueStorage4");
    auto insKvs5 = InstanceSpecifier("KeyValueStorage5");

    // Check the size of KeyValueStorage1 before installing it
    EXPECT_RESULT_VALUE_EQ(GetCurrentKeyValueStorageSize(insKvs1), 0UL);

    // Install the storages and checks if the installation was successful
    ASSERT_RESULT_SUCCESS(OpenKeyValueStorage(insKvs1));
    ASSERT_RESULT_SUCCESS(OpenKeyValueStorage(insKvs2));
    ASSERT_RESULT_SUCCESS(OpenKeyValueStorage(insKvs3));
    ASSERT_RESULT_SUCCESS(OpenKeyValueStorage(insKvs4));
    ASSERT_RESULT_SUCCESS(OpenKeyValueStorage(insKvs5));

    // Check that the storages do exist now.
    ASSERT_TRUE(Filesystem::PathExists(baseLocationKvs + "/kvs1"));
    ASSERT_TRUE(Filesystem::PathExists(baseLocationKvs + "/kvs2"));
    ASSERT_TRUE(Filesystem::PathExists(baseLocationKvs + "/kvs3"));
    ASSERT_TRUE(Filesystem::PathExists(baseLocationKvs + "/kvs4"));
    ASSERT_TRUE(Filesystem::PathExists(baseLocationKvs + "/kvs5"));

    // Check that the content of the storages is correct
    for (int i = 2; i <= 5; i++)
    {
        SCOPED_TRACE("Check installation for KeyValueStorage" + std::to_string(i));

        Result<InstanceSpecifier> insKvsResI = InstanceSpecifier::Create("KeyValueStorage" + std::to_string(i));
        ASSERT_RESULT_SUCCESS(insKvsResI);
        InstanceSpecifier insKvsI = insKvsResI.Value();
        Result<SharedHandle<KeyValueStorage>> kvsResI = OpenKeyValueStorage(insKvsI);
        ASSERT_RESULT_SUCCESS(kvsResI);
        SharedHandle<KeyValueStorage> kvs = kvsResI.Value();

        ASSERT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(-127));
        ASSERT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(-32767));
        ASSERT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(-100000));
        ASSERT_RESULT_VALUE_EQ(kvs->GetValue<float>("Key7_float"), float(100.23456));
        ASSERT_RESULT_VALUE_EQ(kvs->GetValue<double>("Key8_double"), double(400.345647368568));
        ASSERT_RESULT_VALUE_EQ(kvs->GetValue<bool>("Key9_bool"), true);
        ASSERT_RESULT_VALUE_EQ(kvs->GetValue<String>("Key10_string"), String("Prenom Nom"));
    }

    // Check the size of KeyValueStorage1 after installation
    EXPECT_RESULT_VALUE_EQ(GetCurrentKeyValueStorageSize(insKvs1), 8192UL);
}

/// @brief ``GetCurrentKeyValueStorageSize()`` is called on a filled KeyValueStorage with an existing backup:
///        Part1: Install manifest1
TEST(BtGetCurrentKeyValueStorageSize, S8P1_FilledKvsWBackup_Prepare)
{
    // Create instance specifier
    Result<InstanceSpecifier> insKvsRes = InstanceSpecifier::Create("KeyValueStorage2");
    ASSERT_RESULT_SUCCESS(insKvsRes);
    InstanceSpecifier insKvs = insKvsRes.Value();

    // Check that KeyValueStorage2 is not yet installed
    EXPECT_RESULT_VALUE_EQ(GetCurrentKeyValueStorageSize(insKvs), 0ul);

    // Install the manifest
    Result<SharedHandle<KeyValueStorage>> kvsRes = OpenKeyValueStorage(insKvs);
    ASSERT_RESULT_SUCCESS(kvsRes);

    // Remaining stuff has to be done in run.sh which also has to call Part2
}

/// @brief ``GetCurrentKeyValueStorageSize()`` is called on a filled KeyValueStorage with an existing backup:
///        Part2: Install manifest2 and check size
TEST(BtGetCurrentKeyValueStorageSize, S8P2_FilledKvsWBackup_CheckBackupCreated)
{
    // Create instance specifier
    Result<InstanceSpecifier> insKvsRes = InstanceSpecifier::Create("KeyValueStorage2");
    ASSERT_RESULT_SUCCESS(insKvsRes);
    InstanceSpecifier insKvs = insKvsRes.Value();

    // Verify the size of KeyValueStorage2 before opening it again
    EXPECT_RESULT_VALUE_EQ(GetCurrentKeyValueStorageSize(insKvs), 12288UL);

    // Install the new manifest, creating the backup
    Result<SharedHandle<KeyValueStorage>> kvsRes = OpenKeyValueStorage(insKvs);
    ASSERT_RESULT_SUCCESS(kvsRes);
    SharedHandle<KeyValueStorage> kvs = kvsRes.Value();

    // Check that the backup directory exists
    ASSERT_TRUE(Filesystem::PathExists(baseLocationKvs + "/kvs2/backup"));

    // Check that the content of the storage is correct
    ASSERT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(-127));
    ASSERT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(-32767));
    ASSERT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(-100000));
    ASSERT_RESULT_VALUE_EQ(kvs->GetValue<float>("Key7_float"), float(100.23456));
    ASSERT_RESULT_VALUE_EQ(kvs->GetValue<double>("Key8_double"), double(400.345647368568));
    ASSERT_RESULT_VALUE_EQ(kvs->GetValue<bool>("Key9_bool"), true);
    ASSERT_RESULT_VALUE_EQ(kvs->GetValue<String>("Key10_string"), String("Prenom Nom"));

    // Return the new size of KVS2
    EXPECT_RESULT_VALUE_EQ(GetCurrentKeyValueStorageSize(insKvs), 20480UL);
}

/// @brief ``GetCurrentKeyValueStorageSize()`` is called on a filled KeyValueStorage with a removed backup
///        Part3: Reopen with manifest2
TEST(BtGetCurrentKeyValueStorageSize, S8P3_FilledKvsWBackup_CheckBackupRemoved)
{
    // Create instance specifier
    Result<InstanceSpecifier> insKvsRes = InstanceSpecifier::Create("KeyValueStorage2");
    ASSERT_RESULT_SUCCESS(insKvsRes);
    InstanceSpecifier insKvs = insKvsRes.Value();

    // Verify the size of KeyValueStorage2 before opening it again
    EXPECT_RESULT_VALUE_EQ(GetCurrentKeyValueStorageSize(insKvs), 20480UL);

    // Reopen KeyValueStorage2, removing the backup
    ASSERT_RESULT_SUCCESS(OpenKeyValueStorage(insKvs));

    // Check the size of KeyValueStorage2 after the backup has been removed
    EXPECT_RESULT_VALUE_EQ(GetCurrentKeyValueStorageSize(insKvs), 12288UL);
}

/// @brief Parameterized Test for S4 to S7
TEST_P(BtGetCurrentKeyValueStorageSizeParam, paramTest01)
{
    testParameters config = GetParam();

    Result<InstanceSpecifier> insKvsRes = InstanceSpecifier::Create(config.kvsName);
    ASSERT_RESULT_SUCCESS(insKvsRes);
    InstanceSpecifier insKvs = insKvsRes.Value();

    // Get the size of the KeyValueStorage
    EXPECT_RESULT_VALUE_EQ(GetCurrentKeyValueStorageSize(insKvs), config.sizeInitial);

    // Open KeyValueStorage
    Result<SharedHandle<KeyValueStorage>> kvsResult = OpenKeyValueStorage(insKvs);
    ASSERT_RESULT_SUCCESS(kvsResult);

    SharedHandle<KeyValueStorage> kvs = kvsResult.Value();

    // Get the size of the opened KeyValueStorage
    EXPECT_RESULT_VALUE_EQ(GetCurrentKeyValueStorageSize(insKvs), config.sizeAfterOpen);

    // Modify Key content
    ASSERT_RESULT_SUCCESS(kvs->SetValue("Key10_string", String("This is now a longer string!")));
    ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());

    // Get the size of KeyValueStorage
    EXPECT_RESULT_VALUE_EQ(GetCurrentKeyValueStorageSize(insKvs), config.sizeAfterModifiedKVP);

    // Add new Keys

    ASSERT_RESULT_SUCCESS(kvs->SetValue("Key11_string", String("Cupidatat dolore labore anim consequat duis ullamco.")));
    ASSERT_RESULT_SUCCESS(kvs->SetValue("Key12_string",
                                        String("Sunt amet enim ullamco est do minim laboris incididunt occaecat fugiat "
                                               "labore ut nostrud amet.")));
    ASSERT_RESULT_SUCCESS(kvs->SetValue(
        "Key12_string", String("Irure cillum non ullamco laborum Lorem ea occaecat est aliqua tempor cillum.")));
    ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());

    // Get the size of KeyValueStorage
    EXPECT_RESULT_VALUE_EQ(GetCurrentKeyValueStorageSize(insKvs), config.sizeAfterNewKVPs);
}

// Run the parameterized test with the given values
INSTANTIATE_TEST_SUITE_P(Parameterized,
                         BtGetCurrentKeyValueStorageSizeParam,
                         ::testing::Values(testParameters { .scenarioName = "Scenario4",
                                                            .kvsName = "KeyValueStorage2",
                                                            .sizeInitial = 12288,
                                                            .sizeAfterOpen = 12288,
                                                            .sizeAfterModifiedKVP = 12288,
                                                            .sizeAfterNewKVPs = 12288 },
                                           testParameters { .scenarioName = "Scenario5",
                                                            .kvsName = "KeyValueStorage3",
                                                            .sizeInitial = 12296,
                                                            .sizeAfterOpen = 12296,
                                                            .sizeAfterModifiedKVP = 12296,
                                                            .sizeAfterNewKVPs = 12296 },
                                           testParameters { .scenarioName = "Scenario6",
                                                            .kvsName = "KeyValueStorage4",
                                                            .sizeInitial = 24584,
                                                            .sizeAfterOpen = 24584,
                                                            .sizeAfterModifiedKVP = 24584,
                                                            .sizeAfterNewKVPs = 24584 },
                                           testParameters { .scenarioName = "Scenario7",
                                                            .kvsName = "KeyValueStorage5",
                                                            .sizeInitial = 24576,
                                                            .sizeAfterOpen = 24576,
                                                            .sizeAfterModifiedKVP = 24576,
                                                            .sizeAfterNewKVPs = 24576 }),
                         [](const ::testing::TestParamInfo<BtGetCurrentKeyValueStorageSizeParam::ParamType>& info) {
                             return info.param.scenarioName;
                         });

int
main(int argc, char** argv)
{
    // As we use multiple test classes this cannot go to SetUpTestSuite and TearDownTestSuite
    // (would be done for each test class which is not possible due to init/deinit)

    // Set env variables for logging parameters
    TestUtils::setBtLoggingParameters("BtGetCurrentKeyValueStorageSize");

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
