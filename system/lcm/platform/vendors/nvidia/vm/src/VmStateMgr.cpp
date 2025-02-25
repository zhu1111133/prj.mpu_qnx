#include <thread>
#include <algorithm>

#define STM_LOG_CONTEXT VM

#include "logging.hpp"

#include "VmStateMgr.hpp"
#include "nvdvms_client.h"

namespace stm
{
namespace vm
{

static const std::vector<ecu::SysModeType> g_operationalStateEnabledSocModes
{
    {ecu::SysModeType::On},
};

static char g_operational_state_disable_test_flag[]{"/persist/LCM_Test/vm_test.txt"};

/*
 * Allowed state transitions from application:
 *
 * NVDVMS_INIT_DONE --> NVDVMS_OPERATIONAL
 * NVDVMS_INIT_DONE --> NVDVMS_SUSPEND
 * NVDVMS_INIT_DONE --> NVDVMS_DEINIT_PREPARE
 *
 * NVDVMS_OPERATIONAL --> NVDVMS_DEINIT_PREPARE
 *
 * NVDVMS_DEINIT_PREPARE --> NVDVMS_DEINIT
 * NVDVMS_DEINIT_PREPARE --> NVDVMS_DEINIT_REBOOT
 */

VmStateMgr::VmStateMgr(
    msg_loop::EventHelper &event_helper,
    launch::IAppMStateBroadcaster &broadcaster,
    uint32_t retry,
    uint32_t sleep)
: pm::IPowerStateObserver()
, pm::IAppInitDoneNotifier()
, _event_helper{event_helper}
, _operational_state_disable_test_flag{false}
, _sm_state{VmStateMgrType::INITIALIZING}
, _broadcaster{broadcaster}
, _retry{retry}
, _sleep{sleep}
{
    LOG_DEBUG;
    if (0 != access(&g_operational_state_disable_test_flag[0], W_OK)) {
        LOG_DEBUG << "|LCM will set VM to OP default";
    } else {
        _operational_state_disable_test_flag = true;
        LOG_DEBUG << "|LCM will not set VM to OP";
    }
}

VmStateMgr::~VmStateMgr()
{
    LOG_DEBUG;
}

void VmStateMgr::SetStartupPhaseNotifier(IStartupPhaseNotifier *startup_phase_notifier)
{
    _startup_phase_notifier = startup_phase_notifier;
}

void VmStateMgr::Run() /*PRQA S  4211*/
{
    _event_helper.PostTask(std::bind(&VmStateMgr::enterInitDone, this));
}

void VmStateMgr::enterInitDone()
{
    if (_sm_state != VmStateMgrType::INITIALIZING) {
        LOG_ERROR << "expect state: INITIALIZING, but actual: " << _sm_state << ", pls check";
        return;
    }

    bool ret = waitForStates({NVDVMS_INIT_DONE}, _retry, _sleep);
    if (false == ret) {
        LOG_ERROR << "enter NVDVMS_INIT_DONE failed, pls check";
        _sm_state = VmStateMgrType::ERROR;
        return;
    }

    LOG_INFO << "INITIALIZING -> INIT_DONE";
    _sm_state = VmStateMgrType::INIT_DONE;
    _broadcaster.Broadcast(ara::sm::AppMStateType::APPM_INIT_DONE);
    if (_startup_phase_notifier != nullptr) {
        _startup_phase_notifier->InitDone();
    }
}

bool VmStateMgr::isAllowedToEnterOperationalState(ecu::SysModeType sys_mode) const
{
    bool ret{false};

    auto iter = std::find(g_operationalStateEnabledSocModes.begin(), g_operationalStateEnabledSocModes.end(), sys_mode);

    if (iter == g_operationalStateEnabledSocModes.end()) {
        LOG_INFO  << "In " << ecu::SysModeType_Enum_To_String(sys_mode) << " mode, set operational state not allowed";
    } else if (_operational_state_disable_test_flag == true) {
        LOG_INFO  << "test mode on, set operational state not allowed";
    } else {
        ret = true;
    }

    return ret;
}

void VmStateMgr::AppInitPhaseFinished(ecu::SysModeType sys_mode)
{
    if (false == isAllowedToEnterOperationalState(sys_mode)) {
        return;
    }

    auto task = [this] () -> void
    {
        if (_sm_state != VmStateMgrType::INIT_DONE) {
            LOG_ERROR << "expect state: INIT_DONE, but actual: " << _sm_state << ", pls check";
            return;
        }

        NvDvmsStatus result = nvdvms_set_vm_state(NVDVMS_OPERATIONAL);
        if (result != NvDvmsSuccess) {
            LOG_ERROR << "nvdvms_set_vm_state(NVDVMS_OPERATIONAL) call failed with error:" << result;
            _sm_state = VmStateMgrType::ERROR;
            return;
        }

        bool ret = waitForStates({NVDVMS_OPERATIONAL}, _retry, _sleep);
        if (false == ret) {
            LOG_ERROR << "enter NVDVMS_OPERATIONAL failed, pls check";
            _sm_state = VmStateMgrType::ERROR;
            return;
        }

        LOG_INFO << "INIT_DONE -> OPERATIONAL";
        _sm_state = VmStateMgrType::OPERATIONAL;
        _broadcaster.Broadcast(ara::sm::AppMStateType::APPM_OPERATIONAL);
    };
    _event_helper.PostTask(task);
}

void VmStateMgr::PowerStateNotify(pm::StateNotifyType state_notify_type)
{
    if (state_notify_type != pm::StateNotifyType::APP_SHUTDOWN_START) {
        return;
    }

    auto task = [this] () -> void
    {
        if (_sm_state != VmStateMgrType::OPERATIONAL
            && _sm_state != VmStateMgrType::INIT_DONE) {
            LOG_ERROR << "expect state: INIT_DONE / sOPERATIONAL, but actual: " << _sm_state << ", pls check";
            return;
        }

        NvDvmsStatus result = nvdvms_set_vm_state(NVDVMS_DEINIT_PREPARE);
        if (result != NvDvmsSuccess) {
            LOG_ERROR << "nvdvms_set_vm_state(NVDVMS_DEINIT_PREPARE) call failed with error:" << result;
            _sm_state = VmStateMgrType::ERROR;
            return;
        }

        bool ret = waitForStates({NVDVMS_DEINIT_PREPARE}, _retry, _sleep);
        if (false == ret) {
            LOG_ERROR << "enter NVDVMS_DEINIT_PREPARE failed, pls check";
            _sm_state = VmStateMgrType::ERROR;
            return;
        }

        LOG_INFO << "OPERATIONAL -> DEINIT_PREPARE";
        _sm_state = VmStateMgrType::DEINIT_PREPARE;
        _broadcaster.Broadcast(ara::sm::AppMStateType::APPM_DEINIT_PREPARE);
    };
    _event_helper.PostTask(task);
}

bool VmStateMgr::waitForStates(const std::vector<NvDvmsState> &expected_states, const uint32_t retry, const uint32_t sleep)
{
    NvDvmsState state = NVDVMS_MIN;

    uint32_t counter = 0;

    while (counter < retry) {
        NvDvmsStatus result = nvdvms_get_vm_state(&state);
        if (result != NvDvmsSuccess) {
            LOG_ERROR << "nvdvms_get_vm_state call failed with error:" << result;
            _sm_state = VmStateMgrType::ERROR;
            return false;
        } else {
            auto iter = std::find(expected_states.begin(), expected_states.end(), state);
            if (iter != expected_states.end()) {
                LOG_INFO << "vm state already in state: " << state;
                return true;
            }
        }

        counter++;
        std::this_thread::sleep_for(std::chrono::milliseconds(sleep));
    }

    LOG_ERROR << "waitForState() wait state TIMEOUT, current nv state:" << state;

    return false;
}

}  // namespace vm
}  // namespace stm
