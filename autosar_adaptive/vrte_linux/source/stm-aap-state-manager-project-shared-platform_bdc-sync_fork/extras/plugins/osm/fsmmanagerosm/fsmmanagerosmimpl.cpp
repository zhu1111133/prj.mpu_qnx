//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/osm/fsmmanagerosm/fsmmanagerosmimpl.cpp
/// @brief     State machine implementation for OSM plugin (implementation)
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
/// @image     html  ./plugins/osm/fsmmanagerosm/smcosmvrte.png "statemachine OperationalState_VRTE"
/// @image     latex ./plugins/osm/fsmmanagerosm/smcosmvrte.png "statemachine OperationalState_VRTE"
//
//=============================================================================

#define STM_LOG_CONTEXT OSM
#include "bosch/vrte/stm/logging.hpp"

#include "fsmmanagerosmimpl.hpp"

#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/osm/ioperationalstatemanager.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

// We include configmanagerproject.hpp instead of iconfigmanager.hpp, because
// it has constants containing the parameter names.
#include "bosch/vrte/stm/ecucfg/configmanagerproject.hpp"

#include <map>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace osm
{

const std::map<std::string, smcosmvrte::FsmEvent> g_machinefgState2event = {
    {CreateFGRequestData({"MachineFG"}, "Restart"), smcosmvrte::FsmEvent::evRestart},
    {CreateFGRequestData({"MachineFG"}, "Shutdown"), smcosmvrte::FsmEvent::evShutdown}};

const std::map<std::string, smcosmvrte::FsmEvent> g_machinefgState2requestEvent = {
    {std::string("Restart"), smcosmvrte::FsmEvent::evReqRestart},
    {std::string("Shutdown"), smcosmvrte::FsmEvent::evReqShutdown}};

const std::map<uint64_t, smcosmvrte::FsmEvent> g_external2internal = {
    {EV_OSM_FSM_UCM_ACTIVITY_TIMEOUT, smcosmvrte::FsmEvent::evUCMActivityTimeOut},
    {EV_CM_ALL_COMP_OSM_PREPARE_SHUTDOWN, smcosmvrte::FsmEvent::evAllCmpPreparedShutdown},
    {EV_OSM_FSM_PREPARE_SHUTDOWN_TIMEOUT, smcosmvrte::FsmEvent::evPrepareShutdownTimeout},
    {EV_EH_OSM_REQUEST_STATE_CALIBRATE, smcosmvrte::FsmEvent::evRequestStateCalibrate},
    {EV_EH_OSM_REQUEST_STATE_DIAGNOSTIC, smcosmvrte::FsmEvent::evRequestStateDiagnostic},
    {EV_EH_OSM_REQUEST_STATE_RUN, smcosmvrte::FsmEvent::evRequestStateRun},
    {EV_EH_START_UPDATE, smcosmvrte::FsmEvent::evStartUpdateRequest},
    {EV_EH_STOP_UPDATE, smcosmvrte::FsmEvent::evStopUpdateRequest},
    {EV_EH_RESET_MACHINE_SET_FG_STATE, smcosmvrte::FsmEvent::evReqRstMachineFromUpdate},
    {EV_EH_OSM_REQUEST_STATE_DIAGNOSTICRESET, smcosmvrte::FsmEvent::evReqDiagnosticReset},
    {EV_EH_ECURR_EXEC_RESET_DONE, smcosmvrte::FsmEvent::evReqDiagnosticResetDone},
    {EV_FGM_INITIAL_MACHINESTATE_TRANSITION_SUCCESS, smcosmvrte::FsmEvent::evMachineStateStartup}};

CFsmManagerOsmImpl::CFsmManagerOsmImpl(eh::CIEventHandler&            f_eh,
                                       CIOperationalStateManager&     f_osm,
                                       const ecucfg::CIConfigManager& f_ecucfg)
    : smcosmvrte::FsmBehaviour()
    , m_eh(f_eh)
    , m_osm(f_osm)
    , m_prepareShutdownTimeoutThread("OSM_TimeoutThread_Ref", "Prepare_Shutdown_Timeout")
    , m_preventShutdownTimeoutThread("OSM_TimeoutThread_Ref", "Prevent_Shutdown_Timeout")
    , m_delayShutdownTimeoutThread("OSM_TimeoutThread_Ref", "Delay_Shutdown_Timeout")
{
    smcosmvrte::Fsm* fsm{nullptr};

    if (smcosmvrte::Fsm::createFSM(&fsm, this))
    {
        m_fsm.reset(fsm);
    }
    else
    {
        LOG_WARN() << "Failed to initialize FSM";
    }

    m_prepareShutdownTimeout = f_ecucfg.getDuration(ecucfg::PREPARESHUTDOWN_TO_SHUTDOWN_TIMEOUT_DURATION_PARAMETER_NAME,
                                                    m_prepareShutdownTimeout);
    m_preventShutdownTimeout =
        f_ecucfg.getDuration(ecucfg::SHUTDOWN_PREVENTION_TIMEOUT_PARAMETER_NAME, m_preventShutdownTimeout);
    m_afterRunTimeout = f_ecucfg.getDuration(ecucfg::AFTERRUN_TIMER_PARAMETER_NAME, m_afterRunTimeout);
}

std::string CFsmManagerOsmImpl::getCurrentState() const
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

void CFsmManagerOsmImpl::handleSetFgState(const uint64_t f_event, const std::string& f_data)
{
    std::vector<std::string> fgNames;
    std::string              state;
    if (!ParseFGRequestData(f_data, fgNames, state))
    {
        LOG_ERROR() << "Could not parse " << quote(f_data);
        return;
    }

    if (InList("MachineFG", fgNames))
    {
        auto it = g_machinefgState2requestEvent.find(state);
        if (it == g_machinefgState2requestEvent.end())
        {
            LOG_WARN() << "Ignoring " << m_eh.getEventInfo(f_event, f_data) << ", because request state "
                       << quote(state) << " is not supported.";
            return;
        }

        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);

        if (!m_rapidShutdown)
        {
            auto ret = m_delayShutdownTimeoutThread.start(m_afterRunTimeout, [this, state, it]() {
                LOG_DEBUG() << "System will " << state << " when the afterrun timeout elapses.";
                if (m_fsm)
                {
                    m_fsm->acceptEvent(it->second, nullptr);
                }
            });
            if (!ret)
            {
                LOG_ERROR() << "Failed to start shutdown delay thread.";
            }
        }
        else
        {
            if (m_fsm)
            {
                m_fsm->acceptEvent(it->second, nullptr);
            }
        }
    }
}

