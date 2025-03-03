#define STM_LOG_CONTEXT ALL
#include "logging.hpp"


#include "fgm/ifunctiongroup.hpp"
#include "processconfig.hpp"
#include "stringutils.hpp"

#include <array>
#include <map>
#include <thread>

#include "fsmsysmodefgimpl.hpp"
#include "fsmsysmodefgplugin.hpp"
#include "evt/message_fgm.hpp"
#include "global_config.hpp"

namespace stm{
namespace fgm{

const std::map<std::string, fsmsysmodefg::FsmEvent> CFsmSysModeFgImpl::m_state2requestEvent = {
    {"On", fsmsysmodefg::FsmEvent::evSetSysModeFgOn},
    {"HIL", fsmsysmodefg::FsmEvent::evSetSysModeFgHIL},
    {"HOL", fsmsysmodefg::FsmEvent::evSetSysModeFgHOL},
    {"SWUpdate", fsmsysmodefg::FsmEvent::evSetSysModeFgSWUpdate},
    {"DV", fsmsysmodefg::FsmEvent::evSetSysModeFgDV},
    {"CF", fsmsysmodefg::FsmEvent::evSetSysModeFgCF},
    {"EOL", fsmsysmodefg::FsmEvent::evSetSysModeFgEOL},
    {"RCM", fsmsysmodefg::FsmEvent::evSetSysModeFgRCM},
    {"Off", fsmsysmodefg::FsmEvent::evSetSysModeFgOff},
    {"Verify", fsmsysmodefg::FsmEvent::evSetSysModeFgVerify},
    {"Calibrate", fsmsysmodefg::FsmEvent::evSetSysModeFgCalibrate}};

const std::map<std::string, std::array<fsmsysmodefg::FsmEvent, 2>> CFsmSysModeFgImpl::m_state2resultEvent = {
    {"Off", {fsmsysmodefg::FsmEvent::evSetStateSuccessOff, fsmsysmodefg::FsmEvent::evSetStateFailedOff}},
    {"On", {fsmsysmodefg::FsmEvent::evSetStateSuccessOn, fsmsysmodefg::FsmEvent::evSetStateFailedOn}},
    {"HIL", {fsmsysmodefg::FsmEvent::evSetStateSuccessHIL, fsmsysmodefg::FsmEvent::evSetStateFailedHIL}},
    {"HOL", {fsmsysmodefg::FsmEvent::evSetStateSuccessHOL, fsmsysmodefg::FsmEvent::evSetStateFailedHOL}},
    {"SWUpdate", {fsmsysmodefg::FsmEvent::evSetStateSuccessSWUpdate, fsmsysmodefg::FsmEvent::evSetStateFailedSWUpdate}},
    {"DV", {fsmsysmodefg::FsmEvent::evSetStateSuccessDV, fsmsysmodefg::FsmEvent::evSetStateFailedDV}},
    {"CF", {fsmsysmodefg::FsmEvent::evSetStateSuccessCF, fsmsysmodefg::FsmEvent::evSetStateFailedCF}},
    {"EOL", {fsmsysmodefg::FsmEvent::evSetStateSuccessEOL, fsmsysmodefg::FsmEvent::evSetStateFailedEOL}},
    {"RCM", {fsmsysmodefg::FsmEvent::evSetStateSuccessRCM, fsmsysmodefg::FsmEvent::evSetStateFailedRCM}},
    {"Calibrate", {fsmsysmodefg::FsmEvent::evSetStateSuccessCalibrate, fsmsysmodefg::FsmEvent::evSetStateFailedCalibrate}},
    {"Verify", {fsmsysmodefg::FsmEvent::evSetStateSuccessVerify, fsmsysmodefg::FsmEvent::evSetStateFailedVerify}},
    {"Invalid", {fsmsysmodefg::FsmEvent::evSetStateFailed, fsmsysmodefg::FsmEvent::evSetStateFailed}}};

CFsmSysModeFgImpl::CFsmSysModeFgImpl(msg_loop::EventHelper &event_helper, CIFunctionGroup& f_fg)
    : fsmsysmodefg::FsmBehaviour()
    , _event_helper(event_helper)
    , m_fg(f_fg)
{
    fsmsysmodefg::Fsm* fsm{nullptr};
    if (fsmsysmodefg::Fsm::createFSM(&fsm, this))
    {
        m_fsm.reset(fsm);
    }
    else
    {
         LOG_WARN << "Failed to initialize FSM";
    }
}

const char* CFsmSysModeFgImpl::getCurrentState() const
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

void CFsmSysModeFgImpl::acceptEvent(const uint64_t f_event, const std::string& f_data) const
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

void CFsmSysModeFgImpl::requestSetStateOn(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(FunctionGroupSysModeFGState::ON);
}

void CFsmSysModeFgImpl::requestSetStateHIL(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(FunctionGroupSysModeFGState::HIL);
}

void CFsmSysModeFgImpl::requestSetStateHOL(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(FunctionGroupSysModeFGState::HOL);
}

void CFsmSysModeFgImpl::requestSetStateSWUpdate(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(FunctionGroupSysModeFGState::SWUPDATE);
}

void CFsmSysModeFgImpl::requestSetStateDV(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(FunctionGroupSysModeFGState::DV);
}

void CFsmSysModeFgImpl::requestSetStateCF(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(FunctionGroupSysModeFGState::CF);
}

void CFsmSysModeFgImpl::requestSetStateEOL(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(FunctionGroupSysModeFGState::EOL);
}

void CFsmSysModeFgImpl::requestSetStateRCM(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(FunctionGroupSysModeFGState::RCM);
}

void CFsmSysModeFgImpl::requestSetStateOff(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(FunctionGroupCommon::OFF);
}

void CFsmSysModeFgImpl::requestSetStateVerify(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(FunctionGroupSysModeFGState::VERIFY);
}

void CFsmSysModeFgImpl::requestSetStateCalibrate(void* pArg)
{
    std::ignore = pArg;
    LOG_DEBUG;
    m_fg.setState(FunctionGroupSysModeFGState::CALIBRATE);
}

}  // namespace fgm
}  // namespace stm

