/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/core/initialization.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include "tests/common/PersistencyElementSetup.h"
#include "tests/common/RandomData.h"
#include "tests/common/TestUtils.h"

#include <gtest/gtest.h>

#include <iostream>
#include <string>

using namespace ara::per;
using namespace ara::core;

const std::string locationKvs1UserData { "/opt/vrte/apps/BtRecoverKeyValueStorage/var/kvs1/user_data/" };
const std::string locationKvs2UserData { "/opt/vrte/apps/BtRecoverKeyValueStorage/var/kvs2/user_data/" };
const std::string locationKvs3UserData { "/opt/vrte/apps/BtRecoverKeyValueStorage/var/kvs3/user_data/" };

//-----------------------------------------------------------------------------------------------------------------------------------

class BtRecoverKeyValueStorage : public ::testing::Test
{
public:
    static void
    SetUpTestSuite() noexcept
    {
        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtRecoverKeyValueStorage");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifiers
        Result<InstanceSpecifier> insKvs1Res = InstanceSpecifier::Create("KeyValueStorage1");
        Result<InstanceSpecifier> insKvsUnknownRes = InstanceSpecifier::Create("KVS_unknown");
        ASSERT_RESULT_SUCCESS(insKvs1Res);
        ASSERT_RESULT_SUCCESS(insKvsUnknownRes);
        insKvs1 = std::make_unique<InstanceSpecifier>(insKvs1Res.Value());
        insKvsUnknown = std::make_unique<InstanceSpecifier>(insKvsUnknownRes.Value());
    }

    static void
    TearDownTestSuite() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());
    }

    ara::core::String corruptedContent;
    static std::unique_ptr<InstanceSpecifier> insKvs1;
    static std::unique_ptr<InstanceSpecifier> insKvsUnknown;

    static std::string
    createKeyName(int index)
    {
        char nameBuffer[32];
        snprintf(nameBuffer, sizeof(nameBuffer), "Key%d_test_string", index);
        nameBuffer[sizeof(nameBuffer) - 1] = 0;  // terminate string unconditionally
        return std::string(nameBuffer);
    }

    void
    corruptFilesFS(bool master, bool crc, int redundantFilesCount, ara::core::String filename)
    {
        std::vector<std::string> corruptFilesList;

        if (crc)
        {
            BinaryHelper::CorruptFile(PersistencyElementSetupHelper::ComputePerMetaFileCrcPath(filename.c_str()));
        }

        if (master)
        {
            corruptFilesList.push_back(PersistencyElementSetupHelper::ComputePerMasterFilePath(filename.c_str()));
        }

        for (auto i = 1; i <= redundantFilesCount; ++i)
        {
            corruptFilesList.push_back(
                PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(filename.c_str(), std::to_string(i)));
        }

        // corrupt the data
        for (uint32_t i = 0; i < corruptFilesList.size(); ++i)
        {
            Filesystem::CorruptFile(corruptFilesList.at(i));
        }
        corruptedContent = Filesystem::ReadWithWsFromFile(corruptFilesList.at(0));
    }

    void
    corruptFilesRnd(bool master, bool crc, int redundantFilesCount, ara::core::String filename)
    {
        std::vector<std::string> corruptFilesList;

        if (crc)
        {
            BinaryHelper::CorruptFile(PersistencyElementSetupHelper::ComputePerMetaFileCrcPath(filename.c_str()));
        }

        if (master)
        {
            corruptFilesList.push_back(PersistencyElementSetupHelper::ComputePerMasterFilePath(filename.c_str()));
        }

        for (auto i = 1; i <= redundantFilesCount; ++i)
        {
            corruptFilesList.push_back(
                PersistencyElementSetupHelper::ComputePerMetaFileRedundantPath(filename.c_str(), std::to_string(i)));
        }

        // corrupt the data
        for (uint32_t i = 0; i < corruptFilesList.size(); ++i)
        {
            CorruptFileRnd(corruptFilesList.at(i));
        }
        corruptedContent = Filesystem::ReadWithWsFromFile(corruptFilesList.at(0));
    }

    void
    CorruptFileRnd(const std::string& filename)
    {
        std::string contents = ReadFromFile(filename);
        auto size = contents.size();
        contents = RandomData::GenerateRandomString(size);
        WriteToFile(filename, contents);
    }

    void
    WriteToFile(const std::string& filename, const std::string& content)
    {
        std::fstream file;
        file.open(filename, std::fstream::out | std::fstream::trunc);
        file << content;
        file.close();
    }

    std::string
    ReadFromFile(const std::string& filename)
    {
        std::ifstream file(filename);
        std::noskipws(file);  // no skipping of whitespace !!
        std::string contents((std::istream_iterator<char>(file)), std::istream_iterator<char>());
        file.close();
        return contents;
    }
};

