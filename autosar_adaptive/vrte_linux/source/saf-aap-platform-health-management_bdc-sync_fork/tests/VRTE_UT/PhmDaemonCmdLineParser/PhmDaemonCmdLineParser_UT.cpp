//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2021 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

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
///  .. test_spec:: PhmDaemonCmdLineParser Unit Test
///      :id: TS_CLASS_PHM_DAEMON_CMD_LINE_PARSER
///      :status: accepted
///      :tests: SC_BOSCH_VRTE_SAF_TIMERS
///
///      **Test Scope**
///
///          This unit test suite is used to verify the specified functional behavior of `PhmDaemonCmdLineParser` class.
///
///      **Test Design**
///
///      Base for all tests is:
///
///      .. doxygenclass:: tests::unittests::PhmDaemonCmdLineParser_Fixture
///        :members:
///        :protected-members:
///        :private-members:
///        :project: Platform_Health_Management
///
///      **Test cases**
///
///      .. doxygenpage:: PhmDaemonCmdLineParserUnitTestCases
///         :project: Platform_Health_Management
///
/// @endverbatim
/// @}
class PhmDaemonCmdLineParser_Fixture : public ::testing::Test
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
/// |Test Step |        Description                                |    Expected Result                       |
/// +==========+===================================================+==========================================+
/// |  1       | Invoke the parser with "./filename -h"            | 1 (intended termination of parser)       |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Check the output stream if usage is printed       | Syntax: rb-phmd (expected log message)   |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  3       | Invoke the parser with "./filename -?"            | -1 (intended termination of parser)      |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  4       | Check the output stream if usage is printed       | Syntax: rb-phmd (expected log message)   |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(PhmDaemonCmdLineParser_Fixture, PrintUsage)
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
/// |  1       | Invoke the parser with "./filename -k"            | -1 (expected termination of parser)      |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Check the output stream if the usage is printed   |                                          |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(PhmDaemonCmdLineParser_Fixture, InvalidOption)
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
/// |  1       | Invoke the parser with "./filename -v"            | -1 (expected termination of parser)      |
/// +----------+---------------------------------------------------+------------------------------------------+
/// |  2       | Check the output stream if the usage is printed   | Adaptive AUTOSAR release R [...]         |
/// +----------+---------------------------------------------------+------------------------------------------+
///
/// @endverbatim
/// @}
TEST_F(PhmDaemonCmdLineParser_Fixture, PrintVersion)
{
    char* argv[] = {const_cast<char*>("./filename"), const_cast<char*>("-v"), nullptr};
    EXPECT_EQ(1, uut_.parseOptions(2, argv));

    EXPECT_THAT(ostreamOutput_.str(), HasSubstr("Adaptive AUTOSAR release R")) << ostreamOutput_.str();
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
