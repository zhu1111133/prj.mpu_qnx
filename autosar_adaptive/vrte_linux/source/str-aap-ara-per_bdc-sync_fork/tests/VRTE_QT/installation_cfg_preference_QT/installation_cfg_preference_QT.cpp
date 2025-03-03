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

#include <fstream>
#include <iostream>

using ::testing::_;
using ::testing::Invoke;
using ::testing::Return;

using ara::core::InstanceSpecifier;
using ara::core::Result;

constexpr auto kvsPortName1("KVS_R_Port1");
constexpr auto kvsPortName2("KVS_R_Port2");
constexpr auto kvsPortName3("KVS_R_Port3");
constexpr auto kvsPortName4("KVS_R_Port4");
constexpr auto kvsPortName5("KVS_R_Port5");
constexpr auto kvsPortName6("KVS_R_Port6");
constexpr auto kvsPortName7("KVS_R_Port7");
constexpr auto kvsPortName8("KVS_R_Port8");
constexpr auto kvsPortName9("KVS_R_Port9");
constexpr auto kvsPortName10("KVS_R_Port10");

const ara::core::String K1("Key1");
const ara::core::String K2("Key2");
const ara::core::String K3("Key3");
const ara::core::String K4("Key4");

/* Values as per kvs_Init manifest
 * I - Init ( values defined arxml_kvs_init)
 * P1 - Port1 (KVS_R_Port1)
 * K1 - Key1
 */
constexpr auto Value_I_P1_K1 = int32_t(1);
constexpr auto Value_I_P1_K2 = int32_t(2);
constexpr auto Value_I_P1_K3 = int32_t(3);
constexpr auto Value_I_P1_K4 = int32_t(4);

constexpr auto Value_I_P2_K1 = int32_t(5);
constexpr auto Value_I_P2_K2 = int32_t(6);
constexpr auto Value_I_P2_K3 = int32_t(7);
constexpr auto Value_I_P2_K4 = int32_t(8);

constexpr auto Value_I_P3_K1 = int32_t(9);
constexpr auto Value_I_P3_K2 = int32_t(10);
constexpr auto Value_I_P3_K3 = int32_t(11);
constexpr auto Value_I_P3_K4 = int32_t(12);

constexpr auto Value_I_P4_K1 = int32_t(13);
constexpr auto Value_I_P4_K2 = int32_t(14);
constexpr auto Value_I_P4_K3 = int32_t(15);
constexpr auto Value_I_P4_K4 = int32_t(16);

constexpr auto Value_I_P5_K1 = int32_t(17);
constexpr auto Value_I_P5_K2 = int32_t(18);
constexpr auto Value_I_P5_K3 = int32_t(19);
constexpr auto Value_I_P5_K4 = int32_t(20);

constexpr auto Value_I_P6_K1 = int32_t(21);
constexpr auto Value_I_P6_K2 = int32_t(22);
constexpr auto Value_I_P6_K3 = int32_t(23);
constexpr auto Value_I_P6_K4 = int32_t(24);

constexpr auto Value_I_P7_K1 = int32_t(25);

constexpr auto Value_I_P8_K1 = int32_t(26);

constexpr auto Value_I_P9_K1 = int32_t(27);

constexpr auto Value_I_P10_K1 = int32_t(28);

/* Values as per kvs_Test manifest
 * T - Test ( values defined arxml_kvs_test)
 * P1 - Port1 (KVS_R_Port1)
 * K1 - Key1
 */
constexpr auto Value_T_P1_K1 = int32_t(101);
constexpr auto Value_T_P1_K2 = int32_t(102);
constexpr auto Value_T_P1_K3 = int32_t(103);
constexpr auto Value_T_P1_K4 = int32_t(104);

constexpr auto Value_T_P2_K1 = int32_t(105);
constexpr auto Value_T_P2_K2 = int32_t(106);
constexpr auto Value_T_P2_K3 = int32_t(107);
constexpr auto Value_T_P2_K4 = int32_t(108);

