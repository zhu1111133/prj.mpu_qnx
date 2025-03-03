#include <array>
#include <map>
#include <thread>

#define STM_LOG_CONTEXT FGM

#include "fgm/ifunctiongroup.hpp"
#include "logging.hpp"
#include "processconfig.hpp"
#include "stringutils.hpp"

#include "fsmmachinefgimpl.hpp"
#include "global_config.hpp"
#include "evt/message_fgm.hpp"

namespace stm
{
namespace fgm
{
const std::map<std::string, fsmmachinefg::FsmEvent> CFsmMachineFgImpl::m_state2requestEvent
{
    {FunctionGroupMachineFGState::SHUTDOWN,     fsmmachinefg::FsmEvent::evRequestShutdown},
    {FunctionGroupMachineFGState::SHUTDOWNOS,   fsmmachinefg::FsmEvent::evRequestShutdownOS}
};

const std::map<std::string, std::array<fsmmachinefg::FsmEvent, 2>> CFsmMachineFgImpl::m_state2resultEvent
{
    {
        FunctionGroupMachineFGState::SHUTDOWN,
        {
            fsmmachinefg::FsmEvent::evSetStateSuccessShutdown,
            fsmmachinefg::FsmEvent::evSetStateFailedShutdown
        }
    },

    {
        FunctionGroupMachineFGState::SHUTDOWNOS,
        {
            fsmmachinefg::FsmEvent::evSetStateSuccessShutdownOS,
            fsmmachinefg::FsmEvent::evSetStateFailedShutdownOS
        }
    }
};

CFsmMachineFgImpl::CFsmMachineFgImpl(msg_loop::EventHelper &event_helper, CIFunctionGroup &func_group)
: fsmmachinefg::FsmBehaviour()
, _event_helper(event_helper)
, _func_group(func_group)
, m_shutdownType{EShutdownTriggerType::kNone}
{
    fsmmachinefg::Fsm* fsm{nullptr};

    if (fsmmachinefg::Fsm::createFSM(&fsm, this)) {
        _fsm.reset(fsm);
    } else {
        LOG_WARN << "Failed to initialize FSM";
    }
}

const char* CFsmMachineFgImpl::getCurrentState() const
{
    if (_fsm) {
        return _fsm->getStateName();
    } else {
        return "";
    }
}

void CFsmMachineFgImpl::acceptEvent(const uint64_t event, const std::string &fg_state) const
{

    if (_fsm == nullptr) {
        return;
    }

    switch (event)
    {
    case evt::EV_EH_SET_FG_STATE:
    {
        LOG_DEBUG << "current state: " << getCurrentState();

        if (fg_state.empty()) {
            LOG_ERROR << "Event is skipped";
            return;
        }

        const auto iter = getRequestEventMap().find(fg_state);
        if (iter == getRequestEventMap().end()) {
            LOG_ERROR << "Unknown state: " << quote(fg_state);
            return;
        }

        _fsm->acceptEvent(iter->second, nullptr); 
    }
    break;

    case evt::EV_FGM_SET_FG_STATE_SUCCESS:
    case evt::EV_FGM_SET_FG_STATE_FAIL:
    {
        const auto iter = getResultEventMap().find(fg_state);
        if (iter == getResultEventMap().end()) {
            LOG_ERROR << "Unknown state: " << quote(fg_state);
            return;
        }

        // Depending on whether the event is success or not, we take the first event or the second.
        const bool success = (evt::EV_FGM_SET_FG_STATE_SUCCESS == event);
        _fsm->acceptEvent(iter->second[success ? 0UL : 1UL], nullptr);
    }
    break;
    default:
    {
         break;
    }
    }
}

void CFsmMachineFgImpl::entryMachineFgPrepareShutdown(void* pArg)
{
    std::ignore = pArg;
    _func_group.setState(FunctionGroupMachineFGState::SHUTDOWN);
}

void CFsmMachineFgImpl::entryMachineFgShutdownOS(void* pArg)
{
    std::ignore = pArg;
    _func_group.setState(FunctionGroupMachineFGState::SHUTDOWNOS);
}

}  // namespace fgm
}  // namespace stm

