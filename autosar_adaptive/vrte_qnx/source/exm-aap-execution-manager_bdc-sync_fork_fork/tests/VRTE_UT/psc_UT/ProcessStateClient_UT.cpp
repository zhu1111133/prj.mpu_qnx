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
/// @file      ProcessStateClient_UT.cpp
/// @brief     Unit tests for the ProcessStateNotifier class
/// @author    Iulian Roman
//====================================================================================

#include "mocks/Mock_ProcessStateNotifier.hpp"
#include "pipc_sa/shmem/MappedPtr.hpp"
#include "pipc_sa/pimp/Socket.hpp"
#include "gtest/gtest.h"

#define protected public
#define private public

#include "exm/psc/ProcessStateClient.hpp"

// #undef private
// #undef protected

#include <iostream>

namespace exm
{

namespace psc
{
#define protected public
#define private public
class ProcessStateClient_Test : public ProcessStateClient
{
public:
    ProcessStateClient_Test() : ProcessStateClient::ProcessStateClient()
    {
        // left empty
    }
};
} // namespace psc

namespace testing
{
#define protected public
#define private public
/// @brief   Fixture for Process State Client unit test

/// @page ProcessStateClient_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ProcessStateClient_UT
///      :id: TS_UT_ProcessStateClient
///      :status: accepted
///      :tests: SC_EXM_PSC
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
///         This unit test case is to verify the functionalities of ProcessStateClient_UT class.
///
///      **Test Design**
///
///         Google test for ProcessStateClient_UT class.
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
///      .. doxygenpage:: ProcessStateClient_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    ProcessStateClient_UT
class ProcessStateClient_UT : public ::testing::Test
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
    virtual void TearDown() {
        ::testing::DefaultValue<exm::psc::ProcessDatabase const*>::Clear();
        ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Clear();
    }

    psc::ProcessStateClient_Test psc_linux{};
};

/// @page ProcessStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for Init passed**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClient_UT, CallDoInitSucceed)
{
    ::testing::NiceMock<Mock_ProcessStateNotifier> mock;

    EXPECT_CALL(mock, Init()).WillOnce(::testing::Invoke(&mock, &Mock_ProcessStateNotifier::Init_real));
    mock.Init();
    ara::core::Result<void> retObject = psc_linux.Init();
    EXPECT_TRUE(retObject.HasValue());
}

/// @page ProcessStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for init, open failed**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClient_UT, CallDoInitOpenFailed)
{
    EXPECT_CALL(psc_linux.m_unrecoverableStateHolder, open())
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kQueueStateCorrupt));

    ara::core::Result<void> retObject = psc_linux.Init();
    EXPECT_FALSE(retObject.HasValue());
    EXPECT_EQ(retObject.Error(), exm::psc::ProcessStateClientErrc::kCommunicationError);
}

/// @page ProcessStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for init, connect failed**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClient_UT, CallDoInitConnectFailed)
{
    EXPECT_CALL(psc_linux.m_unrecoverableStateHolder, open())
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kOk));

    EXPECT_CALL(psc_linux.m_EXM_PHM_socket, connect(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(pipc_sa::ReturnCode::kGeneralError));

    ara::core::Result<void> retObject = psc_linux.Init();
    EXPECT_FALSE(retObject.HasValue());
    EXPECT_EQ(retObject.Error(), exm::psc::ProcessStateClientErrc::kCommunicationError);
}

/// @page ProcessStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetNextChangedPosixProcess passed**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClient_UT, CallGetNextChangedPosixProcessSucceed)
{
    ::testing::NiceMock<Mock_ProcessStateNotifier> mock;
    exm::psc::UnrecoverableState* unrecoverableStateHolder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverableStateHolder);

    EXPECT_CALL(mock, Init()).WillOnce(::testing::Invoke(&mock, &Mock_ProcessStateNotifier::Init_real));
    mock.Init();
    psc_linux.Init();

    exm::apl::State processStateId = exm::apl::State::IDLE;
    struct timespec tp
    {
        0L, 0L
    };
    const exm::psc::PosixProcess posixProcess{1, processStateId, 1, tp};

    EXPECT_CALL(mock, QueuePosixProcess(::testing::_))
            .WillOnce(::testing::Invoke(&mock, &Mock_ProcessStateNotifier::QueuePosixProcess_real));
    mock.QueuePosixProcess(posixProcess);
    ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>> retObject = psc_linux.GetNextChangedPosixProcess();

    EXPECT_EQ(retObject.HasValue(), true);

    EXPECT_NE(retObject.Value(), ara::core::nullopt);
    delete unrecoverableStateHolder;
}

/// @page ProcessStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetNextChangedPosixProcess where no new PosixProcess is queued**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClient_UT, CallGetNextChangedPosixProcessNoneQueued)
{
    ::testing::NiceMock<Mock_ProcessStateNotifier> mock;
    exm::psc::UnrecoverableState* unrecoverableStateHolder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverableStateHolder);
    

    EXPECT_CALL(mock, Init()).WillOnce(::testing::Invoke(&mock, &Mock_ProcessStateNotifier::Init_real));
    mock.Init();
    psc_linux.Init();
    EXPECT_CALL(psc_linux.m_EXM_PHM_socket, tryReceive_(::testing::_))
        .WillRepeatedly(::testing::Return(pipc_sa::ReturnCode::kQueueEmpty));

    ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>> retObject = psc_linux.GetNextChangedPosixProcess();

    EXPECT_EQ(retObject.HasValue(), true);

    EXPECT_EQ(retObject.Value(), ara::core::nullopt);
    delete unrecoverableStateHolder;
}

