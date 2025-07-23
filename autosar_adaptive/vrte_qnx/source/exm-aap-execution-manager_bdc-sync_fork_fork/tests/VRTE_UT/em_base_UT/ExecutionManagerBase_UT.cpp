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
/// @file      ExecutionManagerBase_UT.cpp
/// @brief     Unit tests for the ExecutionManagerBase class
/// @author    Yohan Pistor
//====================================================================================

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#define private public
#define protected public
#include "em_base/ExecutionManagerBase.hpp"
#undef protected
#undef private
#include "ldr/Loader.hpp"
#include "utils/StdReturnType.hpp"
#include "Test_Config.hpp"
#include "function_replacement/Thread.hpp"
#include "function_replacement/Sched.hpp"
#include "function_replacement/Pipe.hpp"
#include "function_replacement/Time.hpp"
#include "function_replacement/Signal.hpp"
#include "Mock_ITimeoutServer.hpp"
#include "Mock_ILoaderControl.hpp"
#include "Mock_ManifestFrontEnd.hpp"

extern bool gTerminateFlg;
namespace exm
{
namespace testing
{
using ::testing::DoAll;
/// @brief Fixture for Execution Manager base unit testing

/* Class deriving from execution manager base, which can be instantiated and mocks irrelevant interfaces */
class ExecutionManagerSubclass : public em::ExecutionManagerBase
{
public:
    ExecutionManagerSubclass()
            : ExecutionManagerBase(timeoutServer),
              failing_StartEMUserMode(false),
              failing_CancelEMUserMode(false),
              failing_JoinEMUserMode(false),
              failing_ExtendOptString(false),
              HasSubClassMessage(true)
    {
        unrecoverableStateHolder.create(0240U); // 0240 = write, read permission
    }

    void CallSignalHandler(int signal)
    {
        SignalHandler(signal);
    }

    bool failing_StartEMUserMode;
    bool failing_CancelEMUserMode;
    bool failing_JoinEMUserMode;
    bool failing_ExtendOptString;
    bool HasSubClassMessage = true;
    ::testing::NiceMock<Mock_ITimeoutServer> timeoutServer;
    ::testing::NiceMock<Mock_ILoaderControl> loaderControl;

private:
    const char* dummy_helpMessage = "Some nice message \n";

protected:
    /// @brief Method to start any additional user extensions.
    /// This method shall start all additional components for a specific extension.
    /// It shall not block.
    /// @return OK on success, any error code on failure. Failure will cancel the EM.
    virtual StdReturnType StartEMUserMode() override
    {
        if (failing_StartEMUserMode)
        {
            return StdReturnType::FATAL_ERROR;
        }
        return StdReturnType::OK;
    }

    /// @brief Cancel any user mode threads.
    /// Shall stop all looping threads.
    /// @return OK on success, any error code on failure.
    virtual StdReturnType CancelEMUserMode() override
    {
        if (failing_CancelEMUserMode)
        {
            return StdReturnType::FATAL_ERROR;
        }
        return StdReturnType::OK;
    }

    /// @brief Join any user mode threads.
    /// Shall join all user mode threads.
    /// @return OK on success, any error code on failure.
    virtual StdReturnType JoinEMUserMode() override
    {
        if (failing_JoinEMUserMode)
        {
            return StdReturnType::FATAL_ERROR;
        }
        return StdReturnType::OK;
    }

    /// @brief Extend the option string from the subclass
    /// @param[in] string  The array to put additional short opts.
    /// @param[in] maxSize Maximum size of the array for error checking.
    /// @return OK on success, an error code on failure.
    virtual StdReturnType ExtendOptString(em::OptString& optString) override
    {
        (void)optString;

        if (failing_ExtendOptString)
        {
            return StdReturnType::GENERAL_ERROR;
        }
        return StdReturnType::OK;
    }

