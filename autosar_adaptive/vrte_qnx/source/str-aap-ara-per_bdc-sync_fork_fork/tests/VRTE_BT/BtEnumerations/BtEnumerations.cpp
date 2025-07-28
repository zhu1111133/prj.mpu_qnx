/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "ara/per/file_storage.h"
#include "ara/per/per_error_domain.h"
#include "ara/per/recovery.h"

#include "tests/common/filesystem.h"

#include <gtest/gtest.h>

#include <iostream>

using namespace ara::per;
using namespace ara::core;

class BtEnumerations : public ::testing::Test
{ };

/// @brief OpenMode contains the required enum values with the expected numeric value
TEST_F(BtEnumerations, S1_OpenModeContainsRequiredEnumValues)
{
    // Check that all of the OpenMode enum values match the expected numeric value
    EXPECT_EQ(static_cast<std::uint32_t>(OpenMode::kAtTheBeginning), (1 << 0));
    EXPECT_EQ(static_cast<std::uint32_t>(OpenMode::kAtTheEnd), (1 << 1));
    EXPECT_EQ(static_cast<std::uint32_t>(OpenMode::kTruncate), (1 << 2));
    EXPECT_EQ(static_cast<std::uint32_t>(OpenMode::kAppend), (1 << 3));
}

/// @brief Combine kAtTheBeginning and kTruncate using operator | of OpenMode
TEST_F(BtEnumerations, S2_OpenModeCombineAtTheBeginningAndTruncateUsingOr)
{
    // Use operator| to combine kAtTheBeginning and kTruncate
    const OpenMode mode { OpenMode::kAtTheBeginning | OpenMode::kTruncate };
    const std::uint32_t expectedValue { static_cast<std::uint32_t>(OpenMode::kAtTheBeginning) |
                                        static_cast<std::uint32_t>(OpenMode::kTruncate) };
    // Check the combined mode
    EXPECT_EQ(static_cast<std::uint32_t>(mode), expectedValue);
}

/// @brief Combine kAtTheEnd and kAppend using operator | of OpenMode
TEST_F(BtEnumerations, S3_OpenModeCombineAtTheEndAndAppendUsingOr)
{
    // Use operator| to combine kAtTheEnd and kAppend
    const OpenMode mode = { OpenMode::kAtTheEnd | OpenMode::kAppend };
    const std::uint32_t expectedValue { static_cast<std::uint32_t>(OpenMode::kAtTheEnd) |
                                        static_cast<std::uint32_t>(OpenMode::kAppend) };

    // Check the combined mode
    EXPECT_EQ(static_cast<std::uint32_t>(mode), expectedValue);
}

/// @brief Combine kAtTheEnd and kTruncate using operator |= of OpenMode
TEST_F(BtEnumerations, S4_OpenModeCombineAtTheEndAndTruncateUsingCompoundOr)
{
    // Use operator|= to combine kAtTheEnd and kTruncate
    OpenMode mode { OpenMode::kAtTheEnd };
    mode |= OpenMode::kTruncate;
    const std::uint32_t expectedValue { static_cast<std::uint32_t>(OpenMode::kAtTheEnd) |
                                        static_cast<std::uint32_t>(OpenMode::kTruncate) };

    // Check the combined mode
    EXPECT_EQ(static_cast<std::uint32_t>(mode), expectedValue);
}

/// @brief Combine kAtTheBeginning and kAppend using operator |= of OpenMode
TEST_F(BtEnumerations, S5_OpenModeCombineAtTheBeginningAndAppendUsingCompoundOr)
{
    // Use operator|= to combine kAtTheBeginning and kAppend
    OpenMode mode { OpenMode::kAtTheBeginning };
    mode |= OpenMode::kAppend;
    const std::uint32_t expectedValue { static_cast<std::uint32_t>(OpenMode::kAtTheBeginning) |
                                        static_cast<std::uint32_t>(OpenMode::kAppend) };

    // Check the combined mode
    EXPECT_EQ(static_cast<std::uint32_t>(mode), expectedValue);
}

