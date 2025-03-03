/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"
#include "ara/per/key_value_storage.h"
#include "ara/per/per_error_domain.h"
#include "ara/per/update.h"

#include "ara/core/initialization.h"
#include "ara/core/result.h"
#include "ara/core/string.h"
#include "ara/core/string_view.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <fstream>
#include <iostream>

using ::testing::_;
using ::testing::Invoke;
using ::testing::Return;

using ara::core::InstanceSpecifier;
using ara::core::Result;

constexpr auto kvsPortName("DB1_R_PORT");
constexpr auto filePortName("File_R_Port");
constexpr auto file1Name("File1");
constexpr auto file2Name("File2");
constexpr auto processIdentifierEnv("PROCESSIDENTIFIER");
constexpr auto installedStorageFileDirPath1("/opt/vrte/str-aap-ara-per/var/");
constexpr auto installedStorageFileDirPath2("/storages.csv");

std::string g_version;

// helper function to fetch strings from csv formatted data
ara::core::Vector<ara::core::String>
lineToElementPair(ara::core::String line)
{
    ara::core::Vector<ara::core::String> vec;
    while (!line.empty())
    {
        auto pos = line.find(',');
        if (pos != std::string::npos)
        {
            vec.push_back(line.substr(0, pos));
            line.erase(0, pos + 1);
        }
        else
        {
            vec.push_back(line);
            line.clear();
        }
    }
    return vec;
}

// Common helper function
/*
 * versionComparer
 *   - Enter Exec and Storage Version whihc needs to be compared
 *   - pass empty string as parameter to skip a checking a version
 */
bool
versionComparer(std::string compareVersionExec, std::string compareStorageVersion)
{
    bool result(true);

    // compute the version info file path
    std::string persistencyStorageListFilePath = installedStorageFileDirPath1;
    persistencyStorageListFilePath += getenv(processIdentifierEnv);
    persistencyStorageListFilePath += installedStorageFileDirPath2;

    // Try to open the given file and read in the stored version numbers
    std::ifstream persistencyStorageFile(persistencyStorageListFilePath);
    if (persistencyStorageFile.is_open())
    {  // File exists and is open now
        std::string readStorageVersion("");
        std::string readVersionExec("");

        std::string helper;
        getline(persistencyStorageFile, helper);
        auto Vec = lineToElementPair(helper);
        if (Vec.size() == 5)
        {
            readVersionExec = Vec[1].c_str();
            readStorageVersion = Vec[2].c_str();
        }
        else
        {
            std::cout << "Vector String read from persistencyStorageFile is not proper" << std::endl;
        }

        // now compare the given versions
        // compare returns zero only if it matches
        if (compareVersionExec.compare(readVersionExec) != 0)
        {
            std::cout << "Exec version mismatch read:" << readVersionExec << " expected:" << compareVersionExec
                      << std::endl;
            result = false;
        }

        // compare returns zero only if it matches
        if (compareStorageVersion.compare(readStorageVersion) != 0)
        {
            std::cout << "Storage version mismatch read:" << readStorageVersion << " expected:" << compareStorageVersion
                      << std::endl;
            result = false;
        }
    }
    else
    {
        result = false;
    }

    return result;
}

/*
 * updateCallback
 *   - callback to be registered with persistency invoked if update occurs
 */
static bool updateCallbackCalled(false);

