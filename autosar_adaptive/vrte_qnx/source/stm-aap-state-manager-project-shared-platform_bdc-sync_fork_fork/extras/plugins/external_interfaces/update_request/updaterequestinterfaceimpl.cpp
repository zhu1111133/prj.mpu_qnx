//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/update_request/updaterequestinterfaceimpl.cpp
/// @brief     RequestUpdate interface implementation header file
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam EM/STM Team
//
//=============================================================================
// This file implements skeleton parts of UpdateRequest interface, defined for
// STM-UCM communication purpose. So that UCM requests the needed function group
// states in order to perform an update of a software package.

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "updaterequestinterfaceimpl.hpp"

#include "bosch/vrte/stm/ecucfg/configmanagerproject.hpp"
#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/ecucfg/specificprojectconfig.hpp"
#include "bosch/vrte/stm/eh/aracominstanceidentifier.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eventids.hpp"
#include "bosch/vrte/stm/stringutils.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{
using ara::com::InstanceIdentifier;
using ara::core::Future;
using ara::core::Promise;
using ara::sm::update_request::OutputPrepareRollback;
using ara::sm::update_request::OutputPrepareUpdate;
using ara::sm::update_request::OutputRequestUpdateSession;
using ara::sm::update_request::OutputResetMachine;
using ara::sm::update_request::OutputStopUpdateSession;

using ara::sm::update_request::OutputVerifyUpdate;
using ara::sm::update_request::skeleton::UpdateRequestSkeleton;

CUpdateRequestSkeletonImpl::CUpdateRequestSkeletonImpl(CIEventHandler&                    f_eh,
                                                       ecucfg::CIConfigManager&           f_ecucfg,
                                                       persistency::CIPersistencyHandler& f_persistency)
    : UpdateRequestSkeleton(InstanceIdentifier(ARACOM_INSTANCEID_UPDATE_REQUEST),
                            ara::com::MethodCallProcessingMode::kEventSingleThread)
    , CIExternalInterface()
    , m_eh(f_eh)
    , m_ecucfg(f_ecucfg)
    , m_events([this](const uint64_t f_event, const String& f_data) { handleEvent(f_event, f_data); },
               CLogger::Context::EH,
               "IF_UpdateRequest",
               f_ecucfg.getDuration(ecucfg::EVENTLOOP_TIMEOUT_PARAMETER_NAME, ecucfg::EVENTLOOP_TIMEOUT_DEFAULT_VALUE))
    , m_persistency(f_persistency)
    , m_requestUpdateSessionPromise{}
    , m_prepareUpdatePromise{}
    , m_verifyUpdatePromise{}
    , m_stopUpdatePromise{}
    , m_resetMachinePromise{}
    , m_prepareRollbackPromise{}
    , m_mutex{}
    , m_timeoutThread("UCM-IF_Timeout")
    , m_updateTimeout(f_ecucfg.getDuration(ecucfg::SHUTDOWN_PREVENTION_TIMEOUT_PARAMETER_NAME,
                                           ecucfg::SHUTDOWN_PREVENTION_TIMEOUT_DEFAULT_VALUE))
    , m_startupTimeout(
          f_ecucfg.getDuration(ecucfg::STARTUP_TIMEOUT_PARAMETER_NAME, ecucfg::STARTUP_TIMEOUT_DEFAULT_VALUE))
    , m_rejectUpdateFGList{}
{
    static_cast<void>(LOG_DEBUG());

    if (EStdReturnType::NOT_OK != m_eh.intRegisterAtEventHandler(*this, m_interfacePluginName, true))
    {
        LOG_VERBOSE() << "UpdateRequest Interface registered at EH";
    }
    else
    {
        LOG_ERROR() << "UpdateRequest Interface failed to register at EH";
    }

    // Acquire lock to make sure that no call to the interface is done while we are still constructing.
    std::lock_guard<std::mutex> lock{m_mutex};

    // Start offering the ara::com service if persistency initialization is successful
    if (m_persistency.isInitPerSuccess())
    {
        // check for ongoing update session
        checkForOngoingUpdateSession();

        LOG_INFO() << "Starting service for UpdateRequest interface with Instance ID "
                   << ARACOM_INSTANCEID_UPDATE_REQUEST;
        auto res{OfferService()};
        if (res)
        {
            // offering of the UpdateSession was successful
            LOG_DEBUG() << "OfferService successful";
        }
        else
        {
            ara::core::ErrorCode error{res.Error()};
            LOG_ERROR() << "OfferService failed: " << error.Message() << " [" << error.SupportData() << "]";

            // this also means, that if there is any ongoing update session would get blocked, as well as it would 
            // block any reset or shutdown request from an application, due to recovery actions, etc.
            // therefore the update session has to be terminated as well.
            m_persistency.clear(false);
            m_state = State::Startup;
            m_eh.acceptEvent(EV_EH_STOP_UPDATE);    // TODO check if really needed?
        }
    }
    else
    {
        LOG_ERROR() << "Not offering service for UpdateRequest, because persistency initialization was not successful";
    }

    loadRejectedFgsList();

    m_events.start();
}

