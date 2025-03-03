#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "prd_gtest_context.hpp"

#include "lr/Launcher.hpp"

#define private public
#include "sm/SysMonitor.hpp"
#include "sm/PidTracer.hpp"
#include "sm/Component.hpp"
#undef private
#include "utils/PrdFdbus.h"
#include "mocks/Mock_ITimeoutServer.hpp"
#include "ShutdownHandler.hpp"
#include "apl/ApplicationLauncher.hpp"
#include "utils/Expectations.hpp"
#include "lcm_client/LcmClient.hpp"
#include "mocks/Mock_ILcmSocReset.hpp"
#include "mocks/Mock_ISelfTerminatedHandler.hpp"
#include "mocks/Mock_IExecutor.hpp"
#include "mocks/Mock_IProcessFd.hpp"
#include "node_parser/PrdCfgUtils.hpp"
#include "ParserFactory.hpp"
#include "NodeDepAdjuster.hpp"
#include "NodeChecker.hpp"
#include "factory/PowerModeReceiver.hpp"
#include "lcm_client/LcmClientCb.hpp"


extern prd::node_parser::PrdCfgUtils g_prd_cfg_utils;

namespace prd
{
namespace testing
{

static constexpr uint32_t POLLING_TIME = 60000U;
class SysMonitorTest : public ::testing::Test
{
public:
    SysMonitorTest()
        : em_worker_("PRD_AppLauncher")
        , toutserver{}
        , app_launcher_(em_worker_, executor_, toutserver)
        , shutdown_handler_{}
        , launcher_("PRD_Launcher", app_launcher_, g_prd_cfg_utils, shutdown_handler_)
        , slm_(g_prd_cfg_utils, self_terminated_handler_, app_launcher_, process_fd_, launcher_, shutdown_handler_)
        , pm_client_{lcm::PowerModeReceiver::Create()}
        , lcm_client_(*pm_client_, new lcm::LcmClientCb(slm_))
    {
        slm_.set_iresetsoc(&lcm_client_);

        launcher_.set_app_running_state_receiver(&slm_);
    }
    ~SysMonitorTest() noexcept override
    {
    }     
    virtual void SetUp() override
    {
        prd::TestHelper helper;
        helper.load_configuration(prdCfgUtils);
    }

    virtual void TearDown() override
    {
        slm_.cancel();
        slm_.join();
    }

    void post_task(std::function<void()> &&task)
    {
        em_worker_.sendAsync(new GenericJob(std::move(task)));
    }    
    node_parser::PrdCfgUtils prdCfgUtils;
    CBaseWorker em_worker_;
    Mock_ITimeoutServer toutserver;
    NiceMock<Mock_IProcessFd> process_fd_;
    Mock_IExecutor executor_;
    Mock_ISelfTerminatedHandler self_terminated_handler_;
    apl::ApplicationLauncher app_launcher_;
    sh::ShutdownHandler shutdown_handler_;

    lr::Launcher launcher_;

