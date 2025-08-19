/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include "tests/common/fs_helper.h"
#include "tests/generated/test_flatcfg_generated.h"
#include "flatcfg/flatcfg.h"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <sys/stat.h>

#include <algorithm>
#include <cstdlib>
#include <string>
#include <vector>

/// @brief Test suite fixture
class BtLoad : public ::testing::Test
{
  public:
  // environment variable declaration
  static const std::string envVar;
  static std::string envPath;

  /// @brief Run once before first test in suite
  static void
  SetUpTestCase()
  {
    envPath = FileSystemHelper::GetTestDataDirectoryPath();
    ASSERT_FALSE(envPath.empty());
    ASSERT_EQ(0, setenv(envVar.c_str(), envPath.c_str(), 1));
  }
};

// environment variable definition
const std::string BtLoad::envVar = "ECUCFG_ENV_VAR_ROOTFOLDER";
std::string BtLoad::envPath;

/// @brief Attempt to load non-existent SWCL name -> kInvalidSWCLName error
TEST_F(BtLoad, S1_LoadNonExistentSWCLName)
{
  using namespace ara::core;
  using namespace flatcfg;

  FlatCfg cfg(flatbuffers::vrte::TEST {});

  // SWCL name
  const char fileSwcl[] = "NON_EXISTENT";

  // Get list of existing config file names
  Result<Vector<String>> names = cfg.getSwClusterList();
  ASSERT_TRUE(names);
  ASSERT_THAT(*names, ::testing::Not(::testing::Contains(fileSwcl)));

  // Attempt to load non-existent SWCL name
  Result<std::shared_ptr<void>> loadResult = cfg.load(fileSwcl);

  // Check the result
  ASSERT_FALSE(loadResult);
  EXPECT_EQ(loadResult.Error(), FlatCfgErrorCode::kInvalidSWCLName);
}

/// @brief Attempt to load existing SWCL name pointing to non-existent file ->
/// kFileNotFound error
TEST_F(BtLoad, S2_LoadNonExistentFile)
{
  using namespace ara::core;
  using namespace flatcfg;

  FlatCfg cfg(flatbuffers::vrte::TEST {});

  // File path
  const char fileSwcl[] = "DELETE";
  const std::string filePath = BtLoad::envPath + "/test__" + fileSwcl + "_flatcfg.bin";

  // Create config file to be checked
  FileSystemHelper::CreateFile(filePath);

  // Get list of existing config file names
  Result<Vector<String>> names = cfg.getSwClusterList();
  ASSERT_TRUE(names);
  ASSERT_THAT(*names, ::testing::Contains(fileSwcl));

  // Delete created config file
  FileSystemHelper::DeleteFile(filePath);

  // Attempt to load SWCL name corresponding to deleted file
  Result<std::shared_ptr<void>> loadResult = cfg.load(fileSwcl);

  // Check the result
  ASSERT_FALSE(loadResult);
  EXPECT_EQ(loadResult.Error(), FlatCfgErrorCode::kFileNotFound);
}

#ifdef SEC_ENABLED_BSP
/// @brief Attempt to load existing SWCL name pointing to write-only file
/// (EACCESS) -> kFileAccessError
/// @note  Skipped because chmod doesn't affect root - enable when this can be
/// run as non-root user
TEST_F(BtLoad, S3_LoadWriteOnlyFile)
{
  using namespace ara::core;
  using namespace flatcfg;

  FlatCfg cfg(flatbuffers::vrte::TEST {});

  // File path and data
  const char fileSwcl[] = "WRITE_ONLY";
  const std::string filePath = BtLoad::envPath + "/test__" + fileSwcl + "_flatcfg.bin";
  const std::string fileData = "test file data that won't get loaded";

  // Create and write data to config file to be checked
  FileSystemHelper::CreateFile(filePath);
  FileSystemHelper::WriteToFile(filePath, fileData);

  // Make file write-only - returns 0 on success
  ASSERT_EQ(0, chmod(filePath.c_str(), S_IWUSR | S_IWGRP | S_IWOTH));

  // Get list of existing config file names
  Result<Vector<String>> names = cfg.getSwClusterList();
  ASSERT_TRUE(names);
  ASSERT_THAT(*names, ::testing::Contains(fileSwcl));

  // Attempt to load SWCL name corresponding to write-only file
  Result<std::shared_ptr<void>> loadResult = cfg.load(fileSwcl);

  // Check the result
  ASSERT_FALSE(loadResult);
  EXPECT_EQ(loadResult.Error(), FlatCfgErrorCode::kFileAccessError);
}
#endif  // SEC_ENABLED_BSP

