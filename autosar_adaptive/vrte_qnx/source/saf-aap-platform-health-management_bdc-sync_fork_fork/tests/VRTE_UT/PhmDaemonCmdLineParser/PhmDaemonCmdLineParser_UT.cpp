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

#include <string_view>

#include "bosch/vrte/saf/daemon/PhmDaemonCmdLineParser.hpp"
#include "gmock/gmock.h"
#include "gtest/gtest.h"

// used to verify certain parser output printed to the user
using ::testing::HasSubstr;

namespace tests
{
namespace unittests
{

/// @brief Unit Test of PhmDaemonCmdLineParser class
///
/// @page PhmDaemonCmdLineParserUnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: PhmDaemonCmdLineParser_UT
///      :id: TS_UT_PHM-DAEMON-CMD-LINE-PARSER
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_TIMERS
///      :tags:
///         test_equi_class,
///         no_test_boundary,
///         no_test_req_based,
///         test_fault_inj,
///         test_interface
///
///      **Test Scope**
///
///          This unit test suite is used to verify the specified functional behavior of `PhmDaemonCmdLineParser` class.
///
///      **Test Design**
///
///      Base for all tests is:
///
///      .. doxygenclass:: tests::unittests::PhmDaemonCmdLineParser_UT
///        :members:
///        :protected-members:
///        :private-members:
///        :project: Platform_Health_Management
///
///      **Test Method Rationales**
///
///          As there are no dedicated requirements for CLI params, requirements based testing method is not
///          applicable.
///          All valid inputs and exemplary invalid inputs have been tested, no further boundary testing is beneficial.
///
///      **Test cases**
///
///      .. doxygenpage:: PhmDaemonCmdLineParserUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
class PhmDaemonCmdLineParser_UT : public ::testing::Test
{
protected:
    /// Used to capture the parsing info/error output for verification
    std::stringstream ostreamOutput_;

    /// Unit under test
    bosch::vrte::saf::daemon::PhmDaemonCmdLineParser<std::stringstream> uut_{ostreamOutput_};
};

/// @page PhmDaemonCmdLineParserUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that passing -h as cmd line argument to the parser prints out the usage of the PHM daemon.**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                | Expected Result                          |
/// +==========+===================================================+==========================================+
/// |  1       | Invoke parseOptions() with "./filename -h"        | | Valid option (1)                       |
/// |          |                                                   | | Help is printed to output stream       |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Invoke parseOptions() with "./filename -?"        | | Invalid option (-1)                    |
/// |          |                                                   | | Help is printed to output stream       |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(PhmDaemonCmdLineParser_UT, PrintUsage)
{
    char* argv[] = {const_cast<char*>("./filename"), const_cast<char*>("-h"), nullptr};
    EXPECT_EQ(1, uut_.parseOptions(2, argv));

    EXPECT_THAT(ostreamOutput_.str(), HasSubstr("Syntax: rb-phmd")) << ostreamOutput_.str();

    char* argv1[] = {const_cast<char*>("./filename"), const_cast<char*>("-?"), nullptr};
    EXPECT_EQ(-1, uut_.parseOptions(2, argv1));

    EXPECT_THAT(ostreamOutput_.str(), HasSubstr("Syntax: rb-phmd")) << ostreamOutput_.str();
}

/// @page PhmDaemonCmdLineParserUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that passing an invalid cmd line argument to the parser prints out the usage of the PHM
/// daemon.**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Invoke parseOptions() with "./filename -k"        | | Invalid option (-1)                    |
/// |          |                                                   | | Help is printed to output stream       |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(PhmDaemonCmdLineParser_UT, InvalidOption)
{
    char* argv[] = {const_cast<char*>("./filename"), const_cast<char*>("-k"), nullptr};
    EXPECT_EQ(-1, uut_.parseOptions(2, argv));

    EXPECT_THAT(ostreamOutput_.str(), HasSubstr("Syntax: rb-phmd")) << ostreamOutput_.str();
}

/// @page PhmDaemonCmdLineParserUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that passing -v as command line argument to the parser prints out the version information of
/// the PHM daemon.**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Invoke parseOptions() with "./filename -v"        | | Valid option (1)                       |
/// |          |                                                   | | Version is printed to output stream    |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(PhmDaemonCmdLineParser_UT, PrintVersion)
{
    char* argv[] = {const_cast<char*>("./filename"), const_cast<char*>("-v"), nullptr};
    EXPECT_EQ(1, uut_.parseOptions(2, argv));

    EXPECT_THAT(ostreamOutput_.str(), HasSubstr("Adaptive AUTOSAR release R")) << ostreamOutput_.str();
}

/// @page PhmDaemonCmdLineParserUnitTestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Verify that PhmDaemonConfig::getApRelease() returns a valid version number**
///
/// +----------+---------------------------------------------------+------------------------------------------+
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Invoke PhmDaemonConfig::getApRelease()            | char* pointer containing the release id  |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Check the release id                              | Rxx-xx                                   |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(PhmDaemonCmdLineParser_UT, VerifyApRelease)
{
    std::string release_id{bosch::vrte::saf::daemon::PhmDaemonConfig::getApRelease()};
    EXPECT_EQ(6, release_id.length());
    EXPECT_EQ('R', release_id.front());
}

}  // namespace unittests
}  // namespace tests

int main(int argc, char** argv)
{
    // The following line must be executed to initialize Google Mock
    //(and Google Test) before running the tests.
    ::testing::InitGoogleMock(&argc, argv);

    return RUN_ALL_TESTS();
}