void
updateCallback(ara::core::InstanceSpecifier storage, ara::core::String version)
{
    (void)storage;
    (void)version;

    g_version = version.data();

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

/* Test case for update callback SWQT */
/* Test script for use case 1 */
class Installation_callback_QT_UC1 : public testing::Test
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

TEST_F(Installation_callback_QT_UC1, Part1)
{
    Result<InstanceSpecifier> result = InstanceSpecifier::Create(kvsPortName);
    ASSERT_TRUE(result) << "port name not valid: " << kvsPortName;

    // Register the update callback
    ara::per::RegisterApplicationDataUpdateCallback(updateCallback);

    // Open the KVS
    auto kvsRes = ara::per::OpenKeyValueStorage(result.Value());
    ASSERT_TRUE(kvsRes) << "OpenKeyValueStorage failed: " << kvsRes.Error();

    // Check if callback is called
    EXPECT_FALSE(readAndResetUpdateCallbackFlag()) << "Update callback called";  // install phase

    // check the versions are as expected
    EXPECT_TRUE(versionComparer("1.0.0-0", "1.0.0-0")) << "CheckVersion failed:";
}

TEST_F(Installation_callback_QT_UC1, Part2)
{
    Result<InstanceSpecifier> result = InstanceSpecifier::Create(kvsPortName);
    ASSERT_TRUE(result) << "port name not valid: " << kvsPortName;

    // Register the update callback
    ara::per::RegisterApplicationDataUpdateCallback(updateCallback);

    // Open the KVS
    auto kvsRes = ara::per::OpenKeyValueStorage(result.Value());
    ASSERT_TRUE(kvsRes) << "OpenKeyValueStorage failed: " << kvsRes.Error();

    // Check if callback is called
    EXPECT_TRUE(readAndResetUpdateCallbackFlag()) << "Update callback not called";
    EXPECT_EQ(g_version, "1.0.0-0");

    // check the versions are as expected
    EXPECT_TRUE(versionComparer("1.5.0-0", "1.5.0-0")) << "CheckVersion failed:";
}

TEST_F(Installation_callback_QT_UC1, Part3)
{
    Result<InstanceSpecifier> result = InstanceSpecifier::Create(filePortName);
    ASSERT_TRUE(result) << "port name not valid: " << filePortName;

    // Register the update callback
    ara::per::RegisterApplicationDataUpdateCallback(updateCallback);

    // Open the FS
    auto fsRes = ara::per::OpenFileStorage(result.Value());
    EXPECT_TRUE(fsRes) << "OpenFileStorage failed: " << fsRes.Error();

    // Check if callback is called
    // This should fail because this will install the storage rather than update it
    // Installing kvs above does not install fs
    EXPECT_FALSE(readAndResetUpdateCallbackFlag()) << "Update callback called";

    // check the versions are as expected
    EXPECT_TRUE(versionComparer("1.5.0-0", "1.5.0-0")) << "CheckVersion failed:";
}

TEST_F(Installation_callback_QT_UC1, Part4)
{
    // Register the update callback
    ara::per::RegisterApplicationDataUpdateCallback(updateCallback);

    // Call update persistency API
    auto updRes = ara::per::UpdatePersistency();
    ASSERT_TRUE(updRes) << "UpdatePersistency failed: " << updRes.Error();

    // Check if callback is called
    EXPECT_TRUE(readAndResetUpdateCallbackFlag()) << "Update callback not called";
    EXPECT_EQ(g_version, "1.7.0-0");

    // check the versions are as expected
    EXPECT_TRUE(versionComparer("2.0.0-0", "2.0.0-0")) << "CheckVersion failed:";
}

/* Test script for use case 2 */
class Installation_callback_QT_UC2 : public testing::Test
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

TEST_F(Installation_callback_QT_UC2, Part1)
{
    // Register the update callback
    ara::per::RegisterApplicationDataUpdateCallback(updateCallback);

    // Call update persistency API
    auto updRes = ara::per::UpdatePersistency();
    EXPECT_TRUE(updRes) << "UpdatePersistency failed: " << updRes.Error();

    // Check if callback is called
    EXPECT_FALSE(readAndResetUpdateCallbackFlag()) << "Update callback called";

    // check the versions are as expected
    EXPECT_TRUE(versionComparer("1.0.0-0", "1.0.0-0")) << "CheckVersion failed:";
}

TEST_F(Installation_callback_QT_UC2, Part2)
{
    Result<InstanceSpecifier> result = InstanceSpecifier::Create(kvsPortName);
    ASSERT_TRUE(result) << "port name not valid: " << kvsPortName;

    // Register the update callback
    ara::per::RegisterApplicationDataUpdateCallback(updateCallback);

    // Open the KVS
    auto kvsRes = ara::per::OpenKeyValueStorage(result.Value());
    EXPECT_TRUE(kvsRes) << "OpenKeyValueStorage failed: " << kvsRes.Error();

    // Check if callback is called
    EXPECT_FALSE(readAndResetUpdateCallbackFlag()) << "Update callback is called";

    // check the versions are as expected
    EXPECT_TRUE(versionComparer("1.0.0-0", "1.0.0-0")) << "CheckVersion failed:";
}

TEST_F(Installation_callback_QT_UC2, Part3)
{
    Result<InstanceSpecifier> result = InstanceSpecifier::Create(filePortName);
    ASSERT_TRUE(result) << "port name not valid: " << filePortName;

    // Register the update callback
    ara::per::RegisterApplicationDataUpdateCallback(updateCallback);

    // Open the FS
    auto fsRes = ara::per::OpenFileStorage(result.Value());
    EXPECT_TRUE(fsRes) << "OpenFileStorage failed: " << fsRes.Error();

    // Check if callback is called
    EXPECT_FALSE(readAndResetUpdateCallbackFlag()) << "Update callback is called";

    // check the versions are as expected
    EXPECT_TRUE(versionComparer("1.0.0-0", "1.0.0-0")) << "CheckVersion failed:";
}

TEST_F(Installation_callback_QT_UC2, Part4)
{
    // Register the update callback
    ara::per::RegisterApplicationDataUpdateCallback(updateCallback);

    // Call update persistency API
    auto updRes = ara::per::UpdatePersistency();
    EXPECT_TRUE(updRes) << "UpdatePersistency failed: " << updRes.Error();

    // Check if callback is called
    EXPECT_FALSE(readAndResetUpdateCallbackFlag()) << "Update callback is called";

    // check the versions are as expected
    EXPECT_TRUE(versionComparer("1.0.0-0", "1.0.0-0")) << "CheckVersion failed:";
}

/* Test script for use case 3 */
class Installation_callback_QT_UC3 : public testing::Test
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

TEST_F(Installation_callback_QT_UC3, Part1)
{
    // Register the update callback
    ara::per::RegisterApplicationDataUpdateCallback(updateCallback);

    // Call update persistency API
    auto updRes = ara::per::UpdatePersistency();
    EXPECT_TRUE(updRes) << "UpdatePersistency failed: " << updRes.Error();

    // Check if callback is called
    EXPECT_TRUE(readAndResetUpdateCallbackFlag()) << "Update callback not called";
    EXPECT_EQ(g_version, "1.0.0-0");

    // check the versions are as expected
    EXPECT_TRUE(versionComparer("5.0.0-0", "5.0.0-0")) << "CheckVersion failed:";
}

TEST_F(Installation_callback_QT_UC3, Part2)
{
    Result<InstanceSpecifier> result = InstanceSpecifier::Create(kvsPortName);
    ASSERT_TRUE(result) << "port name not valid: " << kvsPortName;

    // Register the update callback
    ara::per::RegisterApplicationDataUpdateCallback(updateCallback);

    // Open the KVS
    auto kvsRes = ara::per::OpenKeyValueStorage(result.Value());
    EXPECT_TRUE(kvsRes) << "OpenKeyValueStorage failed: " << kvsRes.Error();

    // Check if callback is called
    EXPECT_FALSE(readAndResetUpdateCallbackFlag()) << "Update callback is called";
}

TEST_F(Installation_callback_QT_UC3, Part3)
{
    Result<InstanceSpecifier> result = InstanceSpecifier::Create(filePortName);
    ASSERT_TRUE(result) << "port name not valid: " << filePortName;

    // Register the update callback
    ara::per::RegisterApplicationDataUpdateCallback(updateCallback);

    // Open the FS
    auto fsRes = ara::per::OpenFileStorage(result.Value());
    EXPECT_TRUE(fsRes) << "OpenFileStorage failed: " << fsRes.Error();

    // Check if callback is called
    EXPECT_FALSE(readAndResetUpdateCallbackFlag()) << "Update callback is called";
}

TEST_F(Installation_callback_QT_UC3, Part4)
{
    // Register the update callback
    ara::per::RegisterApplicationDataUpdateCallback(updateCallback);

    // Call update persistency API
    auto updRes = ara::per::UpdatePersistency();
    EXPECT_TRUE(updRes) << "UpdatePersistency failed: " << updRes.Error();

    // Check if callback is called
    EXPECT_FALSE(readAndResetUpdateCallbackFlag()) << "Update callback is called";
}

/* Test script for use case 4 */
class Installation_callback_QT_UC4 : public testing::Test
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

TEST_F(Installation_callback_QT_UC4, Part1)
{
    Result<InstanceSpecifier> result = InstanceSpecifier::Create(kvsPortName);
    ASSERT_TRUE(result) << "port name not valid: " << kvsPortName;

    // Open the KVS
    auto kvsRes = ara::per::OpenKeyValueStorage(result.Value());
    ASSERT_TRUE(kvsRes) << "OpenKeyValueStorage failed: " << kvsRes.Error();

    // check the versions are as expected
    EXPECT_TRUE(versionComparer("1.0.0-0", "1.0.0-0")) << "CheckVersion failed:";
}

TEST_F(Installation_callback_QT_UC4, Part2)
{
    Result<InstanceSpecifier> result = InstanceSpecifier::Create(kvsPortName);
    ASSERT_TRUE(result) << "port name not valid: " << kvsPortName;

    // Open the KVS
    auto kvsRes = ara::per::OpenKeyValueStorage(result.Value());
    ASSERT_TRUE(kvsRes) << "OpenKeyValueStorage failed: " << kvsRes.Error();

    // check the versions are as expected
    EXPECT_TRUE(versionComparer("1.5.0-0", "1.5.0-0")) << "CheckVersion failed:";
}

TEST_F(Installation_callback_QT_UC4, Part3)
{
    Result<InstanceSpecifier> result = InstanceSpecifier::Create(filePortName);
    ASSERT_TRUE(result) << "port name not valid: " << filePortName;

    // Open the FS
    auto fsRes = ara::per::OpenFileStorage(result.Value());
    EXPECT_TRUE(fsRes) << "OpenFileStorage failed: " << fsRes.Error();

    // check the versions are as expected
    EXPECT_TRUE(versionComparer("1.5.0-0", "1.5.0-0")) << "CheckVersion failed:";
}

TEST_F(Installation_callback_QT_UC4, Part4)
{
    // Call update persistency API
    auto updRes = ara::per::UpdatePersistency();
    EXPECT_TRUE(updRes) << "UpdatePersistency failed: " << updRes.Error();

    // check the versions are as expected
    EXPECT_TRUE(versionComparer("2.0.0-0", "2.0.0-0")) << "CheckVersion failed:";
}

// Test execution
int
main(int argc, char* argv[])
{
    /* Set env variables for logging parameters */
    setenv("LOGTRACEDEFAULTLOGLEVEL", "info", 1);
    setenv("LOGTRACELOGMODE", "network", 1);
    setenv("LOGTRACEPROCESSDESC", "installation_callback_QT", 1);
    setenv("LOGTRACEPROCESSID", "IN-C", 1);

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
