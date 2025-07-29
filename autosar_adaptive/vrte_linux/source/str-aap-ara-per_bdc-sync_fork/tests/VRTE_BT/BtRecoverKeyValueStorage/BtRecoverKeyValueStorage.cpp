/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/core/initialization.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include "tests/common/PersistencyElementSetup.h"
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
    SetUpTestCase() noexcept
    {
        // Set env variables for logging parameters
        TestUtils::setBtLoggingParameters("BtRecoverKeyValueStorage");

        // Initialize
        ASSERT_RESULT_SUCCESS(Initialize());

        // Create instance specifiers
        Result<InstanceSpecifier> insKvs1Res = InstanceSpecifier::Create("KeyValueStorage1");
        Result<InstanceSpecifier> insKvs2Res = InstanceSpecifier::Create("KeyValueStorage2");
        Result<InstanceSpecifier> insKvs3Res = InstanceSpecifier::Create("KeyValueStorage3");
        Result<InstanceSpecifier> insKvsUnknownRes = InstanceSpecifier::Create("KVS_unknown");
        ASSERT_RESULT_SUCCESS(insKvs1Res);
        ASSERT_RESULT_SUCCESS(insKvs2Res);
        ASSERT_RESULT_SUCCESS(insKvs3Res);
        ASSERT_RESULT_SUCCESS(insKvsUnknownRes);
        insKvs1 = std::make_unique<InstanceSpecifier>(insKvs1Res.Value());
        insKvs2 = std::make_unique<InstanceSpecifier>(insKvs2Res.Value());
        insKvs3 = std::make_unique<InstanceSpecifier>(insKvs3Res.Value());
        insKvsUnknown = std::make_unique<InstanceSpecifier>(insKvsUnknownRes.Value());
    }

    static void
    TearDownTestCase() noexcept
    {
        // Deinitialize
        ASSERT_RESULT_SUCCESS(Deinitialize());
    }

    ara::core::String corruptedContent;
    static std::unique_ptr<InstanceSpecifier> insKvs1;
    static std::unique_ptr<InstanceSpecifier> insKvs2;
    static std::unique_ptr<InstanceSpecifier> insKvs3;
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
    corruptFile(bool master, bool crc, int redundantFilesCount, ara::core::String filename)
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
    corruptFileEnd(bool master, bool crc, int redundantFilesCount, ara::core::String filename)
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
            CorruptFileEnds(corruptFilesList.at(i));
        }
        corruptedContent = Filesystem::ReadWithWsFromFile(corruptFilesList.at(0));
    }

    void
    CorruptFileEnds(const std::string& filename)
    {
        std::string contents = ReadFromFileEnd(filename);
        std::cout << "size of contents for file '" << filename << "': " << contents.size() << std::endl;
        auto size = contents.size();
        contents.insert(4097, filename);
        contents.resize(size);
        WriteToFileEnd(filename, contents);
    }

    void
    WriteToFileEnd(const std::string& filename, const std::string& content)
    {
        std::fstream file;
        file.open(filename, std::fstream::out | std::fstream::trunc);
        file << content;
        file.close();
    }

    std::string
    ReadFromFileEnd(const std::string& filename)
    {
        std::ifstream file(filename);
        std::noskipws(file);  // no skipping of whitespace !!
        std::string contents((std::istream_iterator<char>(file)), std::istream_iterator<char>());
        file.close();
        return contents;
    }
};

std::unique_ptr<InstanceSpecifier> BtRecoverKeyValueStorage::insKvs1;
std::unique_ptr<InstanceSpecifier> BtRecoverKeyValueStorage::insKvs2;
std::unique_ptr<InstanceSpecifier> BtRecoverKeyValueStorage::insKvs3;
std::unique_ptr<InstanceSpecifier> BtRecoverKeyValueStorage::insKvsUnknown;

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
    corruptFile(false, false, 3, locationKvs1UserData);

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
    corruptFile(true, true, 0, locationKvs1UserData);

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
    corruptFile(true, false, 1, locationKvs1UserData);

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
    Result<ara::core::Vector<ara::core::String>> KvsPairs = Result<ara::core::Vector<ara::core::String>>::FromValue();
    ara::core::Vector<ara::core::String> KvsKeys;

    {
        // Open KeyValueStorage
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs1);
        ASSERT_RESULT_SUCCESS(open);

        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Set new keys and get all keys
        ara::core::String teststr(500, 'a');
        int index = 11;
        for (int j = 0; j < 35; ++j)
        {
            auto keyName = createKeyName(index++);
            ASSERT_RESULT_SUCCESS(kvs->SetValue(keyName, teststr));
        }
        ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());

        KvsPairs = kvs->GetAllKeys();
        ASSERT_RESULT_SUCCESS(KvsPairs);
        std::cout << "keys at beginning: " << KvsPairs.Value() << std::endl;
    }

    // Corrupt master, crc and all the redundant files
    corruptFileEnd(true, true, 3, locationKvs1UserData);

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

        auto kvsPairs = kvs->GetAllKeys();
        ASSERT_RESULT_SUCCESS(kvsPairs);
        std::cout << "kvsPairs: " << kvsPairs.Value() << std::endl;

        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(-127));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(-32767));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(-100000));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<float>("Key7_float"), float(100.23456));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<double>("Key8_double"), double(400.345647368568));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<bool>("Key9_bool"), true);
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<String>("Key10_string"), String("Prenom Nom"));
    }
}

