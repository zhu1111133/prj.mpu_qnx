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

#include "VersionInfo_RbPhmd.h"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

namespace tests
{
namespace unittests
{

/// @brief Unit Test of VersionInfo for PHM daemon
///
/// @page VersionInfo_PhmdUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
/// .. test_spec:: VersionInfo_RbPhmd_UT
///     :id: TS_UT_VERSION-INFO-RB-PHMD
///     :status: accepted
///     :tests: SC_BOSCH_VRTE_SAF_DAEMON
///     :tags:
///         no_test_req_based,
///         no_test_boundary,
///         test_equi_class,
///         test_interface,
///         no_test_fault_inj
///
///     **Test Scope**
///
///         This unit test case is to verify the version information of PHM daemon.
///
///     **Test Design**
///
///         Google test to verify the version information of PHM daemon.
///
///      **Test Method Rationales**
///
///         There are no dedicated requirements for this function, requirements based testing method is not
///         applicable. The method has no arguments and returns a static version information, boundary and fault
///         injection testing is therefore not applicable.
///
///     **Test cases**
///
///     .. doxygenpage:: VersionInfo_PhmdUnitTestCases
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

/// @page VersionInfo_PhmdUnitTestCases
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
/// |      2  | Check if the read version information has the format.        | Version format is correct      |
/// |         | {"name":"rb-phmd","version":"#.#.#"} (#: up to 3 digits)     |                                |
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
