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
/// @file      StartupStateStarter_UT.cpp
/// @brief     Unit tests for the StartupStateStarter class
/// @author    Denis Gurita
//====================================================================================

#include "gtest/gtest.h"

#define private public

#include "em/StartupStateStarter.hpp"
#include "em_base/ExecutionManagerBase.hpp"

#include "mocks/Mock_Expectations.hpp"
#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IFuncGroup.hpp"
#include "mocks/Mock_IFuncGroupUniqueIdTranslator.hpp"
#include "mocks/Mock_ITimeout.hpp"
#include "mocks/Mock_ITimeoutServer.hpp"
#include "mocks/Mock_ManifestFrontEnd.hpp"

namespace exm
{
namespace testing
{
using ::testing::DoAll;
/// @brief Test fixture for EM_Full unit testing

/// @page StartupStateStarter_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: StartupStateStarter_UT
///      :id: TS_UT_StartupStateStarter
///      :status: accepted
///      :tests: SC_EXM_EM_FULL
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
///         This unit test case is to verify the startup state transition of the process.
///
///      **Test Design**
///
///         Google test with mocked interfaces for StartupStateStarter_UT class.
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
///      .. doxygenpage:: StartupStateStarter_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    StartupStateStarter_UT
class StartupStateStarter_UT : public ::testing::Test
{
public:
    StartupStateStarter_UT()
            : m_waitForStartup(),
              m_icriterror(),
              m_manifestFrontEnd(),
              startupStarter(new em::StartupStateStarter(m_waitForStartup, m_icriterror, m_manifestFrontEnd)),
              m_timeServer(),
              m_translator(),
              m_fgm()
    {
    }
    virtual ~StartupStateStarter_UT()
    {
        delete startupStarter;
    }

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        ::testing::Mock::VerifyAndClearExpectations(&m_icriterror);
        ::testing::Mock::VerifyAndClearExpectations(&m_timeServer);
        ::testing::Mock::VerifyAndClearExpectations(&m_translator);
        ::testing::Mock::VerifyAndClearExpectations(&m_fgm);
        ::testing::Mock::VerifyAndClearExpectations(&m_timeout);
        ::testing::Mock::VerifyAndClearExpectations(&m_manifestFrontEnd);
    }
    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown() {}

    Mock_Expectations m_waitForStartup;
    Mock_ICriticalError m_icriterror;
    Mock_ManifestFrontEnd m_manifestFrontEnd;

    em::StartupStateStarter* startupStarter;