/// @brief PerErrc contains the required enum values with the expected numeric value
TEST_F(BtEnumerations, S6_PerErrcContainsRequiredEnumValues)
{
    // Check that all of the PerErrc errors match the expected numeric value
    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(PerErrc::kStorageNotFound), 1);
    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(PerErrc::kKeyNotFound), 2);
    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(PerErrc::kIllegalWriteAccess), 3);
    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(PerErrc::kPhysicalStorageFailure), 4);
    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(PerErrc::kIntegrityCorrupted), 5);
    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(PerErrc::kValidationFailed), 6);
    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(PerErrc::kEncryptionFailed), 7);
    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(PerErrc::kDataTypeMismatch), 8);
    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(PerErrc::kInitValueNotAvailable), 9);
    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(PerErrc::kResourceBusy), 10);
    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(PerErrc::kOutOfStorageSpace), 12);
    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(PerErrc::kFileNotFound), 13);
    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(PerErrc::kInvalidPosition), 15);
    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(PerErrc::kIsEof), 16);
    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(PerErrc::kInvalidOpenMode), 17);
    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(PerErrc::kInvalidSize), 18);
    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(PerErrc::kExtGeneric), 256);
    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(PerErrc::kExtParameter), 257);
    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(PerErrc::kExtInternal), 258);
    EXPECT_EQ(static_cast<ara::core::ErrorDomain::CodeType>(PerErrc::kExtNotImplemented), 259);
}

/// @brief FileCreationState contains the required enum values with the expected numeric value
TEST_F(BtEnumerations, S7_FileCreationStateContainsRequiredEnumValues)
{
    // Check that all of the FileCreationState values match the expected numeric value
    EXPECT_EQ(static_cast<std::uint32_t>(FileCreationState::kCreatedDuringInstallion), 1);
    EXPECT_EQ(static_cast<std::uint32_t>(FileCreationState::kCreatedDuringUpdate), 2);
    EXPECT_EQ(static_cast<std::uint32_t>(FileCreationState::kCreatedDuringReset), 3);
    EXPECT_EQ(static_cast<std::uint32_t>(FileCreationState::kCreatedDuringRecovery), 4);
    EXPECT_EQ(static_cast<std::uint32_t>(FileCreationState::kCreatedByApplication), 5);
}

/// @brief FileModificationState contains the required enum values with the expected numeric value
TEST_F(BtEnumerations, S8_FileModificationStateContainsRequiredEnumValues)
{
    // Check that all of the FileModificationState values match the expected numeric value
    EXPECT_EQ(static_cast<std::uint32_t>(FileModificationState::kModifiedDuringUpdate), 2);
    EXPECT_EQ(static_cast<std::uint32_t>(FileModificationState::kModifiedDuringReset), 3);
    EXPECT_EQ(static_cast<std::uint32_t>(FileModificationState::kModifiedDuringRecovery), 4);
    EXPECT_EQ(static_cast<std::uint32_t>(FileModificationState::kModifiedByApplication), 5);
}

/// @brief RecoveryReportKind contains the required enum values with the expected numeric value
TEST_F(BtEnumerations, S9_RecoveryReportKindContainsRequiredEnumValues)
{
    // Check that all of the RecoveryReportKind values match the expected numeric value
    EXPECT_EQ(static_cast<std::uint32_t>(RecoveryReportKind::kKeyValueStorageRecoveryFailed), 1);
    EXPECT_EQ(static_cast<std::uint32_t>(RecoveryReportKind::kKeyValueStorageRecovered), 2);
    EXPECT_EQ(static_cast<std::uint32_t>(RecoveryReportKind::kKeyRecoveryFailed), 3);
    EXPECT_EQ(static_cast<std::uint32_t>(RecoveryReportKind::kKeyRecovered), 4);
    EXPECT_EQ(static_cast<std::uint32_t>(RecoveryReportKind::kFileStorageRecoveryFailed), 5);
    EXPECT_EQ(static_cast<std::uint32_t>(RecoveryReportKind::kFileStorageRecovered), 6);
    EXPECT_EQ(static_cast<std::uint32_t>(RecoveryReportKind::kFileRecoveryFailed), 7);
    EXPECT_EQ(static_cast<std::uint32_t>(RecoveryReportKind::kFileRecovered), 8);
}

/// @brief Origin contains the required enum values with the expected numeric value
TEST_F(BtEnumerations, S10_OriginContainsRequiredEnumValues)
{
    // Check that all of the Origin values match the expected numeric value
    EXPECT_EQ(static_cast<std::uint32_t>(Origin::kBeginning), 0);
    EXPECT_EQ(static_cast<std::uint32_t>(Origin::kCurrent), 1);
    EXPECT_EQ(static_cast<std::uint32_t>(Origin::kEnd), 2);
}

int
main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