std::unique_ptr<InstanceSpecifier> BtRecoverKeyValueStorage::insKvs1;
std::unique_ptr<InstanceSpecifier> BtRecoverKeyValueStorage::insKvsUnknown;

class BtRecoverKeyValueStorageIsolated : public ::testing::Test
{
public:
    static void
    SetUpTestSuite() noexcept
    {
        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtRecoverKeyValueStorage");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifiers
        Result<InstanceSpecifier> insKvs2Res = InstanceSpecifier::Create("KeyValueStorage2");
        ASSERT_RESULT_SUCCESS(insKvs2Res);
        insKvs2 = std::make_unique<InstanceSpecifier>(insKvs2Res.Value());
        Result<InstanceSpecifier> insKvs3Res = InstanceSpecifier::Create("KeyValueStorage3");
        ASSERT_RESULT_SUCCESS(insKvs3Res);
        insKvs3 = std::make_unique<InstanceSpecifier>(insKvs3Res.Value());
    }

    static void
    TearDownTestSuite() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());
    }

    ara::core::String corruptedContent;
    static std::unique_ptr<InstanceSpecifier> insKvs2;
    static std::unique_ptr<InstanceSpecifier> insKvs3;
};

std::unique_ptr<InstanceSpecifier> BtRecoverKeyValueStorageIsolated::insKvs2;
std::unique_ptr<InstanceSpecifier> BtRecoverKeyValueStorageIsolated::insKvs3;

/// @brief RecoverKeyValueStorage() is called on non existing storage
TEST_F(BtRecoverKeyValueStorage, S1_WrongInstanceSpecifier)
{
    // Try to recover KeyValueStorage for non existing storage
    EXPECT_RESULT_ERRORCODE_EQ(RecoverKeyValueStorage(*insKvsUnknown), PerErrc::kStorageNotFound);
}

/// @brief RecoverKeyValueStorage() is called on an already opened storage
TEST_F(BtRecoverKeyValueStorage, S2_KVSInUse)
{
    // Open KeyValueStorage
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
    ASSERT_RESULT_SUCCESS(open);

    // Try to recover KeyValueStorage for already opened storage
    EXPECT_RESULT_ERRORCODE_EQ(RecoverKeyValueStorage(*insKvs1), PerErrc::kResourceBusy);
}

/// @brief RecoverKeyValueStorage() recovers the storage which has corrupted Redundancy file
TEST_F(BtRecoverKeyValueStorage, S3_CorruptAllRedundantFiles)
{
    {
        // Open KeyValueStorage
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);

        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Alter values
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key1_i8", int8_t(0)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key2_i16", int16_t(255)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key3_i32", int32_t(0)));

        ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
    }  // Close KVS

    // Corrupt all the redundant files. master and crc files are valid
    corruptFilesFS(false, false, 3, locationKvs1UserData);

    // try to read after corruption Read should succeed, as implicit recovery will succeed
    // But this will not persist the change
    {
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);

        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Try reading after corruption
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(0));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(255));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(0));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<float>("Key7_float"), float(100.23456));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<double>("Key8_double"), double(400.345647368568));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<bool>("Key9_bool"), true);
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<String>("Key10_string"), String("Prenom Nom"));
    }

    // Recover the KeyValueStorage and if original data is restored after corruption
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs1));
    {
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);

        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Check that the KVS content is as expected
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(0));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(255));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(0));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<float>("Key7_float"), float(100.23456));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<double>("Key8_double"), double(400.345647368568));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<bool>("Key9_bool"), true);
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<String>("Key10_string"), String("Prenom Nom"));
    }
}

