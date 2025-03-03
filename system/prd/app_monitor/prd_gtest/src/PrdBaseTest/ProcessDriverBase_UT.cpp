#include "prd_gtest_context.hpp"

#include "gtest/gtest.h"

#define protected public
#define private public
#include "utils/PrdFdbus.h"
#include "pm_base/ProcessManagerBase.hpp"
#include "pm_base/ExecInfo.hpp"

#undef private
#undef protected
#include "mocks/Mock_IProcessFd.hpp"
#include "mocks/Mock_IProcess.hpp"
#include "mocks/Mock_ISecurityPolicy.hpp"
#include "mocks/MockExecInfo.hpp"

#include "node_parser/PrdCfgUtils.hpp"
#include "function_replacement/Sched.hpp"
#include "function_replacement/SysConf.hpp"
#include "function_replacement/Unistd.hpp"
#include "function_replacement/Wait.hpp"
#include "function_replacement/Time.hpp"
#include "function_replacement/Signal.hpp"

extern prd::node_parser::PrdCfgUtils g_prd_cfg_utils;
namespace prd
{

namespace pm
{
class ProcessManager : public ProcessManagerBase
{
public:
    ProcessManager(
        CBaseWorker &worker,
        IExecInfo &execinfo,
        fds::IProcessFd &proc_fd)
    : ProcessManagerBase(g_prd_cfg_utils, worker, execinfo, proc_fd)
    {
        iexecinfo_.init(g_prd_cfg_utils.get_nodes());
    }
    virtual bool spawn(AppInstId app_id, bool is_report) override
    {
        (void) app_id;
        (void) is_report;
        return true;
    }
    virtual bool terminate(AppInstId app_id) override
    {
        (void) app_id;
        return true;
    }
    virtual bool terminate_forced(AppInstId app_id) override
    {
        (void) app_id;
        return true;
    }
    virtual bool register_pid_for_self_app(AppInstId app_id, pid_t pid) override
    {
        (void) app_id;
        (void) pid;
        return true;
    }
    
};
}   // pm

namespace testing
{

template<typename T>
void set_expect_call(T& execinfo)
{

};

template<>
void set_expect_call(MockExecInfo &mock_execinfo)
{
    EXPECT_CALL(mock_execinfo, init)
        .Times(1);
};
template<typename ExecInfoT>
class ProcessManagerBaseTemplate: public ::testing::Test
{
public:

    ProcessManagerBaseTemplate()
    : proc_fd_{}
    , worker_{"PRD_AppLauncher"}
    {
    }

    ~ProcessManagerBaseTemplate() noexcept override
    {
    }

    virtual void SetUp()
    {   
        set_expect_call(execinfo_);
        process_mgr_.reset(new pm::ProcessManager(worker_, execinfo_, proc_fd_));

        spawn_parameters_.argv = argv;
        spawn_parameters_.environ = envp;
    }

    virtual void TearDown()
    {
    }
    const char* argv[prd::MAX_ARGUMENTS + 2U];
    const char* envp[prd::MAX_EFFECTIVE_ENV_VARIABLES + 1U];    
    pm::spawn_param spawn_parameters_;