    /// @brief Extension to base class argument passing
    /// @param[in] selection The argument identified by getopt.
    /// @param[in] argc Number of arguments given.
    /// @param[in] argv Argument array.
    /// @return OK if all arguments where successfully parsed, INVALID_ARGUMENTS else.
    virtual StdReturnType ParseMoreArguments(Integer selection) override
    {
        (void)selection;
        if (HasSubClassMessage)
        {
            return StdReturnType::OK;
        }

        return StdReturnType::INVALID_STATE;
    }

    /// @subclass extension for help message printed on the screen.
    /// @return A string pointer if needed, nullptr else.
    virtual const char* GetSubclassHelpMessage() override
    {
        if (HasSubClassMessage)
        {
            return dummy_helpMessage;
        }
        return nullptr;
    }

    pipc_sa::shmem::MappedPtr<exm::psc::UnrecoverableState> unrecoverableStateHolder{pipc_sa::utils::StringView(exm::utils::UNRECOVERABLE_STATE_NAME)};
};

///
/// @page ExecutionManagerBase_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: ExecutionManagerBase_UT
///      :id: TS_UT_ExecutionManagerBase
///      :status: accepted
///      :tests:
///         SC_EXM_BASE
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
///         Google test with mocked interfaces for ExecutionManagerBase_UT class.
///
///      **Test Design**
///
///         The following software components are used without modifications:
///             - Execution Manager Base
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
///      .. doxygenpage:: ExecutionManagerBase_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}

/// @class    ExecutionManagerBase_UT
class ExecutionManagerBase_UT : public ::testing::Test
{
public:
    /* Component under test */
    ExecutionManagerSubclass em_base_under_test;