constexpr auto Value_T_P3_K1 = int32_t(109);
constexpr auto Value_T_P3_K2 = int32_t(110);
constexpr auto Value_T_P3_K3 = int32_t(111);
constexpr auto Value_T_P3_K4 = int32_t(112);

constexpr auto Value_T_P4_K1 = int32_t(1013);
constexpr auto Value_T_P4_K2 = int32_t(1014);
constexpr auto Value_T_P4_K3 = int32_t(1015);
constexpr auto Value_T_P4_K4 = int32_t(1016);

constexpr auto Value_T_P5_K1 = int32_t(1017);
constexpr auto Value_T_P5_K2 = int32_t(1018);
constexpr auto Value_T_P5_K3 = int32_t(1019);
constexpr auto Value_T_P5_K4 = int32_t(1020);

constexpr auto Value_T_P6_K1 = int32_t(1021);
constexpr auto Value_T_P6_K2 = int32_t(1022);
constexpr auto Value_T_P6_K3 = int32_t(1023);
constexpr auto Value_T_P6_K4 = int32_t(1024);

constexpr auto Value_T_P7_K1 = int32_t(1025);

constexpr auto Value_T_P8_K1 = int32_t(1026);

constexpr auto Value_T_P9_K1 = int32_t(1027);
constexpr auto Value_T_P10_K1 = int32_t(1028);

// **************************FS PortNames and filename as per manifest**********************

constexpr auto filePortName1("FS_R_Port1");
constexpr auto filePortName2("FS_R_Port2");
constexpr auto filePortName3("FS_R_Port3");
constexpr auto filePortName4("FS_R_Port4");
constexpr auto filePortName5("FS_R_Port5");
constexpr auto filePortName6("FS_R_Port6");
constexpr auto filePortName7("FS_R_Port7");
constexpr auto filePortName8("FS_R_Port8");
constexpr auto filePortName9("FS_R_Port9");
constexpr auto filePortName10("FS_R_Port10");

constexpr auto file1Name("File1");
constexpr auto file2Name("File2");
constexpr auto file3Name("File3");
constexpr auto file4Name("File4");

constexpr auto FS_I_P1_F1_Exp_Content("Installed content from initial content file1 of I_P1_F1\n");
constexpr auto FS_I_P1_F2_Exp_Content("Installed content from initial content file2 of I_P1_F2\n");
constexpr auto FS_I_P1_F3_Exp_Content("Installed content from initial content file3 of I_P1_F3\n");
constexpr auto FS_I_P1_F4_Exp_Content("Installed content from initial content file4 of I_P1_F4\n");

constexpr auto FS_I_P2_F1_Exp_Content("Installed content from initial content file5 of I_P2_F1\n");
constexpr auto FS_I_P2_F2_Exp_Content("Installed content from initial content file6 of I_P2_F2\n");
constexpr auto FS_I_P2_F3_Exp_Content("Installed content from initial content file7 of I_P2_F3\n");
constexpr auto FS_I_P2_F4_Exp_Content("Installed content from initial content file8 of I_P2_F4\n");

constexpr auto FS_I_P3_F1_Exp_Content("Installed content from initial content file9 of I_P3_F1\n");
constexpr auto FS_I_P3_F2_Exp_Content("Installed content from initial content file10 of I_P3_F2\n");
constexpr auto FS_I_P3_F3_Exp_Content("Installed content from initial content file11 of I_P3_F3\n");
constexpr auto FS_I_P3_F4_Exp_Content("Installed content from initial content file12 of I_P3_F4\n");

constexpr auto FS_I_P4_F1_Exp_Content("Installed content from initial content file13 of I_P4_F1\n");
constexpr auto FS_I_P4_F2_Exp_Content("Installed content from initial content file14 of I_P4_F2\n");
constexpr auto FS_I_P4_F3_Exp_Content("Installed content from initial content file15 of I_P4_F3\n");
constexpr auto FS_I_P4_F4_Exp_Content("Installed content from initial content file16 of I_P4_F4\n");

