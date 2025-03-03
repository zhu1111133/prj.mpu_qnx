#include "gtest/gtest.h"
#include "gtest_context.hpp"

#include "EventHelper.hpp"
#include "mocks/vm/MockIVmStateBroadcaster.hpp"
#include "mocks/vm/MockIStartupPhaseNotifier.hpp"

#include "ecu_state/EcuState_Enum.hpp"
#include "global_config.hpp"
#include "VmStateMgr.hpp"
#include "sync_point.hpp"

NvDvmsStatus g_dummy_dvms_status{NvDvmsStatus::NvDvmsSuccess};
NvDvmsState g_dummy_dvms_state{NvDvmsState::NVDVMS_INIT};
bool g_dummy_dvms_state_once_available{false};
bool g_dummy_dvms_state_not_work_flag{false};
NvDvmsState g_dummy_dvms_state_once{NvDvmsState::NVDVMS_INIT};

void EXPECT_VM_STATUS_OK()
{
    g_dummy_dvms_status = NvDvmsStatus::NvDvmsSuccess;
}

void EXPECT_VM_STATUS_FAILED()
{
    g_dummy_dvms_status = NvDvmsStatus::NvDvmsStdError;
}

void EXPECT_SET_VM_STATE_STATUS_OK_BUT_NOT_WORK()
{
    g_dummy_dvms_state_not_work_flag = true;
}

NvDvmsStatus nvdvms_set_vm_state(NvDvmsState state)
{
    if (g_dummy_dvms_state_not_work_flag) {
        return g_dummy_dvms_status;
    }

    g_dummy_dvms_state = state;
    return g_dummy_dvms_status;
}

void EXPECT_VM_STATE_GET_VALUE_ONCE_FROM(NvDvmsState state)
{
    g_dummy_dvms_state_once_available = true;
    g_dummy_dvms_state_once = state;
}

NvDvmsStatus nvdvms_get_vm_state(NvDvmsState *state)
{
    if (g_dummy_dvms_state_once_available) {
        g_dummy_dvms_state_once_available = false;
        *state = g_dummy_dvms_state_once;
        return g_dummy_dvms_status;
    }
    *state = g_dummy_dvms_state;
    return g_dummy_dvms_status;
}

namespace stm
{
namespace testing
{

class VmStateMgrTest : public ::testing::Test
{
public:
    VmStateMgrTest()
    : _event_helper{EventId::EventAnonymous}
    , _vm_state_mgr{_event_helper, _broadcaster, 2, 1}
    {
    }

    ~VmStateMgrTest() noexcept override
    {
        // restore nv dvms state and status here
        g_dummy_dvms_status = NvDvmsStatus::NvDvmsSuccess;
        g_dummy_dvms_state = NvDvmsState::NVDVMS_INIT;
        g_dummy_dvms_state_once = NvDvmsState::NVDVMS_INIT;
        g_dummy_dvms_state_once_available = false;
        g_dummy_dvms_state_not_work_flag = false;
    }

    virtual void SetUp() override
    {
        _event_helper.Start();
    }

    virtual void TearDown() override
    {
        _event_helper.Stop();
    }

protected:
    msg_loop::EventHelper _event_helper;
    NiceMock<vm::MockIVmStateBroadcaster> _broadcaster;
    NiceMock<vm::MockIStartupPhaseNotifier> _startup_phase_notifier;

