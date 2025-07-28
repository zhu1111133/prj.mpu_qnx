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
/// @file      StateClientMockPromise_UT.cpp
/// @brief     STATE_CLIENT test cases with Promise mock
/// @author    Jin Imamura
//====================================================================================

#include "FileSync.hpp"
#include "TestLogger.hpp"
#include "test_support.hpp"
#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "Mock_Promise.hpp"
#include "ara_exec_state_client/CallbackStateClient.hpp"
#include "ara_exec_state_client/StateClientImpl.hpp"
#include "ara_exec_state_client/StateClientNotificator.hpp"
#include "function_replacement/Mutex.hpp"
#include <exception>
#include <stdexcept>
#include <memory>
#include <future>

namespace exm
{

namespace testing
{
/// @brief   Fixture for State Client mockPromise unit test

/// @page StateClientMockPromise_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: StateClientMockPromise_UT
///      :id: TS_UT_StateClientMockPromise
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
///         This unit test case is to verify the functionalities of StateClientMockPromise_UT class.
///
///      **Test Design**
///
///         Google test for StateClientMockPromise_UT class.
///          promise.h is placed only to raise an exception in get_future(), and the following two points have been changed.
///          1.Remove final given to the class so that it can be inherited by the class defined in Mock_Promise.hpp
///          2.Change the definition to virtual to mock get_future()
///          Regarding maintenance, there is no problem as long as you update only when a build error occurs.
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
///      .. doxygenpage:: StateClientMockPromise_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    StateClientMockPromise_UT
class StateClientMockPromise_UT : public ::testing::Test
{
public:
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

/// @page StateClientMockPromise_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test that std::exception occurs in SetState()**
/// @endverbatim
/// @}
TEST_F(StateClientMockPromise_UT, SetStatePromiseException)
{
    std::unique_ptr<ara::core::MockPromise<void>> mockPromise_p{};
    mockPromise_p = std::make_unique<ara::core::MockPromise<void>>();

    EXPECT_CALL(*mockPromise_p, get_future()).Times(1).WillRepeatedly(::testing::Throw(std::exception()));

    ara::core::s_mockPromise_p = std::move(mockPromise_p);

    // SetState() Execution
    ara::exec::FunctionGroup defaultFG = std::move(ara::exec::FunctionGroup::Create("DefaultFG")).Value();
    ara::exec::FunctionGroupState onState = std::move(ara::exec::FunctionGroupState::Create(defaultFG, "On")).Value();
    ara::exec::StateClientImpl::NotificatorAllocator Allocator;
    bosch::vrte::exm::StateClient vrteStateClient;
    ara::exec::StateClientImpl state_client(Allocator, vrteStateClient);
    auto future = state_client.SetState(onState);
    ASSERT_FALSE(future.valid());

    ara::core::s_mockPromise_p = nullptr;
}

/// @page StateClientMockPromise_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test that std::bad_weak_ptr occurs in SetState()**
///
/// @endverbatim
/// @}
TEST_F(StateClientMockPromise_UT, SetStatePromiseBadWeakPtr)
{
    std::unique_ptr<ara::core::MockPromise<void>> mockPromise_p{};
    mockPromise_p = std::make_unique<ara::core::MockPromise<void>>();

    EXPECT_CALL(*mockPromise_p, get_future()).Times(1).WillRepeatedly(::testing::Throw(std::bad_weak_ptr()));

    ara::core::s_mockPromise_p = std::move(mockPromise_p);

    // SetState() Execution
    ara::exec::FunctionGroup defaultFG = std::move(ara::exec::FunctionGroup::Create("DefaultFG")).Value();
    ara::exec::FunctionGroupState onState = std::move(ara::exec::FunctionGroupState::Create(defaultFG, "On")).Value();
    ara::exec::StateClientImpl::NotificatorAllocator Allocator;
    bosch::vrte::exm::StateClient vrteStateClient;
    ara::exec::StateClientImpl state_client(Allocator, vrteStateClient);

    FailLockingIn(1);
    auto future = state_client.SetState(onState);

    ASSERT_FALSE(future.valid());

    ara::core::s_mockPromise_p = nullptr;
}

/// @page StateClientMockPromise_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test that std::invalid_argument occurs in SetState()**
///
/// @endverbatim
/// @}
TEST_F(StateClientMockPromise_UT, SetStatePromiseInvalidArgument)
{
    std::unique_ptr<ara::core::MockPromise<void>> mockPromise_p{};
    mockPromise_p = std::make_unique<ara::core::MockPromise<void>>();

    EXPECT_CALL(*mockPromise_p, get_future()).Times(1).WillRepeatedly(::testing::Throw(std::invalid_argument("invalid_argument")));

    ara::core::s_mockPromise_p = std::move(mockPromise_p);

    // SetState() Execution
    ara::exec::FunctionGroup defaultFG = std::move(ara::exec::FunctionGroup::Create("DefaultFG")).Value();
    ara::exec::FunctionGroupState onState = std::move(ara::exec::FunctionGroupState::Create(defaultFG, "On")).Value();
    ara::exec::StateClientImpl::NotificatorAllocator Allocator;
    bosch::vrte::exm::StateClient vrteStateClient;
    ara::exec::StateClientImpl state_client(Allocator, vrteStateClient);

    FailLockingIn(1);
    auto future = state_client.SetState(onState);

    ASSERT_FALSE(future.valid());

    ara::core::s_mockPromise_p = nullptr;
}

/// @page StateClientMockPromise_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test that std::future_error occurs in SetState()**
///
/// @endverbatim
/// @}
TEST_F(StateClientMockPromise_UT, SetStatePromiseFutureError)
{
    std::unique_ptr<ara::core::MockPromise<void>> mockPromise_p{};
    mockPromise_p = std::make_unique<ara::core::MockPromise<void>>();

    EXPECT_CALL(*mockPromise_p, get_future())
            .Times(1)
            .WillRepeatedly(::testing::Throw(std::future_error(std::future_errc::broken_promise)));

    ara::core::s_mockPromise_p = std::move(mockPromise_p);

    // SetState() Execution
    ara::exec::FunctionGroup defaultFG = std::move(ara::exec::FunctionGroup::Create("DefaultFG")).Value();
    ara::exec::FunctionGroupState onState = std::move(ara::exec::FunctionGroupState::Create(defaultFG, "On")).Value();
    ara::exec::StateClientImpl::NotificatorAllocator Allocator;
    bosch::vrte::exm::StateClient vrteStateClient;
    ara::exec::StateClientImpl state_client(Allocator, vrteStateClient);

    FailLockingIn(1);
    auto future = state_client.SetState(onState);

    ASSERT_FALSE(future.valid());

    ara::core::s_mockPromise_p = nullptr;
}

/// @page StateClientMockPromise_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test that std::exception occurs in GetInitialMachineStateTransitionResult()**
///
/// @endverbatim
/// @}
TEST_F(StateClientMockPromise_UT, GetInitialMachineStateTransitionResultPromiseException)
{
    std::unique_ptr<ara::core::MockPromise<void>> mockPromise_p{};
    mockPromise_p = std::make_unique<ara::core::MockPromise<void>>();

    EXPECT_CALL(*mockPromise_p, get_future()).Times(1).WillRepeatedly(::testing::Throw(std::exception()));

    ara::core::s_mockPromise_p = std::move(mockPromise_p);

    // GetInitialMachineStateTransitionResult() Execution
    ara::exec::StateClientImpl::NotificatorAllocator Allocator;
    bosch::vrte::exm::StateClient vrteStateClientThread;
    ara::exec::StateClientImpl state_client(Allocator, vrteStateClientThread);
    auto future = state_client.GetInitialMachineStateTransitionResult();

    ASSERT_FALSE(future.valid());

    ara::core::s_mockPromise_p = nullptr;
}

/// @page StateClientMockPromise_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test that std::bad_weak_ptr occurs in GetInitialMachineStateTransitionResult()**
///
/// @endverbatim
/// @}
TEST_F(StateClientMockPromise_UT, GetInitialMachineStateTransitionResultPromiseBadWeakPtr)
{
    std::unique_ptr<ara::core::MockPromise<void>> mockPromise_p{};
    mockPromise_p = std::make_unique<ara::core::MockPromise<void>>();

    EXPECT_CALL(*mockPromise_p, get_future()).Times(1).WillRepeatedly(::testing::Throw(std::bad_weak_ptr()));

    ara::core::s_mockPromise_p = std::move(mockPromise_p);

    // GetInitialMachineStateTransitionResult() Execution
    ara::exec::StateClientImpl::NotificatorAllocator Allocator;
    bosch::vrte::exm::StateClient vrteStateClientThread;
    ara::exec::StateClientImpl state_client(Allocator, vrteStateClientThread);

    FailLockingIn(1);
    auto future = state_client.GetInitialMachineStateTransitionResult();

    ASSERT_FALSE(future.valid());

    ara::core::s_mockPromise_p = nullptr;
}

/// @page StateClientMockPromise_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test that std::future_error occurs in GetInitialMachineStateTransitionResult()**
///
/// @endverbatim
/// @}
TEST_F(StateClientMockPromise_UT, GetInitialMachineStateTransitionResultPromiseFutureError)
{
    std::unique_ptr<ara::core::MockPromise<void>> mockPromise_p{};
    mockPromise_p = std::make_unique<ara::core::MockPromise<void>>();

    EXPECT_CALL(*mockPromise_p, get_future())
            .Times(1)
            .WillRepeatedly(::testing::Throw(std::future_error(std::future_errc::broken_promise)));

    ara::core::s_mockPromise_p = std::move(mockPromise_p);

    // GetInitialMachineStateTransitionResult() Execution
    ara::exec::StateClientImpl::NotificatorAllocator Allocator;
    bosch::vrte::exm::StateClient vrteStateClientThread;
    ara::exec::StateClientImpl state_client(Allocator, vrteStateClientThread);

    FailLockingIn(1);
    auto future = state_client.GetInitialMachineStateTransitionResult();

    ASSERT_FALSE(future.valid());

    ara::core::s_mockPromise_p = nullptr;
}

/// @page StateClientMockPromise_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test that std::bad_weak_ptr occurs in GetExecutionError()**
///
/// @endverbatim
/// @}
TEST_F(StateClientMockPromise_UT, GetExecutionErrorPromiseBadWeakPtr)
{
    std::unique_ptr<ara::core::MockPromise<void>> mockPromise_p{};
    mockPromise_p = std::make_unique<ara::core::MockPromise<void>>();

    EXPECT_CALL(*mockPromise_p, get_future()).Times(1).WillRepeatedly(::testing::Throw(std::bad_weak_ptr()));

    ara::core::s_mockPromise_p = std::move(mockPromise_p);

    // GetExecutionError() Execution
    ara::exec::FunctionGroup defaultFG = std::move(ara::exec::FunctionGroup::Create("DefaultFG")).Value();
    ara::exec::StateClientImpl::NotificatorAllocator Allocator;
    bosch::vrte::exm::StateClient vrteStateClientThread;
    ara::exec::StateClientImpl state_client(Allocator, vrteStateClientThread);
    auto result = state_client.GetExecutionError(defaultFG);

    ASSERT_EQ(result, ara::core::Result<ara::exec::ExecutionErrorEvent>::FromError(ara::exec::ExecErrc::kCommunicationError).Error());

    ara::core::s_mockPromise_p = nullptr;
}

/// @page StateClientMockPromise_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test that std::future_error occurs in GetExecutionError()**
///
/// @endverbatim
/// @}
TEST_F(StateClientMockPromise_UT, GetExecutionErrorPromiseFutureError)
{
    std::unique_ptr<ara::core::MockPromise<void>> mockPromise_p{};
    mockPromise_p = std::make_unique<ara::core::MockPromise<void>>();

    EXPECT_CALL(*mockPromise_p, get_future())
            .Times(1)
            .WillRepeatedly(::testing::Throw(std::future_error(std::future_errc::broken_promise)));

    ara::core::s_mockPromise_p = std::move(mockPromise_p);

    // GetExecutionError() Execution
    ara::exec::FunctionGroup defaultFG = std::move(ara::exec::FunctionGroup::Create("DefaultFG")).Value();
    ara::exec::StateClientImpl::NotificatorAllocator Allocator;
    bosch::vrte::exm::StateClient vrteStateClientThread;
    ara::exec::StateClientImpl state_client(Allocator, vrteStateClientThread);
    auto result = state_client.GetExecutionError(defaultFG);

    ASSERT_EQ(result, ara::core::Result<ara::exec::ExecutionErrorEvent>::FromError(ara::exec::ExecErrc::kCommunicationError).Error());

    ara::core::s_mockPromise_p = nullptr;
}

} // namespace testing
} // namespace exm