/// @brief A test scenario to run separately to install KeyValueStorage2 for the next tests
TEST_F(BtRecoverKeyValueStorage, RunIsolated_InstallKeyValueStorage2)
{
    // Open KeyValueStorage2 to install it
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs2);
    ASSERT_RESULT_SUCCESS(open);
    SharedHandle<KeyValueStorage> kvs = open.Value();

    // Check the content
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(1));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(2));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(3));
}

/// @brief A test scenario to run separately to install KeyValueStorage3 for the next tests
TEST_F(BtRecoverKeyValueStorage, RunIsolated_InstallKeyValueStorage3)
{
    // Open KeyValueStorage3 to install it
    Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs3);
    ASSERT_RESULT_SUCCESS(open);
    SharedHandle<KeyValueStorage> kvs = open.Value();

    // Add new values to key-value pairs
    ASSERT_RESULT_SUCCESS(kvs->SetValue("Key1_i8", int8_t(100)));
    ASSERT_RESULT_SUCCESS(kvs->SetValue("Key2_i16", int16_t(200)));
    ASSERT_RESULT_SUCCESS(kvs->SetValue("Key3_i32", int32_t(300)));
    ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());

    // Check the content
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(100));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(200));
    EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(300));
}

/// @brief RecoverKeyValueStorage() recovers a storage where the crc file is removed before opening the storage
TEST_F(BtRecoverKeyValueStorage, S7_RunIsolated_RemoveCrcFileBeforeOpen_CrcOnlyKvs)
{
    // Delete the CRC file on the filesystem
    std::string crcFilePath { locationKvs2UserData + "/crc" };
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(crcFilePath));

    // Attempt to open KeyValueStorage2
    Result<SharedHandle<KeyValueStorage>> kvsRes = OpenKeyValueStorage(*insKvs2);
    ASSERT_RESULT_ERRORCODE_EQ(kvsRes, PerErrc::kIntegrityCorrupted);

    // Recover KeyValueStorage2 and check if original data is restored after corruption
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs2));
    {
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs2);
        ASSERT_RESULT_SUCCESS(open);

        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Check that the KVS content is as expected
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(1));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(2));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(3));
    }
}

/// @brief RecoverKeyValueStorage() recovers a storage where the crc file is removed after opening the storage
TEST_F(BtRecoverKeyValueStorage, S8_RunIsolated_RemoveCrcFileAfterOpen_CrcOnlyKvs)
{
    {
        // Open KeyValueStorage2 to verify that the integrity is intact
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs2);
        ASSERT_RESULT_SUCCESS(open);
    }  // Close KeyValueStorage2

    // Delete the CRC file on the filesystem
    std::string crcFilePath { locationKvs2UserData + "/crc" };
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(crcFilePath));

    // Recover KeyValueStorage2 and check if original data is restored after corruption
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs2));
    {
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs2);
        ASSERT_RESULT_SUCCESS(open);
        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Check that the KVS content is as expected
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(1));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(2));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(3));
    }
}

/// @brief RecoverKeyValueStorage() recovers a storage where the user_data directory is removed before opening the storage
TEST_F(BtRecoverKeyValueStorage, S9_RunIsolated_RemoveUserDataBeforeOpen_CrcOnlyKvs)
{
    // Delete the user_data directory on the filesystem
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(locationKvs2UserData));

    // Attempt to open KeyValueStorage2
    Result<SharedHandle<KeyValueStorage>> kvsRes = OpenKeyValueStorage(*insKvs2);
    ASSERT_RESULT_ERRORCODE_EQ(kvsRes, PerErrc::kIntegrityCorrupted);

    // Call RecoverKeyValueStorage on KeyValueStorage2
    auto recoverRes = RecoverKeyValueStorage(*insKvs2);
    ASSERT_RESULT_ERRORCODE_EQ(recoverRes, PerErrc::kExtRecoveryFailed);
}

/// @brief RecoverKeyValueStorage() recovers a storage where the user_data directory is removed after opening the storage
TEST_F(BtRecoverKeyValueStorage, S10_RunIsolated_RemoveUserDataAfterOpen_CrcOnlyKvs)
{
    {
        // Open KeyValueStorage2 to verify that the integrity is intact
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs2);
        ASSERT_RESULT_SUCCESS(open);
    }  // Close KeyValueStorage2

    // Delete the user_data directory on the filesystem
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(locationKvs2UserData));

    // Call RecoverKeyValueStorage on KeyValueStorage2
    auto recoverRes = RecoverKeyValueStorage(*insKvs2);
    ASSERT_RESULT_ERRORCODE_EQ(recoverRes, PerErrc::kExtRecoveryFailed);
}

