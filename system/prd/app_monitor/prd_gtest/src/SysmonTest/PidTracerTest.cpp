#include <thread>
#include <chrono>

#include "gtest/gtest.h"
#include "TestMacros.hpp"
#include "prd_gtest_context.hpp"
#include "lr/Launcher.hpp"

#define private public
#define protected public
#include "sm/PidTracer.hpp"
#undef protected
#undef private
#include "utils/PrdFdbus.h"
#include "apl/ApplicationLauncher.hpp"
#include "mocks/Mock_ILauncher.hpp"
#include "mocks/Mock_ISelfTerminatedHandler.hpp"
#include "mocks/MockSelfAppStateManager.hpp"
#include "mocks/Mock_IProcessFd.hpp"
#include "mocks/MockLcmSocReset.hpp"

#include "node_parser/PrdCfgUtils.hpp"
#include "ParserFactory.hpp"
#include "NodeDepAdjuster.hpp"
#include "NodeChecker.hpp"

#include "function_replacement/Time.hpp"


using ::testing::Return;
using ::testing::NiceMock;

extern prd::node_parser::PrdCfgUtils g_prd_cfg_utils;

namespace prd
{
namespace testing
{

class PidTracerTest : public ::testing::Test
{
public:
    PidTracerTest()
    : launcher_{}
    , handler_{}
    , self_app_state_mgr_{}
    , iprocfd_{}
    , tracer_{g_prd_cfg_utils, launcher_, handler_, worker_, self_app_state_mgr_, iprocfd_}
    {
        worker_.start();
    }

    ~PidTracerTest() noexcept override
    {
        worker_.exit(1);
        worker_.join();
    }

    virtual void SetUp() override
    {
    }

    virtual void TearDown() override
    {

    }
    void load_configuration()
    {
        // prd::TestHelper helper;
        // helper.load_configuration(dummy_cfg_utils_);
        tracer_.init();
    }

protected:
    CBaseWorker worker_;

