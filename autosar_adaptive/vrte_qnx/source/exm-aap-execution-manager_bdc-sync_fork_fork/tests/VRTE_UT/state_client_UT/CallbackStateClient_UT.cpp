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
/// @file      CallbackStateClient_UT.cpp
/// @brief     Unit tests for the CallbackStateClient class
/// @author    Jin Imamura
//====================================================================================

#include "FileSync.hpp"
#include "TestLogger.hpp"
#include "test_support.hpp"
#include "gtest/gtest.h"
#include "ara_exec_state_client/CallbackStateClient.hpp"
#include "pipc_sa/pimp/Socket.hpp"
#include "exm/psc/common.hpp"
#include "utils/PmrTypes.hpp"
#include "ara_exec_state_client/MemoryPool.hpp"

namespace exm
{

namespace testing
{
/// @brief   Fixture for Callback State Client unit test

/// @page CallbackStateClient_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: CallbackStateClient_UT
///      :id: TS_UT_CallbackStateClient
///      :status: accepted
///      :tests: SC_EXM_STATE_CLIENT
///      :tags:
///         test_equi_class,
///         no_test_boundary,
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
///         This unit test case is to verify the functionalities of CallbackStateClient_UT class.
///
///      **Test Design**
///
///         Google test for CallbackStateClient_UT class.
///
///      **Test Method Rationales**
///
///         The methods do not use the numeric input values, but rather pass them to other functions, or they are not directly included
///         in any mathematical operations or array accesing, so therefore boundary testing is not applicable.
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: CallbackStateClient_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    CallbackStateClient_UT
class CallbackStateClient_UT : public ::testing::Test
{
public:
    /*! \brief  Sets up the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::SetUpTestCase() before running the first
     * test in test case Foo.  Hence a sub-class can define its own
     * SetUpTestCase() method to shadow the one defined in the super class
     */
    static void SetUpTestCase()
    {
        ara::exec::InitAraExecStateClientMemoryPool();
    }

    /*! \brief Tears down the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::TearDownTestCase() after running the last
     * test in test case Foo.  Hence a sub-class can define its own
     * TearDownTestCase() method to shadow the one defined in the super class
     */
    static void TearDownTestCase()
    {
        ara::exec::DeInitAraExecStateClientMemoryPool();
    }

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp() {}

    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown() {}
};

static int count = 0;

void callback_function(const ara::exec::ExecutionErrorEvent& event)
{
    static_cast<void>(event);
    count++;
}

/// @page CallbackStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for SetParameters() Failure**
///
/// @endverbatim
/// @}
TEST_F(CallbackStateClient_UT, SetParametersFailure)
{
    ara::exec::FunctionGroup func = std::move(ara::exec::FunctionGroup::Create("MachineFG")).Value();
    ara::exec::ExecutionErrorEvent value{1, std::move(func)};
    ara::exec::CallbackStateClient callback;

    ASSERT_EQ(count, 0);
    callback.SetParameters(value);
    ASSERT_EQ(count, 0);
}

/// @page CallbackStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for AnyExecErrorEventChanged() Connect Failure**
///
/// @endverbatim
/// @}
TEST_F(CallbackStateClient_UT, AnyExecErrorEventChangedFailure)
{
    ara::exec::CallbackStateClient callback;
    bool result = callback.AnyExecErrorEventChanged();
    ASSERT_EQ(result, false);
}

/// @page CallbackStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for QueuedExecErrorEvent() Connect Failure**
///
/// @endverbatim
/// @}
TEST_F(CallbackStateClient_UT, QueuedExecErrorEventFailure)
{
    ara::exec::CallbackStateClient callback;
    bool result = callback.QueuedExecErrorEvent();
    ASSERT_EQ(result, false);
}

/// @page CallbackStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetNextChangedExecErrorEvent() Connect Failure**
///
/// @endverbatim
/// @}
TEST_F(CallbackStateClient_UT, GetNextChangedExecErrorEventFailure)
{
    ara::exec::CallbackStateClient callback;
    auto result = callback.GetNextChangedExecErrorEvent();
    ASSERT_EQ(result, ara::core::Result<ara::exec::fgStopped>::FromError(ara::exec::ExecErrc::kFailed).Error());
}

/// @page CallbackStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests that fail tryResive() on GetNextChangedExecErrorEvent()**
///
/// @endverbatim
/// @}
TEST_F(CallbackStateClient_UT, GetNextChangedExecErrorEventResiveFailure)
{
    pipc_sa::pimp::Socket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true> socket_FGM;
    socket_FGM.create("FGM_STM");
    ara::exec::CallbackStateClient callback;
    callback.InitSocket();

    auto result = callback.GetNextChangedExecErrorEvent();
    ASSERT_EQ(result, ara::core::Result<ara::exec::fgStopped>::FromError(ara::exec::ExecErrc::kFailed).Error());
    socket_FGM.close();
}

/// @page CallbackStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for WaitForMessage() Connect Failure**
///
/// @endverbatim
/// @}
TEST_F(CallbackStateClient_UT, WaitForMessageFailure)
{
    ara::exec::CallbackStateClient callback;
    callback.WaitForMessage();
}

} // namespace testing
} // namespace exm