    NiceMock<Mock_IProcessFd> proc_fd_;
    CBaseWorker worker_;
    ExecInfoT execinfo_;
    std::unique_ptr<pm::ProcessManager> process_mgr_;
};
using ProcessManagerBaseTest = ProcessManagerBaseTemplate<pm::ExecInfo>;

TEST_F(ProcessManagerBaseTest, FillParametersIndexOutOfBound)
{
    spawn_parameters_.app_id = app_inst_id::FromId(INT16_MAX);
    bool result = process_mgr_->fill_parameters(spawn_parameters_);
    ASSERT_FALSE(result);

    spawn_parameters_.app_id = AppInstId::INVALID;
    result = process_mgr_->fill_parameters(spawn_parameters_);
    ASSERT_FALSE(result);
}

TEST_F(ProcessManagerBaseTest, FillParametersWithoutNonAbosoluteCommandPath)
{
    AppInstId app_id{AppInstId::INVALID};

    // find command without "/" in the path
    for (auto& node : process_mgr_->cfg_utils_.get_nodes()) {
        auto pos = node.command.rfind('/');
        if (pos == std::string::npos) {
            app_id = node.app_id;
            break;
        }       
    }
    ASSERT_NE(app_id, AppInstId::INVALID);

    spawn_parameters_.app_id = app_id;
    auto result = process_mgr_->fill_parameters(spawn_parameters_);
    ASSERT_FALSE(result); 
}

TEST_F(ProcessManagerBaseTest, FillParametersCheckAllNode)
{
    for (auto& node : process_mgr_->cfg_utils_.get_nodes()) {
        spawn_parameters_.app_id = node.app_id;
        process_mgr_->fill_parameters(spawn_parameters_);
    }
}

TEST_F(ProcessManagerBaseTest, set_scheduling_paramsFailed)
{
    FailGetSchedulerIn(1);
    EXPECT_FALSE(process_mgr_->set_scheduling_params());

    FailGetParamIn(1);
    EXPECT_FALSE(process_mgr_->set_scheduling_params());
}

TEST_F(ProcessManagerBaseTest, startFailed)
{
    Mock_IProcess iprocess;

    FailSysConfIn(1, -1);
    // sysconf failed
    EXPECT_FALSE(process_mgr_->start(iprocess, nullptr));

    FailGetGroupsIn(1);
    // getgroups failed
    EXPECT_FALSE(process_mgr_->start(iprocess, nullptr));

    FailGetSchedulerIn(1);
    // set_scheduling_params failed
    EXPECT_FALSE(process_mgr_->start(iprocess, nullptr));

}

TEST_F(ProcessManagerBaseTest, cancel)
{
    process_mgr_->is_quit_ = true;
    EXPECT_FALSE(process_mgr_->cancel());

}

TEST_F(ProcessManagerBaseTest, routineNoChild)
{
    process_mgr_->is_quit_ = true;


    process_mgr_->routine();


    FailNanosleepIn(1);
    process_mgr_->routine();


    FailWaitIdIn(1);
    errno = EINTR;
    process_mgr_->routine();

}

TEST_F(ProcessManagerBaseTest, routineNotQuitInFirstRound)
{
    process_mgr_->is_quit_ = false;
    process_mgr_->set_sleep_time_when_no_spawn(1U);

    FailNanosleepIn(2);
    process_mgr_->routine();

}



TEST_F(ProcessManagerBaseTest, routineSignalNotChild)
{
    process_mgr_->is_quit_ = true;

    siginfo_t sig_info;
    sig_info.si_code = CLD_KILLED;
    SetSigInfo(sig_info);
    FailWaitIdIn(2);
    process_mgr_->routine();

}

TEST_F(ProcessManagerBaseTest, routineCodeStoppedOrContinued)
{
    process_mgr_->is_quit_ = true;

    siginfo_t sig_info;
    sig_info.si_code = CLD_STOPPED;
    SetSigInfo(sig_info);
    FailWaitIdIn(2);
    process_mgr_->routine();

    sig_info.si_code = CLD_CONTINUED;
    SetSigInfo(sig_info);
    FailWaitIdIn(2);
    process_mgr_->routine();
}

TEST_F(ProcessManagerBaseTest, routineForAll)
{
    process_mgr_->is_quit_ = true;

    siginfo_t sig_info;
    sig_info.si_code = CLD_EXITED;
    SetSigInfo(sig_info);
    process_mgr_->routine();
}

TEST_F(ProcessManagerBaseTest, start_state_reporter_Startfails)
{
    Mock_IProcess iprocess;

    process_mgr_->termination_tracker_.is_running_ = false;
    
    process_mgr_->start(iprocess, nullptr);

    process_mgr_->cancel();
    process_mgr_->join();
}

TEST_F(ProcessManagerBaseTest, start_TooManyGroups)
{
    Mock_IProcess iprocess;

    process_mgr_->start(iprocess, nullptr);
    process_mgr_->cancel();
    process_mgr_->join();
}

TEST_F(ProcessManagerBaseTest, start_termination_tracker_createfails)
{
    Mock_IProcess iprocess;

    process_mgr_->termination_tracker_.is_running_ = true;

    bool rv = process_mgr_->start(iprocess, nullptr);

    ASSERT_EQ(rv, false);

    process_mgr_->termination_tracker_.is_running_ = false;
}

TEST_F(ProcessManagerBaseTest, join_termination_tracker_Joinfails)
{
    process_mgr_->termination_tracker_.is_running_ = false;

    process_mgr_->join();
}

TEST_F(ProcessManagerBaseTest, join_state_reporter_Joinfails)
{
    process_mgr_->termination_tracker_.is_running_ = true;

    process_mgr_->join();

    process_mgr_->termination_tracker_.is_running_ = false;
}

TEST_F(ProcessManagerBaseTest, cancel_iprocessNullptr)
{
    process_mgr_->is_quit_ = false;

    process_mgr_->cancel();
}

TEST_F(ProcessManagerBaseTest, send_signal_failsAppIdInvalid)
{
    AppInstId app_id = AppInstId::INVALID;
    int32_t signo = 0;

    bool rv = process_mgr_->send_signal(app_id, signo);
    ASSERT_EQ(rv, false);
}

TEST_F(ProcessManagerBaseTest, handle_termination)
{
    siginfo_t sig_info;
    const AppInstId app_id = AppInstId::FIRST_VALID_ID;
    const pid_t pid = 1212;
    sig_info.si_pid = pid;
    sig_info.si_signo = SIGCHLD;
    process_mgr_->handle_termination(sig_info);
    process_mgr_->handle_self_termination(app_id);


    worker_.start();

    process_mgr_->handle_termination(sig_info);
    // sync to run
    worker_.flush();

    EXPECT_TRUE(process_mgr_->iexecinfo_.set_pid(app_id, pid));
    sig_info.si_status = EXIT_SUCCESS;
    process_mgr_->handle_termination(sig_info);
    // sync to run
    worker_.flush();


    EXPECT_TRUE(process_mgr_->iexecinfo_.set_pid(app_id, pid));
    EXPECT_EQ(process_mgr_->iexecinfo_.get_appid(sig_info.si_pid), app_id);
    sig_info.si_status = SIGTERM;
    process_mgr_->handle_termination(sig_info);
    // sync to run
    worker_.flush();


    EXPECT_TRUE(process_mgr_->iexecinfo_.set_pid(app_id, pid));
    sig_info.si_status = EXIT_FAILURE;
    process_mgr_->handle_termination(sig_info);
    // sync to run
    worker_.flush();


    process_mgr_->handle_self_termination(AppInstId::INVALID);
    // sync to run
    worker_.flush();


    process_mgr_->handle_self_termination(app_id);
    // sync to run
    worker_.flush();

    
    worker_.exit(1);
    worker_.join();
}

TEST_F(ProcessManagerBaseTest, handle_termination_GetAppInfoFails)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;
    siginfo_t sig_info;
    sig_info.si_pid = 815;
    sig_info.si_signo = SIGCHLD;
    process_mgr_->iexecinfo_.set_pid(app_id, sig_info.si_pid);

