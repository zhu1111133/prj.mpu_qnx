//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "VersionInfo_LibrbPhmRecoveryNotification.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace tests
{
namespace unittests
{

/// @brief Unit Test of VersionInfo for recovery-notification library
///
/// @page VersionInfo_LibrbPhmRecoveryNotificationUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: VersionInfo_LibrbPhmRecoveryNotification_UT
///     :id: TS_CLASS_VERSION-INFO-LIB-RB-PHM-RECOVERY-NOTIFICATION
///     :status: accepted
///
///     **Test Scope**
///
///         This unit test case is to verify the version information of recovery-notification library.
///
///     **Test Design**
///
///         Google test to verify the version information of recovery-notification library.
///
///     **Test cases**
///
///     .. doxygenpage:: VersionInfo_LibrbPhmRecoveryNotificationUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}
class VersionInfo_LibrbPhmRecoveryNotification_UT : public ::testing::Test
{
protected:
    VersionInfo_LibrbPhmRecoveryNotification_UT()
    {
    }
    void SetUp()
    {
    }
    void TearDown()
    {
    }
    ~VersionInfo_LibrbPhmRecoveryNotification_UT()
    {
    }
};

/// @page VersionInfo_LibrbPhmRecoveryNotificationUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the version information of recovery-notification library**
///
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |Test Step|        Description                                           |    Expected Result             |
/// +=========+==============================================================+================================+
/// |      1  |Call the function VersionInfo_LibrbPhmRecoveryNotification()  | None                           |
/// |         |to read the current version information of the recovery       |                                |
/// |         |notification library.                                         |                                |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      2  |Check if the read version information has the correct format. | TRUE                           |
/// +---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST(VersionInfo_LibrbPhmRecoveryNotification_UT, VerifyVersionInfo_LibrbPhmRecoveryNotification)
{
    const char* text_p;

    text_p = VersionInfo_LibrbPhmRecoveryNotification();

    std::cout << "Version: " << text_p << std::endl;
    const char* regex =
        "\\{\"name\":\"librb-phm-recovery-notification\",\"version\":\""
        "[[:digit:]]{1,3}.[[:digit:]]{1,3}.[[:digit:]]{1,3}\"\\}";
    std::cout << "Match regular expression: " << regex << std::endl;

    EXPECT_THAT(text_p, ::testing::MatchesRegex(regex));
}

}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    // (and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
