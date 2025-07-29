/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include "common/fc_info.h"
#include "common/fs_helper.h"

#include "flatcfg/flatcfg.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>
#include <stdlib.h>
#include <string>
#include <sys/stat.h>
#include <vector>

// FcBase<T> derived classes so that we can construct FlatCfg
DEFINE_GENERATED_FC_INFO(TEST, 4, 5);
DEFINE_GENERATED_FC_INFO(P, 6, 7);

/// @brief Test suite fixture
class BtGetSwClusterList : public ::testing::Test
{
public:
    // environment variable declaration
    static const std::string envVar;
    static const std::string envPath;

    /// @brief Run once before first test case in suite
    static void SetUpTestCase()
    {
        // Delete the folder where the test files are located (if it exists)
        if (FileSystemHelper::PathExists(envPath))
        {
            FileSystemHelper::DeleteFolder(envPath);
        }

        // Set env variable to the config dir - returns 0 on success
        ASSERT_EQ(0, setenv(envVar.c_str(), envPath.c_str(), 1));
    }

    /// @brief Run once after last test case in suite
    static void TearDownTestCase()
    {
        // Delete the test folder
        FileSystemHelper::DeleteFolder(envPath);

        // Unset env variable - returns 0 on success
        ASSERT_EQ(0, unsetenv(envVar.c_str()));
    }

protected:
    /// @brief Run once before every test in suite
    void SetUp() override
    {
        // Create the folder needed for the test
        FileSystemHelper::CreateFolder(envPath);
    }

    /// @brief Run once after every test in suite
    void TearDown() override
    {
        // Delete test folder
        FileSystemHelper::DeleteFolder(envPath);
    }
};

// environment variable definition
const std::string BtGetSwClusterList::envVar = "ECUCFG_ENV_VAR_ROOTFOLDER";
const std::string BtGetSwClusterList::envPath = "./configs";

/// @brief Attempt getSWCL with missing environment variable for config path -> kInvalidConfigPath
TEST_F(BtGetSwClusterList, MissingConfigPathEnvVar)
{
    using namespace ara::core;
    using namespace flatcfg;

    FlatCfg cfg(flatbuffers::vrte::TEST{});

    // File path
    const std::string filePath = BtGetSwClusterList::envPath + "/test__TEST_flatcfg.bin";

    // Create config file to be checked
    FileSystemHelper::CreateFile(filePath);

    // Unset config path environment variable - returns 0 on success
    ASSERT_EQ(0, unsetenv(BtGetSwClusterList::envVar.c_str()));

    // Get list of existing config file names
    Result<Vector<String>> names = cfg.getSwClusterList();

    // Restore environment variable - returns 0 on success
    ASSERT_EQ(0, setenv(BtGetSwClusterList::envVar.c_str(), BtGetSwClusterList::envPath.c_str(), 1));

    // Check the result
    ASSERT_FALSE(names);
    EXPECT_EQ(names.Error(), FlatCfgErrorCode::kInvalidConfigPath);
}

/// @brief Attempt getSWCL with write-only config directory -> kFileAccessError
/// @details Write-only directories are traversable but you cannot see what files they contain
/// @note Skipped because chmod doesn't affect root - enable when this can be run as non-root user
TEST_F(BtGetSwClusterList, WriteOnlyConfigDir)
{
    using namespace ara::core;
    using namespace flatcfg;

    /// @attention Test is currently skipped
    GTEST_SKIP() << "Skipped because chmod doesn't affect root - enable when this can be run as non-root user";

    FlatCfg cfg(flatbuffers::vrte::TEST{});

    // File path
    const std::string filePath = BtGetSwClusterList::envPath + "/test__TEST_flatcfg.bin";

    // Create config file to be checked
    FileSystemHelper::CreateFile(filePath);

    // Save current permissions for config directory - returns 0 on success
    struct stat fs;
    ASSERT_EQ(0, stat(BtGetSwClusterList::envPath.c_str(), &fs));

    // Make config directory write-only - returns 0 on success
    ASSERT_EQ(0, chmod(BtGetSwClusterList::envPath.c_str(), S_IWUSR | S_IWGRP | S_IWOTH));

    // Get list of existing config file names
    Result<Vector<String>> names = cfg.getSwClusterList();

    // Restore permissions for config directory - returns 0 on success
    ASSERT_EQ(0, chmod(BtGetSwClusterList::envPath.c_str(), fs.st_mode));

    // Check the result
    ASSERT_FALSE(names);
    EXPECT_EQ(names.Error(), FlatCfgErrorCode::kFileAccessError);
}

