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
/// @file      StateClientImpl_UT.cpp
/// @brief     Unit tests for the StateClientImpl class
/// @author    Jin Imamura
//====================================================================================

#include "FileSync.hpp"
#include "TestLogger.hpp"
#include "test_support.hpp"
#include "gtest/gtest.h"
#include "ara_exec_state_client/StateClientImpl.hpp"
#include "pipc_sa/pimp/Socket.hpp"
#include "function_replacement/Mutex.hpp"
#include "utils/MachineFGData.hpp"
#include "pipc_sa/shmem/MappedPtr.hpp"
#define private public
#include "ara_exec_state_client/CallbackStateClient.hpp"
#undef private
#include "utils/PmrTypes.hpp"
#include "ara_exec_state_client/MemoryPool.hpp"

namespace exm
{

namespace testing
{
/// @brief   Fixture for State Client Impl unit test

/// @page StateClientImpl_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: StateClientImpl_UT
///      :id: TS_UT_StateClientImpl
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
///         This unit test case is to verify the functionalities of StateClientImpl_UT class.
///
///      **Test Design**
///
///         Google test for StateClientImpl_UT class.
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
///      .. doxygenpage:: StateClientImpl_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    StateClientImpl_UT
class StateClientImpl_UT : public ::testing::Test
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

pipc_sa::pimp::Socket<exm::utils::PIPCSTM_MAXPAYLOAD, exm::utils::PIPCSTM_QUEUE_SIZE, true> socket_fgm;
static constexpr const uint32_t DEFAULT_READ_WAIT_MS = 200;

void callback_f(const ara::exec::ExecutionErrorEvent& event)
{
    ASSERT_EQ(event.executionError, 1);
    ASSERT_EQ(event.functionGroup.GetFunctionGroupNamePath(), "MachineFG");
    sleep(1);
}

/// @page StateClientImpl_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests that fail assertion() on SetState()**
///
/// @endverbatim
/// @}
TEST_F(StateClientImpl_UT, SetStateAssertionFailure)
{
    ara::exec::FunctionGroup defaultFG = std::move(ara::exec::FunctionGroup::Create("DefaultFG")).Value();
    ara::exec::FunctionGroupState onState = std::move(ara::exec::FunctionGroupState::Create(defaultFG, "On")).Value();

    ara::exec::StateClientImpl::NotificatorAllocator Allocator;
    bosch::vrte::exm::StateClient vrteStateClientThread;
    ara::exec::StateClientImpl state_client(Allocator, vrteStateClientThread);

    FailLockingIn(1);
    auto future = state_client.SetState(onState);

    ASSERT_TRUE(future.valid());
    future.wait();
    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());
}

/// @page StateClientImpl_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests that fail assertion() on GetInitialMachineStateTransitionResult()**
///
/// @endverbatim
/// @}
TEST_F(StateClientImpl_UT, GetInitialMachineStateTransitionResultAssertionFailure)
{
    // GetInitialMachineStateTransitionResult() Execution
    ara::exec::StateClientImpl::NotificatorAllocator Allocator;
    bosch::vrte::exm::StateClient vrteStateClientThread;
    ara::exec::StateClientImpl state_client(Allocator, vrteStateClientThread);

    FailLockingIn(1);
    auto future = state_client.GetInitialMachineStateTransitionResult();

    ASSERT_TRUE(future.valid());
    future.wait();
    auto result = future.GetResult();
    ASSERT_FALSE(result.HasValue());
}

/// @page StateClientImpl_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Tests that fail assertion() on GetExecutionError()**
///
/// @endverbatim
/// @}
TEST_F(StateClientImpl_UT, GetExecutionErrorAssertionFailure)
{
    ara::exec::FunctionGroup defaultFG = std::move(ara::exec::FunctionGroup::Create("DefaultFG")).Value();
    ara::exec::StateClientImpl::NotificatorAllocator Allocator;
    bosch::vrte::exm::StateClient vrteStateClientThread;
    ara::exec::StateClientImpl state_client(Allocator, vrteStateClientThread);

    FailLockingIn(1);
    auto result = state_client.GetExecutionError(defaultFG);

    ASSERT_EQ(result, ara::core::Result<ara::exec::ExecutionErrorEvent>::FromError(ara::exec::ExecErrc::kFailed).Error());
}

/// @page StateClientImpl_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test where MachineFgData open fails in GetInitialMachineStateTransitionResult()**
///
/// @endverbatim
/// @}
TEST_F(StateClientImpl_UT, GetInitialMachineStateTransitionResultOpenFailure)
{
    pipc_sa::shmem::MappedPtr<exm::MachineFgData> machineFgDataMap{pipc_sa::utils::StringView(utils::MACHINE_FG_DATA_NAME)};

    // GetInitialMachineStateTransitionResult() Execution
    ara::exec::StateClientImpl::NotificatorAllocator Allocator;
    bosch::vrte::exm::StateClient vrteStateClientThread;
    ara::exec::StateClientImpl state_client(Allocator, vrteStateClientThread);
    auto future = state_client.GetInitialMachineStateTransitionResult();

    ASSERT_TRUE(future.valid());
}

/// @page StateClientR2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for StateClientImpl::routine**
///
/// @endverbatim
/// @}
TEST_F(StateClientImpl_UT, routineFull)
{
    // Create Send Data
    ara::exec::fgStopped fgS;
    fgS.error = 1;
    char name[exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = "MachineFG\0";
    static_cast<void>(memcpy(fgS.short_name, name, sizeof(fgS.short_name)));

    socket_fgm.create("FGM_STM");

    // Send Data
    for (size_t i = 0; i <= exm::psc::PIPC_QUEUE_SIZE; i++)
    {
        socket_fgm.trySend(fgS);
    }

    // FGM_STM Connect
    std::function<void(const ara::exec::ExecutionErrorEvent&)> StateCallback = callback_f;
    ara::exec::StateClient state_client(StateCallback);

    // Wait for Send Data
    usleep(200000);
    socket_fgm.close();
}

/// @page StateClientR2111_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Unit test case for StateClientImpl::routine when m_socketConnected (CallbackStateClient) is false**
///
/// @endverbatim
/// @}
TEST_F(StateClientImpl_UT, routineFails)
{
    // Create Send Data
    ara::exec::fgStopped fgS;
    fgS.error = 1;
    char name[exm::utils::MAXSIZE_FUNC_GROUP_OR_STATE_NAME] = "MachineFG\0";
    static_cast<void>(memcpy(fgS.short_name, name, sizeof(fgS.short_name)));

    socket_fgm.create("FGM_STM");

    // Send Data
    for (size_t i = 0; i <= exm::psc::PIPC_QUEUE_SIZE; i++)
    {
        socket_fgm.trySend(fgS);
    }

    // FGM_STM Connect
    std::function<void(const ara::exec::ExecutionErrorEvent&)> StateCallback = callback_f;
    ara::exec::StateClient state_client(StateCallback);
    ara::exec::CallbackStateClient::getSharedCallback()->m_socketConnected = false;

    usleep(200000);
    socket_fgm.close();
}

} // namespace testing
} // namespace exm