CUpdateRequestSkeletonImpl::~CUpdateRequestSkeletonImpl()
{
    static_cast<void>(LOG_DEBUG());
    // Since we're already dead, can't do much if deregistration fails.
    static_cast<void>(m_eh.intRemoveClientAtEventHandler(*this, m_interfacePluginName, true));
}

void CUpdateRequestSkeletonImpl::acceptEventFromEh(const uint64_t f_event, const String& f_data)
{
    m_events.push(f_event, f_data);
}

void CUpdateRequestSkeletonImpl::handleEvent(const uint64_t f_event, const String& f_data)
{
    if (EV_SH_ALIVE_TOKEN == f_event && !m_stopAliveResponse)
    {
        m_eh.acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, m_interfacePluginName);
        return;
    }

    std::lock_guard<std::mutex> lock{m_mutex};

    if (EV_EH_UPDATE_TIMEOUT_INTERNAL == f_event)
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        rejectAllPromises();
        m_eh.acceptEvent(EV_EH_UPDATE_TIMEOUT);
        return;
    }

    if (State::StartupFinished == m_state || State::UpdateRunning == m_state)
    {
        // We do not expect any events at this state.
        // Abort early, to not aquire a lock.
        return;
    }

    switch (m_state)
    {
    case State::Startup:
    {
        if (EV_SMM_SM_STARTUP_FINISHED == f_event)
        {
            m_state = State::StartupFinished;

            if (m_persistency.isUpdateSessionActive())
            {
                LOG_INFO() << "Starting up with an already running update session.";
                m_state = State::UpdateRunning;
                // m_eh.acceptEvent(EV_EH_START_UPDATE);   //TODO check this event, it should not be sent here, since at this moment, the update session is active, therefore no permission needed to be requested to the UpdateAllowService 
            }
        }
    }
    break;

    case State::RequestUpdate:
    {
        handleEventRequestUpdate(f_event, f_data);
    }
    break;

    case State::RequestUpdateAfterReset:
    {
        handleEventRequestUpdateAfterReset(f_event, f_data);
    }
    break;

    case State::PrepareUpdate:
    {
        handleEventPrepareUpdate(f_event, f_data);
    }
    break;

    case State::VerifyUpdate:
    {
        handleEventVerifyUpdate(f_event, f_data);
    }
    break;

    case State::StopUpdate:
    {
        handleEventStopUpdate(f_event, f_data);
    }
    break;

    case State::ResetMachine:
    {
        handleEventResetMachine(f_event, f_data);
    }
    break;

    case State::PrepareRollback:
    {
        handleEventPrepareRollback(f_event, f_data);
    }
    break;

    default:
    {
        LOG_ERROR() << "Undefined state (" << static_cast<int>(m_state) << ")";
    }
    break;
    }
}

void CUpdateRequestSkeletonImpl::handleEventRequestUpdateAfterReset(const uint64_t f_event, const String& f_data)
{
    static_cast<void>(f_data);

    switch (f_event)
    {
    case EV_EH_START_UPDATE_NOK:
    {
        m_persistency.clear(false);
        m_state = State::StartupFinished;
        m_timeoutThread.abort();
    }
    break;
    case EV_EH_START_UPDATE_OK:
    {
        m_state = State::UpdateRunning;
    }
    break;
    case EV_SMM_SM_STARTUP_FINISHED:
    {
        m_state = State::UpdateRunning;
        LOG_INFO() << "Starting up with an already running update session.";
    }
    break;
    default:
        break;  // noop
    }
}