/// @brief Attempt getSWCL with config files for 2 processes -> kMultipleProcessesInPath
TEST_F(BtGetSwClusterList, MultipleProcesses)
{
    using namespace ara::core;
    using namespace flatcfg;

    FlatCfg cfg(flatbuffers::vrte::TEST{});

    // File paths
    const std::string filePathProc1 = BtGetSwClusterList::envPath + "/test_proc1__TEST_flatcfg.bin";
    const std::string filePathProc2 = BtGetSwClusterList::envPath + "/test_proc2__TEST_flatcfg.bin";

    // Create config files to be checked
    FileSystemHelper::CreateFile(filePathProc1);
    FileSystemHelper::CreateFile(filePathProc2);

    // Get list of existing config file names
    Result<Vector<String>> names = cfg.getSwClusterList();

    // Check the result
    ASSERT_FALSE(names);
    EXPECT_EQ(names.Error(), FlatCfgErrorCode::kMultipleProcessesInPath);
}

/// @brief Check that config files containing single character process and config names are accepted
TEST_F(BtGetSwClusterList, SingleCharName)
{
    using namespace ara::core;
    using namespace flatcfg;
    using namespace testing;

    FlatCfg cfg(flatbuffers::vrte::P{});

    // File path
    const std::string filePath = BtGetSwClusterList::envPath + "/p_r__C_flatcfg.bin";

    // Create config file to be checked
    FileSystemHelper::CreateFile(filePath);

    // Get list of existing config file names
    Result<Vector<String>> names = cfg.getSwClusterList();

    // Check the result
    ASSERT_TRUE(names);
    EXPECT_THAT(names.Value(), UnorderedElementsAre("C"));
}

/// @brief Check that config files containing process and config names with invalid UTF-8 codepoints are accepted
/// @note Skipped on QNX because QNX disk filesystems require valid UTF-8 file paths
TEST_F(BtGetSwClusterList, InvalidUTF8Name)
{
    using namespace ara::core;
    using namespace flatcfg;
    using namespace testing;

    /// @attention Test is skipped on QNX
#ifdef __QNX__
    // https://www.qnx.com/developers/docs/7.1/#com.qnx.doc.neutrino.user_guide/topic/files_Filename_rules.html
    GTEST_SKIP() << "Skipped on QNX because QNX disk filesystems require valid UTF-8 file paths.";
#endif

    FlatCfg cfg(flatbuffers::vrte::TEST{});

    // Config names
    // Sequences found at https://www.php.net/manual/en/reference.pcre.pattern.modifiers.php#54805
    std::vector<std::string> configNames {
        "\xc3\x28",  // invalid 2 octet sequence
        "\xa0\xa1",  // invalid sequence identifier
        "\xe2\x28\xa1",  // invalid 3 octet sequence (in 2nd octet)
        "\xe2\x82\x28",  // invalid 3 octet sequence (in 3rd octet)
        "\xf0\x28\x8c\xbc",  // invalid 4 octet sequence (in 2nd octet)
        "\xf0\x90\x28\xbc",  // invalid 4 octet sequence (in 3rd octet)
        "\xf0\x28\x8c\x28"   // invalid 4 octet sequence (in 4th octet)
    };

    // Create config files to be checked
    for (const auto& name : configNames)
    {
        FileSystemHelper::CreateFile(BtGetSwClusterList::envPath + "/test__" + name + "_flatcfg.bin");
    }

    // Get list of existing config file names
    Result<Vector<String>> names = cfg.getSwClusterList();

    // Check the result
    ASSERT_TRUE(names);
    EXPECT_THAT(names.Value(), UnorderedElementsAreArray(configNames));
}

/// @brief Call getSWCL with config name with legal and illegal file ending, illegal file should be filtered out
TEST_F(BtGetSwClusterList, FilterIllegalNames)
{
    using namespace ara::core;
    using namespace flatcfg;
    using namespace testing;

    FlatCfg cfg(flatbuffers::vrte::TEST{});

    // File paths
    const std::string legalFilePath = BtGetSwClusterList::envPath + "/test__LEGAL_flatcfg.bin"; // ok
    const std::string illegalFilePath = BtGetSwClusterList::envPath + "/test__ILLEGAL_bad.bin"; // filtered

    // Create config files to be checked
    FileSystemHelper::CreateFile(legalFilePath);
    FileSystemHelper::CreateFile(illegalFilePath);

    // Get list of existing config file names
    Result<Vector<String>> names = cfg.getSwClusterList();

    // Check the result
    ASSERT_TRUE(names);
    EXPECT_THAT(names.Value(), UnorderedElementsAre("LEGAL"));
}

