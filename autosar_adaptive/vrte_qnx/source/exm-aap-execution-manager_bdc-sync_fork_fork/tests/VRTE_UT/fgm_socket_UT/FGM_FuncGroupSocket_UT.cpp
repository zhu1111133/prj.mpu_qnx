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
/// @file      FGM_FuncGroupSocket_UT.cpp
/// @brief     FunctionGroupSocket unit test file
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Alin Maris
//====================================================================================

#include "gtest/gtest.h"
#include "TestMacros.hpp"

#define private public
#include "fgm/FuncGroupSocket.hpp"
#undef private

namespace exm
{
namespace testing
{

/// @class    FGM_FuncGroupSocket_UT
/// @brief Fixture for unit testing of the FGM_FuncGroupSocket_UT class.
///
/// @page FGM_FuncGroupSocket_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: FGM_FuncGroupSocket_UT
///      :id: TS_UT_FGM_FuncGroupSocket
///      :status: accepted
///      :tests: SC_EXM_FGM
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
///         This unit test case is to verify the states of the application instance.
///
///      **Test Design**
///
///         Google test with mocked interfaces for FGM_FuncGroupSocket_UT class.
///
///      **Test cases**
///
///      .. doxygenpage:: FGM_FuncGroupSocket_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
class FGM_FuncGroupSocket_UT : public ::testing::Test
{
public:
    FGM_FuncGroupSocket_UT() {}

    virtual void SetUp() override {}

    virtual void TearDown() override {}

    fgm::FuncGroupSocket m_socket; // Unit under test
};

/// @page FGM_FuncGroupSocket_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroupSocket_UT: Destructor when socket not created**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroupSocket_UT, DtorSocketNotCreated)
{
    m_socket.m_socket_created = false;
}

/// @page FGM_FuncGroupSocket_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroupSocket_UT: create socket success**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroupSocket_UT, createSocketSuccess)
{
    EXPECT_CALL(m_socket.m_pipc_socket, create(::testing::_,::testing::_))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kOk));
    m_socket.createSocket();
    EXPECT_EQ(m_socket.m_socket_created, true);
}

/// @page FGM_FuncGroupSocket_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroupSocket_UT: create socket failure**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroupSocket_UT, createSocketFailure)
{
    EXPECT_CALL(m_socket.m_pipc_socket, create(::testing::_,::testing::_))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kGeneralError));
    m_socket.createSocket();
    EXPECT_EQ(m_socket.m_socket_created, false);
}

/// @page FGM_FuncGroupSocket_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroupSocket_UT: sendError success**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroupSocket_UT, SendErrorSuccess)
{
    m_socket.m_socket_created = true;
    const ara::exec::fgStopped error{};
    EXPECT_EQ(m_socket.sendError(error), StdReturnType::OK);
}

/// @page FGM_FuncGroupSocket_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FGM_FuncGroupSocket_UT: sendError failure**
///
/// @endverbatim
/// @}
TEST_F(FGM_FuncGroupSocket_UT, SendErrorFailure)
{
    m_socket.m_socket_created = false;
    const ara::exec::fgStopped error{};
    EXPECT_EQ(m_socket.sendError(error), StdReturnType::FATAL_ERROR);
}

} // namespace testing
} // namespace exm