    vm::VmStateMgr _vm_state_mgr;
};

using VmStateMgrType = vm::VmStateMgr::VmStateMgrType;
TEST_F(VmStateMgrTest, InitVmStateMgr)
{
}

TEST_F(VmStateMgrTest, EnterInitDone)
{
    g_dummy_dvms_state = NvDvmsState::NVDVMS_INIT_DONE;

    EXPECT_EQ(_vm_state_mgr._sm_state, VmStateMgrType::INITIALIZING);

    _vm_state_mgr.Run();
    _event_helper.Stop();

    EXPECT_EQ(_vm_state_mgr._sm_state, VmStateMgrType::INIT_DONE);
}

TEST_F(VmStateMgrTest, EnterInitDoneWithNotifier)
{
    g_dummy_dvms_state = NvDvmsState::NVDVMS_INIT_DONE;

    _vm_state_mgr.SetStartupPhaseNotifier(&_startup_phase_notifier);

    _vm_state_mgr.Run();
    _event_helper.Stop();
}

TEST_F(VmStateMgrTest, EnterInitDoneInUnexpectState)
{
    g_dummy_dvms_state = NvDvmsState::NVDVMS_INIT_DONE;

    // set from INITIALIZING to INIT_DONE, then enterInitDone() will do nothing
    _vm_state_mgr._sm_state = VmStateMgrType::OPERATIONAL;
    

    _vm_state_mgr.Run();
    _event_helper.Stop();

    // won't change
    EXPECT_EQ(_vm_state_mgr._sm_state, VmStateMgrType::OPERATIONAL);
}

TEST_F(VmStateMgrTest, VM_TEST_FLAG_FILE_ENABLED)
{
    FailAccessIn(1, 0);

    EXPECT_FALSE(_vm_state_mgr.isAllowedToEnterOperationalState(ecu::SysModeType::On));
}

TEST_F(VmStateMgrTest, EnterInitDoneSetVmStateFailed)
{
    EXPECT_VM_STATUS_FAILED();

    _vm_state_mgr.Run();
    _event_helper.Stop();

    // enter failed, translate to ERROR state
    EXPECT_EQ(_vm_state_mgr._sm_state, VmStateMgrType::ERROR);
}

TEST_F(VmStateMgrTest, EnterOperational)
{
    g_dummy_dvms_state = NvDvmsState::NVDVMS_INIT_DONE;

    EXPECT_EQ(_vm_state_mgr._sm_state, VmStateMgrType::INITIALIZING);

    _vm_state_mgr.Run();
    
    // wait for entering init_done
    Sync(_event_helper);

    EXPECT_EQ(_vm_state_mgr._sm_state, VmStateMgrType::INIT_DONE);

    _vm_state_mgr.AppInitPhaseFinished(ecu::SysModeType::On);
    _event_helper.Stop();
}

TEST_F(VmStateMgrTest, EnterOperationalInUnexpectState)
{
    g_dummy_dvms_state = NvDvmsState::NVDVMS_INIT_DONE;

    // set from INITIALIZING to INIT_DONE, then enterInitDone() will do nothing
    _vm_state_mgr._sm_state = VmStateMgrType::INITIALIZING;
    
    _vm_state_mgr.AppInitPhaseFinished(ecu::SysModeType::On);
    _event_helper.Stop();

    // won't change
    EXPECT_EQ(_vm_state_mgr._sm_state, VmStateMgrType::INITIALIZING);
}

TEST_F(VmStateMgrTest, EnterOperationalSetVmStateFailed)
{
    EXPECT_VM_STATUS_FAILED();
    _vm_state_mgr._sm_state = VmStateMgrType::INIT_DONE;

    _vm_state_mgr.AppInitPhaseFinished(ecu::SysModeType::On);
    _event_helper.Stop();

    // enter failed, translate to ERROR state
    EXPECT_EQ(_vm_state_mgr._sm_state, VmStateMgrType::ERROR);
}

TEST_F(VmStateMgrTest, EnterOperationalSetVmStateNotWork)
{
    _vm_state_mgr._sm_state = VmStateMgrType::INIT_DONE;
    EXPECT_SET_VM_STATE_STATUS_OK_BUT_NOT_WORK();

    _vm_state_mgr.AppInitPhaseFinished(ecu::SysModeType::On);
    _event_helper.Stop();

    // enter failed, translate to ERROR state
    EXPECT_EQ(_vm_state_mgr._sm_state, VmStateMgrType::ERROR);
}

TEST_F(VmStateMgrTest, EnterDeInit)
{
    g_dummy_dvms_state = NvDvmsState::NVDVMS_INIT_DONE;

    EXPECT_EQ(_vm_state_mgr._sm_state, VmStateMgrType::INITIALIZING);

    _vm_state_mgr.Run();
    
    // wait for entering init_done
    Sync(_event_helper);

    EXPECT_EQ(_vm_state_mgr._sm_state, VmStateMgrType::INIT_DONE);

    _vm_state_mgr.AppInitPhaseFinished(ecu::SysModeType::On);

    // wait for entering operational
    Sync(_event_helper);

    EXPECT_EQ(_vm_state_mgr._sm_state, VmStateMgrType::OPERATIONAL);

    _vm_state_mgr.PowerStateNotify(pm::StateNotifyType::APP_SHUTDOWN_START);

    // wait for entering operational
    Sync(_event_helper);
    EXPECT_EQ(_vm_state_mgr._sm_state, VmStateMgrType::DEINIT_PREPARE);

    _event_helper.Stop();
}

TEST_F(VmStateMgrTest, EnterDeInitFromInitDone)
{
    g_dummy_dvms_state = NvDvmsState::NVDVMS_INIT_DONE;

    EXPECT_EQ(_vm_state_mgr._sm_state, VmStateMgrType::INITIALIZING);

    _vm_state_mgr.Run();
    
    // wait for entering init_done
    Sync(_event_helper);

    EXPECT_EQ(_vm_state_mgr._sm_state, VmStateMgrType::INIT_DONE);

    _vm_state_mgr.PowerStateNotify(pm::StateNotifyType::APP_SHUTDOWN_START);

    // wait for entering operational
    Sync(_event_helper);
    EXPECT_EQ(_vm_state_mgr._sm_state, VmStateMgrType::DEINIT_PREPARE);

    _event_helper.Stop();
}

TEST_F(VmStateMgrTest, EnterDeInitInUnexpectState)
{
    g_dummy_dvms_state = NvDvmsState::NVDVMS_INIT_DONE;

    // set from INITIALIZING to INIT_DONE, then enterInitDone() will do nothing
    _vm_state_mgr._sm_state = VmStateMgrType::INITIALIZING;
    
    _vm_state_mgr.PowerStateNotify(pm::StateNotifyType::APP_SHUTDOWN_START);
    _event_helper.Stop();

    // won't change
    EXPECT_EQ(_vm_state_mgr._sm_state, VmStateMgrType::INITIALIZING);
}

TEST_F(VmStateMgrTest, EnterDeInitSetVmStateFailed)
{
    EXPECT_VM_STATUS_FAILED();
    _vm_state_mgr._sm_state = VmStateMgrType::OPERATIONAL;

    _vm_state_mgr.PowerStateNotify(pm::StateNotifyType::APP_SHUTDOWN_START);
    _event_helper.Stop();

    // enter failed, translate to ERROR state
    EXPECT_EQ(_vm_state_mgr._sm_state, VmStateMgrType::ERROR);
}

TEST_F(VmStateMgrTest, EnterDeInitSetVmStateNotWork)
{
    _vm_state_mgr._sm_state = VmStateMgrType::OPERATIONAL;
    EXPECT_SET_VM_STATE_STATUS_OK_BUT_NOT_WORK();

    _vm_state_mgr.PowerStateNotify(pm::StateNotifyType::APP_SHUTDOWN_START);
    _event_helper.Stop();

    // enter failed, translate to ERROR state
    EXPECT_EQ(_vm_state_mgr._sm_state, VmStateMgrType::ERROR);
}




// #### no real meaning, for branch coverage ####
TEST_F(VmStateMgrTest, NonExistedVmStateMgrType)
{
    VmStateMgrType out_of_range_type = static_cast<VmStateMgrType>(std::numeric_limits<uint16_t>::max());
    std::cout << out_of_range_type << std::endl;

    _vm_state_mgr.PowerStateNotify(pm::StateNotifyType::MACHINE_FG_SHUTDOWN_START);

}
// ####               end                    ####

}
}