constexpr auto FS_I_P5_F1_Exp_Content("Installed content from initial content file17 of I_P5_F1\n");
constexpr auto FS_I_P5_F2_Exp_Content("Installed content from initial content file18 of I_P5_F2\n");
constexpr auto FS_I_P5_F3_Exp_Content("Installed content from initial content file19 of I_P5_F3\n");
constexpr auto FS_I_P5_F4_Exp_Content("Installed content from initial content file20 of I_P5_F4\n");

constexpr auto FS_I_P6_F1_Exp_Content("Installed content from initial content file21 of I_P6_F1\n");
constexpr auto FS_I_P6_F2_Exp_Content("Installed content from initial content file22 of I_P6_F2\n");
constexpr auto FS_I_P6_F3_Exp_Content("Installed content from initial content file23 of I_P6_F3\n");
constexpr auto FS_I_P6_F4_Exp_Content("Installed content from initial content file24 of I_P6_F4\n");

constexpr auto FS_I_P7_F1_Exp_Content("Installed content from initial content file25 of I_P7_F1\n");

constexpr auto FS_I_P8_F1_Exp_Content("Installed content from initial content file26 of I_P8_F1\n");

constexpr auto FS_I_P9_F1_Exp_Content("Installed content from initial content file27 of I_P9_F1\n");

constexpr auto FS_I_P10_F1_Exp_Content("Installed content from initial content file28 of I_P10_F1\n");

//---------------------------------------------------------------------------

constexpr auto FS_T_P1_F1_Exp_Content("Installed content from initial content file101 of T_P1_F1\n");
constexpr auto FS_T_P1_F2_Exp_Content("Installed content from initial content file102 of T_P1_F2\n");
constexpr auto FS_T_P1_F3_Exp_Content("Installed content from initial content file103 of T_P1_F3\n");
constexpr auto FS_T_P1_F4_Exp_Content("Installed content from initial content file104 of T_P1_F4\n");

constexpr auto FS_T_P2_F1_Exp_Content("Installed content from initial content file105 of T_P2_F1\n");
constexpr auto FS_T_P2_F2_Exp_Content("Installed content from initial content file106 of T_P2_F2\n");
constexpr auto FS_T_P2_F3_Exp_Content("Installed content from initial content file107 of T_P2_F3\n");
constexpr auto FS_T_P2_F4_Exp_Content("Installed content from initial content file108 of T_P2_F4\n");

constexpr auto FS_T_P3_F1_Exp_Content("Installed content from initial content file109 of T_P3_F1\n");
constexpr auto FS_T_P3_F2_Exp_Content("Installed content from initial content file110 of T_P3_F2\n");
constexpr auto FS_T_P3_F3_Exp_Content("Installed content from initial content file111 of T_P3_F3\n");
constexpr auto FS_T_P3_F4_Exp_Content("Installed content from initial content file112 of T_P3_F4\n");

constexpr auto FS_T_P4_F1_Exp_Content("Installed content from initial content file1013 of T_P4_F1\n");
constexpr auto FS_T_P4_F2_Exp_Content("Installed content from initial content file1014 of T_P4_F2\n");
constexpr auto FS_T_P4_F3_Exp_Content("Installed content from initial content file1015 of T_P4_F3\n");
constexpr auto FS_T_P4_F4_Exp_Content("Installed content from initial content file1016 of T_P4_F4\n");

constexpr auto FS_T_P5_F1_Exp_Content("Installed content from initial content file1017 of T_P5_F1\n");
constexpr auto FS_T_P5_F2_Exp_Content("Installed content from initial content file1018 of T_P5_F2\n");
constexpr auto FS_T_P5_F3_Exp_Content("Installed content from initial content file1019 of T_P5_F3\n");
constexpr auto FS_T_P5_F4_Exp_Content("Installed content from initial content file1020 of T_P5_F4\n");

constexpr auto FS_T_P6_F1_Exp_Content("Installed content from initial content file1021 of T_P6_F1\n");
constexpr auto FS_T_P6_F2_Exp_Content("Installed content from initial content file1022 of T_P6_F2\n");
constexpr auto FS_T_P6_F3_Exp_Content("Installed content from initial content file1023 of T_P6_F3\n");
constexpr auto FS_T_P6_F4_Exp_Content("Installed content from initial content file1024 of T_P6_F4\n");

