/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"
#include "ara/per/key_value_storage.h"
#include "ara/per/per_error_domain.h"
#include "ara/per/update.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include "tests/common/TestUtils.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstring>

using ::testing::_;
using ::testing::Invoke;
using ::testing::Return;

using ara::core::InstanceSpecifier;
using ara::core::Result;

constexpr auto kvsPortName1("KVS_R_Port1");
constexpr auto filePortName1("FS_R_Port1");
constexpr auto kvsPortName2("KVS_R_Port2");
constexpr auto filePortName2("FS_R_Port2");

const std::string file1Name("File1");
const std::string file2Name("File2");
const std::string file3Name("File3");
const std::string file4Name("File4");
const std::string file5Name("File5");

// Keys and Values defined for manifest 1
//-------------------------------------------------------//
const ara::core::String Key1("Key1_i8");
const ara::core::String Key2("Key2_i16");
const ara::core::String Key3("Key3_i32");
const ara::core::String Key4("Key4_u8");
const ara::core::String Key5("Key5_u16");
const ara::core::String Key6("Key6_u32");
const ara::core::String Key7("Key7_float");
const ara::core::String Key8("Key8_double");
const ara::core::String Key9("Key9_bool");
const ara::core::String Key10("Key10_string");
const ara::core::String Key11("Key11_string");
const ara::core::String Key12("Key12_u16");

constexpr auto Value1 = int8_t(-128);
constexpr auto Value2 = int16_t(-32767);
constexpr auto Value3 = int32_t(-100000);
constexpr auto Value4 = uint8_t(255);
constexpr auto Value5 = uint16_t(65535);
constexpr auto Value6 = uint32_t(2147483647);
constexpr auto Value7 = float(100.23456);
constexpr auto Value8 = double(400.345647368568);
constexpr auto Value9 = bool(true);
const ara::core::String Value10("Prenom Nom");

const ara::core::String EValue10("John Doe");       // value defined in element_manifest
const ara::core::String EValue11("Joe Farnarkle");  // value defined in element_manifest
constexpr auto EValue12 = uint16_t(1701);           // value defined in element_manifest
//-------------------------------------------------------//

//********************************************************//

// Keys and Values defined for manifest 2
//-------------------------------------------------------//
const ara::core::String KeyA("KeyA_i16");
const ara::core::String KeyB("KeyB_i32");
const ara::core::String KeyC("KeyC_u8");
const ara::core::String KeyD("KeyD_double");
const ara::core::String KeyE("KeyE_bool");
const ara::core::String KeyF("KeyF_string");

constexpr auto ValueA = int16_t(4711);
constexpr auto ValueB = int32_t(24480);
constexpr auto ValueC = uint8_t(42);
constexpr auto ValueD = double(3.14159265);
constexpr auto ValueE = bool(false);
const ara::core::String ValueF("Vorname Nachname");
//-------------------------------------------------------//

// Common helper function
/*
 * updateCallback
 *   - callback to be registered with persistency invoked if update occurs
 */
static bool updateCallbackCalled(false);

void
updateCallback(const ara::core::InstanceSpecifier& storage, ara::core::String version)
{
    (void)storage;
    (void)version;

    updateCallbackCalled = true;
}

bool
readAndResetUpdateCallbackFlag()
{
    // store the flag to temporary variable, before resetting
    bool tmpFlag(updateCallbackCalled);
    // reset the callback flag
    updateCallbackCalled = false;

    return tmpFlag;
}

class Installation_update_QT : public testing::Test
{
public:
    static void
    SetUpTestSuite()
    { }

    static void
    TearDownTestSuite()
    { }

    void
    SetUp() override
    { }

    void
    TearDown() override
    { }
};

// Test case for KVS using collection Init manifest

TEST_F(Installation_update_QT, C_M_Init_OpenKvs_KVS_R_Port1__Success)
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

    ara::core::Vector<ara::core::String> expectedKeys = { Key10, Key1, Key2, Key3, Key7, Key8, Key9 };
    EXPECT_TRUE(keys == expectedKeys) << "Not all the expected keys are present in KVS";

    EXPECT_KEY_VALUE_EQ(kvs.Value(), Key1, Value1);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), Key2, Value2);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), Key3, Value3);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), Key7, Value7);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), Key8, Value8);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), Key9, Value9);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), Key10, Value10);
}