// RULECHECKER_comment(1, 1, check_inaccessible_external_function, "Analyzed in #53032 STM", false);
ara::core::Future<ara::sm::update_request::OutputRequestUpdateSession>
CUpdateRequestSkeletonImpl::RequestUpdateSession()
{
    LOG_INFO() << "UpdateRequest::RequestUpdateSession() received"; /** \note Log used for QT */

    Promise<OutputRequestUpdateSession> promise(std::allocator_arg, promiseAllocatorRequestUpdateSession_);

    std::lock_guard<std::mutex> lock{m_mutex};

    // Reject, if update is already running.
    if (State::UpdateRunning == m_state)
    {
        promise.set_value(OutputRequestUpdateSession{STATUS_NOT_ALLOWED_MULTIPLE_UPDATE_SESSIONS});
        LOG_WARN() << "UpdateRequest::RequestUpdateSession() result = "
                   << static_cast<int>(STATUS_NOT_ALLOWED_MULTIPLE_UPDATE_SESSIONS) << " (Update already running)";
        return promise.get_future();
    }

    // Reject, if we did not yet receive EV_SMM_SM_STARTUP_FINISHED
    if (State::StartupFinished != m_state)
    {
        promise.set_value(OutputRequestUpdateSession{STATUS_REJECTED});
        LOG_WARN() << "UpdateRequest::RequestUpdateSession() result = " << static_cast<int>(STATUS_REJECTED)
                   << " (Cannot start update before startup finished)";
        return promise.get_future();
    }

    m_requestUpdateSessionPromise = std::move(promise);
    m_state                       = State::RequestUpdate;
    m_timeoutThread.start(m_updateTimeout, [this] { acceptEventFromEh(EV_EH_UPDATE_TIMEOUT_INTERNAL); });
    m_eh.acceptEvent(EV_EH_START_UPDATE);

    return m_requestUpdateSessionPromise.get_future();
}

void CUpdateRequestSkeletonImpl::handleEventRequestUpdate(const uint64_t f_event, const String& f_data)
{
    switch (f_event)
    {
    case EV_EH_START_UPDATE_NOK:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        m_state = State::StartupFinished;
        m_timeoutThread.abort();
        m_requestUpdateSessionPromise.set_value(OutputRequestUpdateSession{STATUS_REJECTED});
        LOG_WARN() << "UpdateRequest::RequestUpdateSession() result = " << static_cast<int>(STATUS_REJECTED)
                   << " (Update currently not allowed)";
    }
    break;
    case EV_EH_START_UPDATE_OK:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        m_eh.acceptEvent(EV_EH_NOTIFY_UPDATE_SESSION_GRANTED);
    }
    break;
    case EV_SMM_NOTIFY_UPDATE_SESSION_GRANTED_OK:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        if (!m_persistency.clear(true))
        {
            m_state = State::StartupFinished;
            m_timeoutThread.abort();
            m_requestUpdateSessionPromise.set_value(OutputRequestUpdateSession{STATUS_REJECTED});
            LOG_WARN() << "UpdateRequest::RequestUpdateSession() result = " << static_cast<int>(STATUS_REJECTED)
                       << " (failed to persist update state)";
        }
        else
        {
            m_state = State::UpdateRunning;
            m_requestUpdateSessionPromise.set_value(OutputRequestUpdateSession{STATUS_SUCCESS});
            LOG_INFO() << "UpdateRequest::RequestUpdateSession() result = " << static_cast<int>(STATUS_SUCCESS);
        }
    }
    break;
    default:
        break;  // noop
    }
}