/// @brief RecoverKeyValueStorage() recovers the storage which has corrupted CRC and Master file
TEST_F(BtRecoverKeyValueStorage, S4_CorruptMasterAndCrcFiles)
{
    {
        // Open KeyValueStorage
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);

        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Alter values
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key1_i8", int8_t(1)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key2_i16", int16_t(15)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key3_i32", int32_t(1)));

        // Sync the changes
        ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
    }

    // Corrupt master and crc files. All the redundant files are valid
    corruptFilesFS(true, true, 0, locationKvs1UserData);

    // try to read after corruption Read should succeed, as implicit recovery will succeed
    // But this will not persist the change
    {
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);

        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Try reading after corruption
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(1));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(15));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(1));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<float>("Key7_float"), float(100.23456));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<double>("Key8_double"), double(400.345647368568));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<bool>("Key9_bool"), true);
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<String>("Key10_string"), String("Prenom Nom"));
    }

    // Recover the KeyValueStorage and check if original data is restored after corruption
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs1));
    {
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);

        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Check that the KVS content is as expected
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(1));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(15));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(1));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<float>("Key7_float"), float(100.23456));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<double>("Key8_double"), double(400.345647368568));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<bool>("Key9_bool"), true);
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<String>("Key10_string"), String("Prenom Nom"));
    }
}

/// @brief RecoverKeyValueStorage() recovers the storage which has corrupted Master and one Redundancy file
TEST_F(BtRecoverKeyValueStorage, S5_CorruptMasterAndOneRedundantFiles)
{
    {
        // Open KeyValueStorage
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);

        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Alter values
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key1_i8", int8_t(0)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key2_i16", int16_t(255)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key3_i32", int32_t(0)));

        ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
    }

    // Corrupt master and one of redundant files. crc and all the redundant files but one are valid
    corruptFilesFS(true, false, 1, locationKvs1UserData);

    // try to read after corruption Read should succeed, as implicit recovery will succeed
    // But this will not persist the change
    {
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);

        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Try reading after corruption
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(0));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(255));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(0));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<float>("Key7_float"), float(100.23456));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<double>("Key8_double"), double(400.345647368568));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<bool>("Key9_bool"), true);
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<String>("Key10_string"), String("Prenom Nom"));
    }

    // Recover the KeyValueStorage and check if original data is restored after corruption
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs1));
    {
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);

        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Check that the KVS content is as expected
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(0));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(255));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(0));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<float>("Key7_float"), float(100.23456));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<double>("Key8_double"), double(400.345647368568));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<bool>("Key9_bool"), true);
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<String>("Key10_string"), String("Prenom Nom"));
    }
}

