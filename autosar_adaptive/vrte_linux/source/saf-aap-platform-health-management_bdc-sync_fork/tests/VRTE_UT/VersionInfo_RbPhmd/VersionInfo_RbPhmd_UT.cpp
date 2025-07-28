//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "VersionInfo_RbPhmd.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace tests
{
namespace unittests
{

/// @brief Unit Test of VersionInfo for PHM daemon
///
/// @page VersionInfo_LibrbPhmdUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: VersionInfo_RbPhmd_UT
///     :id: TS_CLASS_VERSION-INFO-RB-PHMD
///     :status: accepted
///     :tests: SC_BOSCH_VRTE_SAF_DAEMON
///
///     **Test Scope**
///
///         This unit test case is to verify the version information of PHM daemon.
///
///     **Test Design**
///
///         Google test to verify the version information of PHM daemon.
///
///     **Test cases**
///
///     .. doxygenpage:: VersionInfo_RbPhmdUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}
class VersionInfo_RbPhmd_UT : public ::testing::Test
{
protected:
    VersionInfo_RbPhmd_UT()
    {
    }
    void SetUp()
    {
    }
    void TearDown()
    {
    }
    ~VersionInfo_RbPhmd_UT()
    {
    }
};

/// @page VersionInfo_RbPhmdUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the version information of PHM daemon**
///
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |Test Step|        Description                                           |    Expected Result             |
/// +=========+==============================================================+================================+
/// |      1  |Call the function VersionInfo_RbPhmd()                        | None                           |
/// |         |to read the current version information of the PHM daemon.    |                                |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      2  |Check if the read version information has the correct format. | TRUE                           |
/// +---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST(VersionInfo_RbPhmd_UT, VerifyVersionInfo_RbPhmd)
{
    const char* text_p;

    text_p = VersionInfo_RbPhmd();

    std::cout << "Version: " << text_p << std::endl;
    const char* regex = "\\{\"name\":\"rb-phmd\",\"version\":\"[[:digit:]]{1,3}.[[:digit:]]{1,3}.[[:digit:]]{1,3}\"\\}";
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