// RULECHECKER_comment(2, 1, check_inaccessible_external_function, "Analysed in #53032 STM", false);
Future<OutputPrepareUpdate>
CUpdateRequestSkeletonImpl::PrepareUpdate(const ara::sm::FunctionGroupList FunctionGroupList)
{
    Vector<String> fgs{toStdVector(FunctionGroupList)};
    String         fgNames{JoinStrings(fgs, FUNCTION_GROUP_LIST_DELIMITER)};

    LOG_INFO() << "UpdateRequest::PrepareUpdate(" << fgNames << ") received"; /** \note Log used for QT */

    Promise<OutputPrepareUpdate> promise(std::allocator_arg, promiseAllocatorPrepareUpdate_);
    std::lock_guard<std::mutex>  lock{m_mutex};

    if (FunctionGroupList.empty())
    {
        promise.set_value(OutputPrepareUpdate{STATUS_REJECTED});
        LOG_WARN() << "UpdateRequest::PrepareUpdate() result = " << static_cast<int>(STATUS_REJECTED)
                   << " (function group list is empty)";
        return promise.get_future();
    }

    // Reject, if no update session is running.
    if (State::UpdateRunning != m_state)
    {
        promise.set_value(OutputPrepareUpdate{STATUS_REJECTED});
        LOG_WARN() << "UpdateRequest::PrepareUpdate() result = " << static_cast<int>(STATUS_REJECTED)
                   << " (Update session not active)";
        return promise.get_future();
    }

    if (containsRejectedFgs(fgs))
    {
        promise.set_value(OutputPrepareUpdate{STATUS_PREPARE_UPDATE_FAILED});
        LOG_WARN() << "UpdateRequest::PrepareUpdate() result = " << static_cast<int>(STATUS_PREPARE_UPDATE_FAILED)
                   << " (Contains rejected FGs)";
        return promise.get_future();
    }

    m_reloadEcuCfgRequired = true;
    m_prepareUpdatePromise = std::move(promise);
    m_state                = State::PrepareUpdate;
    m_eh.acceptEvent(EV_EH_PREPARE_UPDATE, fgNames);

    return m_prepareUpdatePromise.get_future();
}

void CUpdateRequestSkeletonImpl::handleEventPrepareUpdate(const uint64_t f_event, const String& f_data)
{
    switch (f_event)
    {
    case EV_EH_PREPARE_UPDATE_FAILURE:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        m_prepareUpdatePromise.set_value(OutputPrepareUpdate{STATUS_PREPARE_UPDATE_FAILED});
        m_state = State::UpdateRunning;
        LOG_WARN() << "UpdateRequest::PrepareUpdate() result = " << static_cast<int>(STATUS_PREPARE_UPDATE_FAILED);
    }
    break;
    case EV_EH_PREPARE_UPDATE_SUCCESS:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        m_prepareUpdatePromise.set_value(OutputPrepareUpdate{STATUS_SUCCESS});
        m_state = State::UpdateRunning;
        LOG_INFO() << "UpdateRequest::PrepareUpdate() result = " << static_cast<int>(STATUS_SUCCESS);
    }
    break;
    default:
        break;  // noop
    }
}

// RULECHECKER_comment(1, 2, check_inaccessible_external_function, "Analysed in #53032 STM", false);
Future<OutputVerifyUpdate> CUpdateRequestSkeletonImpl::VerifyUpdate(const ara::sm::FunctionGroupList FunctionGroupList)
{
    Vector<String> fgs{toStdVector(FunctionGroupList)};
    String         fgNames{JoinStrings(fgs, FUNCTION_GROUP_LIST_DELIMITER)};

    LOG_INFO() << "UpdateRequest::VerifyUpdate(" << fgNames << ") received"; /** \note Log used for QT */

    Promise<OutputVerifyUpdate> promise(std::allocator_arg, promiseAllocatorVerifyupdate_);
    std::lock_guard<std::mutex> lock{m_mutex};

    if (FunctionGroupList.empty())
    {
        promise.set_value(OutputVerifyUpdate{STATUS_REJECTED});
        LOG_WARN() << "UpdateRequest::VerifyUpdate() result = " << static_cast<int>(STATUS_REJECTED)
                   << " (function group list is empty)";
        return promise.get_future();
    }

    // Reject, if no update session is running.
    if (State::UpdateRunning != m_state)
    {
        promise.set_value(OutputVerifyUpdate{STATUS_REJECTED});
        LOG_WARN() << "UpdateRequest::VerifyUpdate() result = " << static_cast<int>(STATUS_REJECTED)
                   << " (Update session not active)";
        return promise.get_future();
    }

    if (containsRejectedFgs(fgs))
    {
        promise.set_value(OutputVerifyUpdate{STATUS_VERIFY_UPDATE_FAILED});
        LOG_WARN() << "UpdateRequest::VerifyUpdate() result = " << static_cast<int>(STATUS_VERIFY_UPDATE_FAILED)
                   << " (Contains rejected FGs)";
        return promise.get_future();
    }

    if (m_reloadEcuCfgRequired)
    {
        if (m_ecucfg.reloadEcuCfg())
        {
            m_reloadEcuCfgRequired = false;
            loadRejectedFgsList();
        }
        else
        {
            LOG_ERROR() << "Reloading configuration failed!";
            promise.set_value(OutputVerifyUpdate{STATUS_VERIFY_UPDATE_FAILED});
            return promise.get_future();
        }
    }

    m_verifyUpdatePromise = std::move(promise);
    m_state               = State::VerifyUpdate;
    m_eh.acceptEvent(EV_EH_VERIFY_UPDATE, fgNames);

    return m_verifyUpdatePromise.get_future();
}

