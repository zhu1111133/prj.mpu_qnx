/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "utils/execution_client.h"

#include "ara/per/file_storage.h"
#include "ara/per/key_value_storage.h"
#include "ara/per/per_error_domain.h"
#include "ara/per/update.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include "tests/common/TestUtils.h"
#include "tests/common/filesystem.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstring>

using ::testing::_;
using ::testing::Invoke;
using ::testing::Return;

using ara::core::InstanceSpecifier;
using ara::core::Result;

using namespace std;
using namespace ara::per;
using namespace ara::core;

///////////////////////// backup Paths info
const std::string centralStoragePath("/opt/vrte/str-aap-ara-per/var/");

const std::string kvsStorage1("kvs_01");
const std::string kvs1BackupPath("/opt/vrte/apps/update_backup_operations/per/kvs_01/backup");
const std::string fsStorage1("fs_01");
const std::string fs1BackupPath("/opt/vrte/apps/update_backup_operations/per/fs_01/backup");
const std::string kvsStorage2("kvs_02");
const std::string kvs2BackupPath("/opt/vrte/apps/update_backup_operations/per/kvs_02/backup");
const std::string fsStorage2("fs_02");
const std::string fs2BackupPath("/opt/vrte/apps/update_backup_operations/per/fs_02/backup");
const std::string backupFileName("backups.csv");

ara::core::String
getBackupCsvFilePath()
{
    ara::core::String path = centralStoragePath;
    auto execClientExt = utils::make_ExecutionClientExt();
    path += '/';
    path += execClientExt->GetProcessIdentifier();
    path += "/backups.csv";

    return path;
}

const std::string initialContent1("Installed content from initial content fs1 File_01\n");
const std::string initialContent2("Installed content from initial content fs2 File_01\n");
const std::string initialContent3("Installed content from initial content fs2 File_03\n");
const std::string dynamicData("dynamic data");

////////////////////////////////////////////////////

constexpr auto kvsPortName1("KVS_01");
constexpr auto filePortName1("FS_01");
constexpr auto kvsPortName2("KVS_02");
constexpr auto filePortName2("FS_02");

const std::string file1("File_01");        // initial file in manifest 1
const std::string file3("File_03");        // initial file in manifest 3
const std::string fileDynamic("File123");  // dynamically created file

///////////////////// Keys and Values defined for manifest 1 //////////////////////////////

// initial keys
const ara::core::String m1_Key1("Key1_i8");
const ara::core::String m1_Key2("Key2_i16");
const ara::core::String m1_Key3("Key3_string");

// initial values
constexpr int8_t m1_Value1 = -128;
constexpr int16_t m1_Value2 = -32767;
const ara::core::String m1_Value3("Prenom Nom");

//------------------------------------------------------------------------------------------

///////////////////// Keys and Values defined for manifest 2 ////////////////////////////////

// initial keys
const ara::core::String m2_Key1("Key1_i16");
const ara::core::String m2_Key2("Key2_i32");
const ara::core::String m2_Key3("Key3_string");

// initial values
constexpr int16_t m2_Value1 = 4711;
constexpr int32_t m2_Value2 = 24480;
const ara::core::String m2_Value3("Vorname Nachname");

//--------------------------------------------------------------------------------------------

///////////////////// Keys and Values defined for manifest 2 ////////////////////////////////

// initial keys
const ara::core::String m3_Key1_1("Key1_i8");
const ara::core::String m3_Key1_2("Key2_i16");
const ara::core::String m3_Key1_3("Key3_string");
const ara::core::String m3_Key2_1("Key1_i8");
const ara::core::String m3_Key2_2("Key3_string");

// initial values
const int8_t m3_Value1_1 = -108;
const int16_t m3_Value1_2 = -24354;
const ara::core::String m3_Value1_3("Data String");

const int8_t m3_Value2_1 = -119;
const ara::core::String m3_Value2_2("Test String");

//--------------------------------------------------------------------------------------------

class update_backup_operations_QT : public testing::Test
{
public:
    static void
    SetUpTestCase()
    { }

    static void
    TearDownTestCase()
    { }