    NiceMock<Mock_ILauncher> launcher_;
    NiceMock<Mock_ISelfTerminatedHandler> handler_;
    NiceMock<MockSelfAppStateManager> self_app_state_mgr_;
    NiceMock<Mock_IProcessFd> iprocfd_;
    sm::PidTracer tracer_;
};

TEST_F(PidTracerTest, NotMonitoredIfOneShotApp)
{
    // oneshot app
    {
        auto monitored = sm::PidTracer::is_ready_to_be_monitored(ResetLevel::SERVICE_ONLY, true);
        EXPECT_FALSE(monitored);
    }

    // NO_RST app
    {
        auto monitored = sm::PidTracer::is_ready_to_be_monitored(ResetLevel::NO_RST, true);
        EXPECT_FALSE(monitored);
    }
}

TEST_F(PidTracerTest, MonitoredApp)
{
    {
        auto monitored = sm::PidTracer::is_ready_to_be_monitored(ResetLevel::SERVICE_ONLY, false);
        EXPECT_TRUE(monitored);
    }

    {
        auto monitored = sm::PidTracer::is_ready_to_be_monitored(ResetLevel::SERVICE_ONLY, false);
        EXPECT_TRUE(monitored);
    }
}

TEST_F(PidTracerTest, CrashedListEmptyCheck)
{
    EXPECT_TRUE(tracer_.crashed_processes_.empty());
}

TEST_F(PidTracerTest, CheckPidValid)
{
    std::string name = "SelfComponent_name";
    sm::SelfComponent selfComponent(name,AppInstId::FIRST_VALID_ID,sm::Component::State::NO_OPERATION ,ResetLevel::SOC,MonitorTimeout::MONITOR_PROCESS_DONE,MonitorTimeoutAction::NO_ACTION);
    tracer_.do_check_pid_valid(selfComponent);

    sm::SelfComponent selfComponent2(name,AppInstId::FIRST_VALID_ID,sm::Component::State::TERMINATED,ResetLevel::SOC,MonitorTimeout::MONITOR_PROCESS_DONE,MonitorTimeoutAction::NO_ACTION);
    tracer_.do_check_pid_valid(selfComponent2);

    sm::SelfComponent selfComponent3(name,AppInstId::FIRST_VALID_ID,sm::Component::State::RUNNING,ResetLevel::SOC,MonitorTimeout::MONITOR_PROCESS_DONE,MonitorTimeoutAction::NO_ACTION);
    tracer_.do_check_pid_valid(selfComponent3);

    sm::SelfComponent selfComponent4(name,AppInstId::FIRST_VALID_ID,sm::Component::State::RUNNING,ResetLevel::SOC,MonitorTimeout::MONITOR_PROCESS_DONE,MonitorTimeoutAction::NO_ACTION);
    selfComponent4.set_pid(1);
    tracer_.do_check_pid_valid(selfComponent4);
}

TEST_F(PidTracerTest, CheckAppStatusChanged)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;
    AppInstStatus status_CANCELLED = AppInstStatus::CANCELLED;
    AppInstStatus status_ERROR = AppInstStatus::ERROR;
    AppInstStatus status_RUNNING = AppInstStatus::RUNNING;
    AppInstStatus status_TERMINATED = AppInstStatus::TERMINATED;
    sm::CrashedNotificator crashedNotificator(tracer_);
    crashedNotificator.app_status_changed(app_id,status_CANCELLED);
    crashedNotificator.app_status_changed(app_id,status_ERROR);
    crashedNotificator.app_status_changed(app_id,status_RUNNING);
    crashedNotificator.app_status_changed(app_id,status_TERMINATED);
}

TEST_F(PidTracerTest, AddCrashFlagForNode)
{
    tracer_.add_crash_flag_for_node(AppInstId::INVALID);
    tracer_.add_crash_flag_for_node(AppInstId::FIRST_VALID_ID);
}

TEST_F(PidTracerTest, CheckHandleExmAppCrash)
{
    tracer_.do_handle_exm_app_crash(AppInstId::INVALID);

    load_configuration();

    std::string name = "ExmComponent_name";
    sm::ExmComponent exmComponent90(name,AppInstId::FIRST_VALID_ID,sm::Component::State::TERMINATED,ResetLevel::NO_RST,MonitorTimeout::MONITOR_PROCESS_DONE,MonitorTimeoutAction::NO_ACTION);
    sm::ExmComponent exmComponent91(name,app_inst_id::FromId(2u),sm::Component::State::RUNNING,ResetLevel::NO_RST,MonitorTimeout::MONITOR_PROCESS_DONE,MonitorTimeoutAction::NO_ACTION);
    exmComponent91.crashed_flag_=true;
    tracer_.exm_container_.push_back(&exmComponent90);
    tracer_.exm_container_.push_back(&exmComponent91);
    tracer_.do_handle_exm_app_crash(AppInstId::FIRST_VALID_ID);
    tracer_.do_handle_exm_app_crash(app_inst_id::FromId(2u));
}

TEST_F(PidTracerTest, StartMonitoring)
{
    load_configuration();

    tracer_.start_monitoring();
    tracer_.stop_monitoring();
}

TEST_F(PidTracerTest, CheckIsInAnyContainer)
{
    load_configuration();
    
    for (auto& component : tracer_.exm_container_) {
        tracer_.is_in_any_container(component->app_id());
    }
    for (auto& component : tracer_.self_container_) {
        tracer_.is_in_any_container(component->app_id());
    }
}

TEST_F(PidTracerTest, SetState)
{
    load_configuration();
    

    
    
    for (auto& component : tracer_.exm_container_) {
        tracer_.set_state(component->app_id(), sm::Component::State::RUNNING);
    }
    for (auto& component : tracer_.exm_container_) {
        tracer_.set_state(component->app_id(), sm::Component::State::RUNNING);
    }
}

TEST_F(PidTracerTest, HandOverExmNodesNotInGettingPidState)
{
    load_configuration();
    

    
    ASSERT_NE(tracer_.exm_container_.size(), 0u);
    tracer_.exm_container_.front()->set_state(sm::Component::State::RUNNING);
    tracer_.hand_over_exm_nodes();
}

TEST_F(PidTracerTest, HandOverExmNodesBothInSelfAndExm)
{
    load_configuration();
    

    
    ASSERT_NE(tracer_.exm_container_.size(), 0u);
    ASSERT_NE(tracer_.self_container_.size(), 0u);
    const_cast<AppInstId&>(tracer_.exm_container_.front()->app_id_) = tracer_.self_container_.front()->app_id_;
    tracer_.hand_over_exm_nodes();
}

TEST_F(PidTracerTest, HandleProcessInfoNotInGettingPidState)
{
    load_configuration();
    

    
    ASSERT_NE(tracer_.exm_container_.size(), 0u);
    ASSERT_NE(tracer_.self_container_.size(), 0u);
    auto& component = tracer_.self_container_.front();
    component->set_state(sm::Component::State::RUNNING);

    tracer_.collector_.handle_process_info(component->name(), 1122);
}

TEST_F(PidTracerTest, HandleProcessInfoOutOfBound)
{
    load_configuration();
    

    
    ASSERT_NE(tracer_.exm_container_.size(), 0u);
    ASSERT_NE(tracer_.self_container_.size(), 0u);
    auto& component = tracer_.self_container_.front();
    const_cast<AppInstId&>(component->app_id_) = app_inst_id::FromId(1000);

    tracer_.collector_.handle_process_info(component->name(), 1122);

    const_cast<AppInstId&>(component->app_id_) = app_inst_id::FromId(-1);

    tracer_.collector_.handle_process_info(component->name(), 1122);
}

TEST_F(PidTracerTest, HandleProcessInfo)
{
    load_configuration();
    

    
    ASSERT_NE(tracer_.exm_container_.size(), 0u);
    ASSERT_NE(tracer_.self_container_.size(), 0u);
    pid_t pid_base = 1122;
    for(auto& component : tracer_.self_container_) {
        tracer_.collector_.handle_process_info(component->name(), ++pid_base);
    }

    tracer_.collector_.handle_process_info("/bin/without_keyword_app", ++pid_base);
    tracer_.collector_.handle_process_info("without_keyword_app", ++pid_base);

    tracer_.collector_.handle_process_info("not_existed", ++pid_base);
    tracer_.collector_.handle_process_info("/usr/bin/susd_controller", ++pid_base);

}

TEST_F(PidTracerTest, CollectDoneNotReady)
{
    load_configuration();
    

    
    ASSERT_NE(tracer_.exm_container_.size(), 0u);
    ASSERT_NE(tracer_.self_container_.size(), 0u);
    tracer_.collect_done();
}

TEST_F(PidTracerTest, CollectDonePass)
{
    load_configuration();
    

    
    ASSERT_NE(tracer_.exm_container_.size(), 0u);
    ASSERT_NE(tracer_.self_container_.size(), 0u);

    for(auto& component : tracer_.self_container_) {
        component->set_state(sm::Component::State::RUNNING);
    }

    tracer_.collect_done();

}

// app crashed before moinitor function works
TEST_F(PidTracerTest, ReceiveExmAppCrashedNotifyBeforeMonitoring)
{
    load_configuration();
    

    ASSERT_NE(tracer_.exm_container_.size(), 0u);
    ASSERT_NE(tracer_.self_container_.size(), 0u);

    AppInstId app_id = AppInstId::INVALID;
    for(auto& component : tracer_.exm_container_) {
        if (component->level() == ResetLevel::SERVICE_ONLY) {
            app_id = component->app_id();
            component->set_state(sm::Component::State::RUNNING);
            break;
        }
    }
    ASSERT_NE(AppInstId::INVALID, app_id);
    ASSERT_EQ(tracer_.power_mode_, sm::PidTracer::StatePowerMode::RESUMED);

    EXPECT_TRUE(tracer_.do_handle_exm_app_crash(app_id));
    // INIT and queue size 1
    ASSERT_EQ(tracer_.crashed_handle_state_, sm::PidTracer::CrashedHandleState::NOT_WORK);
    

    tracer_.do_start_monitoring();
    tracer_.do_stop_monitoring();
        
        
}

// suspend
TEST_F(PidTracerTest, ReceiveExmAppCrashedNotifyBeforeSuspendAndMonitoringWithResumeAfterMonitoring)
{
    load_configuration();
    

    ASSERT_NE(tracer_.exm_container_.size(), 0u);
    ASSERT_NE(tracer_.self_container_.size(), 0u);

    AppInstId app_id = AppInstId::INVALID;
    for(auto& component : tracer_.exm_container_) {
        if (component->level() == ResetLevel::SERVICE_ONLY) {
            app_id = component->app_id();
            component->set_state(sm::Component::State::RUNNING);
            break;
        }
    }
    ASSERT_NE(AppInstId::INVALID, app_id);
    ASSERT_EQ(tracer_.power_mode_, sm::PidTracer::StatePowerMode::RESUMED);
    tracer_.do_suspending();
    ASSERT_EQ(tracer_.power_mode_, sm::PidTracer::StatePowerMode::SUSPENDED);

    EXPECT_TRUE(tracer_.do_handle_exm_app_crash(app_id));
    ASSERT_EQ(tracer_.crashed_handle_state_, sm::PidTracer::CrashedHandleState::NOT_WORK);
    

    tracer_.do_start_monitoring();
    

    tracer_.do_resuming();
    

    tracer_.do_stop_monitoring();
    
        
}

// suspend
TEST_F(PidTracerTest, ReceiveExmAppCrashedNotifyBeforeSuspendAndMonitoringWithResumeBeforeMonitoring)
{
    load_configuration();
    

    ASSERT_NE(tracer_.exm_container_.size(), 0u);
    ASSERT_NE(tracer_.self_container_.size(), 0u);

    AppInstId app_id = AppInstId::INVALID;
    for(auto& component : tracer_.exm_container_) {
        if (component->level() == ResetLevel::SERVICE_ONLY) {
            app_id = component->app_id();
            component->set_state(sm::Component::State::RUNNING);
            break;
        }
    }
    ASSERT_NE(AppInstId::INVALID, app_id);
    ASSERT_EQ(tracer_.power_mode_, sm::PidTracer::StatePowerMode::RESUMED);
    tracer_.do_suspending();
    ASSERT_EQ(tracer_.power_mode_, sm::PidTracer::StatePowerMode::SUSPENDED);

    EXPECT_TRUE(tracer_.do_handle_exm_app_crash(app_id));
    ASSERT_EQ(tracer_.crashed_handle_state_, sm::PidTracer::CrashedHandleState::NOT_WORK);
    

    tracer_.do_resuming();
    ASSERT_EQ(tracer_.crashed_handle_state_, sm::PidTracer::CrashedHandleState::NOT_WORK);
    

    tracer_.do_start_monitoring();
    

    tracer_.do_stop_monitoring();
    
        
}

// suspend
TEST_F(PidTracerTest, ReceiveExmAppCrashedNotifySuspendBeforeFinishLaunch)
{
    load_configuration();
    

    ASSERT_NE(tracer_.exm_container_.size(), 0u);
    ASSERT_NE(tracer_.self_container_.size(), 0u);

    AppInstId app_id = AppInstId::INVALID;
    for(auto& component : tracer_.exm_container_) {
        if (component->level() == ResetLevel::SERVICE_ONLY) {
            app_id = component->app_id();
            component->set_state(sm::Component::State::RUNNING);
            break;
        }
    }
    ASSERT_NE(AppInstId::INVALID, app_id);
    ASSERT_EQ(tracer_.power_mode_, sm::PidTracer::StatePowerMode::RESUMED);

    EXPECT_TRUE(tracer_.do_handle_exm_app_crash(app_id));
    ASSERT_EQ(tracer_.crashed_handle_state_, sm::PidTracer::CrashedHandleState::NOT_WORK);
    

    tracer_.do_start_monitoring();
    

    tracer_.do_suspending();
    ASSERT_EQ(tracer_.power_mode_, sm::PidTracer::StatePowerMode::SUSPENDED);

    tracer_.do_resuming();
    tracer_.do_stop_monitoring();

}

// suspend
TEST_F(PidTracerTest, ReceiveExmAppsCrashedNotifySuspendBeforeFinishLaunch)
{
    load_configuration();
    

    ASSERT_NE(tracer_.exm_container_.size(), 0u);
    ASSERT_NE(tracer_.self_container_.size(), 0u);

    constexpr uint32_t ARRARY_SIZE = 2u;
    const std::vector<AppInstId> unexpect_app_ids{AppInstId::INVALID, AppInstId::INVALID};
    std::vector<AppInstId> app_ids{unexpect_app_ids};
    ASSERT_EQ(app_ids.size(), ARRARY_SIZE);

    uint32_t num = 0;
    for(auto& component : tracer_.exm_container_) {
        if (component->level() == ResetLevel::SERVICE_ONLY) {
            app_ids[num++] = component->app_id();
            component->set_state(sm::Component::State::RUNNING);
            if (num == ARRARY_SIZE) {
                break;
            }
        }
    }

    ASSERT_NE(app_ids, unexpect_app_ids);

    ASSERT_EQ(tracer_.power_mode_, sm::PidTracer::StatePowerMode::RESUMED);

    for (auto& app_id : app_ids) {
        EXPECT_TRUE(tracer_.do_handle_exm_app_crash(app_id));
    }

    ASSERT_EQ(tracer_.crashed_handle_state_, sm::PidTracer::CrashedHandleState::NOT_WORK);
    ASSERT_EQ(tracer_.crashed_processes_.size(), 2u);

    tracer_.do_start_monitoring();

    tracer_.do_suspending();
    ASSERT_EQ(tracer_.power_mode_, sm::PidTracer::StatePowerMode::SUSPENDED);    

    tracer_.do_resuming();
    

    tracer_.do_stop_monitoring();
    
}

// app crashed after moinitor function works
TEST_F(PidTracerTest, ReceiveExmAppCrashedNotifyAfterMonitoring)
{
    load_configuration();
    

    ASSERT_NE(tracer_.exm_container_.size(), 0u);
    ASSERT_NE(tracer_.self_container_.size(), 0u);

    AppInstId app_id = AppInstId::INVALID;
    for(auto& component : tracer_.exm_container_) {
        if (component->level() == ResetLevel::SERVICE_ONLY) {
            app_id = component->app_id();
            component->set_state(sm::Component::State::RUNNING);
            break;
        }
    }
    ASSERT_NE(AppInstId::INVALID, app_id);
    ASSERT_EQ(tracer_.power_mode_, sm::PidTracer::StatePowerMode::RESUMED);

    tracer_.do_start_monitoring();

    

    EXPECT_TRUE(tracer_.do_handle_exm_app_crash(app_id));
    // INIT and queue size 1
    

    tracer_.do_stop_monitoring();
    
        
}

// 2 apps crashed before moinitor function works
TEST_F(PidTracerTest, ReceiveExmAppsCrashedNotifyBeforeMonitoring)
{
    load_configuration();
    

    ASSERT_NE(tracer_.exm_container_.size(), 0u);
    ASSERT_NE(tracer_.self_container_.size(), 0u);

    constexpr uint32_t ARRARY_SIZE = 2u;
    const std::vector<AppInstId> unexpect_app_ids{AppInstId::INVALID, AppInstId::INVALID};
    std::vector<AppInstId> app_ids{unexpect_app_ids};
    ASSERT_EQ(app_ids.size(), ARRARY_SIZE);

    uint32_t num = 0;
    for(auto& component : tracer_.exm_container_) {
        if (component->level() == ResetLevel::SERVICE_ONLY) {
            app_ids[num++] = component->app_id();
            component->set_state(sm::Component::State::RUNNING);
            if (num == ARRARY_SIZE) {
                break;
            }
        }
    }

    ASSERT_NE(app_ids, unexpect_app_ids);
    ASSERT_EQ(tracer_.power_mode_, sm::PidTracer::StatePowerMode::RESUMED);
    for (auto& app_id : app_ids) {
        EXPECT_TRUE(tracer_.do_handle_exm_app_crash(app_id));
    }
    // INIT and queue size ARRARY_SIZE
    ASSERT_EQ(tracer_.crashed_handle_state_, sm::PidTracer::CrashedHandleState::NOT_WORK);
    ASSERT_EQ(tracer_.crashed_processes_.size(), ARRARY_SIZE);

    tracer_.do_start_monitoring();
    
    tracer_.do_stop_monitoring();

    
    
}

// 2 apps crashed, one before moinitor function works, another after finish launch
TEST_F(PidTracerTest, ReceiveExmAppsCrashedNotifyOneBeforeMonitoringAnotherAfterFinishLaunch)
{
    load_configuration();
    

    ASSERT_NE(tracer_.exm_container_.size(), 0u);
    ASSERT_NE(tracer_.self_container_.size(), 0u);

    constexpr uint32_t ARRARY_SIZE = 2u;
    const std::vector<AppInstId> unexpect_app_ids{AppInstId::INVALID, AppInstId::INVALID};
    std::vector<AppInstId> app_ids{unexpect_app_ids};
    ASSERT_EQ(app_ids.size(), ARRARY_SIZE);

    uint32_t num = 0;
    for(auto& component : tracer_.exm_container_) {
        if (component->level() == ResetLevel::SERVICE_ONLY) {
            app_ids[num++] = component->app_id();
            component->set_state(sm::Component::State::RUNNING);
            if (num == ARRARY_SIZE) {
                break;
            }
        }
    }

    ASSERT_NE(app_ids, unexpect_app_ids);
    ASSERT_EQ(tracer_.power_mode_, sm::PidTracer::StatePowerMode::RESUMED);
    
    EXPECT_TRUE(tracer_.do_handle_exm_app_crash(app_ids[0]));

    ASSERT_EQ(tracer_.crashed_handle_state_, sm::PidTracer::CrashedHandleState::NOT_WORK);
    

    tracer_.do_start_monitoring();
    

    EXPECT_TRUE(tracer_.do_handle_exm_app_crash(app_ids[1]));
    

    tracer_.do_stop_monitoring();
}

// 2 apps crashed, one before moinitor function works,
// another after moinitor function works but before finish launch
TEST_F(PidTracerTest, ReceiveExmAppsCrashedNotifyOneBeforeMonitoringAnotherAfterWorksButBeforeFinishLaunch)
{
    load_configuration();
    

    ASSERT_NE(tracer_.exm_container_.size(), 0u);
    ASSERT_NE(tracer_.self_container_.size(), 0u);

    constexpr uint32_t ARRARY_SIZE = 2u;
    const std::vector<AppInstId> unexpect_app_ids{AppInstId::INVALID, AppInstId::INVALID};
    std::vector<AppInstId> app_ids{unexpect_app_ids};
    ASSERT_EQ(app_ids.size(), ARRARY_SIZE);

    uint32_t num = 0;
    for(auto& component : tracer_.exm_container_) {
        if (component->level() == ResetLevel::SERVICE_ONLY) {
            app_ids[num++] = component->app_id();
            component->set_state(sm::Component::State::RUNNING);
            if (num == ARRARY_SIZE) {
                break;
            }
        }
    }

    ASSERT_NE(app_ids, unexpect_app_ids);
    ASSERT_EQ(tracer_.power_mode_, sm::PidTracer::StatePowerMode::RESUMED);
    
    EXPECT_TRUE(tracer_.do_handle_exm_app_crash(app_ids[0]));

    ASSERT_EQ(tracer_.crashed_handle_state_, sm::PidTracer::CrashedHandleState::NOT_WORK);
    ASSERT_EQ(tracer_.crashed_processes_.size(), 1U);

    tracer_.do_start_monitoring();

    EXPECT_TRUE(tracer_.do_handle_exm_app_crash(app_ids[1]));
    ASSERT_EQ(tracer_.crashed_processes_.size(), 0u);

    tracer_.do_stop_monitoring();

    
}

TEST_F(PidTracerTest, SelfComponentWithoutGettingPidState)
{
    load_configuration();
        
    ASSERT_NE(tracer_.self_container_.size(), 0u);
    auto& component = tracer_.self_container_.front();
    component->set_state(sm::Component::State::NO_OPERATION);
    tracer_.do_start_monitoring();
    tracer_.do_stop_monitoring();

}

TEST_F(PidTracerTest, DoRestarted)
{
    load_configuration();
        
    ASSERT_NE(tracer_.exm_container_.size(), 0u);
    ASSERT_NE(tracer_.self_container_.size(), 0u);
    tracer_.do_start_monitoring();
    EXPECT_FALSE(tracer_.do_prehandle_crashed_process(tracer_.exm_container_.front()->app_id())); 

    tracer_.do_stop_monitoring();
}

TEST_F(PidTracerTest, DoPrehandleCrashedProcessWithUnknownState)
{
    load_configuration();
        

    
    ASSERT_NE(tracer_.exm_container_.size(), 0u);

    tracer_.crashed_handle_state_ = static_cast<sm::PidTracer::CrashedHandleState>(static_cast<int32_t>(sm::PidTracer::CrashedHandleState::READY) + 1);
    EXPECT_TRUE(tracer_.do_prehandle_crashed_process(AppInstId::INVALID));
}

TEST_F(PidTracerTest, PickCrashedAppsWithUnknownResetLevel)
{
    load_configuration();

    ASSERT_NE(tracer_.exm_container_.size(), 0u);
    AppInstId id{AppInstId::INVALID};
    for(auto& component : tracer_.exm_container_) {
        if (component->level() == ResetLevel::SERVICE_ONLY) {
            id = component->app_id();
            auto& rw_level = const_cast<ResetLevel&>(component->level_);
            rw_level = static_cast<ResetLevel>(static_cast<int32_t>(ResetLevel::NO_RST) + 1);
            break;
        }
    }
    ASSERT_NE(AppInstId::INVALID, id);

    tracer_.do_start_monitoring();

    tracer_.do_prehandle_crashed_process(id);
    tracer_.do_pick_next_crashed_apps();
    tracer_.do_stop_monitoring();
    
}

TEST_F(PidTracerTest, PickCrashedApps)
{
    load_configuration();

    
    ASSERT_NE(tracer_.exm_container_.size(), 0u);
    AppInstId id{AppInstId::INVALID};
    for(auto& component : tracer_.exm_container_) {
        if (component->level() == ResetLevel::SERVICE_ONLY) {
            id = component->app_id();
            break;
        }
    }
    ASSERT_NE(AppInstId::INVALID, id);
    tracer_.do_prehandle_crashed_process(id);
    tracer_.do_pick_next_crashed_apps();

}

TEST_F(PidTracerTest, PickCrashedInvalidAppId)
{
    load_configuration();

    
    ASSERT_NE(tracer_.exm_container_.size(), 0u);
    tracer_.crashed_handle_state_ = sm::PidTracer::CrashedHandleState::READY;

    ASSERT_FALSE(tracer_.do_prehandle_crashed_process(AppInstId::INVALID));

    tracer_.do_pick_next_crashed_apps();
}

TEST_F(PidTracerTest, SocResetCheck)
{
    std::string name("vehicleservice");
    MockLcmSocReset soc_reset;
    EXPECT_CALL(soc_reset, do_socreset)
        .Times(1);
    
    tracer_.set_iresetsoc(&soc_reset);
    tracer_.do_socreset(name);
}

TEST_F(PidTracerTest, AppCrashedInShutdownPhase)
{
    load_configuration();

    
    ASSERT_NE(tracer_.exm_container_.size(), 0u);
    tracer_.do_shutdown();
    ASSERT_TRUE(tracer_.do_prehandle_crashed_process(AppInstId::INVALID));

    // check if able to be called multi-times
    tracer_.do_shutdown();

}



TEST_F(PidTracerTest, HandleProcessCrashed)
{
    load_configuration();

    
    ASSERT_NE(tracer_.self_container_.size(), 0u);
    ASSERT_NE(tracer_.exm_container_.size(), 0u);

    auto& component = tracer_.exm_container_.front();
    tracer_.power_mode_ = sm::PidTracer::StatePowerMode::SUSPENDED;
    tracer_.do_handle_process_crashed(*component);

    auto& self_component = tracer_.self_container_.front();
    tracer_.power_mode_ = sm::PidTracer::StatePowerMode::SUSPENDED;
    tracer_.do_handle_process_crashed(*self_component);

    tracer_.power_mode_ = sm::PidTracer::StatePowerMode::SHUTING_DOWN;
    tracer_.do_handle_process_crashed(*component);

    tracer_.power_mode_ = static_cast<sm::PidTracer::StatePowerMode>(INT8_MAX);
    tracer_.do_handle_process_crashed(*component);
    auto tmp = *component;
    const_cast<ResetLevel&>(tmp.level_) = static_cast<ResetLevel>(UINT8_MAX);
    tracer_.do_handle_process_crashed(tmp);

}

TEST_F(PidTracerTest, CheckProcessRunningStates)
{
    load_configuration();

    
    ASSERT_NE(tracer_.self_container_.size(), 0u);

    // running
    {
        for(auto& component : tracer_.self_container_) {
            component->set_state(sm::Component::State::RUNNING);
        }
        tracer_.do_check_process_states(nullptr);
    }

}

TEST_F(PidTracerTest, CheckProcessStartingStates)
{
    load_configuration();

    
    ASSERT_NE(tracer_.self_container_.size(), 0u);

    // starting
    {
        pid_t pid_base = 1122;
        for(auto& component : tracer_.self_container_) {
            component->set_state(sm::Component::State::STARTING);
            component->set_pid(++pid_base);
        }
        tracer_.do_check_process_states(nullptr);
    }

}

TEST_F(PidTracerTest, CheckProcessNoOperationStates)
{
    load_configuration();

    
    ASSERT_NE(tracer_.self_container_.size(), 0u);

    // no operation
    {
        for(auto& component : tracer_.self_container_) {
            component->set_state(sm::Component::State::NO_OPERATION);
        }
        tracer_.do_check_process_states(nullptr);
    }
}

TEST_F(PidTracerTest, CheckProcessDefaultCase)
{
    load_configuration();

    
    ASSERT_NE(tracer_.self_container_.size(), 0u);

    // no operation
    {
        for(auto& component : tracer_.self_container_) {
            component->set_state(static_cast<sm::Component::State>(INT8_MAX));
        }
        tracer_.do_check_process_states(nullptr);
    }
}

TEST_F(PidTracerTest, CheckProcessStatePidValid)
{
    load_configuration();

    
    ASSERT_NE(tracer_.self_container_.size(), 0u);

    {
        auto component = tracer_.self_container_.front();
        component->set_pid(getpid());
        component->set_state(sm::Component::State::RUNNING);
        tracer_.do_check_process_states(nullptr);
    }
}

TEST_F(PidTracerTest, HandleExmAppCrash)
{
    load_configuration();

    
    ASSERT_NE(tracer_.exm_container_.size(), 0u);

    AppInstId id = tracer_.exm_container_.front()->app_id();
    tracer_.exm_container_.front()->set_state(sm::Component::State::RUNNING);

    tracer_.do_handle_exm_app_crash(id);

}

TEST_F(PidTracerTest, CollectDataWithInvalidId)
{
    load_configuration();

    tracer_.collect_data(AppInstId::INVALID, 1212);
}

TEST_F(PidTracerTest, CollectData)
{
    load_configuration();
    ASSERT_NE(tracer_.self_container_.size(), 0u);
    auto& component = tracer_.self_container_.front();

    tracer_.collect_data(component->app_id(), 1212);
}

TEST_F(PidTracerTest, do_get_killing_nodes)
{
    load_configuration();
    ASSERT_NE(tracer_.exm_container_.size(), 0u);
    auto& component = tracer_.exm_container_.front();
    tracer_.exm_container_.front()->set_state(sm::Component::State::NO_OPERATION);

    AppInstIds app_ids;
    tracer_.do_get_killing_nodes(app_ids);
}

TEST_F(PidTracerTest, clear_others)
{
    to_int32(AppInstId::FIRST_VALID_ID);
}

}
}