/// @brief RecoverKeyValueStorage() recovers the storage which has corrupted Redundancy, CRC and Master files
TEST_F(BtRecoverKeyValueStorage, S6_CorruptMasterAndCrcAndAllRedundantFiles)
{
    ara::core::Vector<ara::core::String> keysInitValueVal;
    const ara::core::String prenomNom = "Prenom Nom";

    {
        // Open KeyValueStorage
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);

        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Get keys with initial value
        auto keysInitValueRes = kvs->GetAllKeys();
        ASSERT_TRUE(keysInitValueRes);
        keysInitValueVal = keysInitValueRes.Value();
        ASSERT_EQ(keysInitValueVal.size(), 7);

        // Check values
        ASSERT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(0));
        ASSERT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(255));
        ASSERT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(0));
        ASSERT_RESULT_VALUE_EQ(kvs->GetValue<float>("Key7_float"), float(100.23456));
        ASSERT_RESULT_VALUE_EQ(kvs->GetValue<double>("Key8_double"), double(400.345647368568));
        ASSERT_RESULT_VALUE_EQ(kvs->GetValue<bool>("Key9_bool"), true);
        ASSERT_RESULT_VALUE_EQ(kvs->GetValue<String>("Key10_string"), prenomNom);

        // Set new keys
        ara::core::String teststr(500, 'a');
        int index = 11;
        for (int j = 0; j < 35; ++j)
        {
            auto keyName = createKeyName(index++);
            ASSERT_RESULT_SUCCESS(kvs->SetValue(keyName, teststr));
        }
        ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
    }

    // Corrupt master, crc and all the redundant files
    corruptFilesRnd(true, true, 3, locationKvs1UserData);

    // Try reading after corruption
    {
        EXPECT_RESULT_ERRORCODE_EQ(OpenKeyValueStorage(*insKvs1), PerErrc::kValidationFailed);
    }

    // Recover the KeyValueStorage and check if original data is restored after corruption
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs1));
    {
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);

        SharedHandle<KeyValueStorage> kvs = open.Value();

        auto keysRecoveredRes = kvs->GetAllKeys();
        ASSERT_TRUE(keysRecoveredRes);
        auto keysRecoveredVal = keysRecoveredRes.Value();

        ASSERT_EQ(keysInitValueVal.size(), keysRecoveredVal.size());
        for (int j = 0; j < keysRecoveredVal.size(); ++j)
        {
            ASSERT_EQ(keysInitValueVal[j], keysRecoveredVal[j]);
        }

        ASSERT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(-127));
        ASSERT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(-32767));
        ASSERT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(-100000));
        ASSERT_RESULT_VALUE_EQ(kvs->GetValue<float>("Key7_float"), float(100.23456));
        ASSERT_RESULT_VALUE_EQ(kvs->GetValue<double>("Key8_double"), double(400.345647368568));
        ASSERT_RESULT_VALUE_EQ(kvs->GetValue<bool>("Key9_bool"), true);
        ASSERT_RESULT_VALUE_EQ(kvs->GetValue<String>("Key10_string"), prenomNom);
    }
}

/// @brief A test scenario to run separately to install KeyValueStorage2 for the next tests
TEST_F(BtRecoverKeyValueStorageIsolated, InstallKeyValueStorage2)
{
    // Open KeyValueStorage2 to install it
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs2);
    ASSERT_RESULT_SUCCESS(open);
    SharedHandle<KeyValueStorage> kvs = open.Value();

    // Set new values to the key-value pairs
    ASSERT_RESULT_SUCCESS(kvs->SetValue<int8_t>("Key1_i8", int8_t(111)));
    ASSERT_RESULT_SUCCESS(kvs->SetValue<int16_t>("Key2_i16", int16_t(222)));
    ASSERT_RESULT_SUCCESS(kvs->SetValue<int32_t>("Key3_i32", int32_t(333)));
    ASSERT_RESULT_SUCCESS(kvs->SetValue<int32_t>("NewKey", int32_t(444)));
    ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
}

/// @brief A test scenario to run separately to install KeyValueStorage3 for the next tests
TEST_F(BtRecoverKeyValueStorageIsolated, InstallKeyValueStorage3)
{
    // Open KeyValueStorage3 to install it
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs3);
    ASSERT_RESULT_SUCCESS(open);
    SharedHandle<KeyValueStorage> kvs = open.Value();

    // Set new values to the key-value pairs
    ASSERT_RESULT_SUCCESS(kvs->SetValue<int8_t>("Key1_i8", int8_t(111)));
    ASSERT_RESULT_SUCCESS(kvs->SetValue<int16_t>("Key2_i16", int16_t(222)));
    ASSERT_RESULT_SUCCESS(kvs->SetValue<int32_t>("Key3_i32", int32_t(333)));
    ASSERT_RESULT_SUCCESS(kvs->SetValue<int32_t>("NewKey", int32_t(444)));
    ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
}