constexpr auto FS_T_P7_F1_Exp_Content("Installed content from initial content file1025 of T_P7_F1\n");

constexpr auto FS_T_P8_F1_Exp_Content("Installed content from initial content file1026 of T_P8_F1\n");

constexpr auto FS_T_P9_F1_Exp_Content("Installed content from initial content file1027 of T_P9_F1\n");

constexpr auto FS_T_P10_F1_Exp_Content("Installed content from initial content file1028 of T_P10_F1\n");

constexpr auto processIdentifierEnv("PROCESSIDENTIFIER");
constexpr auto versionInfoDir("/opt/vrte/persistent/str-aap-ara-per/");
constexpr auto versionInfoSuffixPath("_version.cfg");

ara::core::String kvsPhysicalPath("/opt/vrte/share/demo/str-aap-ara-per/update-install");
const ara::core::String Key1("Key1");
const ara::core::String Key2("Key2");
const ara::core::String Key3("Key3");
const ara::core::String Key4("Key4");
const ara::core::String Key5("Key5");
const ara::core::String Key6("Key6");
const ara::core::String Key7("Key7");
const ara::core::String Key8("Key8");
const ara::core::String Key9("Key9");
const ara::core::String Key10("Key10");
ara::core::String expectedFile1Content("Installed content from initial content File 1");
ara::core::String expectedFile2Content("Installed content from initial content File 2");
ara::core::String expectedFile3Content("Installed content from initial content File 3");
ara::core::String expectedFile4Content("Installed content from initial content File 4");
ara::core::String expectedFile5Content("Installed content from initial content File 5");
ara::core::String expectedFile6Content("Installed content from initial content File 6");
ara::core::String expectedFile7Content("Installed content from initial content File 7");
ara::core::String expectedFile8Content("Installed content from initial content File 8");
ara::core::String expectedFile9Content("Installed content from initial content File 9");
ara::core::String expectedFile10Content("Installed content from initial content File 10");
ara::core::String expectedFile11Content("Installed content from initial content File 11");
ara::core::String expectedFile12Content("Installed content from initial content File 12");
ara::core::String expectedFile13Content("Installed content from initial content File 13");
ara::core::String expectedFile14Content("Installed content from initial content File 14");
ara::core::String expectedFile15Content("Installed content from initial content File 15");
ara::core::String expectedFile16Content("Installed content from initial content File 16");
ara::core::String expectedFile17Content("Installed content from initial content File 17");
ara::core::String expectedFile18Content("Installed content from initial content File 18");
ara::core::String expectedFile19Content("Installed content from initial content File 19");
ara::core::String expectedFile20Content("Installed content from initial content File 20");
ara::core::String expectedFile21Content("Installed content from initial content File 21");
ara::core::String expectedFile22Content("Installed content from initial content File 22");
ara::core::String expectedFile23Content("Installed content from initial content File 23");
ara::core::String expectedFile24Content("Installed content from initial content File 24");
ara::core::String expectedFile25Content("Installed content from initial content File 25");
ara::core::String expectedFile26Content("Installed content from initial content File 26");
ara::core::String expectedFile27Content("Installed content from initial content File 27");
ara::core::String expectedFile28Content("Installed content from initial content File 29");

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

// Common helper function
/*
 * versionComparer
 *   - Enter Exec and SWC Version whihc needs to be compared
 *   - pass empty string as parameter to skip a checking a version
 */