    /*! \brief SetUp Test Fixture
     *
     *  This is called for every test fixture (TEST_F) before the test body execution
     *
     *  \return void
     */
    virtual void SetUp()
    {
        MfeConfig = exm::testing::Config::StartReturnsOK;
    }
    /*! \brief TearDown Test Fixture
     *
     *  This is called for every test fixture (TEST_F) after the test body execution
     *
     *  \return void
     *
     */
    virtual void TearDown()
    {
        em_base_under_test.cancel();
        em_base_under_test.join();
    }
};

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test successful call to ExecutionManagerBase::start**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, start_OK)
{
    EXPECT_CALL(em_base_under_test.mfeObject, GetEmProcessConfig(::testing::_))
            .WillRepeatedly(::testing::Return(exm::StdReturnType::OK));
    EXPECT_CALL(em_base_under_test.mfeObject, InitMachineFG())
            .WillRepeatedly(::testing::Return(exm::StdReturnType::OK));
    StdReturnType retval = em_base_under_test.start(ldr::getLoaderControl());
    ASSERT_EQ(retval, StdReturnType::OK);
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failing GetEmProcessConfig in ExecutionManagerBase::start**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, start_GetEmProcessConfig_failure)
{
    EXPECT_CALL(em_base_under_test.mfeObject, GetEmProcessConfig(::testing::_))
            .WillRepeatedly(::testing::Return(exm::StdReturnType::INVALID_STATE));
    StdReturnType retval = em_base_under_test.start(ldr::getLoaderControl());
    ASSERT_EQ(retval, StdReturnType::GENERAL_ERROR);
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failing InitMachineFG in ExecutionManagerBase::start**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, start_InitMachineFG_failure)
{
    EXPECT_CALL(em_base_under_test.mfeObject, GetEmProcessConfig(::testing::_))
            .WillRepeatedly(::testing::Return(exm::StdReturnType::OK));
    EXPECT_CALL(em_base_under_test.mfeObject, InitMachineFG())
            .WillRepeatedly(::testing::Return(exm::StdReturnType::GENERAL_ERROR));
    StdReturnType retval = em_base_under_test.start(ldr::getLoaderControl());
    ASSERT_EQ(retval, StdReturnType::FATAL_ERROR);
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failing ExMConfig::start in ExecutionManagerBase::start**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, failing_ExMConfig)
{
    EXPECT_CALL(em_base_under_test.mfeObject, GetEmProcessConfig(::testing::_))
            .WillRepeatedly(::testing::Return(exm::StdReturnType::OK));
    /* Let ExMConfig::start fail */
    MfeConfig = exm::testing::Config::StartReturnsError;
    StdReturnType retval = em_base_under_test.start(ldr::getLoaderControl());
    ASSERT_EQ(retval, StdReturnType::FATAL_ERROR);
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failing TimeoutServer::start in ExecutionManagerBase::start**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, failing_TimeoutServer)
{
    EXPECT_CALL(em_base_under_test.mfeObject, GetEmProcessConfig(::testing::_))
            .WillRepeatedly(::testing::Return(exm::StdReturnType::OK));
    /* Let TimeoutServer::start fail */
    ON_CALL(em_base_under_test.timeoutServer, Start(::testing::_, ::testing::_))
            .WillByDefault(::testing::Return(StdReturnType::FATAL_ERROR));
    StdReturnType retval = em_base_under_test.start(ldr::getLoaderControl());
    ASSERT_NE(retval, StdReturnType::OK);
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failing ProcessDriver::start in ExecutionManagerBase::start**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, failing_ProcessDriver)
{
    EXPECT_CALL(em_base_under_test.mfeObject, GetEmProcessConfig(::testing::_))
            .WillRepeatedly(::testing::Return(exm::StdReturnType::OK));
    /* Let ProcessDriver::start fail */
    FailThreadCreateIn(2);
    StdReturnType retval = em_base_under_test.start(ldr::getLoaderControl());
    ASSERT_EQ(retval, StdReturnType::FATAL_ERROR);
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failing FileDescriptorServer::GetNewPipe in ExecutionManagerBase::start**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, failing_FileDescriptorServer)
{
    EXPECT_CALL(em_base_under_test.mfeObject, GetEmProcessConfig(::testing::_))
            .WillRepeatedly(::testing::Return(exm::StdReturnType::OK));
    /* Let FileDescriptorServer::GetNewPipe fail */
    FailPipeIn(1);
    StdReturnType retval = em_base_under_test.start(ldr::getLoaderControl());
    ASSERT_EQ(retval, StdReturnType::FATAL_ERROR);
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failing ApplicationWorker::start in ExecutionManagerBase::start**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, failing_ApplicationWorker)
{
    EXPECT_CALL(em_base_under_test.mfeObject, GetEmProcessConfig(::testing::_))
            .WillRepeatedly(::testing::Return(exm::StdReturnType::OK));
    /* Let ApplicationWorker::start fail */
    em_base_under_test.apwObject.isStarted = true;
    StdReturnType retval = em_base_under_test.start(ldr::getLoaderControl());
    ASSERT_EQ(retval, StdReturnType::FATAL_ERROR);
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failing ExecutionManagerBase::StartEMUserMode in ExecutionManagerBase::start**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, failing_StartEMUserMode)
{
    EXPECT_CALL(em_base_under_test.mfeObject, GetEmProcessConfig(::testing::_))
            .WillRepeatedly(::testing::Return(exm::StdReturnType::OK));
    /* Let ExecutionManagerBase::StartEMUserMode fail */
    em_base_under_test.failing_StartEMUserMode = true;
    StdReturnType retval = em_base_under_test.start(ldr::getLoaderControl());
    ASSERT_EQ(retval, StdReturnType::FATAL_ERROR);
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failing sched_setscheduler in ExecutionManagerBase::em_scheduling**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, em_scheduling)
{
    EXPECT_CALL(em_base_under_test.mfeObject, GetEmProcessConfig(::testing::_))
            .WillRepeatedly(::testing::Return(exm::StdReturnType::OK));
    /* Let sched_setscheduler fail */
    FailSetSchedulerIn(1);
    StdReturnType retval = em_base_under_test.start(ldr::getLoaderControl());
    ASSERT_EQ(retval, StdReturnType::GENERAL_ERROR);

    ON_CALL(em_base_under_test.loaderControl, get_em_sched(::testing::_, ::testing::_))
            .WillByDefault(DoAll(::testing::SetArgReferee<0>(3), ::testing::Return(StdReturnType::OK)));
    retval = em_base_under_test.start(em_base_under_test.loaderControl);
    ASSERT_EQ(retval, StdReturnType::GENERAL_ERROR);

    ON_CALL(em_base_under_test.loaderControl, get_em_sched(::testing::_, ::testing::_))
            .WillByDefault(::testing::Return(StdReturnType::NOT_APPLICABLE));
    retval = em_base_under_test.start(em_base_under_test.loaderControl);
    ASSERT_EQ(retval, StdReturnType::OK);

    ON_CALL(em_base_under_test.loaderControl, get_em_sched(::testing::_, ::testing::_))
            .WillByDefault(::testing::Return(StdReturnType::FATAL_ERROR));
    retval = em_base_under_test.start(em_base_under_test.loaderControl);
    ASSERT_EQ(retval, StdReturnType::GENERAL_ERROR);
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failing ExecutionManagerBase::ExtendOptString in ExecutionManagerBase::ParseArguments**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, failing_ExtendOptString)
{
    /* Let ExecutionManagerBase::ExtendOptString fail */
    em_base_under_test.failing_ExtendOptString = true;
    exm::Integer _argc = 2;
    char arg0[] = "dummy";
    char arg1[] = "-arg1";
    char* _argv[] = {arg0, arg1};
    StdReturnType retval = em_base_under_test.ParseArguments(_argc, _argv);
    ASSERT_EQ(retval, StdReturnType::GENERAL_ERROR);
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Test usage of GetSubclassHelpMessage in ExecutionManagerBase::ParseArguments**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, GetSubclassHelpMessage)
{
    exm::Integer _argc = 2;
    char arg0[] = "dummy";
    char arg1[] = "-h";
    char* _argv[] = {arg0, arg1};
    StdReturnType retval = em_base_under_test.ParseArguments(_argc, _argv);
    ASSERT_EQ(retval, StdReturnType::INVALID_ARGUMENTS);
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Get Subclass Help Without Message**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, GetSubclassHelpWithoutMessage)
{
    em_base_under_test.HasSubClassMessage = false;
    exm::Integer _argc = 3;
    char arg0[] = "dummy";
    char arg1[] = "-xyz";
    char arg2[] = "-abcd";
    char* _argv[] = {arg0, arg1, arg2};
    StdReturnType retval = em_base_under_test.ParseArguments(_argc, _argv);
    ASSERT_NE(retval, StdReturnType::OK);
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Get Subclass Help Without valid Message**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, GetSubclassHelpWithoutValidMessage)
{
    exm::Integer _argc = 3;
    char arg0[] = "dummy";
    char arg1[] = "-xyz";
    char arg2[] = "-abcd";
    char* _argv[] = {arg0, arg1, arg2};
    StdReturnType retval = em_base_under_test.ParseArguments(_argc, _argv);
    ASSERT_EQ(retval, StdReturnType::OK);
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failing ExecutionManagerBase::CancelEMUserMode and TimeoutServer::Cancel in ExecutionManagerBase::Cancel**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, failing_Cancel)
{
    /* Let EMUserMode::cancel fail */
    em_base_under_test.failing_CancelEMUserMode = true;
    /* Let TimeoutServer::cancel fail */
    ON_CALL(em_base_under_test.timeoutServer, cancel()).WillByDefault(::testing::Return(StdReturnType::FATAL_ERROR));
    /* cancel() is called inside TearDown() */
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failing ExecutionManagerBase::JoinEMUserMode and TimeoutServer::Join in ExecutionManagerBase::Join**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, failing_Join)
{
    /* Let EMUserMode::join fail */
    em_base_under_test.failing_JoinEMUserMode = true;
    /* Let TimeoutServer::join fail */
    ON_CALL(em_base_under_test.timeoutServer, Join()).WillByDefault(::testing::Return(StdReturnType::FATAL_ERROR));
    /* Join() is called inside TearDown() */
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call ExecutionManagerBase::routine when child process is not running**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, routineChildProcessNotRunning)
{
    gTerminateFlg = true;
    em_base_under_test.routine();
    gTerminateFlg = false;
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failing Time::RelativeSleep in ExecutionManagerBase::routine**
///
/// @endverbatim
/// @}
// From coverage report, this test case seems not covering RelativeSleep fail path
TEST_F(ExecutionManagerBase_UT, failing_routine)
{
    EXPECT_CALL(em_base_under_test.mfeObject, GetEmProcessConfig(::testing::_))
            .WillRepeatedly(::testing::Return(exm::StdReturnType::OK));
    /* Let Time::RelativeSleep fail */
    FailClockNanosleepIn(1);
    StdReturnType retval = em_base_under_test.start(ldr::getLoaderControl());
    ASSERT_EQ(retval, StdReturnType::OK);
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failing ExecutionManagerBase::SetTerminateBehavior in ExecutionManagerBase::start when
/// ExecutionManagerBase::RegisterSignalHandlers fails**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, failing_SetTerminateBehaviorWhenRegisterSignalHandlersFails)
{
    EXPECT_CALL(em_base_under_test.mfeObject, GetEmProcessConfig(::testing::_))
            .WillRepeatedly(::testing::Return(exm::StdReturnType::OK));
    /* Let ExecutionManagerBase::SetTerminateBehavior fail */
    FailSigactionIn(1);
    StdReturnType retval = em_base_under_test.start(ldr::getLoaderControl());
    ASSERT_NE(retval, StdReturnType::OK);
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failing ExecutionManagerBase::SetTerminateBehavior in ExecutionManagerBase::start when utils::Thread::create fails**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, failing_SetTerminateBehaviorWhenCreateFails)
{
    EXPECT_CALL(em_base_under_test.mfeObject, GetEmProcessConfig(::testing::_))
            .WillRepeatedly(::testing::Return(exm::StdReturnType::OK));
    /* Let ExecutionManagerBase::SetTerminateBehavior fail */
    FailThreadAttrInitIn(1);
    StdReturnType retval = em_base_under_test.start(ldr::getLoaderControl());
    ASSERT_NE(retval, StdReturnType::OK);
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call ExecutionManagerBase::SignalHandler**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, callSignalHandler)
{
    ASSERT_EQ(gTerminateFlg, false);
    em_base_under_test.CallSignalHandler(0);
    ASSERT_EQ(gTerminateFlg, true);
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Failing exm::mfe::GetEmProcessConfig in ExecutionManagerBase::start**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, failing_GetEmProcessConfig)
{
    EXPECT_CALL(em_base_under_test.mfeObject, GetEmProcessConfig(::testing::_))
            .WillRepeatedly(::testing::Return(exm::StdReturnType::GENERAL_ERROR));
    StdReturnType retval = em_base_under_test.start(ldr::getLoaderControl());
    ASSERT_NE(retval, StdReturnType::OK);
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: test for preCleanup call**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, preCleanup_call)
{
    EXPECT_CALL(em_base_under_test.mfeObject, preCleanup()).WillOnce(::testing::Return());
    em_base_under_test.preCleanup();
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: getILogStaticDataAccessor returns mock mfeObject**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, getILogStaticDataAccessor)
{
    char* processName{nullptr};
    EXPECT_CALL(em_base_under_test.mfeObject, GetProcessName(::testing::_, ::testing::_))
        .WillOnce(::testing::Return(StdReturnType::OK));
    EXPECT_EQ(em_base_under_test.getILogStaticDataAccessor().GetProcessName(AppInstId::INVALID, &processName), StdReturnType::OK);
}

/// @page ExecutionManagerBase_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: getIFuncGroupUniqueIdTranslator returns mock mfeObject**
///
/// @endverbatim
/// @}
TEST_F(ExecutionManagerBase_UT, getIFuncGroupUniqueIdTranslator)
{
    const char* func_group_id{nullptr};
    EXPECT_CALL(em_base_under_test.mfeObject, GetFuncGroupId(::testing::_))
        .WillOnce(::testing::Return(FuncGroupId::INVALID));
    EXPECT_EQ(em_base_under_test.getIFuncGroupUniqueIdTranslator().GetFuncGroupId(func_group_id), FuncGroupId::INVALID);
}

} // namespace testing
} // namespace exm