/// @brief Attempt to load empty config file -> kFileEmpty error
TEST_F(BtLoad, S4_LoadEmptyFile)
{
  using namespace ara::core;
  using namespace flatcfg;

  FlatCfg cfg(flatbuffers::vrte::TEST {});

  // File path
  const char fileSwcl[] = "EMPTY";
  const std::string filePath = BtLoad::envPath + "/test__" + fileSwcl + "_flatcfg.bin";

  // Create empty config file to be checked
  FileSystemHelper::CreateFile(filePath);

  // Get list of existing config file names
  Result<Vector<String>> names = cfg.getSwClusterList();
  ASSERT_TRUE(names);
  ASSERT_THAT(*names, ::testing::Contains(fileSwcl));

  // Attempt to load SWCL name corresponding to empty file
  Result<std::shared_ptr<void>> loadResult = cfg.load(fileSwcl);

  // Check the result
  ASSERT_FALSE(loadResult);
  EXPECT_EQ(loadResult.Error(), FlatCfgErrorCode::kFileEmpty);
}

/// @brief Attempt to load config file structured for buffer overflow ->
/// kInvalidBinaryFormat error
TEST_F(BtLoad, S5_LoadMaliciousFile)
{
  using namespace ara::core;
  using namespace flatcfg;

  FlatCfg cfg(flatbuffers::vrte::TEST {});

  // File path and data
  const char fileSwcl[] = "MALICIOUS";
  const std::string filePath = BtLoad::envPath + "/test__" + fileSwcl + "_flatcfg.bin";
  const std::string fileData("\0\0\0a", 4);  // need size in constructor, otherwise string is empty
  // ^^ first 4 bytes is interpreted as little endian uint32_t offset to root of
  // table

  // Create and write data to config file to be checked
  FileSystemHelper::CreateFile(filePath);
  FileSystemHelper::WriteToFile(filePath, fileData);

  // Get list of existing config file names
  Result<Vector<String>> names = cfg.getSwClusterList();
  ASSERT_TRUE(names);
  ASSERT_THAT(*names, ::testing::Contains(fileSwcl));

  // Attempt to load SWCL name corresponding to malicious file
  Result<std::shared_ptr<void>> loadResult = cfg.load(fileSwcl);

  // Check the result
  ASSERT_FALSE(loadResult);
  EXPECT_EQ(loadResult.Error(), FlatCfgErrorCode::kInvalidBinaryFormat);
}

/// @brief Attempt to load config file with wrong FC name in binary -> kBadName
/// error
TEST_F(BtLoad, S6_LoadFileWithBadName)
{
  using namespace ara::core;
  using namespace flatcfg;

  FlatCfg cfg(flatbuffers::vrte::TEST {});

  // Expected SWCL name
  const char fileSwcl[] = "BAD_NAME";

  // Get list of existing config file names
  Result<Vector<String>> names = cfg.getSwClusterList();
  ASSERT_TRUE(names);
  ASSERT_THAT(*names, ::testing::Contains(fileSwcl));

  // Attempt to load SWCL name corresponding to valid file with wrong value for
  // FC name in binary
  Result<std::shared_ptr<void>> loadResult = cfg.load(fileSwcl);

  // Check the result
  ASSERT_FALSE(loadResult);
  EXPECT_EQ(loadResult.Error(), FlatCfgErrorCode::kBadName);
}

/// @brief Attempt to load config file with wrong major version in binary ->
/// kBadVersionMajor error
TEST_F(BtLoad, S7_LoadFileWithBadMajorVersion)
{
  using namespace ara::core;
  using namespace flatcfg;

  FlatCfg cfg(flatbuffers::vrte::TEST {});

  // Expected SWCL name
  const char fileSwcl[] = "BAD_VMAJ";

  // Get list of existing config file names
  Result<Vector<String>> names = cfg.getSwClusterList();
  ASSERT_TRUE(names);
  ASSERT_THAT(*names, ::testing::Contains(fileSwcl));

  // Attempt to load SWCL name corresponding to valid file with wrong value for
  // major version in binary
  Result<std::shared_ptr<void>> loadResult = cfg.load(fileSwcl);

  // Check the result
  ASSERT_FALSE(loadResult);
  EXPECT_EQ(loadResult.Error(), FlatCfgErrorCode::kBadVersionMajor);
}

/// @brief Attempt to load config file with wrong minor version in binary ->
/// kBadVersionMinor error
TEST_F(BtLoad, S8_LoadFileWithBadMinorVersion)
{
  using namespace ara::core;
  using namespace flatcfg;

  FlatCfg cfg(flatbuffers::vrte::TEST {});

  // Expected SWCL name
  const char fileSwcl[] = "BAD_VMIN";

  // Get list of existing config file names
  Result<Vector<String>> names = cfg.getSwClusterList();
  ASSERT_TRUE(names);
  ASSERT_THAT(*names, ::testing::Contains(fileSwcl));

  // Attempt to load SWCL name corresponding to valid file with wrong value for
  // minor version in binary
  Result<std::shared_ptr<void>> loadResult = cfg.load(fileSwcl);

  // Check the result
  ASSERT_FALSE(loadResult);
  EXPECT_EQ(loadResult.Error(), FlatCfgErrorCode::kBadVersionMinor);
}