void CUpdateRequestSkeletonImpl::handleEventVerifyUpdate(const uint64_t f_event, const String& f_data)
{
    switch (f_event)
    {
    case EV_EH_VERIFY_UPDATE_FAILURE:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        m_verifyUpdatePromise.set_value(OutputVerifyUpdate{STATUS_VERIFY_UPDATE_FAILED});
        m_state = State::UpdateRunning;
        LOG_WARN() << "UpdateRequest::VerifyUpdate() result = " << static_cast<int>(STATUS_VERIFY_UPDATE_FAILED);
    }
    break;
    case EV_EH_VERIFY_UPDATE_SUCCESS:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        m_verifyUpdatePromise.set_value(OutputVerifyUpdate{STATUS_SUCCESS});
        m_state = State::UpdateRunning;
        LOG_INFO() << "UpdateRequest::VerifyUpdate() result = " << static_cast<int>(STATUS_SUCCESS);
    }
    break;
    default:
        break;  // noop
    }
}

// RULECHECKER_comment(1, 1, check_inaccessible_external_function, "Analysed in #53032 STM", false);
Future<OutputStopUpdateSession> CUpdateRequestSkeletonImpl::StopUpdateSession(void)
{
    LOG_INFO() << "UpdateRequest::StopUpdateSession() received"; /** \note Log used for BT */

    Promise<OutputStopUpdateSession> promise(std::allocator_arg, promiseAllocatorStopUpdateSession_);

    std::lock_guard<std::mutex> lock{m_mutex};

    // Reject, if no update session is running.
    if (State::UpdateRunning != m_state)
    {
        promise.set_value(OutputStopUpdateSession{STATUS_REJECTED});
        LOG_WARN() << "UpdateRequest::StopUpdateSession() result = " << static_cast<int>(STATUS_REJECTED)
                   << " (Update session not active)";
        return promise.get_future();
    }

    m_stopUpdatePromise = std::move(promise);
    m_state             = State::StopUpdate;
    m_eh.acceptEvent(EV_EH_STOP_UPDATE);

    return m_stopUpdatePromise.get_future();
}

void CUpdateRequestSkeletonImpl::handleEventStopUpdate(const uint64_t f_event, const String& f_data)
{
    switch (f_event)
    {
    case EV_EH_STOP_UPDATE_FAILURE:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        m_stopUpdatePromise.set_value(OutputStopUpdateSession{STATUS_REJECTED});
        m_state = State::StartupFinished;
        m_timeoutThread.abort();
        LOG_WARN() << "UpdateRequest::StopUpdateSession() result = " << static_cast<int>(STATUS_REJECTED);
    }
    break;
    case EV_EH_STOP_UPDATE_SUCCESS:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        m_stopUpdatePromise.set_value(OutputStopUpdateSession{STATUS_SUCCESS});
        m_state = State::StartupFinished;
        m_timeoutThread.abort();
        m_persistency.clear(false);
        LOG_INFO() << "UpdateRequest::StopUpdateSession() result = " << static_cast<int>(STATUS_SUCCESS);
    }
    break;
    default:
        break;  // noop
    }
}

// RULECHECKER_comment(1, 1, check_inaccessible_external_function, "Analyzed in #53032 STM", false);
Future<OutputResetMachine> CUpdateRequestSkeletonImpl::ResetMachine()
{
    LOG_INFO() << "UpdateRequest::ResetMachine() received"; /** \note Log used for BT */

    Promise<OutputResetMachine> promise(std::allocator_arg, promiseAllocatorResetMachine_);
    std::lock_guard<std::mutex> lock{m_mutex};

    // Reject, if no update session is running.
    if (State::UpdateRunning != m_state)
    {
        promise.set_value(OutputResetMachine{STATUS_REJECTED});
        LOG_WARN() << "UpdateRequest::ResetMachine() result = " << static_cast<int>(STATUS_REJECTED)
                   << " (Update session not active)";
        return promise.get_future();
    }

    m_resetMachinePromise = std::move(promise);
    m_state               = State::ResetMachine;
    m_eh.acceptEvent(EV_EH_RESET_MACHINE);

    return m_resetMachinePromise.get_future();
}