    void
    SetUp() override
    { }

    void
    TearDown() override
    { }
};

// Test case for KVS using collection Init manifest

TEST_F(update_backup_operations_QT, UC1)
{
    Result<InstanceSpecifier> result = InstanceSpecifier::Create(kvsPortName1);
    ASSERT_TRUE(result) << "port name not valid: " << kvsPortName1;

    // Open the KVS
    auto kvs = ara::per::OpenKeyValueStorage(result.Value());
    ASSERT_TRUE(kvs) << "OpenKeyValueStorage failed: " << kvs.Error();

    // Get all keys
    auto keysRes = kvs.Value()->GetAllKeys();
    ASSERT_TRUE(keysRes);
    auto keys = keysRes.Value();
    ASSERT_FALSE(keys.empty()) << "No Keys Present for port " << kvsPortName1 << " in storage" << std::endl;

    ara::core::Vector<ara::core::String> expectedKeys = { m1_Key1, m1_Key2, m1_Key3 };
    EXPECT_TRUE(keys == expectedKeys) << "Not all the expected keys are present in KVS";

    EXPECT_KEY_VALUE_EQ(kvs.Value(), m1_Key1, m1_Value1);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), m1_Key2, m1_Value2);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), m1_Key3, m1_Value3);

    // Open the FS
    result = InstanceSpecifier::Create(filePortName1);
    ASSERT_TRUE(result) << "port name not valid: " << filePortName1;

    auto fsRes = ara::per::OpenFileStorage(result.Value());
    ASSERT_TRUE(fsRes) << "OpenFileStorage failed: " << fsRes.Error();
    auto fsHdl = fsRes.Value();

    // check the file1 in FS contains expected data
    // NOTE: the data is in run.sh
    string fileContent;
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fsHdl, file1, fileContent));
    EXPECT_EQ(fileContent, initialContent1);

    ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fsHdl, fileDynamic, dynamicData));

    // Open the FS2
    result = InstanceSpecifier::Create(filePortName2);
    ASSERT_TRUE(result) << "port name not valid: " << filePortName2;

    auto fsRes2 = ara::per::OpenFileStorage(result.Value());
    ASSERT_TRUE(fsRes2) << "OpenFileStorage failed: " << fsRes2.Error();
    auto fsHdl2 = fsRes2.Value();

    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fsHdl2, file1, fileContent));
    EXPECT_EQ(fileContent, initialContent2);
}

TEST_F(update_backup_operations_QT, UC2)
{
    Result<InstanceSpecifier> result = InstanceSpecifier::Create(kvsPortName1);
    ASSERT_TRUE(result) << "port name not valid: " << kvsPortName1;

    // Open the KVS
    auto kvs = ara::per::OpenKeyValueStorage(result.Value());
    ASSERT_TRUE(kvs) << "OpenKeyValueStorage failed: " << kvs.Error();

    // Get all keys
    auto keysRes = kvs.Value()->GetAllKeys();
    ASSERT_TRUE(keysRes);
    auto keys = keysRes.Value();
    ASSERT_FALSE(keys.empty()) << "No Keys Present for port " << kvsPortName1 << " in storage" << std::endl;

    ara::core::Vector<ara::core::String> expectedKeys1 = { m2_Key1, m2_Key2, m2_Key3 };

    EXPECT_TRUE(keys == expectedKeys1) << "Not all the expected keys are present in KVS";

    EXPECT_KEY_VALUE_EQ(kvs.Value(), m2_Key1, m2_Value1);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), m2_Key2, m2_Value2);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), m2_Key3, m2_Value3);

    // Open the FS
    result = InstanceSpecifier::Create(filePortName1);
    ASSERT_TRUE(result) << "port name not valid: " << filePortName1;

    auto fsRes = ara::per::OpenFileStorage(result.Value());
    ASSERT_TRUE(fsRes) << "OpenFileStorage failed: " << fsRes.Error();
    auto fsHdl = fsRes.Value();

    // check the file1 in FS contains expected data
    // NOTE: the data is in run.sh
    string fileContent;
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fsHdl, file1, fileContent));
    EXPECT_EQ(fileContent, initialContent1);

    EXPECT_TRUE(Filesystem::PathExists(getBackupCsvFilePath().c_str()));  // backups.csv exists
    EXPECT_TRUE(Filesystem::PathExists(fs1BackupPath.c_str()));           // backup for fs1 exists
    EXPECT_FALSE(Filesystem::PathExists(fs2BackupPath.c_str()));          // backup for fs2 not created
    EXPECT_TRUE(Filesystem::PathExists(kvs1BackupPath.c_str()));          // backup for kvs1 exists
}

