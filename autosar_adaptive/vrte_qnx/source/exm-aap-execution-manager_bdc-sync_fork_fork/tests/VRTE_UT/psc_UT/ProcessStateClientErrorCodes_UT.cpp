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
//
/// @file      ProcessStateClientErrorCodes_UT.cpp
/// @brief     Unit tests for ProcessStateClientErrorCodes.hpp
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Alin Maris
//====================================================================================

#include <limits>

#include "gtest/gtest.h"

#include "exm/psc/ProcessStateClientErrorCodes.hpp"

namespace exm
{
namespace testing
{

/// @page ProcessStateClientErrorCodes_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProcessStateClientErrorCodes_UT
///      :id: TS_UT_ProcessStateClientErrorCodes
///      :status: accepted
///      :tests: SC_EXM_PSC
///      :tags:
///         test_equi_class,
///         test_boundary,
///         test_fault_inj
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
///         This unit test case is to verify the functionalities of ProcessStateClientErrorCodes class.
///
///      **Test Design**
///
///         Google test for ProcessStateClientErrorCodes class.
///
///         The following parameters have been boundary-tested:
///         +---------------------+--------------+-----------------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                                   | TestCase                                                        |
///         +=====================+==============+=========================================+=================================================================+
///         | errorCode           | Valid        | std::numeric_limits<std::int32_t>::min()| | min: `ProcessStateClientErrDomain_Message_Min`                |
///         |                     |              |            <= errorCode <=              | | max: `ProcessStateClientErrDomain_Message_Max`                |
///         |                     |              | std::numeric_limits<std::int32_t>::max()| | 1, 2, 4, 5, 6, 7, 99: `ProcessStateClientErrDomain_Message`   |
///         +---------------------+--------------+-----------------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: ProcessStateClientErrorCodes_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ProcessStateClientErrorCodes_UT
class ProcessStateClientErrorCodes_UT : public ::testing::Test
{
};

/// @page ProcessStateClientErrorCodes_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ExecException::ExecException()**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClientErrorCodes_UT, ExecException_constructor)
{
    ara::core::ErrorDomain::SupportDataType data{1};
    exm::psc::ProcessStateClientErrc eCode{exm::psc::ProcessStateClientErrc::kGeneralError};
    ara::core::ErrorCode araCoreErrCode{exm::psc::MakeErrorCode(eCode, data)};

    exm::psc::ExecException execExeption{araCoreErrCode};
}

/// @page ProcessStateClientErrorCodes_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ProcessStateClientErrDomain::Message()**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClientErrorCodes_UT, ProcessStateClientErrDomain_Message)
{
    ara::core::ErrorDomain::CodeType errCode[] = {1, 2, 4, 5, 6, 7, 99};
    EXPECT_STREQ(exm::psc::GetProcessStateClientErrDomain().Message(errCode[0]), "Some unspecified error occurred");
    EXPECT_STREQ(exm::psc::GetProcessStateClientErrDomain().Message(errCode[1]), "Communication error occurred");
    EXPECT_STREQ(exm::psc::GetProcessStateClientErrDomain().Message(errCode[2]), "No more memory space for writing new PosixProcesses");
    EXPECT_STREQ(exm::psc::GetProcessStateClientErrDomain().Message(errCode[3]), "EXM cannot use the posix APIs or signals");
    EXPECT_STREQ(exm::psc::GetProcessStateClientErrDomain().Message(errCode[4]), "EXM cannot communicate with the STM daemon");
    EXPECT_STREQ(exm::psc::GetProcessStateClientErrDomain().Message(errCode[5]), "Rollback of the EXM configuration failed!");
    EXPECT_STREQ(exm::psc::GetProcessStateClientErrDomain().Message(errCode[6]), "Unknown error code!");
}

/// @page ProcessStateClientErrorCodes_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ProcessStateClientErrDomain::Message()**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClientErrorCodes_UT, ProcessStateClientErrDomain_Message_Max)
{
    ara::core::ErrorDomain::CodeType errCode{std::numeric_limits<std::int32_t>::max()};
    EXPECT_STREQ(exm::psc::GetProcessStateClientErrDomain().Message(errCode), "Unknown error code!");
}

/// @page ProcessStateClientErrorCodes_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ProcessStateClientErrDomain::Message()**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClientErrorCodes_UT, ProcessStateClientErrDomain_Message_Min)
{
    ara::core::ErrorDomain::CodeType errCode{std::numeric_limits<std::int32_t>::min()};
    EXPECT_STREQ(exm::psc::GetProcessStateClientErrDomain().Message(errCode), "Unknown error code!");
}

/// @page ProcessStateClientErrorCodes_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ProcessStateClientErrDomain::Name()**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClientErrorCodes_UT, ProcessStateClientErrDomain_Name)
{
    EXPECT_STREQ(exm::psc::GetProcessStateClientErrDomain().Name(), "ProcessStateClientErrc");
}

/// @page ProcessStateClientErrorCodes_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for ProcessStateClientErrDomain::ThrowAsException()**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClientErrorCodes_UT, ProcessStateClientErrDomain_Throw)
{
    ara::core::ErrorDomain::SupportDataType data = 2;
    exm::psc::ProcessStateClientErrc eCode = exm::psc::ProcessStateClientErrc::kGeneralError;
    ara::core::ErrorCode araCoreErrCode = exm::psc::MakeErrorCode(eCode, data);
    auto& execErrorDomain = exm::psc::GetProcessStateClientErrDomain();
    ASSERT_THROW(execErrorDomain.ThrowAsException(araCoreErrCode), exm::psc::ExecException);
}

} // namspace testing
} // namespace exm