//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/*! \file      ExecutionManagerBase_UT.cpp
 *  \brief     Execution Manager Base Test Cases
 *  \copyright Robert Bosch GmbH  2019
 *  \author    Yohan Pistor
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "em_base/ExecutionManagerBase.hpp"
#include "ldr/Loader.hpp"
#include "Test_Config.hpp"
#include "function_replacement/Thread.hpp"
#include "function_replacement/Sched.hpp"
#include "function_replacement/Pipe.hpp"
#include "mocks/Mock_ITimeoutServer.hpp"

namespace exm
{
namespace testing
{
/// @brief Fixture for Execution Manager base unit testing

/* Class deriving from execution manager base, which can be instantiated and mocks irrelevant interfaces */
class ExecutionManagerSubclass : public em::ExecutionManagerBase
{
public:
    ExecutionManagerSubclass():ExecutionManagerBase(timeoutServer),
    failing_StartEMUserMode(false),
    failing_ExtendOptString(false),
    HasSubClassMessage(true)
    {}

    bool failing_StartEMUserMode;
    bool failing_ExtendOptString;
    bool HasSubClassMessage = true;
    ::testing::NiceMock<Mock_ITimeoutServer> timeoutServer;

private:
    const char* dummy_helpMessage = "Some nice message \n";

protected:
    /// @brief Method to start any additional user extensions.
    /// This method shall start all additional components for a specific extension.
    /// It shall not block.
    /// @return OK on success, any error code on failure. Failure will cancel the EM.
    virtual StdReturnType StartEMUserMode() override
    {
        if(failing_StartEMUserMode)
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
        return StdReturnType::OK;
    }

    /// @brief Join any user mode threads.
    /// Shall join all user mode threads.
    /// @return OK on success, any error code on failure.
    virtual StdReturnType JoinEMUserMode() override
    {
        return StdReturnType::OK;
    }

    /// @brief Extend the option string from the subclass
    /// @param[in] string  The array to put additional short opts.
    /// @param[in] maxSize Maximum size of the array for error checking.
    /// @return OK on success, an error code on failure.
    virtual StdReturnType ExtendOptString(em::OptString& optString) override
    {
        (void) optString;

        if(failing_ExtendOptString)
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
        (void) selection;
        if(HasSubClassMessage)
        {
            return StdReturnType::OK;
        }

        return StdReturnType::INVALID_STATE;
    }

    /// @subclass extension for help message printed on the screen.
    /// @return A string pointer if needed, nullptr else.
    virtual const char* GetSubclassHelpMessage() override
    {
        if(HasSubClassMessage)
        {
            return dummy_helpMessage;
        }
        return nullptr;
    }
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
///
///      **Test Scope**
///
///          Google test with mocked interfaces for ExecutionManagerBase_UT class.
///
///      **Test Design**
///
///          The following software components are used without modifications:
///             - Execution Manager Base
///
///      **Test cases**
///
///      .. doxygenpage:: ExecutionManagerBase_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}

/// @class    ExecutionManagerBase_UT
class ExecutionManagerBase_UT: public ::testing::Test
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

        translator = &em_base_under_test.getIFuncGroupUniqueIdTranslator();
        accessor = &em_base_under_test.getILogStaticDataAccessor();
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

    exm::fga::IFuncGroupUniqueIdTranslator* translator;
    exm::log::ILogStaticDataAccessor* accessor;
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
    /* First check that everything is settled up properly */
    StdReturnType retval = em_base_under_test.start(ldr::getLoaderControl());
    ASSERT_EQ(retval,StdReturnType::OK);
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
    /* Let ExMConfig::start fail */
    MfeConfig = exm::testing::Config::StartReturnsError;
    StdReturnType retval = em_base_under_test.start(ldr::getLoaderControl());
    ASSERT_EQ(retval,StdReturnType::FATAL_ERROR);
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
    /* Let TimeoutServer::start fail */
    ON_CALL(em_base_under_test.timeoutServer, Start()).WillByDefault(::testing::Return(StdReturnType::FATAL_ERROR));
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
    /* Let ProcessDriver::start fail */
    FailThreadCreateIn(2);
    StdReturnType retval = em_base_under_test.start(ldr::getLoaderControl());
    ASSERT_EQ(retval,StdReturnType::FATAL_ERROR);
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
    /* Let FileDescriptorServer::GetNewPipe fail */
    FailPipeIn(2);
    StdReturnType retval = em_base_under_test.start(ldr::getLoaderControl());
    ASSERT_EQ(retval,StdReturnType::FATAL_ERROR);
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
    /* Let ApplicationWorker::start fail */
    FailThreadCreateIn(4);
    StdReturnType retval = em_base_under_test.start(ldr::getLoaderControl());
    ASSERT_EQ(retval,StdReturnType::FATAL_ERROR);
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
    /* Let ExecutionManagerBase::StartEMUserMode fail */
    em_base_under_test.failing_StartEMUserMode = true;
    StdReturnType retval = em_base_under_test.start(ldr::getLoaderControl());
    ASSERT_EQ(retval,StdReturnType::FATAL_ERROR);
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
    /* Let sched_setscheduler fail */
    FailSetSchedulerIn(1);
    StdReturnType retval = em_base_under_test.start(ldr::getLoaderControl());
    ASSERT_EQ(retval,StdReturnType::GENERAL_ERROR);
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
    ASSERT_EQ(retval,StdReturnType::GENERAL_ERROR);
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
    ASSERT_EQ(retval,StdReturnType::INVALID_ARGUMENTS);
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
    ASSERT_NE(retval,StdReturnType::OK);
}

}
}