TEST_F(update_backup_operations_QT, UC3)
{
    Result<InstanceSpecifier> result = InstanceSpecifier::Create(kvsPortName1);
    ASSERT_TRUE(result) << "port name not valid: " << kvsPortName1;

    // Open the KVS
    auto kvs = ara::per::OpenKeyValueStorage(result.Value());
    ASSERT_TRUE(kvs) << "OpenKeyValueStorage failed: " << kvs.Error();

    // Get all keys
    auto keysRes = kvs.Value()->GetAllKeys();
    ASSERT_TRUE(keysRes);
    auto keys = keysRes.Value();
    ASSERT_FALSE(keys.empty()) << "No Keys Present for port " << kvsPortName1 << " in storage" << std::endl;

    ara::core::Vector<ara::core::String> expectedKeys = { m1_Key1, m1_Key2, m1_Key3 };
    EXPECT_TRUE(keys == expectedKeys) << "Not all the expected keys are present in KVS";

    EXPECT_KEY_VALUE_EQ(kvs.Value(), m1_Key1, m1_Value1);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), m1_Key2, m1_Value2);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), m1_Key3, m1_Value3);

    // KVS 2
    result = InstanceSpecifier::Create(kvsPortName2);
    ASSERT_TRUE(result) << "port name not valid: " << kvsPortName2;

    // Open the KVS 2
    auto kvs2 = ara::per::OpenKeyValueStorage(result.Value());
    ASSERT_TRUE(kvs2) << "OpenKeyValueStorage failed: " << kvs2.Error();

    // Get all keys
    auto keysRes2 = kvs2.Value()->GetAllKeys();
    ASSERT_TRUE(keysRes2);
    auto keys2 = keysRes2.Value();
    ASSERT_FALSE(keys2.empty()) << "No Keys Present for port " << kvsPortName2 << " in storage" << std::endl;

    ara::core::Vector<ara::core::String> expectedKeys1 = { m3_Key2_1, m3_Key2_2 };
    EXPECT_TRUE(keys2 == expectedKeys1) << "Not all the expected keys are present in KVS";

    EXPECT_KEY_VALUE_EQ(kvs2.Value(), m3_Key2_1, m3_Value2_1);
    EXPECT_KEY_VALUE_EQ(kvs2.Value(), m3_Key2_2, m3_Value2_2);

    // Open the FS
    result = InstanceSpecifier::Create(filePortName1);
    ASSERT_TRUE(result) << "port name not valid: " << filePortName1;

    auto fsRes = ara::per::OpenFileStorage(result.Value());
    ASSERT_TRUE(fsRes) << "OpenFileStorage failed: " << fsRes.Error();
    auto fsHdl = fsRes.Value();

    // check the file1 in FS contains expected data
    // NOTE: the data is in run.sh
    string fileContent;
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fsHdl, file1, fileContent));
    EXPECT_EQ(fileContent, initialContent1);

    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fsHdl, fileDynamic, fileContent));
    EXPECT_EQ(fileContent, dynamicData);

    result = InstanceSpecifier::Create(filePortName2);
    ASSERT_TRUE(result) << "port name not valid: " << filePortName2;

    auto fsRes2 = ara::per::OpenFileStorage(result.Value());
    ASSERT_TRUE(fsRes2) << "OpenFileStorage failed: " << fsRes2.Error();
    auto fsHdl2 = fsRes2.Value();

    // File shall not exist
    auto fileReadAccessorRes = fsHdl2->OpenFileReadOnly(file1);
    ASSERT_FALSE(fileReadAccessorRes);

    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fsHdl2, file3, fileContent));
    EXPECT_EQ(fileContent, initialContent3);
}

