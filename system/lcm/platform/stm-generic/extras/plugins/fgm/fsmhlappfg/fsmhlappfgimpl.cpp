#include <array>
#include <map>
#include <thread>

#define STM_LOG_CONTEXT ALL

#include "logging.hpp"


#include "fgm/ifunctiongroup.hpp"
#include "processconfig.hpp"
#include "stringutils.hpp"

#include "fsmhlappfgimpl.hpp"
#include "fsmhlappfgplugin.hpp"
#include "evt/message_fgm.hpp"
#include "global_config.hpp"

namespace stm{
namespace fgm{

const std::map<std::string, fsmhlappfg::FsmEvent> CFsmHlAppFgImpl::m_state2requestEvent = {
    {"On", fsmhlappfg::FsmEvent::evSetHlAppFgOn},
    {"HIL", fsmhlappfg::FsmEvent::evSetHlAppFgHIL},
    {"HOL", fsmhlappfg::FsmEvent::evSetHlAppFgHOL},
    {"SWUpdate", fsmhlappfg::FsmEvent::evSetHlAppFgSWUpdate},
    {"DV", fsmhlappfg::FsmEvent::evSetHlAppFgDV},
    {"CF", fsmhlappfg::FsmEvent::evSetHlAppFgCF},
    {"EOL", fsmhlappfg::FsmEvent::evSetHlAppFgEOL},
    {"RCM", fsmhlappfg::FsmEvent::evSetHlAppFgRCM},
    {"Off", fsmhlappfg::FsmEvent::evSetHlAppFgOff},
    {"Verify", fsmhlappfg::FsmEvent::evSetHlAppFgVerify},
    {"Calibrate", fsmhlappfg::FsmEvent::evSetHlAppFgCalibrate}};

const std::map<std::string, std::array<fsmhlappfg::FsmEvent, 2>> CFsmHlAppFgImpl::m_state2resultEvent = {
    {"Off", {fsmhlappfg::FsmEvent::evSetStateSuccessOff, fsmhlappfg::FsmEvent::evSetStateFailedOff}},
    {"On", {fsmhlappfg::FsmEvent::evSetStateSuccessOn, fsmhlappfg::FsmEvent::evSetStateFailedOn}},
    {"HIL", {fsmhlappfg::FsmEvent::evSetStateSuccessHIL, fsmhlappfg::FsmEvent::evSetStateFailedHIL}},
    {"HOL", {fsmhlappfg::FsmEvent::evSetStateSuccessHOL, fsmhlappfg::FsmEvent::evSetStateFailedHOL}},
    {"SWUpdate", {fsmhlappfg::FsmEvent::evSetStateSuccessSWUpdate, fsmhlappfg::FsmEvent::evSetStateFailedSWUpdate}},
    {"DV", {fsmhlappfg::FsmEvent::evSetStateSuccessDV, fsmhlappfg::FsmEvent::evSetStateFailedDV}},
    {"CF", {fsmhlappfg::FsmEvent::evSetStateSuccessCF, fsmhlappfg::FsmEvent::evSetStateFailedCF}},
    {"EOL", {fsmhlappfg::FsmEvent::evSetStateSuccessEOL, fsmhlappfg::FsmEvent::evSetStateFailedEOL}},
    {"RCM", {fsmhlappfg::FsmEvent::evSetStateSuccessRCM, fsmhlappfg::FsmEvent::evSetStateFailedRCM}},
    {"Calibrate", {fsmhlappfg::FsmEvent::evSetStateSuccessCalibrate, fsmhlappfg::FsmEvent::evSetStateFailedCalibrate}},
    {"Verify", {fsmhlappfg::FsmEvent::evSetStateSuccessVerify, fsmhlappfg::FsmEvent::evSetStateFailedVerify}},
    {"Invalid", {fsmhlappfg::FsmEvent::evSetStateFailed, fsmhlappfg::FsmEvent::evSetStateFailed}}};

CFsmHlAppFgImpl::CFsmHlAppFgImpl(msg_loop::EventHelper &event_helper, CIFunctionGroup& f_fg)
    : fsmhlappfg::FsmBehaviour()
    , _event_helper(event_helper)
    , m_fg(f_fg)
{
    fsmhlappfg::Fsm* fsm{nullptr};

    if (fsmhlappfg::Fsm::createFSM(&fsm, this))  // must true
    {
        m_fsm.reset(fsm);
    }
    else
    {
        LOG_WARN << "Failed to initialize FSM";
    }
}

const char* CFsmHlAppFgImpl::getCurrentState() const
{
    if (m_fsm)
    {
        return m_fsm->getStateName();
    }
    else
    {
        return "";
    }
}

void CFsmHlAppFgImpl::acceptEvent(const uint64_t f_event, const std::string& f_data) const
{
    switch (f_event)
    {
    case evt::EV_EH_SET_FG_STATE:
    {
        LOG_DEBUG << " current state: " + quote(getCurrentState());

        if (!f_data.empty())
        {
            const auto it = getRequestEventMap().find(f_data);
            if (it != getRequestEventMap().end())
            {
                if (m_fsm)
                {
                    m_fsm->acceptEvent(it->second, nullptr);
                }
            }
            else
            {
                LOG_WARN << "Unknown state: " << quote(f_data);
            }
        }
        else
        {
            LOG_DEBUG << "Event is skipped";
        }
    }
    break;

    case evt::EV_FGM_SET_FG_STATE_SUCCESS:
    case evt::EV_FGM_SET_FG_STATE_FAIL:
    {
        const auto it = getResultEventMap().find(f_data);
        if (it != getResultEventMap().end())
        {
            // Depending on whether the event is success or not, we take the first event or the second.
            const bool success = (evt::EV_FGM_SET_FG_STATE_SUCCESS == f_event);
            if (m_fsm)
            {
                m_fsm->acceptEvent(it->second[success ? 0UL : 1UL], nullptr);
            }
        }
        else
        {
            LOG_WARN << "Unknown state: " << quote(f_data);
        }
    }
    break;

    default:
    {
         break;
    }
    }
}

void CFsmHlAppFgImpl::requestSetStateOn(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(FunctionGroupHlAppFGState::ON);
}

void CFsmHlAppFgImpl::requestSetStateHIL(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(FunctionGroupHlAppFGState::HIL);
}

void CFsmHlAppFgImpl::requestSetStateHOL(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(FunctionGroupHlAppFGState::HOL);
}

void CFsmHlAppFgImpl::requestSetStateSWUpdate(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(FunctionGroupHlAppFGState::SWUPDATE);
}

void CFsmHlAppFgImpl::requestSetStateDV(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(FunctionGroupHlAppFGState::DV);
}

void CFsmHlAppFgImpl::requestSetStateCF(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(FunctionGroupHlAppFGState::CF);
}

void CFsmHlAppFgImpl::requestSetStateEOL(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(FunctionGroupHlAppFGState::EOL);
}

void CFsmHlAppFgImpl::requestSetStateRCM(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(FunctionGroupHlAppFGState::RCM);
}

void CFsmHlAppFgImpl::requestSetStateOff(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(FunctionGroupCommon::OFF);
}

void CFsmHlAppFgImpl::requestSetStateVerify(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(FunctionGroupHlAppFGState::VERIFY);
}

void CFsmHlAppFgImpl::requestSetStateCalibrate(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(FunctionGroupHlAppFGState::CALIBRATE);
}

}  // namespace fgm
}  // namespace stm

