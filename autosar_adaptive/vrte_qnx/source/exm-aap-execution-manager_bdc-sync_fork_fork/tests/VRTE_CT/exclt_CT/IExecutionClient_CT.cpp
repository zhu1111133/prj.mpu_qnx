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
/// @file      IExecutionClient_CT.cpp
/// @brief     Component test for the IExecutionClient.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Maria Sumedre
//=====================================================================================

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IFileDescriptor.hpp"
#include "mocks/Mock_IProcess.hpp"

#include "utils/DaemonMemoryPool.hpp"
#include "ara/exec/IExecutionClient.hpp"
#include "ara/exec/execution_client.h"
#include "exclt/ExecutionClientImpl.hpp"
#include "prd_base/StateReporter.hpp"
#include <unistd.h>

using testing::_;
using ::testing::Return;

namespace exm
{
namespace exclt
{
extern ExecutionClientImpl gclient;
}
} // namespace exm

namespace exm
{
namespace testing
{

class EXCLT_CT : public ::testing::Test
{
public:
    EXCLT_CT() {}

    /*! \brief  Sets up the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::SetUpTestCase() before running the first
     * test in test case Foo.  Hence a sub-class can define its own
     * SetUpTestCase() method to shadow the one defined in the super class
     */
    static void SetUpTestCase()
    {
        exm::utils::InitDaemonMemoryPool();
    }

    /*! \brief Tears down the stuff shared by all tests in this test case.
     *
     * Google Test will call Foo::TearDownTestCase() after running the last
     * test in test case Foo.  Hence a sub-class can define its own
     * TearDownTestCase() method to shadow the one defined in the super class
     */
    static void TearDownTestCase()
    {
        exm::utils::DeInitDaemonMemoryPool();
    }

    void SetUp() override
    {
        // Setting EXE_CLIENT_ENV_VAR variable for the process with FIRST_VALID_ID (0)
        setenv(utils::EXE_CLIENT_ENV_VAR, "0", 1);

        exm::exclt::ExecutionClientImpl* executionClientImp = new (&exm::exclt::gclient) exm::exclt::ExecutionClientImpl();
        (void)executionClientImp;

        // Start the StateReporter thread
        EXPECT_EQ(stateReporter.Start(&mockProcess), StdReturnType::OK);
    }

    void TearDown() override
    {
        // Cancel and Join the StateReporter thread
        EXPECT_EQ(stateReporter.Cancel(), StdReturnType::OK);
        EXPECT_EQ(stateReporter.Join(), StdReturnType::OK);

        // Unset EXE_CLIENT_ENV_VAR variable
        unsetenv(utils::EXE_CLIENT_ENV_VAR);
    }

    Mock_ICriticalError mockCriticalError;
    Mock_IFileDescriptor mockFileDescriptor;
    Mock_IProcess mockProcess;

    prd::StateReporter stateReporter{mockCriticalError, mockFileDescriptor};
    ara::exec::ExecutionClient client;
};

TEST_F(EXCLT_CT, ReportExecutionStateValidInput)
{
    // Interaction between an external process, Execution Client and State Reporter

    // StateReporter::PrepareProcess -> FileDescriptor::SetProcessEnv
    EXPECT_CALL(mockFileDescriptor, SetProcessEnv(AppInstId::FIRST_VALID_ID, utils::EXE_CLIENT_ENV_VAR))
            .WillRepeatedly(Return(StdReturnType::OK));
    // Preparing the socket used by the process that will send "kRunning"
    EXPECT_EQ(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID), StdReturnType::OK);

    // Reply from exm to ReportExecutionState
    EXPECT_EQ(stateReporter.ReportClientFeedback(AppInstId::FIRST_VALID_ID, StdReturnType::OK), StdReturnType::OK);

    // Method to be tested
    auto result = client.ReportExecutionState(ara::exec::ExecutionState::kRunning);
    // If successful, the result has a value
    EXPECT_TRUE(result.HasValue());
}

TEST_F(EXCLT_CT, ReportExecutionStateInvalidInput)
{
    // Interaction between an external process and Execution Client

    // StateReporter::PrepareProcess -> FileDescriptor::SetProcessEnv
    EXPECT_CALL(mockFileDescriptor, SetProcessEnv(AppInstId::FIRST_VALID_ID, utils::EXE_CLIENT_ENV_VAR))
            .WillRepeatedly(Return(StdReturnType::OK));
    // Preparing the socket used by the process
    EXPECT_EQ(stateReporter.PrepareProcess(AppInstId::FIRST_VALID_ID), StdReturnType::OK);

    // Method to be tested with invalid input
    auto result = client.ReportExecutionState(static_cast<ara::exec::ExecutionState>(255));

    // Is expected that the result hasn't a value, but an error
    EXPECT_FALSE(result.HasValue());
    EXPECT_TRUE(result.CheckError(ara::exec::ExecErrc::kGeneralError));
}

} // namespace testing
} // namespace exm