    sm::SysMonitor slm_;
    std::unique_ptr<lcm::PowerModeReceiver> pm_client_;
    lcm::LcmClient lcm_client_;
};

TEST_F(SysMonitorTest, Init_first)
{
    slm_.init();
    slm_.set_notifier(app_launcher_);

    slm_.start();
}

TEST_F(SysMonitorTest, Init_not_first)
{
    slm_.init();
    slm_.set_notifier(app_launcher_);

    slm_.hand_over_exm_nodes();

    slm_.start();
}

TEST_F(SysMonitorTest, set_iresetsoc)
{
    Mock_ILcmSocReset iLcmSocReset;
    slm_.tracer_.set_iresetsoc(&iLcmSocReset);
    slm_.start();
    auto action = [this] ()
    {
        std::string name = "do_socreset";
        slm_.tracer_.do_socreset(name);
    };
    post_task(action);
}

TEST_F(SysMonitorTest, monitor_potential_processes)
{
    slm_.monitor_potential_processes();
    slm_.monitor_potential_processes();
}

TEST_F(SysMonitorTest, add_crash_flag_for_self_nodes)
{
    slm_.start();
    slm_.add_crash_flag_for_self_nodes();
}

TEST_F(SysMonitorTest, Shutdown)
{
    slm_.start();

    slm_.shutdown_prepare();
    slm_.shutdown();
    slm_.quit_ = true;
    slm_.join();
    slm_.quit_ = false;
}

TEST_F(SysMonitorTest, Suspending)
{
    slm_.start();
    slm_.suspending();
}

TEST_F(SysMonitorTest, Resuming)
{
    slm_.start();
    slm_.resuming();
}

TEST_F(SysMonitorTest, set_terminated)
{
    slm_.start();
    slm_.set_terminated(AppInstId::INVALID);
    slm_.set_terminated(AppInstId::FIRST_VALID_ID);
}

TEST_F(SysMonitorTest, set_running)
{
    slm_.start();
    slm_.set_running(AppInstId::INVALID);
    slm_.set_running(AppInstId::FIRST_VALID_ID);
}

//###############################PidTracerTest#########################//
TEST_F(SysMonitorTest, Init)
{
    slm_.init();
    slm_.start();
    slm_.tracer_.add_crash_flag_for_self_nodes();
}

TEST_F(SysMonitorTest, print_self_nodes)
{
    slm_.start();
    std::string name = "SelfComponent_name";
    sm::SelfComponent selfComponent(name,AppInstId::FIRST_VALID_ID,sm::Component::State::GETTING_PID,ResetLevel::NO_RST,MonitorTimeout::MONITOR_PROCESS_DONE,MonitorTimeoutAction::NO_ACTION);
    sm::SelfComponent selfComponent2(name,app_inst_id::FromId(2u),sm::Component::State::GETTING_PID,ResetLevel::NO_RST,MonitorTimeout::MONITOR_PROCESS_DONE,MonitorTimeoutAction::FOLLOW_RESET_LEVEL);
    slm_.tracer_.self_container_.push_back(&selfComponent);
    slm_.tracer_.self_container_.push_back(&selfComponent2);
    slm_.tracer_.print_self_nodes();
}

TEST_F(SysMonitorTest, print_exm_nodes)
{
    slm_.start();
    std::string name = "ExmComponent_name";
    sm::ExmComponent exmComponent(name,AppInstId::FIRST_VALID_ID,sm::Component::State::RUNNING,ResetLevel::NO_RST,MonitorTimeout::MONITOR_PROCESS_DONE,MonitorTimeoutAction::NO_ACTION);
    slm_.tracer_.exm_container_.push_back(&exmComponent);
    slm_.tracer_.print_exm_nodes();

    auto action = [this] ()
    {
        AppInstIds app_ids;
        slm_.tracer_.do_get_killing_nodes(app_ids);
    };
    post_task(action);
}

TEST_F(SysMonitorTest, do_start_monitoring)
{
    slm_.init();
    slm_.tracer_.crashed_processes_.push_back(AppInstId::FIRST_VALID_ID);
    slm_.tracer_.power_mode_ = sm::PidTracer::StatePowerMode::RESUMED;

    auto action = [this] ()
    {
        slm_.tracer_.do_start_monitoring();
    };
    post_task(action);    
}

TEST_F(SysMonitorTest, is_in_any_container)
{
    slm_.start();
    slm_.tracer_.is_in_any_container(AppInstId::FIRST_VALID_ID);
}

TEST_F(SysMonitorTest, do_shutdown_resume_monitoring)
{
    slm_.start();
    slm_.tracer_.power_mode_ = sm::PidTracer::StatePowerMode::SHUTING_DOWN;

    auto action = [this] ()
    {
        slm_.tracer_.do_shutdown();
        slm_.tracer_.resume_monitoring();
    };
    post_task(action);      
}

TEST_F(SysMonitorTest, set_state)
{
    slm_.init();
    slm_.start();
    std::string name = "ExmComponent_name";
    sm::ExmComponent exmComponent(name,AppInstId::FIRST_VALID_ID,sm::Component::State::RUNNING,ResetLevel::NO_RST,MonitorTimeout::MONITOR_PROCESS_DONE,MonitorTimeoutAction::NO_ACTION);
    slm_.tracer_.exm_container_.push_back(&exmComponent);

    auto action = [this] ()
    {
        slm_.tracer_.set_state(AppInstId::FIRST_VALID_ID,sm::Component::State::RUNNING);
        slm_.tracer_.set_state(AppInstId::FIRST_VALID_ID,sm::Component::State::GETTING_PID);
    };
    post_task(action);       
}

TEST_F(SysMonitorTest, do_prehandle_crashed_process)
{
    slm_.start();

    auto action = [this] ()
    {
        slm_.tracer_.power_mode_ = sm::PidTracer::StatePowerMode::SUSPENDED;
        slm_.tracer_.do_prehandle_crashed_process(AppInstId::FIRST_VALID_ID);

        slm_.tracer_.crashed_processes_.push_back(AppInstId::FIRST_VALID_ID);
        slm_.tracer_.do_prehandle_crashed_process(AppInstId::FIRST_VALID_ID);
    };
    post_task(action);    
}

}
}