// Test case for KVS using collection Init manifest

TEST_F(update_backup_operations_QT, UC4)
{
    Result<InstanceSpecifier> result = InstanceSpecifier::Create(kvsPortName1);
    ASSERT_TRUE(result) << "port name not valid: " << kvsPortName1;

    // Open the KVS
    auto kvs = ara::per::OpenKeyValueStorage(result.Value());
    ASSERT_TRUE(kvs) << "OpenKeyValueStorage failed: " << kvs.Error();

    // Get all keys
    auto keysRes = kvs.Value()->GetAllKeys();
    ASSERT_TRUE(keysRes);
    auto keys = keysRes.Value();
    ASSERT_FALSE(keys.empty()) << "No Keys Present for port " << kvsPortName1 << " in storage" << std::endl;

    ara::core::Vector<ara::core::String> expectedKeys = { m1_Key1, m1_Key2, m1_Key3 };
    EXPECT_TRUE(keys == expectedKeys) << "Not all the expected keys are present in KVS";

    EXPECT_KEY_VALUE_EQ(kvs.Value(), m1_Key1, m1_Value1);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), m1_Key2, m1_Value2);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), m1_Key3, m1_Value3);

    // Open the FS
    result = InstanceSpecifier::Create(filePortName1);
    ASSERT_TRUE(result) << "port name not valid: " << filePortName1;

    auto fsRes = ara::per::OpenFileStorage(result.Value());
    ASSERT_TRUE(fsRes) << "OpenFileStorage failed: " << fsRes.Error();
    auto fsHdl = fsRes.Value();

    // check the file1 in FS contains expected data
    // NOTE: the data is in run.sh
    string fileContent;
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fsHdl, file1, fileContent));
    EXPECT_EQ(fileContent, initialContent1);

    ASSERT_TRUE(TestUtils::writeToFileUsingPersistency(fsHdl, fileDynamic, dynamicData));

    // Open the FS2
    result = InstanceSpecifier::Create(filePortName2);
    ASSERT_TRUE(result) << "port name not valid: " << filePortName2;

    auto fsRes2 = ara::per::OpenFileStorage(result.Value());
    ASSERT_TRUE(fsRes2) << "OpenFileStorage failed: " << fsRes2.Error();
    auto fsHdl2 = fsRes2.Value();

    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fsHdl2, file1, fileContent));
    EXPECT_EQ(fileContent, initialContent2);
}

TEST_F(update_backup_operations_QT, UC5)
{
    Result<InstanceSpecifier> result = InstanceSpecifier::Create(kvsPortName1);
    ASSERT_TRUE(result) << "port name not valid: " << kvsPortName1;

    // Open the KVS
    auto kvs = ara::per::OpenKeyValueStorage(result.Value());
    ASSERT_TRUE(kvs) << "OpenKeyValueStorage failed: " << kvs.Error();

    // Get all keys
    auto keysRes = kvs.Value()->GetAllKeys();
    ASSERT_TRUE(keysRes);
    auto keys = keysRes.Value();
    ASSERT_FALSE(keys.empty()) << "No Keys Present for port " << kvsPortName1 << " in storage" << std::endl;

    ara::core::Vector<ara::core::String> expectedKeys1 = { m2_Key1, m2_Key2, m2_Key3 };

    EXPECT_TRUE(keys == expectedKeys1) << "Not all the expected keys are present in KVS";

    EXPECT_KEY_VALUE_EQ(kvs.Value(), m2_Key1, m2_Value1);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), m2_Key2, m2_Value2);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), m2_Key3, m2_Value3);

    // Open the FS
    result = InstanceSpecifier::Create(filePortName1);
    ASSERT_TRUE(result) << "port name not valid: " << filePortName1;

    auto fsRes = ara::per::OpenFileStorage(result.Value());
    ASSERT_TRUE(fsRes) << "OpenFileStorage failed: " << fsRes.Error();
    auto fsHdl = fsRes.Value();

    // check the file1 in FS contains expected data
    // NOTE: the data is in run.sh
    string fileContent;
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fsHdl, file1, fileContent));
    EXPECT_EQ(fileContent, initialContent1);

    EXPECT_TRUE(Filesystem::PathExists(getBackupCsvFilePath().c_str()));  // backups.csv exists
    EXPECT_TRUE(Filesystem::PathExists(fs1BackupPath.c_str()));           // backup for fs1 exists
    EXPECT_FALSE(Filesystem::PathExists(fs2BackupPath.c_str()));          // backup for fs2 not created
    EXPECT_TRUE(Filesystem::PathExists(kvs1BackupPath.c_str()));          // backup for kvs1 exists
}

