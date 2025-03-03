#ifndef VM_INCLUDE_VM_STATE_MGR_HPP
#define VM_INCLUDE_VM_STATE_MGR_HPP

#include "nvdvms_types.h"
#include "launch/IAppMStateBroadcaster.hpp"
#include "IStartupPhaseNotifier.hpp"
#include "EventHelper.hpp"
#include "pm/IPowerStateObserver.hpp"
#include "ecu_state/EcuState_Enum.hpp"
#include "pm/IAppInitDoneNotifier.hpp"

namespace stm
{
namespace vm
{
class VmStateMgr : public pm::IPowerStateObserver, public pm::IAppInitDoneNotifier
{
public:
    enum class VmStateMgrType : uint16_t
    {
        INITIALIZING,
        INIT_DONE,
        OPERATIONAL,
        DEINIT_PREPARE,
        ERROR
    };

    VmStateMgr(
        msg_loop::EventHelper &event_helper,
        launch::IAppMStateBroadcaster &broadcaster,
        uint32_t retry = 100,
        uint32_t sleep = 100);

    VmStateMgr(VmStateMgr const &) = delete;
    VmStateMgr &operator = (VmStateMgr const &) = delete;
    VmStateMgr(VmStateMgr &&) = delete;
    VmStateMgr &operator = (VmStateMgr &&) = delete;

    ~VmStateMgr();

    void Run();

    void AppInitPhaseFinished(ecu::SysModeType sys_mode) override;

    void SetStartupPhaseNotifier(IStartupPhaseNotifier *startup_phase_notifier);

    void PowerStateNotify(pm::StateNotifyType state_notify_type) override;

private:

    bool isAllowedToEnterOperationalState(ecu::SysModeType sys_mode) const;

    /// @brief used to wait for the state reached
    /// @param[in] expected_states: expected states
    /// @param[in] retry: wait times
    /// @param[in] sleep: sleep time between wait
    /// @return true if expected state reached    
    bool waitForStates(const std::vector<NvDvmsState> &expected_states, const uint32_t retry, const uint32_t sleep);

    void enterInitDone();

private:
    msg_loop::EventHelper &_event_helper;
    bool _operational_state_disable_test_flag;
    VmStateMgrType _sm_state;
    launch::IAppMStateBroadcaster &_broadcaster;
    IStartupPhaseNotifier *_startup_phase_notifier{nullptr};
    const uint32_t _retry;
    const uint32_t _sleep;
};

using VmStateMgrType = VmStateMgr::VmStateMgrType;
inline std::ostream& operator<<(std::ostream& out, const VmStateMgrType& value)
{
    static std::map<VmStateMgr::VmStateMgrType, std::string> strCodeMap = /*PRQA S 2328*/
    {
        {VmStateMgrType::INITIALIZING            , "VMMGR_STATE_INIT"                   },
        {VmStateMgrType::INIT_DONE               , "VMMGR_STATE_INIT_DONE"              },
        {VmStateMgrType::OPERATIONAL             , "VMMGR_STATE_OPERATIONAL"            },
        {VmStateMgrType::DEINIT_PREPARE          , "VMMGR_STATE_DEINIT_PREPARE"         },
        {VmStateMgrType::ERROR                   , "VMMGR_STATE_ERROR"                  },
    };

    if (strCodeMap.count(value) == 0UL) {
        std::ostringstream converter;
        converter << static_cast<int>(value); /*PRQA S 2427*/
        out << ("Unknown VmStateMgrType:" + converter.str());
    } else {
        out << strCodeMap[value];
    }
    return out;
}
}  // namespace vm
}  // namespace stm


#endif // VM_INCLUDE_VM_STATE_MGR_HPP
