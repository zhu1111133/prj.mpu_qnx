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
/// @file      UcmTriggerReceiver_UT.cpp
/// @brief     Unit tests for the UcmTriggerReceiver class
/// @author    Denis Gurita
//====================================================================================

#include "gtest/gtest.h"

#define private public

#include "em/UcmTriggerReceiver.hpp"

#include "mocks/Mock_ExmFlatCfg.hpp"
#include "mocks/Mock_FlatbufferParser.hpp"
#include "mocks/Mock_ManifestFrontEnd.hpp"
#include "utils/PmrTypes.hpp"
#include "utils/DaemonMemoryPool.hpp"
#include "ara/core/initialization.h"
#include "UnrecoverableStateAccessor.hpp"

#include "ucm/ipc/ipc_client.h"
#include "ucm/ipc/message.h"

namespace exm
{
namespace testing
{
/// @brief Test fixture for UcmTriggerReceiver unit testing

/// @page UcmTriggerReceiver_UnitTest
/// @{
/// @verbatim embed:rst:leading-slashes
///  .. test_spec:: UcmTriggerReceiver_UT
///      :id: TS_UT_UcmTriggerReceiver
///      :status: accepted
///      :tests: SC_EXM_EM_FULL
///      :tags:
///         test_equi_class,
///         test_boundary,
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
///         Google test with mocked interfaces for UcmTriggerReceiver_UT class.
///
///         The following parameter have been boundary-tested:
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///         | Parameter           | Type         | Value                            | TestCase |
///         +=====================+==============+==================================+=================================================================+
///         | msg                 | Valid        | ["" <= size_t]                   | | "": `exm_reparse_emptyMsg`_ |
///         +---------------------+--------------+----------------------------------+-----------------------------------------------------------------+
///
///      **Test Method Rationales**
///
///         The fault injection has been facilitated by calling different methods with wrong input values and / or empty
///         strings / vectors, aswell as using MOCKs for inducing the desired outcome.
///
///      **Test cases**
///
///      .. doxygenpage:: UcmTriggerReceiver_TestCases
///         :project: exm_aap_execution_manager
///
/// @endverbatim
/// @}
/// @class    UcmTriggerReceiver_UT
class UcmTriggerReceiver_UT : public ::testing::Test
{
public:
    UcmTriggerReceiver_UT() {}
    virtual ~UcmTriggerReceiver_UT() {}

    static void SetUpTestSuite()
    {
        auto rt = ara::core::Initialize();
        exm::utils::InitDaemonMemoryPool();

        if (rt.HasValue() == false)
        {
            ara::core::ErrorCode ec = rt.Error();
            /**
             * An error in Initialize is according to specification not
             * recoverable, we are in an undefined state and ARA APIs SHALL not be
             * called.
             **/
            std::cerr << "init error: " << ec.Message() << "[" << ec.SupportData()
                      << "]\n"; // PRQA S 3803 #Function invocation involves an overloaded operator
        }
    }

    static void TearDownTestSuite()
    {
        exm::utils::DeInitDaemonMemoryPool();
        auto rt = ara::core::Deinitialize();
        if (rt.HasValue() == false)
        {
            ara::core::ErrorCode ec = rt.Error();
            std::cerr << "deinit error: " << ec.Message() << "[" << ec.SupportData()
                      << "]\n"; // PRQA S 3803 #Function invocation involves an overloaded operator
        }
    }

