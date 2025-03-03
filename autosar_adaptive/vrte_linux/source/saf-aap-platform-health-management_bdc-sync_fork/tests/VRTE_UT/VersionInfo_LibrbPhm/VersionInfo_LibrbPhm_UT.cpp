//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "VersionInfo_LibrbPhm.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace tests
{
namespace unittests
{

/// @brief Unit Test of VersionInfo for PHM library
///
/// @page VersionInfo_LibrbPhmUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: VersionInfo_LibrbPhm_UT
///     :id: TS_CLASS_VERSION-INFO-LIB-RB-PHM
///     :status: accepted
///
///     **Test Scope**
///
///         This unit test case is to verify the version information of PHM library.
///
///     **Test Design**
///
///         Google test to verify the version information of PHM library.
///
///     **Test cases**
///
///     .. doxygenpage:: VersionInfo_LibrbPhmUnitTestCases
///        :project: Platform_Health_Management
///
/// @endverbatim
/// @}
class VersionInfo_LibrbPhm_UT : public ::testing::Test
{
protected:
    VersionInfo_LibrbPhm_UT()
    {
    }
    void SetUp()
    {
    }
    void TearDown()
    {
    }
    ~VersionInfo_LibrbPhm_UT()
    {
    }
};

/// @page VersionInfo_LibrbPhmUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify the version information of PHM library**
///
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |Test Step|        Description                                           |    Expected Result             |
/// +=========+==============================================================+================================+
/// |      1  |Call the function VersionInfo_LibrbPhm()                      | None                           |
/// |         |to read the current version information of the PHM library.   |                                |
/// +---------+--------------------------------------------------------------+--------------------------------+
/// |      2  |Check if the read version information has the correct format. | TRUE                           |
/// +---------+--------------------------------------------------------------+--------------------------------+
///
/// @endverbatim
/// @}
TEST(VersionInfo_LibrbPhm_UT, VerifyVersionInfo_LibrbPhm)
{
    const char* text_p;

    text_p = VersionInfo_LibrbPhm();

    std::cout << "Version: " << text_p << std::endl;
    const char* regex =
        "\\{\"name\":\"librb-phm\",\"version\":\""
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