/// @brief Load config file and compare FC name/version, expect matches
/// generated header constants
TEST_F(BtLoad, S9_LoadGoodFile)
{
  using namespace ara::core;
  using namespace flatcfg;

  FlatCfg cfg(flatbuffers::vrte::TEST {});

  // Expected SWCL name
  const char fileSwcl[] = "GOOD";

  // Get list of existing config file names
  Result<Vector<String>> names = cfg.getSwClusterList();
  ASSERT_TRUE(names);
  ASSERT_THAT(*names, ::testing::Contains(fileSwcl));

  // Attempt to load SWCL name corresponding to good file
  Result<std::shared_ptr<void>> loadResult = cfg.load(fileSwcl);

  // Check the result
  ASSERT_TRUE(loadResult);

  // Check parsed binary values
  auto* testPtr = GetTest(loadResult->get());
  auto* namePtr = testPtr->functionCluster();
  ASSERT_NE(nullptr, namePtr);
  ASSERT_STREQ(flatbuffers::vrte::TEST::name(), namePtr->c_str());
  ASSERT_EQ(flatbuffers::vrte::TEST::versionMajor(), testPtr->versionMajor());
  ASSERT_EQ(flatbuffers::vrte::TEST::versionMinor(), testPtr->versionMinor());
}

/// @brief Load config file, modify FC name in binary, reload file, expect
/// failure second time -> kBadName error
TEST_F(BtLoad, S10_LoadModifyReloadGoodFile)
{
  using namespace ara::core;
  using namespace flatcfg;

  FlatCfg cfg(flatbuffers::vrte::TEST {});

  // File path and data
  const char fileSwcl[] = "ALTERED";
  const std::string filePath = BtLoad::envPath + "/test__" + fileSwcl + "_flatcfg.bin";
  const std::string fileData = FileSystemHelper::ReadFromFile(BtLoad::envPath + "/test__GOOD_flatcfg.bin");

  // Create and write data to config file to be checked
  FileSystemHelper::CreateFile(filePath);
  FileSystemHelper::WriteToFile(filePath, fileData);

  // Get list of existing config file names
  Result<Vector<String>> names = cfg.getSwClusterList();
  ASSERT_TRUE(names);
  ASSERT_THAT(*names, ::testing::Contains(fileSwcl));

  // Attempt to load SWCL name corresponding to created file
  Result<std::shared_ptr<void>> loadResult = cfg.load(fileSwcl);

  // Check the result
  ASSERT_TRUE(loadResult);
  // No need to check actual values, that's tested in other scenarios
  // We just care about checking if the file is cached (it shouldn't be)

  // Modify FC name in binary
  const std::string newFileData = FileSystemHelper::ReadFromFile(BtLoad::envPath + "/test__BAD_NAME_flatcfg.bin");
  FileSystemHelper::DeleteFile(filePath);
  FileSystemHelper::CreateFile(filePath);
  FileSystemHelper::WriteToFile(filePath, newFileData);

  // Attempt to load same file again
  loadResult = cfg.load(fileSwcl);

  // Check the result
  ASSERT_FALSE(loadResult);
  EXPECT_EQ(loadResult.Error(), FlatCfgErrorCode::kBadName);
}

// @brief Load multiple configuration files expect success
TEST_F(BtLoad, S11_LoadMultipleConfigurations){
    using namespace ara::core;
    using namespace flatcfg;

    FlatCfg cfg(flatbuffers::vrte::TEST {});

    // File path and data for file A
    const char fileSwclA[] = "MULTIPLEA";
    const std::string filePathA = BtLoad::envPath + "/test__" + fileSwclA + "_flatcfg.bin";
    const std::string fileDataA = FileSystemHelper::ReadFromFile(BtLoad::envPath + "/test__GOOD_flatcfg.bin");

    // File path and data for file B
    const char fileSwclB[] = "MULTIPLEB";
    const std::string filePathB = BtLoad::envPath + "/test__" + fileSwclB + "_flatcfg.bin";
    const std::string fileDataB = FileSystemHelper::ReadFromFile(BtLoad::envPath + "/test__GOOD_flatcfg.bin");

    // Create and write data to config file to be checked for file A
    FileSystemHelper::CreateFile(filePathA);
    FileSystemHelper::WriteToFile(filePathA, fileDataA);

    // Create and write data to config file to be checked for file B
    FileSystemHelper::CreateFile(filePathB);
    FileSystemHelper::WriteToFile(filePathB, fileDataB);

    // Get list of existing config file names
    Result<Vector<String>> names = cfg.getSwClusterList();
    ASSERT_TRUE(names);
    //Check created SWCL name is on list
    ASSERT_THAT(*names, ::testing::Contains(fileSwclA));
    ASSERT_THAT(*names, ::testing::Contains(fileSwclB));

    // Attempt to load SWCL name corresponding to created files
    Result<std::shared_ptr<void>> loadResultA = cfg.load(fileSwclA);
    Result<std::shared_ptr<void>> loadResultB = cfg.load(fileSwclB);
    // Check success
    ASSERT_TRUE(loadResultA);
    ASSERT_TRUE(loadResultB);

}

/// @brief Generic main for tests, returns 0 if all tests run successfully
int
main(int argc, char** argv)
{
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