void CFsmManagerOsmImpl::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    switch (f_event)
    {
    case EV_EH_SET_FG_STATE:
    {
        handleSetFgState(f_event, f_data);
    }
    break;

    case EV_EH_ECUERS_REQUEST:
    {
        if (f_data == "1")
        {
            m_rapidShutdown = true;
            m_eh.acceptEvent(EV_OSM_ECUERS_ACCEPTED, f_data);
        }
        else if (f_data == "0")
        {
            m_rapidShutdown = false;
            m_eh.acceptEvent(EV_OSM_ECUERS_ACCEPTED, f_data);
        }
        else
        {
            m_eh.acceptEvent(EV_OSM_ECUERS_REJECTED, std::string("ResetTypeNotSupported"));
        }
    }
    break;

    case EV_FGM_SET_FG_STATE_SUCCESS:
    {
        auto it = g_machinefgState2event.find(f_data);
        if (it != g_machinefgState2event.end())
        {
            if (m_fsm)
            {
                LOG_DEBUG() << strevent(f_event, f_data);
                m_fsm->acceptEvent(it->second, nullptr);
            }
        }
    }
    break;

    case EV_EH_DIAG_ACTIVITY_ACTIVE:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data) << " Diagnostic is activated.";
        m_diagActivity = true;
    }
    break;

    case EV_EH_DIAG_ACTIVITY_INACTIVE:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data) << " Diagnostic is deactivated.";
        m_diagActivity = false;
    }
    break;

    default:
    {
        auto it = g_external2internal.find(f_event);
        if (it != g_external2internal.end())
        {
            if (m_fsm)
            {
                LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data) << " -> " << static_cast<int>(it->second);
                m_fsm->acceptEvent(it->second, nullptr);
            }
        }
    }
    break;
    }
}