bool
versionComparer(std::string compareVersionExec, std::string compareVersionSWC)
{
    bool result(true);

    // compute the version info file path
    std::string versionInfoPath = versionInfoDir;
    versionInfoPath += getenv(processIdentifierEnv);
    versionInfoPath += versionInfoSuffixPath;

    // Try to open the given file and read in the stored version numbers
    std::ifstream versionInfoFile(versionInfoPath);
    if (versionInfoFile.is_open())
    {  // File exists and is open now
        std::string readVersionSWC("");
        std::string readVersionExec("");

        std::string helper;
        getline(versionInfoFile, helper);
        readVersionSWC = helper.c_str();
        getline(versionInfoFile, helper);
        readVersionExec = helper.c_str();

        // now compare the given versions
        // a non-empty exec version is present compare
        if (compareVersionExec.length() > 0)
        {
            // compare returns zero only if it matches
            result &= compareVersionExec.compare(readVersionExec) ? false : true;
            EXPECT_TRUE(result) << "Exec version mismatch read:" << readVersionExec << " expected:" << compareVersionExec;
        }
        // a non-empty Software cluster version is present compare
        if (compareVersionSWC.length() > 0)
        {
            // compare returns zero only if it matches
            result &= compareVersionSWC.compare(readVersionSWC) ? false : true;
            EXPECT_TRUE(result) << "SWC version mismatch read:" << readVersionSWC << " expected:" << compareVersionSWC;
        }
    }
    else
    {
        result = false;
    }

    return result;
}

class Installation_cfg_preference_QT_UC1 : public testing::Test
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

    void
    vaildate_KVS(ara::core::String portname,
                 ara::core::Vector<int32_t> Values_set,
                 ara::core::Vector<ara::core::String> expectedKeys)
    {
        Result<InstanceSpecifier> result = InstanceSpecifier::Create(portname);
        ASSERT_TRUE(result) << "port name not valid: " << portname;

        // Open the KVS
        auto kvs = ara::per::OpenKeyValueStorage(result.Value());
        ASSERT_TRUE(kvs) << "OpenKeyValueStorage failed: " << kvs.Error();

        // Get all keys
        auto keysRes = kvs.Value()->GetAllKeys();
        ASSERT_TRUE(keysRes);
        auto keys = keysRes.Value();
        ASSERT_FALSE(keys.empty()) << "No Keys Present for port " << portname << " in storage" << std::endl;

        EXPECT_TRUE(keys == expectedKeys) << "Not all the expected keys are present in KVS";
        ASSERT_EQ(Values_set.size(), expectedKeys.size())
            << "Values Set size:" << Values_set.size() << "is not matching to Keys Set size: " << expectedKeys.size();
        for (unsigned int i = 0; i < Values_set.size() && Values_set.size() == expectedKeys.size(); i++)
        {
            EXPECT_KEY_VALUE_EQ(kvs.Value(), expectedKeys[i], Values_set[i]);
        }
    }

    void
    validate_FS(ara::core::String portname,
                std::vector<std::string> expectedfiles,
                std::vector<std::string> expectedfilesContent)
    {
        Result<InstanceSpecifier> result1 = InstanceSpecifier::Create(portname);
        ASSERT_TRUE(result1) << "port name not valid: " << portname;

        // Open the FS
        auto fsRes = ara::per::OpenFileStorage(result1.Value());
        ASSERT_TRUE(fsRes) << "OpenFileStorage failed: " << fsRes.Error();
        auto fsHdl = fsRes.Value();

        ASSERT_EQ(expectedfiles.size(), expectedfilesContent.size())
            << "expectedfiles Set size:" << expectedfiles.size()
            << "is not matching to expectedfilesContent Set size: " << expectedfilesContent.size();

        std::string fileContent;
        for (unsigned int i = 0; i < expectedfiles.size() && expectedfilesContent.size() == expectedfiles.size(); i++)
        {
            ASSERT_TRUE(TestUtils::readFromFileUsingPersistency(fsHdl, expectedfiles[i], fileContent));
            EXPECT_EQ(fileContent, expectedfilesContent[i]);
        }
    }
};

