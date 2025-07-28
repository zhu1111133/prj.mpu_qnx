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
/// @file      IProcessStateNotifier_CT.cpp
/// @brief     Component test for the IProcessStateNotifier.hpp header
/// @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
/// @author    Riho Miyake
//=====================================================================================

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#define protected public
#define private public
#include <apl/ApplicationInstance.hpp>

#include "UnrecoverableStateAccessor.hpp"
#include "apl/ApplicationLauncher.hpp"

#include "mocks/Mock_IAppInstPropertiesAccessor.hpp"
#include "mocks/Mock_IAppInstanceLauncher.hpp"
#include "mocks/Mock_IAppInstanceLauncherNotificator.hpp"
#include "mocks/Mock_IApplicationError.hpp"
#include "mocks/Mock_ICriticalError.hpp"
#include "mocks/Mock_IExecutor.hpp"
#include "mocks/Mock_IOperation.hpp"
#include "mocks/Mock_ITimeout.hpp"
#include "mocks/Mock_ITimeoutNotificator.hpp"
#include "mocks/Mock_ITimeoutServer.hpp"
#include "mocks/Mock_ProcessStateNotifier.hpp"

using testing::_;
using ::testing::Return;

namespace exm
{
namespace testing
{

class PSN_CT : public ::testing::Test
{
public:
    PSN_CT() : executor(), criticalError(), appError(), appInstancePropertiesAccessor(), timeoutServer(), timeout_notif(), notificator()
    {
        unrecoverableStateHolder.create(0240U); // 0240 = write, read permission
    }

    void SetUp() override {}

    void TearDown() override {}

    /*! \brief EXE Interface Mock */
    ::testing::NiceMock<Mock_IExecutor> executor;

    /*! \brief REP Interface Mock */
    ::testing::NiceMock<Mock_ICriticalError> criticalError;

    /*! \brief REP Interface Mock */
    ::testing::NiceMock<Mock_IApplicationError> appError;

    /*! \brief MFE Interface Mock */
    ::testing::NiceMock<Mock_IAppInstPropertiesAccessor> appInstancePropertiesAccessor;

    /*! \brief ITimeoutServer Interface Mock */
    ::testing::NiceMock<Mock_ITimeoutServer> timeoutServer;

    /*! \brief ITimeoutServer Interface Mock */
    ::testing::NiceMock<Mock_ITimeoutNotificator> timeout_notif;

    /*! \brief Notificator Interface Mock */
    Mock_IAppInstanceLauncherNotificator* notificator;

    const AppInstId appid = AppInstId::FIRST_VALID_ID;

    /*! \brief SesReporter object */
    ses::SesReporter sesReporter;

    pipc_sa::shmem::MappedPtr<exm::psc::UnrecoverableState> unrecoverableStateHolder{
            pipc_sa::utils::StringView(exm::utils::UNRECOVERABLE_STATE_NAME)};
};

TEST_F(PSN_CT, InitAndQueuePosixProcessSuccess)
{
    // ________________________method to be tested________________________
    // ApplicationLauncher::ApplicationLauncher -> ProcessStateNotifier::Init
    exm::apl::ApplicationLauncher apl(
            appInstancePropertiesAccessor, executor, criticalError, appError, timeoutServer, sesReporter); // Unit under test
    Mock_IAppInstanceLauncherNotificator notificator;

    exm::apl::ApplicationInstance* app = nullptr;
    auto rv = apl.accessor.appContainer.GetOrCreate(appid, &app);
    EXPECT_EQ(rv, StdReturnType::OK);
    app->state.store(exm::apl::ApplicationInstance::State::INITIALIZING);
    app->SetProcessNotifier(&apl.proc_notifier);
    exm::apl::Operation* op = nullptr;
    rv = apl.accessor.opContainer.GetOrCreate(appid, &op);
    EXPECT_NE(op, nullptr);
    EXPECT_EQ(rv, StdReturnType::OK);
    op->Initiate(exm::apl::IOperation::Type::STARTING, &notificator);
    EXPECT_CALL(notificator, AppInstStatusChanged(_, _, _)).Times(1).WillOnce(Return(StdReturnType::OK));
    EXPECT_CALL(apl.proc_notifier.m_EXM_PHM_socket, trySend_(::testing::_)).WillOnce(::testing::Return(pipc_sa::ReturnCode::kOk));
    EXPECT_CALL(apl.proc_notifier.m_EXM_PHM_socket, close()).WillOnce(Return(pipc_sa::ReturnCode::kOk));
    // ________________________method to be tested________________________
    // ApplicationLauncher::ReportState -> ApplicationInstance::ChangeState
    // -> ApplicationInstance::ChangeStateToRunning -> ApplicationInstance::notifyProcessUpdate -> ProcessStateNotifier::QueuePosixProcess
    apl.ReportState(appid, exm::apl::ApplicationInstance::State::RUNNING, exm::apl::IProcess::AppTermState::TERM_SUCCESS, nullptr);
}

} // namespace testing
} // namespace exm