    Mock_ManifestFrontEnd mockMfe;
};

/// @page UcmTriggerReceiver_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: PollUcmMsgQueue fails due to Thread::create failed**
///
/// @endverbatim
/// @}
TEST_F(UcmTriggerReceiver_UT, PollUcmMsgQueueFails)
{
    em::UcmTriggerReceiver ucmTriggerReceiver(mockMfe);
    ucmTriggerReceiver.listenerThread.threadRunning = true;
    ASSERT_EQ(ucmTriggerReceiver.PollUcmMsgQueue(), StdReturnType::FATAL_ERROR);
    ucmTriggerReceiver.listenerThread.threadRunning = false;
    ASSERT_EQ(ucmTriggerReceiver.cancel(), StdReturnType::GENERAL_ERROR);
    ASSERT_EQ(ucmTriggerReceiver.Join(), StdReturnType::GENERAL_ERROR);
}

/// @page UcmTriggerReceiver_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: UcmTriggerReceiver::cancel failed**
///
/// @endverbatim
/// @}
TEST_F(UcmTriggerReceiver_UT, cancelFailed)
{
    em::UcmTriggerReceiver ucmTriggerReceiver(mockMfe);

    ASSERT_EQ(ucmTriggerReceiver.cancel(), StdReturnType::GENERAL_ERROR);
}

/// @page UcmTriggerReceiver_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: UcmTriggerReceiver::Join failed**
///
/// @endverbatim
/// @}
TEST_F(UcmTriggerReceiver_UT, JoinFailed)
{
    em::UcmTriggerReceiver ucmTriggerReceiver(mockMfe);

    ASSERT_EQ(ucmTriggerReceiver.Join(), StdReturnType::GENERAL_ERROR);

    ucmTriggerReceiver.isInitialized = true;
    ASSERT_EQ(ucmTriggerReceiver.Join(), StdReturnType::GENERAL_ERROR);
}

/// @page UcmTriggerReceiver_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Don't listen on routine**
///
/// @endverbatim
/// @}
TEST_F(UcmTriggerReceiver_UT, routineDoNotListen)
{
    em::UcmTriggerReceiver ucmTriggerReceiver(mockMfe);

    ucmTriggerReceiver.shouldStop.store(true);
    ucmTriggerReceiver.routine();
}

/// @page UcmTriggerReceiver_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: exm_reparse returns true**
///
/// @endverbatim
/// @}
TEST_F(UcmTriggerReceiver_UT, exm_reparseTrue)
{
    em::UcmTriggerReceiver ucmTriggerReceiver(mockMfe);

    bosch::vrte::ucm::ipc::Message::Action act{};
    const ara::core::StringView msg("Test");
    bosch::vrte::ucm::ipc::Message::UpdateContext updateCtx = bosch::vrte::ucm::ipc::Message::UpdateContext::kActivate;
    ASSERT_EQ(ucmTriggerReceiver.exm_reparse(act, updateCtx, msg), true);
}

/// @page UcmTriggerReceiver_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Check for empty msg parameter of the exm_reparse method**
///
/// @endverbatim
/// @}
TEST_F(UcmTriggerReceiver_UT, exm_reparse_emptyMsg)
{
    em::UcmTriggerReceiver ucmTriggerReceiver(mockMfe);

    bosch::vrte::ucm::ipc::Message::Action act{};
    const ara::core::StringView msg("");
    bosch::vrte::ucm::ipc::Message::UpdateContext updateCtx = bosch::vrte::ucm::ipc::Message::UpdateContext::kActivate;
    ASSERT_EQ(ucmTriggerReceiver.exm_reparse(act, updateCtx, msg), true);
}

/// @page UcmTriggerReceiver_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: exm_reparse returns false**
///
/// @endverbatim
/// @}
TEST_F(UcmTriggerReceiver_UT, exm_reparseFalse)
{
    // It is simpler to use Mock_FlatBufferParser than to directly set the behavior of Mock_ManifestFrontEnd, so it is implemented as
    // follows.
    std::unique_ptr<Mock_FlatBufferParser> pMockFlatBufferParser = std::make_unique<Mock_FlatBufferParser>();
    EXPECT_CALL(*pMockFlatBufferParser, getModeGroupARPaths(::testing::_)).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    mockMfe.flatCfgUtils.m_pFlatBufferParser = std::move(pMockFlatBufferParser);
    em::UcmTriggerReceiver ucmTriggerReceiver(mockMfe);

    bosch::vrte::ucm::ipc::Message::Action act{};
    const ara::core::StringView msg("Test");
    bosch::vrte::ucm::ipc::Message::UpdateContext updateCtx = bosch::vrte::ucm::ipc::Message::UpdateContext::kActivate;
    ASSERT_EQ(ucmTriggerReceiver.exm_reparse(act, updateCtx, msg), false);
}

/// @page UcmTriggerReceiver_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call UcmTriggerReceiver::exm_reparse method with failed rollback**
///
/// @endverbatim
/// @}
TEST_F(UcmTriggerReceiver_UT, exm_reparseRollbackFailed)
{
    // It is simpler to use Mock_FlatBufferParser than to directly set the behavior of Mock_ManifestFrontEnd, so it is implemented as
    // follows.
    std::unique_ptr<Mock_FlatBufferParser> pMockFlatBufferParser = std::make_unique<Mock_FlatBufferParser>();
    EXPECT_CALL(*pMockFlatBufferParser, getModeGroupARPaths(::testing::_)).WillOnce(::testing::Return(StdReturnType::GENERAL_ERROR));

    mockMfe.flatCfgUtils.m_pFlatBufferParser = std::move(pMockFlatBufferParser);
    em::UcmTriggerReceiver ucmTriggerReceiver(mockMfe);

    bosch::vrte::ucm::ipc::Message::Action act{bosch::vrte::ucm::ipc::Message::Action::kUpdate};
    const ara::core::StringView msg("Test");
    bosch::vrte::ucm::ipc::Message::UpdateContext updateCtx = bosch::vrte::ucm::ipc::Message::UpdateContext::kRollback;
    ASSERT_EQ(ucmTriggerReceiver.exm_reparse(act, updateCtx, msg), false);
}

/// @page UcmTriggerReceiver_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: IPC_Server::listen returns IPC_ErrorCode::kOk in routine**
///
/// @endverbatim
/// @}
TEST_F(UcmTriggerReceiver_UT, listenOkInRoutine)
{
    std::unique_ptr<Mock_FlatBufferParser> pMockFlatBufferParser = std::make_unique<Mock_FlatBufferParser>();
    EXPECT_CALL(*pMockFlatBufferParser, getModeGroupARPaths(::testing::_))
            .Times(2)
            .WillOnce(::testing::DoDefault())
            .WillOnce(::testing::Invoke([&]() {
                usleep(100000U);
                return StdReturnType::OK;
            }));
    mockMfe.flatCfgUtils.m_pFlatBufferParser = std::move(pMockFlatBufferParser);

    em::UcmTriggerReceiver ucmTriggerReceiver(mockMfe);

    ASSERT_EQ(ucmTriggerReceiver.PollUcmMsgQueue(), StdReturnType::OK);

    // UCM Client
    bosch::vrte::ucm::ipc::lib::fun::string swc("ucm-swc");

    bosch::vrte::ucm::ipc::IPC_Client ucm_client("UCMS_IPC_EXM_SOCKET");

    bosch::vrte::ucm::ipc::Message::Action act = bosch::vrte::ucm::ipc::Message::Action::kInstall;
    bosch::vrte::ucm::ipc::Message::UpdateContext updateCtx = bosch::vrte::ucm::ipc::Message::UpdateContext::kActivate;
    bosch::vrte::ucm::ipc::Message::Result res = bosch::vrte::ucm::ipc::Message::Result::kFailure;

    ucm_client.request(act, updateCtx, swc);

    ucm_client.response(act, updateCtx, res, swc);
    ASSERT_EQ(res, bosch::vrte::ucm::ipc::Message::Result::kSuccess);

    ucm_client.request(act, updateCtx, swc);

    ASSERT_EQ(ucmTriggerReceiver.cancel(), StdReturnType::OK);
    ASSERT_EQ(ucmTriggerReceiver.Join(), StdReturnType::OK);
}

/// @page UcmTriggerReceiver_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: IPC_Server::listen returns IPC_ErrorCode::kQueueEmpty in routine**
///
/// @endverbatim
/// @}

TEST_F(UcmTriggerReceiver_UT, listenQueueEmptyInRoutine)
{
    em::UcmTriggerReceiver ucmTriggerReceiver(mockMfe);

    ASSERT_EQ(ucmTriggerReceiver.PollUcmMsgQueue(), StdReturnType::OK);

    bosch::vrte::ucm::ipc::IPC_Client ucm_client("UCMS_IPC_EXM_SOCKET");

    bosch::vrte::ucm::ipc::Message::Action act = bosch::vrte::ucm::ipc::Message::Action::kInstall;
    bosch::vrte::ucm::ipc::Message::UpdateContext updateCtx = bosch::vrte::ucm::ipc::Message::UpdateContext::kActivate;
    bosch::vrte::ucm::ipc::Message::Result res = bosch::vrte::ucm::ipc::Message::Result::kFailure;

    bosch::vrte::ucm::ipc::lib::fun::string swc("ucm-swc");
    ucm_client.request(act, updateCtx, swc);

    ucm_client.response(act, updateCtx, res, swc);
    ASSERT_EQ(res, bosch::vrte::ucm::ipc::Message::Result::kSuccess);

    // wait for the UCM queue is empty.
    usleep(100000U);

    ASSERT_EQ(ucmTriggerReceiver.cancel(), StdReturnType::OK);
    ASSERT_EQ(ucmTriggerReceiver.Join(), StdReturnType::OK);
}


/// @page UcmTriggerReceiver_TestCases
/// @{
/// @verbatim embed:rst:leading-slashes
/// **Test case: Call UcmTriggerReceiver::routine method with m_isUCMRollbackFail set to true**
///
/// @endverbatim
/// @}
TEST_F(UcmTriggerReceiver_UT, RoutineRollbackFailed)
{
    em::UcmTriggerReceiver ucmTriggerReceiver(mockMfe);

    ASSERT_EQ(ucmTriggerReceiver.PollUcmMsgQueue(), StdReturnType::OK);

    bosch::vrte::ucm::ipc::IPC_Client ucm_client("UCMS_IPC_EXM_SOCKET");

    bosch::vrte::ucm::ipc::Message::Action act = bosch::vrte::ucm::ipc::Message::Action::kInstall;
    bosch::vrte::ucm::ipc::Message::UpdateContext updateCtx = bosch::vrte::ucm::ipc::Message::UpdateContext::kActivate;
    bosch::vrte::ucm::ipc::Message::Result res = bosch::vrte::ucm::ipc::Message::Result::kFailure;

    bosch::vrte::ucm::ipc::lib::fun::string swc("ucm-swc");
    pipc_sa::shmem::MappedPtr<exm::psc::UnrecoverableState> unrecoverableStateHolder{pipc_sa::utils::StringView(exm::utils::UNRECOVERABLE_STATE_NAME)};
    unrecoverableStateHolder.create(0240U); // 0240 = write, read permission
    ucmTriggerReceiver.m_isUCMRollbackFail = true;
    ucm_client.request(act, updateCtx, swc);

    ucm_client.response(act, updateCtx, res, swc);
    ASSERT_EQ(res, bosch::vrte::ucm::ipc::Message::Result::kSuccess);

    // wait for the UCM queue to be empty.
    usleep(100000U);

    ASSERT_EQ(ucmTriggerReceiver.cancel(), StdReturnType::OK);
    ASSERT_EQ(ucmTriggerReceiver.Join(), StdReturnType::OK);
}

} // namespace testing
} // namespace exm
