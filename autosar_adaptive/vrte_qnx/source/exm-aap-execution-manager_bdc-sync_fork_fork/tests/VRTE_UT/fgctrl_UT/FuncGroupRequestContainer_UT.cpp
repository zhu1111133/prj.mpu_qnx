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
/// @file      FuncGroupRequestContainer_UT.cpp
/// @brief     Declaration/Definition of FuncGroupRequestContainer_UT
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Riho Miyake
//====================================================================================

#include "gtest/gtest.h"
#define private public
#include "fgctrl/FuncGroupRequestContainer.hpp"
#undef private
namespace exm
{

namespace testing
{

/// @class FuncGroupRequestContainer_UT
/// @brief Fixture for Functional Group Controller unit testing
///
/// @page FuncGroupRequestContainer_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FuncGroupRequestContainer_UT
///      :id: TS_UT_FuncGroupRequestContainer
///      :status: accepted
///      :tests:
///         SC_EXM_FGCTRL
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
///          This test is focusing on Functional Group Controller.
///
///      **Test Design**
///
///         Google test with mocked interfaces for FuncGroupRequestContainer_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: FuncGroupRequestContainer_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @brief Test fixture class for FuncGroupRequestContainer
class FuncGroupRequestContainer_UT : public ::testing::Test
{
public:
    void SetUp() {}

    virtual void TearDown() {}

    FuncGroupRequestContainer fgRequestContainer;
};

/// @page FuncGroupRequestContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for GetRequest when request is nullptr**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupRequestContainer_UT, GetRequestNullRequest)
{
    ASSERT_EQ(fgRequestContainer.GetRequest(static_cast<FuncGroupId>(1), nullptr), StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupRequestContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for GetFreeElement when request is nullptr**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupRequestContainer_UT, GetFreeElementNullRequest)
{
    ASSERT_EQ(fgRequestContainer.GetFreeElement(nullptr), StdReturnType::INVALID_ARGUMENTS);
}

/// @page FuncGroupRequestContainer_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test for GetFreeElement when no unused request exist**
///
/// @endverbatim
/// @}
TEST_F(FuncGroupRequestContainer_UT, GetFreeElementRequestFull)
{
    exm::FuncGroupRequest* request;
    for (uint32_t count = 0U; count < exm::fgctrl::config::maxNrOfRequests; count++)
    {
        fgRequestContainer.requests[count].SetState(exm::FuncGroupRequest::State::WaitForResult);
    }

    ASSERT_EQ(fgRequestContainer.GetFreeElement(&request), StdReturnType::INSUFFICIENT_RESOURCES);
}

} // namespace testing
} // namespace exm