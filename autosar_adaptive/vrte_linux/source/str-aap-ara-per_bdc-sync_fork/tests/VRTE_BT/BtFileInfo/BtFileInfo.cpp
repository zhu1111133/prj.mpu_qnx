/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"

#include <tests/common/defined_helper.h>

#include <gtest/gtest.h>

#include <iostream>

DEFINED_GLOBAL_SETUP_MEMBER(creationTime);
DEFINED_GLOBAL_SETUP_MEMBER(modificationTime);
DEFINED_GLOBAL_SETUP_MEMBER(accessTime);
DEFINED_GLOBAL_SETUP_MEMBER(fileCreationState);
DEFINED_GLOBAL_SETUP_MEMBER(fileModificationState);

class BtFileInfo : public ::testing::Test
{ };

/// @brief FileInfo struct is defined
TEST_F(BtFileInfo, S1_FileInfoStructDefined)
{
    // Check that PerErrorDomain is implemented
    EXPECT_TRUE(tests::common::is_defined<ara::per::FileInfo>::value);
}

/// @brief Check that FileInfo.creationTime is a defined member of the FileInfo struct
TEST_F(BtFileInfo, S2_CreationTimeExists)
{
    EXPECT_DEFINED_MEMBER(ara::per::FileInfo, creationTime);
}

/// @brief Check that FileInfo.modificationTime is a defined member of the FileInfo struct
TEST_F(BtFileInfo, S3_ModificationTimeExists)
{
    EXPECT_DEFINED_MEMBER(ara::per::FileInfo, modificationTime);
}

/// @brief Check that FileInfo.accessTime is a defined member of the FileInfo struct
TEST_F(BtFileInfo, S4_AccessTimeExists)
{
    EXPECT_DEFINED_MEMBER(ara::per::FileInfo, accessTime);
}

/// @brief Check that FileInfo.fileCreationState is a defined member of the FileInfo struct
TEST_F(BtFileInfo, S5_FileCreationStateExists)
{
    EXPECT_DEFINED_MEMBER(ara::per::FileInfo, fileCreationState);
}

/// @brief Check that FileInfo.fileModificationState is a defined member of the FileInfo struct
TEST_F(BtFileInfo, S6_FileModificationStateExists)
{
    EXPECT_DEFINED_MEMBER(ara::per::FileInfo, fileModificationState);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