/// @page ProcessStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetNextChangedPosixProcess, InState returns true**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClient_UT, CallGetNextChangedPosixProcessInState)
{
    exm::psc::UnrecoverableState* unrecoverable_state_holder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverable_state_holder);
    EXPECT_CALL(psc_linux.m_unrecoverableStateHolder, operatorArrow_())
        .WillRepeatedly(::testing::Return(unrecoverable_state_holder));
    exm::psc::ProcessStateClientErrc error_state{exm::psc::ProcessStateClientErrc::kGeneralError};    
    unrecoverable_state_holder->SetUnrecoverableState(error_state);

    ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>> retObject = psc_linux.GetNextChangedPosixProcess();

    EXPECT_FALSE(retObject.HasValue());

    delete unrecoverable_state_holder;
}

/// @page ProcessStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetNextChangedPosixProcess, GetOverflowFlag returns true**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClient_UT, CallGetNextChangedPosixProcessGetOverflowFlag)
{
    exm::psc::UnrecoverableState* unrecoverable_state_holder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverable_state_holder);
    EXPECT_CALL(psc_linux.m_unrecoverableStateHolder, operatorArrow_())
        .WillRepeatedly(::testing::Return(unrecoverable_state_holder));
    // exm::psc::ProcessStateClientErrc error_state{exm::psc::ProcessStateClientErrc::kGeneralError};    
    // unrecoverable_state_holder->SetUnrecoverableState(error_state);
    EXPECT_CALL(psc_linux.m_EXM_PHM_socket, getOverflowFlag())
        .WillRepeatedly(::testing::Return(true));

    ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>> retObject = psc_linux.GetNextChangedPosixProcess();

    EXPECT_FALSE(retObject.HasValue());

    delete unrecoverable_state_holder;
}

/// @page ProcessStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetNextChangedPosixProcess, tryReceive returns kQueueStateCorrupt**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClient_UT, CallGetNextChangedPosixProcessTryReceivekQueueStateCorrupt)
{
    exm::psc::UnrecoverableState* unrecoverable_state_holder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverable_state_holder);
    EXPECT_CALL(psc_linux.m_unrecoverableStateHolder, operatorArrow_())
        .WillRepeatedly(::testing::Return(unrecoverable_state_holder));
    EXPECT_CALL(psc_linux.m_EXM_PHM_socket, getOverflowFlag())
        .WillRepeatedly(::testing::Return(false));
    EXPECT_CALL(psc_linux.m_EXM_PHM_socket, tryReceive_(::testing::_))
        .WillRepeatedly(::testing::Return(pipc_sa::ReturnCode::kQueueStateCorrupt));

    ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>> retObject = psc_linux.GetNextChangedPosixProcess();

    EXPECT_FALSE(retObject.HasValue());
    EXPECT_EQ(retObject.Error(), exm::psc::ProcessStateClientErrc::kCommunicationError);

    delete unrecoverable_state_holder;
}

/// @page ProcessStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetNextChangedPosixProcess, tryReceive returns kQueuePayloadCorrupt**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClient_UT, CallGetNextChangedPosixProcessTryReceivekQueuePayloadCorrupt)
{
    exm::psc::UnrecoverableState* unrecoverable_state_holder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverable_state_holder);
    EXPECT_CALL(psc_linux.m_unrecoverableStateHolder, operatorArrow_())
        .WillRepeatedly(::testing::Return(unrecoverable_state_holder));
    EXPECT_CALL(psc_linux.m_EXM_PHM_socket, getOverflowFlag())
        .WillRepeatedly(::testing::Return(false));
    EXPECT_CALL(psc_linux.m_EXM_PHM_socket, tryReceive_(::testing::_))
        .WillRepeatedly(::testing::Return(pipc_sa::ReturnCode::kQueuePayloadCorrupt));

    ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>> retObject = psc_linux.GetNextChangedPosixProcess();

    EXPECT_FALSE(retObject.HasValue());
    EXPECT_EQ(retObject.Error(), exm::psc::ProcessStateClientErrc::kCommunicationError);

    delete unrecoverable_state_holder;
}

/// @page ProcessStateClient_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test for GetNextChangedPosixProcess, tryReceive returns -1**
///
/// @endverbatim
/// @}
TEST_F(ProcessStateClient_UT, CallGetNextChangedPosixProcessTryReceiveDefault)
{
    exm::psc::UnrecoverableState* unrecoverable_state_holder = new exm::psc::UnrecoverableState();
    ::testing::DefaultValue<exm::psc::UnrecoverableState const*>::Set(unrecoverable_state_holder);
    EXPECT_CALL(psc_linux.m_unrecoverableStateHolder, operatorArrow_())
        .WillRepeatedly(::testing::Return(unrecoverable_state_holder));
    EXPECT_CALL(psc_linux.m_EXM_PHM_socket, getOverflowFlag())
        .WillRepeatedly(::testing::Return(false));
    EXPECT_CALL(psc_linux.m_EXM_PHM_socket, tryReceive_(::testing::_))
        .WillRepeatedly(::testing::Return(static_cast<pipc_sa::ReturnCode>(-1)));

    ara::core::Result<ara::core::Optional<exm::psc::PosixProcess>> retObject = psc_linux.GetNextChangedPosixProcess();

    EXPECT_FALSE(retObject.HasValue());
    EXPECT_EQ(retObject.Error(), exm::psc::ProcessStateClientErrc::kGeneralError);

    delete unrecoverable_state_holder;
}

} // namespace testing
} // namespace exm