    process_mgr_->handle_termination(sig_info);
}

TEST_F(ProcessManagerBaseTest, handle_termination_reset_pidFails)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;
    siginfo_t sig_info;
    sig_info.si_signo = SIGCHLD;
    process_mgr_->iexecinfo_.reset_pid(app_id);

    process_mgr_->handle_termination(sig_info);

}

TEST_F(ProcessManagerBaseTest, handle_termination_Directreport_state)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;
    siginfo_t sig_info;
    sig_info.si_pid = 815;
    sig_info.si_signo = SIGCHLD;
    process_mgr_->iexecinfo_.set_pid(app_id, sig_info.si_pid);

    process_mgr_->handle_termination(sig_info);
}

TEST_F(ProcessManagerBaseTest, handle_termination_Directreport_stateWriteFail)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;
    siginfo_t sig_info;
    sig_info.si_pid = 815;
    sig_info.si_signo = SIGCHLD;
    process_mgr_->iexecinfo_.set_pid(app_id, sig_info.si_pid);

    process_mgr_->handle_termination(sig_info);
}

TEST_F(ProcessManagerBaseTest, send_signal_killFails)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;
    int32_t signo = 0;
    pid_t pid = 0;

    process_mgr_->iexecinfo_.set_pid(app_id, pid);

    ASSERT_FALSE(process_mgr_->send_signal(app_inst_id::FromId(1000), signo));
}

TEST_F(ProcessManagerBaseTest, send_signalKillOK)
{
    const AppInstId app_id = AppInstId::FIRST_VALID_ID;
    int32_t signo = -9;
    const pid_t pid = 1212;

    process_mgr_->iexecinfo_.set_pid(app_id, pid);
    SuccessKillIn(1);
    ASSERT_TRUE(process_mgr_->send_signal(app_id, signo));
}