// Test case for FS using collection Init manifest
TEST_F(Installation_update_QT, C_M_Init_OpenFs_FS_R_Port1__Success)
{
    Result<InstanceSpecifier> result = InstanceSpecifier::Create(filePortName1);
    ASSERT_TRUE(result) << "port name not valid: " << filePortName1;

    // Open the FS
    auto fsRes = ara::per::OpenFileStorage(result.Value());
    ASSERT_TRUE(fsRes) << "OpenFileStorage failed: " << fsRes.Error();
    auto fsHdl = fsRes.Value();

    // check the file1 in FS contains expected data
    // NOTE: the data is in run.sh
    std::string fileContent;
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fsHdl, file1Name, fileContent));
    EXPECT_EQ(fileContent, "Installed content from initial content File 1\n");

    // check the file2 in FS contains expected data
    // NOTE: the data is in run.sh
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fsHdl, file2Name, fileContent));
    EXPECT_EQ(fileContent, "Installed content from initial content File 2\n");

    // check the file3 in FS contains expected data
    // NOTE: the data is in run.sh
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fsHdl, file3Name, fileContent));
    EXPECT_EQ(fileContent, "Installed content from initial content File 3\n");
}

// Test case for wrong Port failure check in KVS using collection Test manifest
// wrong port KVS_R_PORT1
TEST_F(Installation_update_QT, C_M_Test_OpenKvs_KVS_R_Port1__Fail)
{
    // open nonexisting KVS port
    Result<InstanceSpecifier> nonExistingInstSpecRes = InstanceSpecifier::Create(kvsPortName1);
    EXPECT_TRUE(nonExistingInstSpecRes) << "port name not valid: " << kvsPortName1;
    if (nonExistingInstSpecRes)
    {
        // Open the FS port as KVS
        auto kvsFsRes = ara::per::OpenKeyValueStorage(nonExistingInstSpecRes.Value());
        EXPECT_FALSE(kvsFsRes) << "OpenKeyValueStorage opened for " << kvsPortName1;
        if (!kvsFsRes)
        {
            ASSERT_EQ(kvsFsRes.Error(), ara::per::PerErrc::kStorageNotFound) << "Incorrect error code returned";
        }
    }
}

// Test case for KVS using collection Test manifest
// port KVS_R_PORT2
TEST_F(Installation_update_QT, C_M_Test_OpenKvs_KVS_R_Port2_Success)
{

    Result<InstanceSpecifier> result = InstanceSpecifier::Create(kvsPortName2);
    ASSERT_TRUE(result) << "port name not valid: " << kvsPortName2;

    // Open the KVS
    auto kvs = ara::per::OpenKeyValueStorage(result.Value());
    ASSERT_TRUE(kvs) << "OpenKeyValueStorage failed: " << kvs.Error();

    // Get all keys
    auto keysRes = kvs.Value()->GetAllKeys();
    ASSERT_TRUE(keysRes);
    auto keys = keysRes.Value();
    ASSERT_FALSE(keys.empty()) << "No Keys Present for port " << kvsPortName2 << " in storage" << std::endl;

    ara::core::Vector<ara::core::String> expectedKeys = { KeyA, KeyB, KeyD, KeyE, KeyF };
    EXPECT_TRUE(keys == expectedKeys) << "Not all the expected keys are present in KVS";

    EXPECT_KEY_VALUE_EQ(kvs.Value(), KeyA, ValueA);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), KeyB, ValueB);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), KeyD, ValueD);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), KeyE, ValueE);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), KeyF, ValueF);
}

// Test case for wrong Port failure check in FS using collection Test manifest
// wrong port FS_R_PORT1
TEST_F(Installation_update_QT, C_M_Test_OpenFS_FS_R_Port1__Fail)
{
    Result<InstanceSpecifier> result = InstanceSpecifier::Create(filePortName1);
    ASSERT_TRUE(result) << "port name not valid: " << filePortName1;

    // open the nonexisting  FS
    auto fsReopenRes = ara::per::OpenFileStorage(result.Value());
    EXPECT_FALSE(fsReopenRes) << "OpenFileStorage reopened";
    if (!fsReopenRes)
    {
        EXPECT_EQ(fsReopenRes.Error(), ara::per::PerErrc::kStorageNotFound) << "Incorrect error code returned";
    }
}

// Test case for FS using collection Test manifest
// port FS_R_PORT2
TEST_F(Installation_update_QT, C_M_Test_OpenFS_FS_R_Port2__Success)
{
    Result<InstanceSpecifier> result1 = InstanceSpecifier::Create(filePortName2);
    ASSERT_TRUE(result1) << "port name not valid: " << filePortName2;

    // Open the FS
    auto fsRes = ara::per::OpenFileStorage(result1.Value());
    ASSERT_TRUE(fsRes) << "OpenFileStorage failed: " << fsRes.Error();
    auto fsHdl = fsRes.Value();

    // check the file3 in FS contains expected data
    // NOTE: the data is in run.sh
    std::string fileContent;
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fsHdl, file3Name, fileContent));
    EXPECT_EQ(fileContent, "Installed content from initial content File 3\n");
}