/// @brief RecoverKeyValueStorage() is called on a CRC only storage where the crc file is removed before opening the storage
TEST_F(BtRecoverKeyValueStorageIsolated, S7_RemoveCrcFileBeforeOpen_CrcOnlyKvs)
{
    // Delete the crc file from the filesystem using a non-ara::per function
    std::string crcFilePath { locationKvs2UserData + "/crc" };
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(crcFilePath));

    // Recover KeyValueStorage2
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs2));

    // Check that KeyValueStorage2 content has been reset to initial values
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs2);
    ASSERT_RESULT_SUCCESS(open);
    SharedHandle<KeyValueStorage> kvs = open.Value();
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(1));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(2));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(3));
    EXPECT_RESULT_ERRORCODE_EQ(kvs->GetValue<int32_t>("NewKey"), PerErrc::kKeyNotFound);
}

/// @brief RecoverKeyValueStorage() is called on a CRC only storage where the crc file is removed after opening the storage
TEST_F(BtRecoverKeyValueStorageIsolated, S8_RemoveCrcFileAfterOpen_CrcOnlyKvs)
{
    {
        // Open KeyValueStorage2 to install it
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs2);
        ASSERT_RESULT_SUCCESS(open);
        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Set new values to the key-value pairs
        ASSERT_RESULT_SUCCESS(kvs->SetValue<int8_t>("Key1_i8", int8_t(111)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue<int16_t>("Key2_i16", int16_t(222)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue<int32_t>("Key3_i32", int32_t(333)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue<int32_t>("NewKey", int32_t(444)));
        ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
    }  // Close KeyValueStorage2

    // Delete the crc file from the filesystem using a non-ara::per function
    std::string crcFilePath { locationKvs2UserData + "/crc" };
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(crcFilePath));

    // Recover KeyValueStorage2
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs2));

    // Check that KeyValueStorage2 content has been reset to initial values
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs2);
    ASSERT_RESULT_SUCCESS(open);
    SharedHandle<KeyValueStorage> kvs = open.Value();
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(1));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(2));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(3));
    EXPECT_RESULT_ERRORCODE_EQ(kvs->GetValue<int32_t>("NewKey"), PerErrc::kKeyNotFound);
}

/// @brief RecoverKeyValueStorage() is called on a CRC only storage where the user_data directory is removed before opening the storage
TEST_F(BtRecoverKeyValueStorageIsolated, S9_RemoveUserDataBeforeOpen_CrcOnlyKvs)
{
    // Delete the user_data directory on the filesystem
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(locationKvs2UserData));

    // Recover KeyValueStorage2
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs2));

    // Check that KeyValueStorage2 content has been reset to initial values
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs2);
    ASSERT_RESULT_SUCCESS(open);
    SharedHandle<KeyValueStorage> kvs = open.Value();
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(1));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(2));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(3));
    EXPECT_RESULT_ERRORCODE_EQ(kvs->GetValue<int32_t>("NewKey"), PerErrc::kKeyNotFound);
}

/// @brief RecoverKeyValueStorage() is called on a CRC only storage where the user_data directory is removed after opening the storage
TEST_F(BtRecoverKeyValueStorageIsolated, S10_RemoveUserDataAfterOpen_CrcOnlyKvs)
{
    {
        // Open KeyValueStorage2 to install it
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs2);
        ASSERT_RESULT_SUCCESS(open);
        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Set new values to the key-value pairs
        ASSERT_RESULT_SUCCESS(kvs->SetValue<int8_t>("Key1_i8", int8_t(111)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue<int16_t>("Key2_i16", int16_t(222)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue<int32_t>("Key3_i32", int32_t(333)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue<int32_t>("NewKey", int32_t(444)));
        ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
    }  // Close KeyValueStorage2

    // Delete the user_data directory on the filesystem
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(locationKvs2UserData));

    // Recover KeyValueStorage2
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs2));

    // Check that KeyValueStorage2 content has been reset to initial values
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs2);
    ASSERT_RESULT_SUCCESS(open);
    SharedHandle<KeyValueStorage> kvs = open.Value();
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(1));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(2));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(3));
    EXPECT_RESULT_ERRORCODE_EQ(kvs->GetValue<int32_t>("NewKey"), PerErrc::kKeyNotFound);
}