void CUpdateRequestSkeletonImpl::handleEventResetMachine(const uint64_t f_event, const String& f_data)
{
    switch (f_event)
    {
    case EV_FGM_SET_FG_STATE_FAIL:
    {
        if (MACHINE_FG_RESET_DATA == f_data)
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            m_resetMachinePromise.set_value(OutputResetMachine{STATUS_RESET_MACHINE_FAILED});
            m_state             = State::UpdateRunning;
            m_stopAliveResponse = true;
            LOG_WARN() << "UpdateRequest::ResetMachine() result = " << static_cast<int>(STATUS_RESET_MACHINE_FAILED);
        }
    }
    break;
    case EV_FGM_SET_FG_STATE_INVALID:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        m_resetMachinePromise.set_value(OutputResetMachine{STATUS_RESET_MACHINE_FAILED});
        m_state             = State::UpdateRunning;
        m_stopAliveResponse = true;
        LOG_WARN() << "UpdateRequest::ResetMachine() result = " << static_cast<int>(STATUS_RESET_MACHINE_FAILED);
    }
    break;
    case EV_FGM_SET_FG_STATE_SUCCESS:
    {
        if (MACHINE_FG_RESET_DATA == f_data)
        {
            LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
            m_resetMachinePromise.set_value(OutputResetMachine{STATUS_SUCCESS});
            m_state = State::UpdateRunning;
            m_persistency.clear(false);
            LOG_INFO() << "UpdateRequest::ResetMachine() result = " << static_cast<int>(STATUS_SUCCESS);
        }
    }
    break;
    default:
        break;  // noop
    }
}

// RULECHECKER_comment(2, 1, check_inaccessible_external_function, "Analysed in #53032 STM", false);
Future<OutputPrepareRollback>
CUpdateRequestSkeletonImpl::PrepareRollback(const ara::sm::FunctionGroupList FunctionGroupList)
{
    Vector<String> fgs{toStdVector(FunctionGroupList)};
    String         fgNames{JoinStrings(fgs, FUNCTION_GROUP_LIST_DELIMITER)};

    LOG_INFO() << "UpdateRequest::PrepareRollback(" << fgNames << ") received"; /** \note Log used for QT */

    Promise<OutputPrepareRollback> promise(std::allocator_arg, promiseAllocatorPrepareRollback_);
    std::lock_guard<std::mutex>    lock{m_mutex};

    if (FunctionGroupList.empty())
    {
        promise.set_value(OutputPrepareRollback{STATUS_REJECTED});
        LOG_WARN() << "UpdateRequest::PrepareRollback() result = " << static_cast<int>(STATUS_REJECTED)
                   << " (function group list is empty)";
        return promise.get_future();
    }

    // Reject, if update is already running.
    if (State::UpdateRunning != m_state)
    {
        promise.set_value(OutputPrepareRollback{STATUS_REJECTED});
        LOG_WARN() << "UpdateRequest::PrepareRollback() result = " << static_cast<int>(STATUS_REJECTED)
                   << " (Update session not active)";
        return promise.get_future();
    }

    if (containsRejectedFgs(fgs))
    {
        promise.set_value(OutputPrepareRollback{STATUS_PREPARE_ROLLBACK_FAILED});
        LOG_WARN() << "UpdateRequest::PrepareRollback() result = " << static_cast<int>(STATUS_PREPARE_ROLLBACK_FAILED)
                   << " (Contains rejected FGs)";
        return promise.get_future();
    }

    m_reloadEcuCfgRequired   = true;
    m_prepareRollbackPromise = std::move(promise);
    m_state                  = State::PrepareRollback;
    /*RULECHECKER_comment(3, 1, check_underlying_cvalue_conversion,
    "False positive: vector initialization list, see PWI #39591", false);*/
    m_eh.acceptEvent(EV_EH_PREPARE_ROLLBACK, fgNames);

    return m_prepareRollbackPromise.get_future();
}