void CFsmManagerOsmImpl::EntryInit(void* pArg)
{
    static_cast<void>(pArg);
    LOG_INFO() << "OSM INIT state entry";
}

void CFsmManagerOsmImpl::EntryPrepare_Shutdown(void* pArg)
{
    static_cast<void>(pArg);
    LOG_INFO() << "OSM PREPARE_SHUTDOWN state entry";

    // Start timeout to make sure that we proceed to state SHUTDOWN in case
    // we get stuck in PREPARE_SHUTDOWN for too long.
    auto ret = m_prepareShutdownTimeoutThread.start(m_prepareShutdownTimeout, [this]() {
        LOG_INFO() << "PREPARE_SHUTDOWN timeout activated (" << m_prepareShutdownTimeout.count()
                   << " ms). "
                      "Trying to proceed to SHUTDOWN state by sending EV_OSM_FSM_PREPARE_SHUTDOWN_TIMEOUT.";
        acceptEvent(EV_OSM_FSM_PREPARE_SHUTDOWN_TIMEOUT, std::string());
    });
    if (!ret)
    {
        LOG_ERROR() << "Failed to start shutdown prepare timeout thread.";
    }
}

void CFsmManagerOsmImpl::EntryRun(void* pArg)
{
    static_cast<void>(pArg);
    LOG_INFO() << "OSM RUN state entry";
    m_eh.acceptEvent(EV_OSM_RUN_REACHED);
}

void CFsmManagerOsmImpl::EntryCalibrate(void* pArg)
{
    static_cast<void>(pArg);
    LOG_INFO() << "OSM CALIBRATE state entry";
    m_eh.acceptEvent(EV_OSM_STATE_CALIBRATE_REACHED);
    /* RULECHECKER_comment(2, 1, check_underlying_cvalue_conversion,
       "False positive: vector initialization list, see PWI #39591", false); */
    m_eh.acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "Calibrate"));
}

void CFsmManagerOsmImpl::EntryDiagnostic(void* pArg)
{
    static_cast<void>(pArg);
    LOG_INFO() << "OSM DIAGNOSTIC state entry";
    m_eh.acceptEvent(EV_OSM_STATE_DIAGNOSTIC_REACHED);
}

void CFsmManagerOsmImpl::EntryDiagnosticReset(void* pArg)
{
    static_cast<void>(pArg);
    LOG_INFO() << "OSM DIAGNOSTIC RESET state entry";
    m_eh.acceptEvent(EV_OSM_STATE_DIAGNOSTICRESET_REACHED);
    m_eh.acceptEvent(EV_OSM_REQUEST_RESET_OK);
}

void CFsmManagerOsmImpl::EntryShutdown(void* pArg)
{
    static_cast<void>(pArg);
    LOG_INFO() << "OSM SHUTDOWN state entry";
}

void CFsmManagerOsmImpl::EntryUpdate(void* pArg)
{
    static_cast<void>(pArg);
    LOG_INFO() << "OSM UPDATE state entry";
    m_eh.acceptEvent(EV_OSM_START_UPDATE_OK);
    m_eh.acceptEvent(EV_OSM_UPDATE_REACHED);
}

void CFsmManagerOsmImpl::ExitInit(void* pArg)
{
    static_cast<void>(pArg);
}

void CFsmManagerOsmImpl::ExitPrepare_Shutdown(void* pArg)
{
    static_cast<void>(pArg);
    LOG_DEBUG() << "Exit PREPARE_SHUTDOWN state";
    m_prepareShutdownTimeoutThread.abort();
}