TEST_F(update_backup_operations_QT, UC6)
{
    Result<InstanceSpecifier> result = InstanceSpecifier::Create(kvsPortName1);
    ASSERT_TRUE(result) << "port name not valid: " << kvsPortName1;

    // Open the KVS
    auto kvs = ara::per::OpenKeyValueStorage(result.Value());
    ASSERT_TRUE(kvs) << "OpenKeyValueStorage failed: " << kvs.Error();

    // Get all keys
    auto keysRes = kvs.Value()->GetAllKeys();
    ASSERT_TRUE(keysRes);
    auto keys = keysRes.Value();
    ASSERT_FALSE(keys.empty()) << "No Keys Present for port " << kvsPortName1 << " in storage" << std::endl;

    ara::core::Vector<ara::core::String> expectedKeys1 = { m2_Key1, m2_Key2, m2_Key3 };

    EXPECT_TRUE(keys == expectedKeys1) << "Not all the expected keys are present in KVS";

    EXPECT_KEY_VALUE_EQ(kvs.Value(), m2_Key1, m2_Value1);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), m2_Key2, m2_Value2);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), m2_Key3, m2_Value3);

    // Open the FS
    result = InstanceSpecifier::Create(filePortName1);
    ASSERT_TRUE(result) << "port name not valid: " << filePortName1;

    auto fsRes = ara::per::OpenFileStorage(result.Value());
    ASSERT_TRUE(fsRes) << "OpenFileStorage failed: " << fsRes.Error();
    auto fsHdl = fsRes.Value();

    // check the file1 in FS contains expected data
    // NOTE: the data is in run.sh
    string fileContent;
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fsHdl, file1, fileContent));
    EXPECT_EQ(fileContent, initialContent1);

    EXPECT_TRUE(Filesystem::PathExists(getBackupCsvFilePath().c_str()));  // backups.csv exists
    EXPECT_FALSE(Filesystem::PathExists(fs1BackupPath.c_str()));          // backup for fs1 removed
    EXPECT_FALSE(Filesystem::PathExists(kvs1BackupPath.c_str()));         // backup for kvs1 removed
}

// Test execution
int
main(int argc, char* argv[])
{
    /* Set env variables for logging parameters */
    setenv("LOGTRACEDEFAULTLOGLEVEL", "info", 1);
    setenv("LOGTRACELOGMODE", "network", 1);
    setenv("LOGTRACEPROCESSDESC", "installation_update_QT", 1);
    setenv("LOGTRACEPROCESSID", "IN-I", 1);

    ara::core::Result<void> rt;

    // ara::core::Initialize() SHALL be called before all other ARA APIs,
    // according to the ADAPTIVE AUTOSAR specification.
    rt = ara::core::Initialize();
    if (!rt)
    {
        ara::core::ErrorCode ec = rt.Error();
        // An error in Initialize is according to specification not
        // recoverable, we are in an undefined state and ARA APIs SHALL not be
        // called.
        std::cerr << "init error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }

    ::testing::InitGoogleTest(&argc, argv);
    auto gtest_rt = RUN_ALL_TESTS();

    rt = ara::core::Deinitialize();
    if (!rt)
    {
        ara::core::ErrorCode ec = rt.Error();
        std::cerr << "deinit error: " << ec.Message() << "[" << ec.SupportData() << "]\n";
        return 1;
    }

    return gtest_rt;
}