TEST_F(Installation_cfg_preference_QT_UC1, Part1)
{

    ara::core::Vector<ara::core::String> expectedKeys = { K1, K2, K3, K4 };

    ara::core::Vector<int32_t> Values_set = { Value_I_P1_K1, Value_I_P1_K2, Value_I_P1_K3, Value_I_P1_K4 };
    vaildate_KVS(kvsPortName1, Values_set, expectedKeys);
    Values_set.clear();

    Values_set = { Value_I_P2_K1, Value_I_P2_K2, Value_I_P2_K3, Value_I_P2_K4 };
    vaildate_KVS(kvsPortName2, Values_set, expectedKeys);
    Values_set.clear();

    Values_set = { Value_I_P3_K1, Value_I_P3_K2, Value_I_P3_K3, Value_I_P3_K4 };
    vaildate_KVS(kvsPortName3, Values_set, expectedKeys);
    Values_set.clear();

    Values_set = { Value_I_P4_K1, Value_I_P4_K2, Value_I_P4_K3, Value_I_P4_K4 };
    vaildate_KVS(kvsPortName4, Values_set, expectedKeys);
    Values_set.clear();

    Values_set = { Value_I_P5_K1, Value_I_P5_K2, Value_I_P5_K3, Value_I_P5_K4 };
    vaildate_KVS(kvsPortName5, Values_set, expectedKeys);
    Values_set.clear();

    Values_set = { Value_I_P6_K1, Value_I_P6_K2, Value_I_P6_K3, Value_I_P6_K4 };
    vaildate_KVS(kvsPortName6, Values_set, expectedKeys);
    Values_set.clear();

    expectedKeys.clear();

    expectedKeys = { K1 };

    Values_set = { Value_I_P7_K1 };
    vaildate_KVS(kvsPortName7, Values_set, expectedKeys);
    Values_set.clear();

    Values_set = { Value_I_P8_K1 };
    vaildate_KVS(kvsPortName8, Values_set, expectedKeys);
    Values_set.clear();

    Values_set = { Value_I_P9_K1 };
    vaildate_KVS(kvsPortName9, Values_set, expectedKeys);
    Values_set.clear();

    Values_set = { Value_I_P10_K1 };
    vaildate_KVS(kvsPortName10, Values_set, expectedKeys);
    Values_set.clear();
}

TEST_F(Installation_cfg_preference_QT_UC1, Part2)
{
    // Call update persistency API
    auto updRes = ara::per::UpdatePersistency();
    EXPECT_TRUE(updRes) << "UpdatePersistency failed: " << updRes.Error();

    ara::core::Vector<ara::core::String> expectedKeys = { K2, K3 };

    ara::core::Vector<int32_t> Values_set = { Value_I_P1_K2, Value_T_P1_K3 };
    vaildate_KVS(kvsPortName1, Values_set, expectedKeys);
    Values_set.clear();

    expectedKeys.clear();
    expectedKeys = { K2, K3, K4 };
    Values_set = { Value_I_P2_K2, Value_T_P2_K3, Value_I_P2_K4 };
    vaildate_KVS(kvsPortName2, Values_set, expectedKeys);
    Values_set.clear();

    expectedKeys.clear();
    // todo: Key K4 with Value Value_I_P3_K4 is a corner case and
    // the behaviour is undefined as per the Autosar standardss
    expectedKeys = { K2, K3, K4 };
    Values_set = { Value_I_P3_K2, Value_T_P3_K3, Value_I_P3_K4 };
    vaildate_KVS(kvsPortName3, Values_set, expectedKeys);
    Values_set.clear();

    expectedKeys.clear();
    expectedKeys = { K2, K3 };
    Values_set = { Value_I_P4_K2, Value_T_P4_K3 };
    vaildate_KVS(kvsPortName4, Values_set, expectedKeys);
    Values_set.clear();

    expectedKeys.clear();
    expectedKeys = { K2, K3, K4 };
    Values_set = { Value_I_P5_K2, Value_T_P5_K3, Value_I_P5_K4 };
    vaildate_KVS(kvsPortName5, Values_set, expectedKeys);
    Values_set.clear();

    expectedKeys.clear();
    // todo: Key K4 with Value Value_I_P6_K4 is a corner case and
    // the behaviour is undefined as per the Autosar standards
    expectedKeys = { K2, K3, K4 };
    Values_set = { Value_I_P6_K2, Value_T_P6_K3, Value_I_P6_K4 };
    vaildate_KVS(kvsPortName6, Values_set, expectedKeys);
    Values_set.clear();

    expectedKeys.clear();
    expectedKeys = { K1 };

    Values_set = { Value_I_P7_K1 };
    vaildate_KVS(kvsPortName7, Values_set, expectedKeys);
    Values_set.clear();

    Result<InstanceSpecifier> result = InstanceSpecifier::Create(kvsPortName8);
    ASSERT_TRUE(result) << "port name not valid: " << kvsPortName8;

    // Open the KVS
    auto kvs = ara::per::OpenKeyValueStorage(result.Value());
    ASSERT_TRUE(kvs) << "OpenKeyValueStorage failed: " << kvs.Error();

    // Get all keys
    auto keysRes = kvs.Value()->GetAllKeys();
    ASSERT_TRUE(keysRes);
    auto keys = keysRes.Value();
    ASSERT_TRUE(keys.empty()) << "No Keys Present for port " << kvsPortName8 << " in storage" << std::endl;
    Values_set.clear();

    Values_set = { Value_I_P9_K1 };
    vaildate_KVS(kvsPortName9, Values_set, expectedKeys);
    Values_set.clear();

    Values_set = { Value_T_P10_K1 };
    vaildate_KVS(kvsPortName10, Values_set, expectedKeys);
    Values_set.clear();
}