void CFsmManagerOsmImpl::ExitRun(void* pArg)
{
    static_cast<void>(pArg);
    LOG_DEBUG() << "Exit RUN state";
}

void CFsmManagerOsmImpl::ExitUpdate(void* pArg)
{
    static_cast<void>(pArg);
    LOG_INFO() << "Reset the shutdown prevention, shutdown is allowed";
    m_preventShutdownTimeoutThread.abort();
    m_eh.acceptEvent(EV_OSM_UPDATE_EXIT);
}

void CFsmManagerOsmImpl::ExitCalibrate(void* pArg)
{
    static_cast<void>(pArg);
    LOG_DEBUG() << "Exit CALIBRATE state";
    /* RULECHECKER_comment(2, 1, check_underlying_cvalue_conversion,
       "False positive: vector initialization list, see PWI #39591", false); */
    m_eh.acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "On"));
}

void CFsmManagerOsmImpl::ExitDiagnostic(void* pArg)
{
    static_cast<void>(pArg);
    LOG_DEBUG() << "Exit DIAGNOSTIC state";
}

void CFsmManagerOsmImpl::ExitDiagnosticReset(void* pArg)
{
    static_cast<void>(pArg);
    LOG_DEBUG() << "Exit DIAGNOSTIC RESET state";
}

void CFsmManagerOsmImpl::vActivateUCMActivity(void* pArg)
{
    static_cast<void>(pArg);
    LOG_DEBUG() << "UCM is activated";
    m_ucmActivity = true;
}

void CFsmManagerOsmImpl::vDeactivateUCMActivity(void* pArg)
{
    static_cast<void>(pArg);
    LOG_DEBUG() << "UCM is de-activated";
    m_ucmActivity = false;
}

void CFsmManagerOsmImpl::vPointOfNoReturnReached(void* pArg)
{
    static_cast<void>(pArg);
    LOG_INFO() << "PONR = TRUE";
    m_ponr = true;

    /* RULECHECKER_comment(2, 1, check_underlying_cvalue_conversion,
       "False positive: vector initialization list, see PWI #39591", false); */
    m_eh.acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"DefaultFG"}, "Off"));
    /* RULECHECKER_comment(2, 1, check_underlying_cvalue_conversion,
       "False positive: vector initialization list, see PWI #39591", false); */
    m_eh.acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"PlatformFG"}, "Off"));
    m_eh.acceptEvent(EV_OSM_POINT_OF_NO_RETURN_REACHED);
}

void CFsmManagerOsmImpl::vPrepareShutdownEntered(void* pArg)
{
    static_cast<void>(pArg);
    LOG_DEBUG() << "Enter PREPARE_SHUTDOWN state";
    m_eh.acceptEvent(EV_OSM_PREPARE_SHUTDOWN_ENTERED);
}

void CFsmManagerOsmImpl::vPrepareShutdownReached(void* pArg)
{
    static_cast<void>(pArg);
    LOG_DEBUG() << "Reach PREPARE_SHUTDOWN state";
    m_eh.acceptEvent(EV_OSM_PREPARE_SHUTDOWN_REACHED);
}

void CFsmManagerOsmImpl::vRunEntered(void* pArg)
{
    static_cast<void>(pArg);
    LOG_DEBUG() << "Enter RUN state";
    m_eh.acceptEvent(EV_OSM_RUN_ENTERED);
}

void CFsmManagerOsmImpl::vShutdownEntered(void* pArg)
{
    static_cast<void>(pArg);
    LOG_DEBUG() << "Enter SHUTDOWN state";
    /* RULECHECKER_comment(2, 1, check_underlying_cvalue_conversion,
       "False positive: vector initialization list, see PWI #39591", false); */
    m_eh.acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"MachineFG"}, "Shutdown_Entered"));
    m_eh.acceptEvent(EV_OSM_SHUTDOWN_ENTERED);
}