TEST_F(ProcessManagerBaseTest, send_signalKillFailedWithErrno)
{
    const AppInstId app_id = AppInstId::FIRST_VALID_ID;
    int32_t signo = 0;
    const pid_t pid = 1212;

    process_mgr_->iexecinfo_.set_pid(app_id, pid);


    FailKillIn(1);
    errno = ESRCH;
    // treat ESRCH as OK as process already terminated
    ASSERT_TRUE(process_mgr_->send_signal(app_id, signo));


    FailKillIn(1);
    errno = EINTR;
    ASSERT_FALSE(process_mgr_->send_signal(app_id, signo));
    
}

TEST_F(ProcessManagerBaseTest, set_sleep_time_when_no_spawn)
{
    process_mgr_->set_sleep_time_when_no_spawn(1U);
}

TEST_F(ProcessManagerBaseTest, print_child_termination_infoNormalExit)
{
    const AppInstId app_id = AppInstId::FIRST_VALID_ID;
    siginfo_t sig_info;
    sig_info.si_signo = SIGCHLD;
    sig_info.si_code = CLD_EXITED;
    sig_info.si_status = 0;
    process_mgr_->print_child_termination_info(app_id, sig_info);

    sig_info.si_code = CLD_KILLED;
    sig_info.si_status = 0;
    process_mgr_->print_child_termination_info(app_id, sig_info);

    sig_info.si_code = CLD_EXITED;
    sig_info.si_status = -1;
    process_mgr_->print_child_termination_info(app_id, sig_info);
}

TEST_F(ProcessManagerBaseTest, print_child_termination_infoNotSIGCHILD)
{
    const AppInstId app_id = AppInstId::FIRST_VALID_ID;
    siginfo_t sig_info;
    sig_info.si_signo = SIGCONT;
    process_mgr_->print_child_termination_info(app_id, sig_info);
}

TEST_F(ProcessManagerBaseTest, print_child_termination_infoBySignal)
{
    const AppInstId app_id = AppInstId::FIRST_VALID_ID;
    siginfo_t sig_info;
    sig_info.si_signo = SIGCHLD;
    sig_info.si_code = CLD_KILLED;
    sig_info.si_status = -9;
    process_mgr_->print_child_termination_info(app_id, sig_info);

    sig_info.si_code = CLD_DUMPED;
    sig_info.si_status = -9;
    process_mgr_->print_child_termination_info(app_id, sig_info);

    sig_info.si_code = CLD_TRAPPED;
    sig_info.si_status = -9;
    process_mgr_->print_child_termination_info(app_id, sig_info);

    sig_info.si_code = CLD_STOPPED;
    sig_info.si_status = -9;
    process_mgr_->print_child_termination_info(app_id, sig_info);

    sig_info.si_code = CLD_CONTINUED;
    sig_info.si_status = -9;
    process_mgr_->print_child_termination_info(app_id, sig_info);

    sig_info.si_code = INT32_MAX;
    sig_info.si_status = -9;
    process_mgr_->print_child_termination_info(app_id, sig_info);
    
}

using ProcessManagerBaseMockExecInfoTest = ProcessManagerBaseTemplate<MockExecInfo>;
TEST_F(ProcessManagerBaseMockExecInfoTest, handle_terminationResetPidFailed)
{

    AppInstId app_id = AppInstId::FIRST_VALID_ID;

    EXPECT_CALL(execinfo_, get_appid)
        .WillOnce(Return(app_id));
                
    EXPECT_CALL(execinfo_, reset_pid)
        .WillOnce(Return(false));

    worker_.start();


    siginfo_t sig_info;
    sig_info.si_pid = 815;
    sig_info.si_signo = SIGCHLD;

    process_mgr_->handle_termination(sig_info);

    worker_.exit(1);
    worker_.join();
}

TEST_F(ProcessManagerBaseMockExecInfoTest, handle_self_terminationResetPidFailed)
{
    AppInstId app_id = AppInstId::FIRST_VALID_ID;

    EXPECT_CALL(execinfo_, reset_pid)
        .WillOnce(Return(false));

    worker_.start();

    process_mgr_->handle_self_termination(app_id);

    worker_.exit(1);
    worker_.join();    
}


}   // testing
}   // prd