TEST_F(Installation_cfg_preference_QT_UC1, Part3)
{

    std::vector<std::string> expectedfiles = { file1Name, file2Name, file3Name, file4Name };

    std::vector<std::string> expectedfileContent = {
        FS_I_P1_F1_Exp_Content, FS_I_P1_F2_Exp_Content, FS_I_P1_F3_Exp_Content, FS_I_P1_F4_Exp_Content
    };
    validate_FS(filePortName1, expectedfiles, expectedfileContent);

    expectedfileContent.clear();
    expectedfileContent = { FS_I_P2_F1_Exp_Content, FS_I_P2_F2_Exp_Content, FS_I_P2_F3_Exp_Content, FS_I_P2_F4_Exp_Content };
    validate_FS(filePortName2, expectedfiles, expectedfileContent);

    expectedfileContent.clear();
    expectedfileContent = { FS_I_P3_F1_Exp_Content, FS_I_P3_F2_Exp_Content, FS_I_P3_F3_Exp_Content, FS_I_P3_F4_Exp_Content };
    validate_FS(filePortName3, expectedfiles, expectedfileContent);

    expectedfileContent.clear();
    expectedfileContent = { FS_I_P4_F1_Exp_Content, FS_I_P4_F2_Exp_Content, FS_I_P4_F3_Exp_Content, FS_I_P4_F4_Exp_Content };
    validate_FS(filePortName4, expectedfiles, expectedfileContent);

    expectedfileContent.clear();
    expectedfileContent = { FS_I_P5_F1_Exp_Content, FS_I_P5_F2_Exp_Content, FS_I_P5_F3_Exp_Content, FS_I_P5_F4_Exp_Content };
    validate_FS(filePortName5, expectedfiles, expectedfileContent);

    expectedfileContent.clear();
    expectedfileContent = { FS_I_P6_F1_Exp_Content, FS_I_P6_F2_Exp_Content, FS_I_P6_F3_Exp_Content, FS_I_P6_F4_Exp_Content };
    validate_FS(filePortName6, expectedfiles, expectedfileContent);

    expectedfileContent.clear();
    expectedfiles.clear();
    expectedfiles = { file1Name };
    expectedfileContent = { FS_I_P7_F1_Exp_Content };
    validate_FS(filePortName7, expectedfiles, expectedfileContent);

    expectedfileContent.clear();
    expectedfiles.clear();
    expectedfiles = { file1Name };
    expectedfileContent = { FS_I_P8_F1_Exp_Content };
    validate_FS(filePortName8, expectedfiles, expectedfileContent);

    expectedfileContent.clear();
    expectedfiles.clear();
    expectedfiles = { file1Name };
    expectedfileContent = { FS_I_P9_F1_Exp_Content };
    validate_FS(filePortName9, expectedfiles, expectedfileContent);

    expectedfileContent.clear();
    expectedfiles.clear();
    expectedfiles = { file1Name };
    expectedfileContent = { FS_I_P10_F1_Exp_Content };
    validate_FS(filePortName10, expectedfiles, expectedfileContent);
}

