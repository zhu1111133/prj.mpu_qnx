//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
/// @file      VersionInfo_UT.cpp
/// @brief     Unit tests for the VersionInfo_Librb_StateClient class
/// @author    Denis Gurita
//====================================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "VersionInfo_LibrbStateClient.h"

namespace exm
{
namespace testing
{
/// @brief Fixture for unit testing of the VersionInfo_LibrbStateClient

/// @page VersionInfo_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: VersionInfo_UT
///      :id: TS_UT_VersionInfo
///      :status: accepted
///      :tests: SC_EXM_FGCLT
///
///      **Test Environment**
///         The script `ut_setup.py` is used to build the unit tests for Linux and QNX. The same script then copies the built artifacts on a QEMU machine, and calls the script `ut_run.py` to handle the test execution.
///         The build artifacts are the test executables and various dynamic and static libraries.
///         The target image for the Unit tests downloads the required libraries from conan packages.
///
///      **Test Preparation**
///         The Unit Tests are run via the `ut_run.py` script. Once the tests are built, they are copied over to the QEMU machine.
///         Each test is run sequentially due to various system calls which may affect the results if run parallelly. The test script opens a SSH connection to the QEMU machine and runs the test executable.
///         The script collects both the manner in which the test finishes and its output for creating the test reports which will be available as artifacts and also for generating the documentation.
///
///      **Test Scope**
///
///           This test is focusing on the functionality of the VersionInfo_Librb_StateClient function.
///
///      **Test Design**
///
///         Google test with mocked interfaces for VersionInfo_LibrbStateClient_UT.
///
///      **Test cases**
///
///      .. doxygenpage:: VersionInfo_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    VersionInfo_UT
/// @brief    Fixture for VersionInfo_LibrbStateClient component testing
///
class VersionInfo_UT : public ::testing::Test
{
public:
    VersionInfo_UT() {}

    virtual void SetUp() override {}

    virtual void TearDown() override {}
};

/// @page VersionInfo_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Calling the VersionInfo_Librb_StateClient function and verifying the returned value**
///
/// @endverbatim
/// @}
TEST_F(VersionInfo_UT, ReturnTest)
{
    const char* versionInfo = "";
    versionInfo = VersionInfo_Librb_StateClient();
    ASSERT_NE(versionInfo, "");
}

} // namespace testing
} // namespace exm