void CFsmManagerOsmImpl::vShutdownReached(void* pArg)
{
    static_cast<void>(pArg);
    LOG_DEBUG() << "Reach SHUTDOWN state";
    /* RULECHECKER_comment(2, 1, check_underlying_cvalue_conversion,
       "False positive: vector initialization list, see PWI #39591", false); */
    m_eh.acceptEvent(EV_EH_SET_FG_STATE, CreateFGRequestData({"MachineFG"}, "Shutdown_Reached"));
    m_eh.acceptEvent(EV_OSM_SHUTDOWN_REACHED);  // @todo: whats the difference to EV_OSM_SHUTDOWN_REACHED_TRUE?
    m_eh.acceptEvent(EV_OSM_SHUTDOWN_REACHED_TRUE);
}

void CFsmManagerOsmImpl::vUpdateEntered(void* pArg)
{
    static_cast<void>(pArg);
    LOG_DEBUG() << "Enter UPDATE state";
    m_eh.acceptEvent(EV_OSM_UPDATE_ENTERED);
    m_eh.acceptEvent(EV_OSM_FSM_UCM_DOMAIN_INFO_SW_UPDATE);
}

void CFsmManagerOsmImpl::vCalibrateEntered(void* pArg)
{
    static_cast<void>(pArg);
    LOG_DEBUG() << "Enter CALIBRATE state";
    m_eh.acceptEvent(EV_OSM_STATE_CALIBRATE_ENTERED);
}

void CFsmManagerOsmImpl::vDiagnosticEntered(void* pArg)
{
    static_cast<void>(pArg);
    LOG_DEBUG() << "Enter DIAGNOSTIC state";
    m_eh.acceptEvent(EV_OSM_STATE_DIAGNOSTIC_ENTERED);
}

void CFsmManagerOsmImpl::vDiagnosticResetEntered(void* pArg)
{
    static_cast<void>(pArg);
    LOG_DEBUG() << "Enter DIAGNOSTIC RESET state";
    m_eh.acceptEvent(EV_OSM_STATE_DIAGNOSTICRESET_ENTERED);
}

bool CFsmManagerOsmImpl::isDiagNotActivated(void* pArg)
{
    static_cast<void>(pArg);
    return !m_diagActivity;
}

bool CFsmManagerOsmImpl::isPONRnotReached(void* pArg)
{
    static_cast<void>(pArg);
    return !m_ponr;
}

bool CFsmManagerOsmImpl::isUCMNOTActivated(void* pArg)
{
    static_cast<void>(pArg);
    return !m_ucmActivity;
}

void CFsmManagerOsmImpl::vSetPreventShutdown(void* pArg)
{
    static_cast<void>(pArg);
    LOG_INFO() << "Shutdown is prevented";
    auto ret = m_preventShutdownTimeoutThread.start(m_preventShutdownTimeout, [this]() {
        LOG_INFO() << "Preventing Shutdown timed out.";
        acceptEvent(EV_OSM_FSM_UCM_ACTIVITY_TIMEOUT, std::string());
        m_eh.acceptEvent(EV_OSM_FSM_PREVENTSHUTDOWN_DISABLE);
    });
    if (!ret)
    {
        LOG_ERROR() << "Failed to start shutdown prevention timeout thread.";
    }
}

void CFsmManagerOsmImpl::vSendStartUpdateReqNOK(void* pArg)
{
    static_cast<void>(pArg);
    LOG_DEBUG() << "Request Start Update NOK ";
    m_eh.acceptEvent(EV_OSM_START_UPDATE_REQ_NOK);
}

void CFsmManagerOsmImpl::vSendDiagnosticResetReqOK(void* pArg)
{
    static_cast<void>(pArg);
    LOG_DEBUG() << "Request Start Diagnostic Reset OK ";
    m_eh.acceptEvent(EV_OSM_REQUEST_RESET_OK);
}

void CFsmManagerOsmImpl::vSendDiagnosticResetReqNOK(void* pArg)
{
    static_cast<void>(pArg);
    LOG_DEBUG() << "Request Start Diagnostic Reset NOK ";
    m_eh.acceptEvent(EV_OSM_REQUEST_RESET_NOK);
}

}  // namespace osm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