TEST_F(Installation_cfg_preference_QT_UC1, Part4)
{

    auto updRes = ara::per::UpdatePersistency();
    EXPECT_TRUE(updRes) << "UpdatePersistency failed: " << updRes.Error();
    std::vector<std::string> expectedfiles = { file2Name, file3Name };

    std::vector<std::string> expectedfileContent = { FS_I_P1_F2_Exp_Content, FS_T_P1_F3_Exp_Content };

    validate_FS(filePortName1, expectedfiles, expectedfileContent);

    expectedfileContent.clear();
    expectedfiles.clear();
    expectedfiles = { file2Name, file3Name, file4Name };
    expectedfileContent = { FS_I_P2_F2_Exp_Content, FS_T_P2_F3_Exp_Content, FS_I_P2_F4_Exp_Content };
    validate_FS(filePortName2, expectedfiles, expectedfileContent);

    expectedfileContent.clear();
    expectedfiles.clear();
    // todo for file4Name, the content of FS_I_P3_F4_Exp_Content is a corner case and
    // the behaviour is undefined as per the Autosar standards
    expectedfiles = { file2Name, file3Name, file4Name };
    expectedfileContent = { FS_I_P3_F2_Exp_Content, FS_T_P3_F3_Exp_Content, FS_I_P3_F4_Exp_Content };
    validate_FS(filePortName3, expectedfiles, expectedfileContent);

    expectedfileContent.clear();
    expectedfiles.clear();
    expectedfiles = { file2Name, file3Name };
    expectedfileContent = { FS_I_P4_F2_Exp_Content, FS_T_P4_F3_Exp_Content };
    validate_FS(filePortName4, expectedfiles, expectedfileContent);

    expectedfileContent.clear();
    expectedfiles.clear();
    expectedfiles = { file2Name, file3Name, file4Name };
    expectedfileContent = { FS_I_P5_F2_Exp_Content, FS_T_P5_F3_Exp_Content, FS_I_P5_F4_Exp_Content };
    validate_FS(filePortName5, expectedfiles, expectedfileContent);

    expectedfileContent.clear();
    expectedfiles.clear();
    // todo: for file4Name, the content of FS_I_P6_F4_Exp_Content is a corner case and
    // the behaviour is undefined as per the Autosar standards
    expectedfiles = { file2Name, file3Name, file4Name };
    expectedfileContent = { FS_I_P6_F2_Exp_Content, FS_T_P6_F3_Exp_Content, FS_I_P6_F4_Exp_Content };
    validate_FS(filePortName6, expectedfiles, expectedfileContent);

    expectedfileContent.clear();
    expectedfiles.clear();
    expectedfiles = { file1Name };
    expectedfileContent = { FS_I_P7_F1_Exp_Content };
    validate_FS(filePortName7, expectedfiles, expectedfileContent);

    Result<InstanceSpecifier> result1 = InstanceSpecifier::Create(filePortName8);
    ASSERT_TRUE(result1) << "port name not valid: " << filePortName8;
    // Open the FS
    auto fsRes = ara::per::OpenFileStorage(result1.Value());
    ASSERT_TRUE(fsRes) << "OpenFileStorage failed: " << fsRes.Error();
    auto fsHdl = fsRes.Value();
    auto fileReadAccessorRes = fsHdl->OpenFileReadOnly(file1Name);
    ASSERT_FALSE(fileReadAccessorRes);

    expectedfileContent.clear();
    expectedfileContent = { FS_I_P9_F1_Exp_Content };
    validate_FS(filePortName9, expectedfiles, expectedfileContent);

    expectedfileContent.clear();
    expectedfileContent = { FS_T_P10_F1_Exp_Content };
    validate_FS(filePortName10, expectedfiles, expectedfileContent);
}

// Test execution
int
main(int argc, char* argv[])
{
    /* Set env variables for logging parameters */
    setenv("LOGTRACEDEFAULTLOGLEVEL", "info", 1);
    setenv("LOGTRACELOGMODE", "network", 1);
    setenv("LOGTRACEPROCESSDESC", "installation_cfg_preference_QT", 1);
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
