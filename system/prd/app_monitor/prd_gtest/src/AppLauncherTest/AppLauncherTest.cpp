#include "gmock_extra_action.hpp"
#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "prd_gtest_context.hpp"

#include "node_parser/PrdCfgUtils.hpp"
#define private public
#include "apl/ApplicationLauncher.hpp"
#undef private
#include "prd_node.hpp"
#include "apl/IProcess.hpp"
#include "utils/PrdFdbus.h"
#include "mocks/Mock_IExecutor.hpp"
#include "mocks/Mock_ITimeoutNotificator.hpp"
#include "mocks/Mock_ITimeoutServer.hpp"
#include "mocks/MockAppInstanceLauncherNotificator.hpp"
#include "mocks/MockApplicationInstance.hpp"

namespace prd
{
namespace testing
{
class AppLauncherTest : public ::testing::Test
{
public:

    AppLauncherTest()
        : em_worker_("PRD_AppLauncher")
        , executor_()
        , timeout_server_()
        , apl_(em_worker_, executor_, timeout_server_)
    {
    }
    ~AppLauncherTest() noexcept override
    {
    }
    static void SetUpTestCase()
    {
    }

    static void TearDownTestCase()
    {
    }

    virtual void SetUp() override
    {
        node_parser::Nodes root_nodes;
        node_parser::Node node;
        root_nodes.push_back(node);
        apl_.init(root_nodes, notificator_);
        em_worker_.start();
    }

    virtual void TearDown() override
    {
        em_worker_.exit(1);
        em_worker_.join();
    }
    MockAppInstanceLauncherNotificator notificator_;
    CBaseWorker em_worker_;
    Mock_IExecutor executor_;
    NiceMock<Mock_ITimeoutServer> timeout_server_;

    apl::ApplicationLauncher apl_;

private:
};

TEST_F(AppLauncherTest, StartAppInvaidId)
{
    apl_.start_app(AppInstId::INVALID);
    apl_.start_app(app_inst_id::FromId(1000));
}

TEST_F(AppLauncherTest, StartApp)
{
    apl_.start_app(AppInstId::FIRST_VALID_ID);
}

TEST_F(AppLauncherTest, StopAppInvaidId)
{
    apl_.stop_app(AppInstId::INVALID);
    apl_.stop_app(app_inst_id::FromId(1000));
}

TEST_F(AppLauncherTest, StopApp)
{
    apl_.stop_app(AppInstId::FIRST_VALID_ID);
}

TEST_F(AppLauncherTest, truly_terminate_with_errorInvaidId)
{
    apl_.truly_terminate_with_error(AppInstId::INVALID);
    apl_.truly_terminate_with_error(app_inst_id::FromId(1000));
}

TEST_F(AppLauncherTest, truly_terminate_with_error)
{
    apl_.truly_terminate_with_error(AppInstId::FIRST_VALID_ID);
}

TEST_F(AppLauncherTest, runningInvaidId)
{
    apl_.running(AppInstId::INVALID);
    apl_.running(app_inst_id::FromId(1000));
}

TEST_F(AppLauncherTest, running)
{
    apl_.running(AppInstId::FIRST_VALID_ID);
}

TEST_F(AppLauncherTest, terminatingInvaidId)
{
    apl_.terminating(AppInstId::INVALID);
    apl_.terminating(app_inst_id::FromId(1000));
}

TEST_F(AppLauncherTest, terminating)
{
    apl_.terminating(AppInstId::FIRST_VALID_ID);
}

TEST_F(AppLauncherTest, terminatedInvaidId)
{
    apl::IProcess::AppTermState term_state = apl::IProcess::AppTermState::TERM_SUCCESS;
    apl_.terminated(AppInstId::INVALID, term_state);
    apl_.terminated(app_inst_id::FromId(1000), term_state);
}

TEST_F(AppLauncherTest, terminated)
{
    apl::IProcess::AppTermState term_state = apl::IProcess::AppTermState::TERM_SUCCESS;
    apl_.terminated(AppInstId::FIRST_VALID_ID, term_state);
}

TEST_F(AppLauncherTest, set_pid_2_execinfo)
{
    apl_.set_pid_2_execinfo(AppInstId::FIRST_VALID_ID, 1212);
}

TEST_F(AppLauncherTest, report_self_running)
{
    apl_.report_self_running(AppInstId::FIRST_VALID_ID, 1212);
}

TEST_F(AppLauncherTest, timeout_notificationNullptr)
{
    apl_.timeout_notification(nullptr);
}

TEST_F(AppLauncherTest, timeout_notificationInvalidId)
{
    Mock_ITimeoutNotificator notificator;
    node_parser::Node node;

    apl::ApplicationInstance app_inst(app_inst_id::FromId(1000), apl_, notificator, node);
    apl_.timeout_notification(&app_inst);

    apl::ApplicationInstance app_inst2(AppInstId::INVALID, apl_, notificator, node);
    apl_.timeout_notification(&app_inst2);
}

TEST_F(AppLauncherTest, timeout_notification)
{
    Mock_ITimeoutNotificator notificator;
    node_parser::Node node;

    apl::ApplicationInstance app_inst(AppInstId::FIRST_VALID_ID, apl_, notificator, node);
    apl_.timeout_notification(&app_inst);
}

TEST_F(AppLauncherTest, StateAppWithInitateStartFailed)
{
    MockApplicationInstance *app_inst = new MockApplicationInstance();

    EXPECT_CALL(*app_inst, initiate_start)
        .WillOnce(Return(false));
    EXPECT_CALL(*app_inst, initiate_stop)
        .WillOnce(Return(false));


    // ugly code to satisfy the initiate_start case
    auto* reserved = apl_.instances_[0];
    apl_.instances_[0] = reinterpret_cast<apl::ApplicationInstance*>(app_inst);

    apl_.start_app(AppInstId::FIRST_VALID_ID);
    apl_.stop_app(AppInstId::FIRST_VALID_ID);

    // sync point
    em_worker_.flush();
    apl_.instances_[0] = reserved;
    delete app_inst;
}

TEST_F(AppLauncherTest, StateAppWithInitateStartSucc)
{
    MockApplicationInstance *app_inst = new MockApplicationInstance();

    EXPECT_CALL(*app_inst, initiate_start)
        .WillOnce(Return(true));
    EXPECT_CALL(*app_inst, initiate_stop)
        .WillOnce(Return(true));    


    // ugly code to satisfy the initiate_start case
    auto* reserved = apl_.instances_[0];
    apl_.instances_[0] = reinterpret_cast<apl::ApplicationInstance*>(app_inst);

    apl_.start_app(AppInstId::FIRST_VALID_ID);
    apl_.stop_app(AppInstId::FIRST_VALID_ID);

    // sync point
    em_worker_.flush();
    apl_.instances_[0] = reserved;
    delete app_inst;
}

TEST_F(AppLauncherTest, remove_dependencies_on_oneshot_apps)
{
    apl_.remove_dependencies_on_oneshot_apps();
}




} // testing
} // prd