void CUpdateRequestSkeletonImpl::handleEventPrepareRollback(const uint64_t f_event, const String& f_data)
{
    switch (f_event)
    {
    case EV_EH_PREPARE_ROLLBACK_FAILURE:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        m_prepareRollbackPromise.set_value(OutputPrepareRollback{STATUS_PREPARE_ROLLBACK_FAILED});
        m_state = State::UpdateRunning;
        LOG_WARN() << "UpdateRequest::PrepareRollback() result = " << static_cast<int>(STATUS_PREPARE_ROLLBACK_FAILED);
    }
    break;
    case EV_EH_PREPARE_ROLLBACK_SUCCESS:
    {
        LOG_DEBUG() << m_eh.getEventInfo(f_event, f_data);
        m_persistency.clear(true);
        m_prepareRollbackPromise.set_value(OutputPrepareRollback{STATUS_SUCCESS});
        m_state = State::UpdateRunning;
        LOG_INFO() << "UpdateRequest::PrepareRollback() result = " << static_cast<int>(STATUS_SUCCESS);
    }
    break;
    default:
        break;  // noop
    }
}

// RULECHECKER_comment(1, 1, check_inaccessible_external_function, "Analysed in #53032 STM", false);
Vector<String> CUpdateRequestSkeletonImpl::toStdVector(const ara::sm::FunctionGroupList& f_fgs)
{
    Vector<String> ret{};

    for (const auto& fg : f_fgs)
    {
        ret.push_back(String(fg.begin(), fg.end()));
    }

    return ret;
}

void CUpdateRequestSkeletonImpl::checkForOngoingUpdateSession()
{
    if( m_persistency.isUpdateSessionActive() )
    {   
        m_state = State::RequestUpdateAfterReset;
        LOG_INFO() << "Ongoing update session detected.";
    }
    else 
    {
        // remains default value
        m_state = State::Startup;
        LOG_INFO() << "No active update session detected.";
    }
}

void CUpdateRequestSkeletonImpl::loadRejectedFgsList()
{
    m_rejectUpdateFGList.clear();
    String rejectUpdateFGListString{};
    if (m_ecucfg.getStmConfigParameter(rejectUpdateFGListString, ecucfg::REJECT_UPDATE_FG_LIST_PARAMETER_NAME,
                                       ecucfg::SHORTNAME_MACHINE, ecucfg::SHORTNAME_STM_MODULE_INSTANTIATION))
    {
        LOG_INFO() << "Read rejectUpdateFGList: " << quote(rejectUpdateFGListString);
        Vector<String> additionalFgs{SplitString(rejectUpdateFGListString, SEMICOLON_DELIMITER)};
        // coverity[autosar_cpp14_a4_7_1_violation] size cannot exceed maximum size of size_t in 64-bit system
        m_rejectUpdateFGList.reserve(1UL + additionalFgs.size());
        m_rejectUpdateFGList.push_back(ecucfg::REJECT_UPDATE_FG_LIST_DEFAULT_VALUE);
        m_rejectUpdateFGList.insert(m_rejectUpdateFGList.cend(), additionalFgs.begin(), additionalFgs.end());
    }
}

bool CUpdateRequestSkeletonImpl::containsRejectedFgs(const Vector<String>& f_fgs) const
{
    for (auto rejectUpdateFG : m_rejectUpdateFGList)
    {
        if (std::find(f_fgs.begin(), f_fgs.end(), rejectUpdateFG) != f_fgs.end())
        {
            LOG_ERROR() << quote(rejectUpdateFG) << " is not allowed in Update.";
            return true;
        }
    }

    return false;
}

void CUpdateRequestSkeletonImpl::rejectAllPromises()
{
    switch (m_state)
    {
    case State::RequestUpdate:
    {
        m_requestUpdateSessionPromise.set_value(OutputRequestUpdateSession{STATUS_REJECTED});
    }
    break;
    case State::PrepareUpdate:
    {
        m_prepareUpdatePromise.set_value(OutputPrepareUpdate{STATUS_REJECTED});
    }
    break;
    case State::VerifyUpdate:
    {
        m_verifyUpdatePromise.set_value(OutputVerifyUpdate{STATUS_REJECTED});
    }
    break;
    case State::StopUpdate:
    {
        m_stopUpdatePromise.set_value(OutputStopUpdateSession{STATUS_REJECTED});
    }
    break;
    case State::ResetMachine:
    {
        m_resetMachinePromise.set_value(OutputResetMachine{STATUS_REJECTED});
    }
    break;
    case State::PrepareRollback:
    {
        m_prepareRollbackPromise.set_value(OutputPrepareRollback{STATUS_REJECTED});
    }
    break;
    default:  // noop
        break;
    }
    m_state = State::StartupFinished;
    LOG_ERROR() << "Update session timed out.";
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