// Test case for KVS using ELEMENT init manifest
// port KVS_R_PORT1
TEST_F(Installation_update_QT, E_M_Init_OpenKvs_KVS_R_Port1_Success)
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

    ara::core::Vector<ara::core::String> expectedKeys = { Key10, Key1, Key2, Key3, Key7, Key8, Key9 };
    EXPECT_TRUE(keys == expectedKeys) << "Not all the expected keys are present in KVS";

    EXPECT_KEY_VALUE_EQ(kvs.Value(), Key1, Value1);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), Key2, Value2);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), Key3, Value3);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), Key7, Value7);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), Key8, Value8);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), Key9, Value9);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), Key10, EValue10);
}

// Test case for FS using ELEMENT init manifest
// port FS_R_PORT1
TEST_F(Installation_update_QT, E_M_Init_OpenFS_FS_R_Port1_Success)
{
    Result<InstanceSpecifier> result = InstanceSpecifier::Create(filePortName1);
    ASSERT_TRUE(result) << "port name not valid: " << filePortName1;

    // Open the FS
    auto fsRes = ara::per::OpenFileStorage(result.Value());
    ASSERT_TRUE(fsRes) << "OpenFileStorage failed: " << fsRes.Error();
    auto fsHdl = fsRes.Value();

    // check the file1 in FS contains expected data
    // NOTE: the data is in run.sh
    std::string fileContent;
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fsHdl, file1Name, fileContent));
    EXPECT_EQ(fileContent, "Installed content from initial content File 1\n");

    // check the file2 in FS contains expected data
    // NOTE: the data is in run.sh
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fsHdl, file2Name, fileContent));
    EXPECT_EQ(fileContent, "Installed content from initial content File 2\n");

    // check the file3 in FS contains expected data
    // NOTE: the data is in run.sh
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fsHdl, file3Name, fileContent));
    EXPECT_EQ(fileContent, "Installed content from initial content File 3\n");

    // check the file4 in FS contains expected data
    // NOTE: the data is in run.sh
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fsHdl, file4Name, fileContent));
    EXPECT_EQ(fileContent, "Installed content from initial content File 4\n");
}

// Test case for KVS using ELEMENT Test manifest
// port KVS_R_PORT1
TEST_F(Installation_update_QT, E_M_Test_OpenKvs_KVS_R_Port1_Success)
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

    constexpr auto v1 = int8_t(-128);
    constexpr auto v7 = float(16.2015);
    constexpr auto v8 = double(11.20212021);
    constexpr auto v9 = bool(false);

    ara::core::Vector<ara::core::String> expectedKeys = { Key11, Key12, Key1, Key7, Key8, Key9 };
    EXPECT_TRUE(keys == expectedKeys) << "Not all the expected keys are present in KVS";

    EXPECT_KEY_VALUE_EQ(kvs.Value(), Key1, v1);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), Key7, v7);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), Key8, v8);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), Key9, v9);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), Key11, EValue11);
    EXPECT_KEY_VALUE_EQ(kvs.Value(), Key12, EValue12);
}

// Test case for FS using ELEMENT Test manifest
// port FS_R_PORT1
TEST_F(Installation_update_QT, E_M_Test_OpenFS_FS_R_Port1_Success)
{
    Result<InstanceSpecifier> result = InstanceSpecifier::Create(filePortName1);
    ASSERT_TRUE(result) << "port name not valid: " << filePortName1;

    // Open the FS
    auto fsRes = ara::per::OpenFileStorage(result.Value());
    ASSERT_TRUE(fsRes) << "OpenFileStorage failed: " << fsRes.Error();
    auto fsHdl = fsRes.Value();

    // check the file1 in FS contains expected data
    // NOTE: the data is in run.sh
    std::string fileContent;
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fsHdl, file1Name, fileContent));
    EXPECT_EQ(fileContent, "Installed content from initial content File 1\n");

    // check the file2 in FS contains expected data
    // NOTE: the data is in run.sh
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fsHdl, file2Name, fileContent));
    EXPECT_EQ(fileContent, "Installed content from initial content File 3\n");

    // check the file5 in FS contains expected data
    // NOTE: the data is in run.sh
    ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fsHdl, file5Name, fileContent));
    EXPECT_EQ(fileContent, "Installed content from initial content File 5\n");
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