/// @brief RecoverKeyValueStorage() is called on a CRC and MooN storage where the crc file is removed before opening the storage
TEST_F(BtRecoverKeyValueStorageIsolated, S11_RemoveCrcFileBeforeOpen_CrcAndMoonKvs)
{
    // Delete the crc file from the filesystem using a non-ara::per function
    std::string crcFilePath { locationKvs3UserData + "crc" };
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(crcFilePath));

    // Recover KeyValueStorage3
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs3));

    // Check that KeyValueStorage3 content was recovered
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs3);
    ASSERT_RESULT_SUCCESS(open);
    SharedHandle<KeyValueStorage> kvs = open.Value();
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(111));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(222));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(333));
}

/// @brief RecoverKeyValueStorage() recovers a CRC and MooN storage where the crc file is removed after opening the storage
TEST_F(BtRecoverKeyValueStorageIsolated, S12_RemoveCrcFileAfterOpen_CrcAndMoonKvs)
{
    {
        // Open KeyValueStorage3 to install it
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs3);
        ASSERT_RESULT_SUCCESS(open);
        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Set new values to the key-value pairs
        ASSERT_RESULT_SUCCESS(kvs->SetValue<int8_t>("Key1_i8", int8_t(111)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue<int16_t>("Key2_i16", int16_t(222)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue<int32_t>("Key3_i32", int32_t(333)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue<int32_t>("NewKey", int32_t(444)));
        ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
    }  // Close KeyValueStorage3

    // Delete the crc file from the filesystem using a non-ara::per function
    std::string crcFilePath { locationKvs3UserData + "crc" };
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(crcFilePath));

    // Recover KeyValueStorage3
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs3));

    // Check that KeyValueStorage3 content was recovered
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs3);
    ASSERT_RESULT_SUCCESS(open);
    SharedHandle<KeyValueStorage> kvs = open.Value();
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(111));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(222));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(333));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("NewKey"), int32_t(444));
}

/// @brief RecoverKeyValueStorage() recovers a CRC and MooN storage where the user_data directory is removed before opening the storage
TEST_F(BtRecoverKeyValueStorageIsolated, S13_RemoveUserDataBeforeOpen_CrcAndMoonKvs)
{
    // Delete the user_data directory on the filesystem
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(locationKvs3UserData));

    // Recover KeyValueStorage3
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs3));

    // Check that KeyValueStorage3 content has been reset to initial values
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs3);
    ASSERT_RESULT_SUCCESS(open);
    SharedHandle<KeyValueStorage> kvs = open.Value();
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(100));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(200));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(300));
    EXPECT_RESULT_ERRORCODE_EQ(kvs->GetValue<int32_t>("NewKey"), PerErrc::kKeyNotFound);
}

/// @brief RecoverKeyValueStorage() recovers a CRC and MooN storage where the user_data directory is removed after opening the storage
TEST_F(BtRecoverKeyValueStorageIsolated, S14_RemoveUserDataAfterOpen_CrcAndMoonKvs)
{
    {
        // Open KeyValueStorage3 to install it
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs3);
        ASSERT_RESULT_SUCCESS(open);
        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Set new values to the key-value pairs
        ASSERT_RESULT_SUCCESS(kvs->SetValue<int8_t>("Key1_i8", int8_t(111)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue<int16_t>("Key2_i16", int16_t(222)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue<int32_t>("Key3_i32", int32_t(333)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue<int32_t>("NewKey", int32_t(444)));
        ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
    }  // Close KeyValueStorage3

    // Delete the user_data directory on the filesystem
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(locationKvs3UserData));

    // Recover KeyValueStorage3
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs3));

    // Check that KeyValueStorage3 content has been reset to initial values
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs3);
    ASSERT_RESULT_SUCCESS(open);
    SharedHandle<KeyValueStorage> kvs = open.Value();
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(100));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(200));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(300));
    EXPECT_RESULT_ERRORCODE_EQ(kvs->GetValue<int32_t>("NewKey"), PerErrc::kKeyNotFound);
}

int
main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}