/// @brief RecoverKeyValueStorage() recovers a storage where the crc file is removed before opening the storage
TEST_F(BtRecoverKeyValueStorage, S11_RunIsolated_RemoveCrcFileBeforeOpen_CrcAndMoonKvs)
{
    // Delete the CRC file on the filesystem
    std::string crcFilePath { locationKvs3UserData + "crc" };
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(crcFilePath));

    // Attempt to open KeyValueStorage3
    Result<SharedHandle<KeyValueStorage>> kvsRes = OpenKeyValueStorage(*insKvs3);
    ASSERT_RESULT_ERRORCODE_EQ(kvsRes, PerErrc::kIntegrityCorrupted);

    // Recover KeyValueStorage3 and check if original data is restored after corruption
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs3));
    {
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs3);
        ASSERT_RESULT_SUCCESS(open);
        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Check that the KVS content is as expected
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(100));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(200));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(300));
    }
}

/// @brief RecoverKeyValueStorage() recovers a storage where the crc file is removed after opening the storage
TEST_F(BtRecoverKeyValueStorage, S12_RunIsolated_RemoveCrcFileAfterOpen_CrcAndMoonKvs)
{
    {
        // Open KeyValueStorage3 to verify that the integrity is intact
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs3);
        ASSERT_RESULT_SUCCESS(open);
        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Add new values to key-value pairs
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key1_i8", int8_t(100)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key2_i16", int16_t(200)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key3_i32", int32_t(300)));
        ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
    }  // Close KeyValueStorage3

    // Delete the CRC file on the filesystem
    std::string crcFilePath { locationKvs3UserData + "crc" };
    ASSERT_TRUE(TestUtils::deleteFileAndVerify(crcFilePath));

    // Recover KeyValueStorage3 and check if original data is restored after corruption
    ASSERT_RESULT_SUCCESS(RecoverKeyValueStorage(*insKvs3));
    {
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs3);
        ASSERT_RESULT_SUCCESS(open);
        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Check that the KVS content is as expected
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int8_t>("Key1_i8"), int8_t(100));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int16_t>("Key2_i16"), int16_t(200));
        EXPECT_RESULT_VALUE_EQ(kvs->GetValue<int32_t>("Key3_i32"), int32_t(300));
    }
}

/// @brief RecoverKeyValueStorage() recovers a storage where the user_data directory is removed before opening the storage
TEST_F(BtRecoverKeyValueStorage, S13_RunIsolated_RemoveUserDataBeforeOpen_CrcAndMoonKvs)
{
    // Delete the user_data directory on the filesystem
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(locationKvs3UserData));

    // Attempt to open KeyValueStorage3
    Result<SharedHandle<KeyValueStorage>> kvsRes = OpenKeyValueStorage(*insKvs3);
    ASSERT_RESULT_ERRORCODE_EQ(kvsRes, PerErrc::kIntegrityCorrupted);

    // Call RecoverKeyValueStorage on KeyValueStorage3
    auto recoverRes = RecoverKeyValueStorage(*insKvs3);
    ASSERT_RESULT_ERRORCODE_EQ(recoverRes, PerErrc::kExtRecoveryFailed);
}

/// @brief RecoverKeyValueStorage() recovers a storage where the user_data directory is removed after opening the storage
TEST_F(BtRecoverKeyValueStorage, S14_RunIsolated_RemoveUserDataAfterOpen_CrcAndMoonKvs)
{
    {
        // Open KeyValueStorage3 to verify that the integrity is intact
        Result<SharedHandle<KeyValueStorage>> open = OpenKeyValueStorage(*insKvs3);
        ASSERT_RESULT_SUCCESS(open);
        SharedHandle<KeyValueStorage> kvs = open.Value();

        // Add new values to key-value pairs
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key1_i8", int8_t(100)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key2_i16", int16_t(200)));
        ASSERT_RESULT_SUCCESS(kvs->SetValue("Key3_i32", int32_t(300)));
        ASSERT_RESULT_SUCCESS(kvs->SyncToStorage());
    }  // Close KeyValueStorage3

    // Delete the user_data directory on the filesystem
    ASSERT_TRUE(TestUtils::deleteDirAndVerify(locationKvs3UserData));

    // Call RecoverKeyValueStorage on KeyValueStorage3
    auto recoverRes = RecoverKeyValueStorage(*insKvs3);
    ASSERT_RESULT_ERRORCODE_EQ(recoverRes, PerErrc::kExtRecoveryFailed);
}

int
main(int argc, char* argv[])
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}