    Mock_ITimeoutServer m_timeServer;
    Mock_IFuncGroupUniqueIdTranslator m_translator;
    ::testing::NiceMock<Mock_IFuncGroup> m_fgm;
    ::testing::NiceMock<Mock_ITimeout> m_timeout;
};

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StartTransition fails on 'GetNew'**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, StartTransition_FailsOnGetNew)
{
    EXPECT_CALL(m_timeServer, GetNew(::testing::_))
            .WillOnce(DoAll(::testing::SetArgReferee<0>(&m_timeout), ::testing::Return(StdReturnType::GENERAL_ERROR)));

    EXPECT_CALL(m_translator, GetFuncGroupId(::testing::_)).Times(0);
    EXPECT_CALL(m_translator, GetFuncGroupStateId(::testing::_, ::testing::_)).Times(0);
    EXPECT_CALL(m_timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);
    EXPECT_CALL(m_fgm, SetState(::testing::_, ::testing::_, ::testing::_)).Times(0);

    StdReturnType rv = startupStarter->StartTransition(m_timeServer, m_translator, m_fgm, 0);
    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StartTransition fails on 'GetFuncGroupId'**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, StartTransition_FailsOnGetFuncGroupId)
{
    pipc_sa::shmem::MappedPtr<exm::MachineFgData> machineFgDataMap{pipc_sa::utils::StringView(utils::MACHINE_FG_DATA_NAME)};
    EXPECT_EQ(machineFgDataMap.create(0640U), pipc_sa::ReturnCode::kOk);
    strcpy(machineFgDataMap->MachineFG, "/FunctionGroups/MachineFG");
    strcpy(machineFgDataMap->StartupState, "/FunctionGroups/MachineFG/Off");

    startupStarter->timeout = &m_timeout;

    EXPECT_CALL(m_timeServer, GetNew(::testing::_)).Times(0);

    EXPECT_CALL(m_translator, GetFuncGroupId(::testing::_)).WillOnce(::testing::Return(FuncGroupId::INVALID));

    EXPECT_CALL(m_translator, GetFuncGroupStateId(::testing::_, ::testing::_)).Times(0);
    EXPECT_CALL(m_timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);
    EXPECT_CALL(m_fgm, SetState(::testing::_, ::testing::_, ::testing::_)).Times(0);

    StdReturnType rv = startupStarter->StartTransition(m_timeServer, m_translator, m_fgm, 0);
    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StartTransition fails on 'open' the MachineFGData**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, StartTransition_FailsOnOpenMachineFGData)
{
    startupStarter->timeout = &m_timeout;
    EXPECT_CALL(m_timeServer, GetNew(::testing::NotNull())).Times(0);
    StdReturnType rv = startupStarter->StartTransition(m_timeServer, m_translator, m_fgm, 0);
    ASSERT_EQ(rv, StdReturnType::GENERAL_ERROR);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StartTransition fails on 'GetFuncGroupStateId'**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, StartTransition_FailsOnGetFuncGroupStateId)
{
    pipc_sa::shmem::MappedPtr<exm::MachineFgData> machineFgDataMap{pipc_sa::utils::StringView(utils::MACHINE_FG_DATA_NAME)};
    EXPECT_EQ(machineFgDataMap.create(0640U), pipc_sa::ReturnCode::kOk);
    strcpy(machineFgDataMap->MachineFG, "/FunctionGroups/MachineFG");
    strcpy(machineFgDataMap->StartupState, "/FunctionGroups/MachineFG/Startup");

    EXPECT_CALL(m_timeServer, GetNew(::testing::_))
            .WillOnce(DoAll(::testing::SetArgReferee<0>(&m_timeout), ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(m_translator, GetFuncGroupId(::testing::_)).WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));

    EXPECT_CALL(m_translator, GetFuncGroupStateId(::testing::_, ::testing::_)).WillOnce(::testing::Return(FuncGroupStateId::INVALID));

    EXPECT_CALL(m_timeout, Start(::testing::_, ::testing::_, ::testing::_)).Times(0);
    EXPECT_CALL(m_fgm, SetState(::testing::_, ::testing::_, ::testing::_)).Times(0);

    StdReturnType rv = startupStarter->StartTransition(m_timeServer, m_translator, m_fgm, 0);
    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StartTransition fails on 'SetAppPropertiesAccessor'**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, StartTransition_FailsOnSetAppPropertiesAccessor)
{
    pipc_sa::shmem::MappedPtr<exm::MachineFgData> machineFgDataMap{pipc_sa::utils::StringView(utils::MACHINE_FG_DATA_NAME)};
    EXPECT_EQ(machineFgDataMap.create(0640U), pipc_sa::ReturnCode::kOk);
    strcpy(machineFgDataMap->MachineFG, "/FunctionGroups/MachineFG");
    strcpy(machineFgDataMap->StartupState, "/FunctionGroups/MachineFG/Startup");

    EXPECT_CALL(m_timeServer, GetNew(::testing::_))
            .WillOnce(DoAll(::testing::SetArgReferee<0>(&m_timeout), ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(m_translator, GetFuncGroupId(::testing::_)).WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));
    EXPECT_CALL(m_translator, GetFuncGroupStateId(::testing::_, ::testing::_)).WillOnce(::testing::Return(FuncGroupStateId::INTRANSITION));

    EXPECT_CALL(m_fgm, SetAppPropertiesAccessor(::testing::_, ::testing::_, ::testing::_))
            .WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    StdReturnType rv = startupStarter->StartTransition(m_timeServer, m_translator, m_fgm, 0);
    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StartTransition fails on 'Start'**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, StartTransition_FailsOnStart)
{
    pipc_sa::shmem::MappedPtr<exm::MachineFgData> machineFgDataMap{pipc_sa::utils::StringView(utils::MACHINE_FG_DATA_NAME)};
    EXPECT_EQ(machineFgDataMap.create(0640U), pipc_sa::ReturnCode::kOk);
    strcpy(machineFgDataMap->MachineFG, "/FunctionGroups/MachineFG");
    strcpy(machineFgDataMap->StartupState, "/FunctionGroups/MachineFG/Startup");

    EXPECT_CALL(m_timeServer, GetNew(::testing::_))
            .WillOnce(DoAll(::testing::SetArgReferee<0>(&m_timeout), ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(m_translator, GetFuncGroupId(::testing::_)).WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));
    EXPECT_CALL(m_translator, GetFuncGroupStateId(::testing::_, ::testing::_)).WillOnce(::testing::Return(FuncGroupStateId::INTRANSITION));

    EXPECT_CALL(m_timeout, Start(::testing::_, ::testing::_, ::testing::_)).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    EXPECT_CALL(m_fgm, SetState(::testing::_, ::testing::_, ::testing::_)).Times(0);

    StdReturnType rv = startupStarter->StartTransition(m_timeServer, m_translator, m_fgm, 0);
    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StartTransition fails on 'SetState'**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, StartTransition_FailsOnSetState)
{
    pipc_sa::shmem::MappedPtr<exm::MachineFgData> machineFgDataMap{pipc_sa::utils::StringView(utils::MACHINE_FG_DATA_NAME)};
    EXPECT_EQ(machineFgDataMap.create(0640U), pipc_sa::ReturnCode::kOk);
    strcpy(machineFgDataMap->MachineFG, "/FunctionGroups/MachineFG");
    strcpy(machineFgDataMap->StartupState, "/FunctionGroups/MachineFG/Startup");

    EXPECT_CALL(m_timeServer, GetNew(::testing::_))
            .WillOnce(DoAll(::testing::SetArgReferee<0>(&m_timeout), ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(m_translator, GetFuncGroupId(::testing::_)).WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));
    EXPECT_CALL(m_translator, GetFuncGroupStateId(::testing::_, ::testing::_)).WillOnce(::testing::Return(FuncGroupStateId::INTRANSITION));
    EXPECT_CALL(m_timeout, Start(::testing::_, ::testing::_, ::testing::_)).WillOnce(::testing::Return(StdReturnType::OK));

    EXPECT_CALL(m_fgm, SetState(::testing::_, ::testing::_, ::testing::_)).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    StdReturnType rv = startupStarter->StartTransition(m_timeServer, m_translator, m_fgm, 0);
    ASSERT_NE(rv, StdReturnType::OK);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: StartTransition succeeds**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, StartTransition_Succeeds)
{
    pipc_sa::shmem::MappedPtr<exm::MachineFgData> machineFgDataMap{pipc_sa::utils::StringView(utils::MACHINE_FG_DATA_NAME)};
    EXPECT_EQ(machineFgDataMap.create(0640U), pipc_sa::ReturnCode::kOk);
    strcpy(machineFgDataMap->MachineFG, "/FunctionGroups/MachineFG");
    strcpy(machineFgDataMap->StartupState, "/FunctionGroups/MachineFG/Startup");

    EXPECT_CALL(m_timeServer, GetNew(::testing::_))
            .WillOnce(DoAll(::testing::SetArgReferee<0>(&m_timeout), ::testing::Return(StdReturnType::OK)));
    EXPECT_CALL(m_translator, GetFuncGroupId(::testing::_)).WillOnce(::testing::Return(FuncGroupId::FIRST_VALID_ID));
    EXPECT_CALL(m_translator, GetFuncGroupStateId(::testing::_, ::testing::_)).WillOnce(::testing::Return(FuncGroupStateId::INTRANSITION));
    EXPECT_CALL(m_timeout, Start(::testing::_, ::testing::_, ::testing::_)).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(m_fgm, SetState(::testing::_, ::testing::_, ::testing::_)).WillOnce(::testing::Return(StdReturnType::OK));

    StdReturnType rv = startupStarter->StartTransition(m_timeServer, m_translator, m_fgm, 0);
    ASSERT_EQ(rv, StdReturnType::OK);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupStateChanged error due to machineStateId**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, FuncGroupStateChanged_ErrorDueTomachineStateId)
{
    startupStarter->timeout = &m_timeout;

    startupStarter->machineStateId = FuncGroupId::FIRST_VALID_ID;
    startupStarter->startupStateId = FuncGroupStateId::FIRST_VALID_ID;

    EXPECT_CALL(m_icriterror, report(exm::rep::ICriticalError::CriticalError::GENERAL_ERROR)).Times(0);

    EXPECT_CALL(m_timeout, Cancel()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(m_waitForStartup, BroadcastOneCall()).WillOnce(::testing::Return(StdReturnType::OK));

    FuncGroupId fgId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;

    startupStarter->FuncGroupStateChanged(fgId, fgsId);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupStateChanged error due to startupStateId**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, FuncGroupStateChanged_ErrorDueTostartupStateId)
{
    startupStarter->timeout = &m_timeout;

    startupStarter->machineStateId = FuncGroupId::FIRST_VALID_ID;
    startupStarter->startupStateId = FuncGroupStateId::FIRST_VALID_ID;

    EXPECT_CALL(m_icriterror, report(exm::rep::ICriticalError::CriticalError::INVALID_STATE)).Times(1);
    EXPECT_CALL(m_icriterror, report(exm::rep::ICriticalError::CriticalError::GENERAL_ERROR)).Times(0);

    EXPECT_CALL(m_timeout, Cancel()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(m_waitForStartup, BroadcastOneCall()).WillOnce(::testing::Return(StdReturnType::OK));

    FuncGroupId fgId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId fgsId = FuncGroupStateId::INVALID;
    startupStarter->FuncGroupStateChanged(fgId, fgsId);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupStateChanged error due to Cancel**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, FuncGroupStateChanged_ErrorDueToCancel)
{
    startupStarter->timeout = &m_timeout;

    startupStarter->machineStateId = FuncGroupId::FIRST_VALID_ID;
    startupStarter->startupStateId = FuncGroupStateId::FIRST_VALID_ID;

    EXPECT_CALL(m_icriterror, report(exm::rep::ICriticalError::CriticalError::INVALID_STATE)).Times(0);
    EXPECT_CALL(m_icriterror, report(exm::rep::ICriticalError::CriticalError::GENERAL_ERROR)).Times(1);

    EXPECT_CALL(m_timeout, Cancel()).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));
    EXPECT_CALL(m_waitForStartup, BroadcastOneCall()).WillOnce(::testing::Return(StdReturnType::OK));

    FuncGroupId fgId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;
    startupStarter->FuncGroupStateChanged(fgId, fgsId);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupStateChanged error due to BroadcastOneCall**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, FuncGroupStateChanged_ErrorDueBroadcastOneCall)
{
    startupStarter->timeout = &m_timeout;

    startupStarter->machineStateId = FuncGroupId::FIRST_VALID_ID;
    startupStarter->startupStateId = FuncGroupStateId::FIRST_VALID_ID;

    EXPECT_CALL(m_icriterror, report(exm::rep::ICriticalError::CriticalError::INVALID_STATE)).Times(1);
    EXPECT_CALL(m_icriterror, report(exm::rep::ICriticalError::CriticalError::GENERAL_ERROR)).Times(0);

    EXPECT_CALL(m_timeout, Cancel()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(m_waitForStartup, BroadcastOneCall()).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    FuncGroupId fgId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;
    startupStarter->FuncGroupStateChanged(fgId, fgsId);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupStateChanged with cause specified success**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, FuncGroupStateChanged_WithCauseSpecified_Success)
{
    startupStarter->timeout = &m_timeout;

    startupStarter->machineStateId = FuncGroupId::FIRST_VALID_ID;
    startupStarter->startupStateId = FuncGroupStateId::FIRST_VALID_ID;

    EXPECT_CALL(m_icriterror, report(exm::rep::ICriticalError::CriticalError::INVALID_STATE)).Times(0);
    EXPECT_CALL(m_icriterror, report(exm::rep::ICriticalError::CriticalError::GENERAL_ERROR)).Times(0);

    EXPECT_CALL(m_timeout, Cancel()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(m_waitForStartup, BroadcastOneCall()).WillOnce(::testing::Return(StdReturnType::OK));

    FuncGroupId fgId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;
    auto cancelCause = bosch::vrte::exm::StateClientResult::CANCELLED;

    startupStarter->FuncGroupStateChanged(fgId, fgsId, cancelCause);

    EXPECT_CALL(m_fgm, SetMachineFGStartupResult(::testing::_, bosch::vrte::exm::StateClientResult::CANCELLED))
            .WillOnce(::testing::Return(StdReturnType::OK));

    startupStarter->SetMachineFGStartupResult(m_fgm);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: FuncGroupStateChanged with cause specified error machineFG not configured**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, FuncGroupStateChanged_WithCauseSpecified_ErrorMachineFGNotConfigured)
{
    startupStarter->timeout = &m_timeout;

    startupStarter->machineStateId = FuncGroupId::INVALID;
    startupStarter->startupStateId = FuncGroupStateId::FIRST_VALID_ID;

    EXPECT_CALL(m_icriterror, report(exm::rep::ICriticalError::CriticalError::INVALID_STATE)).Times(1);
    EXPECT_CALL(m_icriterror, report(exm::rep::ICriticalError::CriticalError::GENERAL_ERROR)).Times(0);

    EXPECT_CALL(m_timeout, Cancel()).WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_CALL(m_waitForStartup, BroadcastOneCall()).WillOnce(::testing::Return(StdReturnType::OK));

    FuncGroupId fgId = FuncGroupId::FIRST_VALID_ID;
    FuncGroupStateId fgsId = FuncGroupStateId::FIRST_VALID_ID;
    auto cancelCause = bosch::vrte::exm::StateClientResult::CANCELLED;

    startupStarter->FuncGroupStateChanged(fgId, fgsId, cancelCause);

    startupStarter->SetMachineFGStartupResult(m_fgm);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call TimeoutNotification**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, TimeoutNotification_Called)
{
    EXPECT_CALL(m_icriterror, report(exm::rep::ICriticalError::CriticalError::TIMEOUT)).Times(1);

    startupStarter->TimeoutNotification(nullptr);
}

/// @page StartupStateStarter_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call Destructor**
///
/// @endverbatim
/// @}
TEST_F(StartupStateStarter_UT, Destructor)
{
    Mock_Expectations m_expec;
    Mock_ICriticalError m_err;
    em::StartupStateStarter* stStSt = new em::StartupStateStarter(m_expec, m_err, m_manifestFrontEnd);
    delete stStSt;
}

} // namespace testing
} // namespace exm
