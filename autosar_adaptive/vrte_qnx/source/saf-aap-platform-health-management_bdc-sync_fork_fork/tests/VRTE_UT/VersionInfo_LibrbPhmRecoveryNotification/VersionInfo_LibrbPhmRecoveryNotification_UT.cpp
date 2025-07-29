//=====================================================================================
// C O P Y R I G H T
//-------------------------------------------------------------------------------------
// \copyright (c) 2021-2024, Robert Bosch GmbH and ETAS GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//=====================================================================================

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
///     :id: TS_UT_VERSION-INFO-LIB-RB-PHM-RECOVERY-NOTIFICATION
///     :status: accepted
///     :tests: SC_ARA_PHM_RECOVERY-NOTIFICATION
///     :tags:
///         no_test_req_based,
///         no_test_boundary,
///         test_equi_class,
///         test_interface,
///         no_test_fault_inj
///
///     **Test Scope**
///
///         This unit test case is to verify the version information of recovery-notification library.
///
///     **Test Design**
///
///         Google test to verify the version information of recovery-notification library.
///
///      **Test Method Rationales**
///
///         There are no dedicated requirements for this function, requirements based testing method is not
///         applicable. The method has no arguments and returns a static version information, boundary and fault
///         injection testing is therefore not applicable.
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
/// |      2  | Check if the read version information has the format.        | Version format is correct      |
/// |         | {"name":"librb-phm-recovery-notification",                   |                                |
/// |         | "version":"#.#.#"} (#: up to 3 digits)                       |                                |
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