/// @brief Check that unrecognised process names are filtered out
TEST_F(BtGetSwClusterList, FilterUnrecognisedProcessNames)
{
    using namespace ara::core;
    using namespace flatcfg;
    using namespace testing;

    FlatCfg cfg(flatbuffers::vrte::TEST{});

    // File paths
    const std::string recognisedFilePath = BtGetSwClusterList::envPath + "/test__Good_flatcfg.bin"; // ok
    const std::string unrecognisedFilePath = BtGetSwClusterList::envPath + "/hmm__Bad_flatcfg.bin"; // filtered

    // Create config files to be checked
    FileSystemHelper::CreateFile(recognisedFilePath);
    FileSystemHelper::CreateFile(unrecognisedFilePath);

    // Get list of existing config file names
    Result<Vector<String>> names = cfg.getSwClusterList();

    // Check the result
    ASSERT_TRUE(names);
    EXPECT_THAT(names.Value(), UnorderedElementsAre("Good"));
}

/// @brief Check that extended FC names (e.g. tester for test) are filtered out
TEST_F(BtGetSwClusterList, FilterExtendedFcNames)
{
    using namespace ara::core;
    using namespace flatcfg;
    using namespace testing;

    FlatCfg cfg(flatbuffers::vrte::TEST{});

    // File paths
    const std::string normalFilePath = BtGetSwClusterList::envPath + "/test__Good_flatcfg.bin";     // ok
    const std::string extendedFilePath = BtGetSwClusterList::envPath + "/tester__Bad_flatcfg.bin";  // filtered

    // Create config files to be checked
    FileSystemHelper::CreateFile(normalFilePath);
    FileSystemHelper::CreateFile(extendedFilePath);

    // Get list of existing config file names
    Result<Vector<String>> names = cfg.getSwClusterList();

    // Check the result
    ASSERT_TRUE(names);
    EXPECT_THAT(names.Value(), UnorderedElementsAre("Good"));
}

/// @brief Check that non-regular files are filtered out
TEST_F(BtGetSwClusterList, FilterNonRegularFiles)
{
    using namespace ara::core;
    using namespace flatcfg;
    using namespace testing;

    FlatCfg cfg(flatbuffers::vrte::TEST{});

    // create directory with valid SwCluster name - returns 0 on success
    const std::string dirPath = BtGetSwClusterList::envPath + "/test__mkdir_flatcfg.bin";
    ASSERT_EQ(0, mkdir(dirPath.c_str(), S_IRWXU | S_IRGRP | S_IXGRP | S_IROTH | S_IXOTH)); // chmod 755

    // create named fifo pipe with valid SwCluster name - returns 0 on success
    const std::string fifoPath = BtGetSwClusterList::envPath + "/test__mkfifo_flatcfg.bin";
    ASSERT_EQ(0, mkfifo(fifoPath.c_str(), S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH)); // chmod 644

    // create regular file with valid SwCluster name
    const std::string regFilePath = BtGetSwClusterList::envPath + "/test__file_flatcfg.bin";
    FileSystemHelper::CreateFile(regFilePath);

    // Get list of existing config file names
    Result<Vector<String>> names = cfg.getSwClusterList();

    // Check the result
    ASSERT_TRUE(names);
    EXPECT_THAT(names.Value(), UnorderedElementsAre("file"));
}

/// @brief Check that various SWCL names are recognised correctly
TEST_F(BtGetSwClusterList, VariousSWCLNames)
{
    using namespace ara::core;
    using namespace flatcfg;
    using namespace testing;

    FlatCfg cfg(flatbuffers::vrte::TEST{});

    // Config names
    std::vector<std::string> configNames { "SWCL3_long", "SWCL2_very_long", "SWCL7_flatcfg", "flatcfg_SWCL13" };

    // Create config files to be checked
    for (const auto& name : configNames)
    {
        FileSystemHelper::CreateFile(BtGetSwClusterList::envPath + "/test__" + name + "_flatcfg.bin");
    }

    // Get list of existing config file names
    Result<Vector<String>> names = cfg.getSwClusterList();

    // Check the result
    ASSERT_TRUE(names);
    EXPECT_THAT(names.Value(), UnorderedElementsAreArray(configNames));
}

/// @brief Check that getSWCL with empty config directory returns empty list (and not error)
TEST_F(BtGetSwClusterList, EmptyConfigDirectory)
{
    using namespace ara::core;
    using namespace flatcfg;

    FlatCfg cfg(flatbuffers::vrte::TEST{});

    // Do not create any config files

    // Get list of existing config file names
    Result<Vector<String>> names = cfg.getSwClusterList();

    // Check the result
    ASSERT_TRUE(names);
    EXPECT_EQ(names->empty(), true);
}

/// @brief Generic main for tests, returns 0 if all tests run successfully
int main(int argc, char** argv)
{
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}