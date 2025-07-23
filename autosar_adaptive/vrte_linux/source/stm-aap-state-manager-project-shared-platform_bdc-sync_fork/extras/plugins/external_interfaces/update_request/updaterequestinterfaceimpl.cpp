//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by DENSO Corporation. All rights reserved.
//
// This file is property of DENSO Corporation. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/external_interfaces/update_request/updaterequestinterfaceimpl.cpp
/// @brief     RequestUpdate interface implementation header file
/// @copyright DENSO Corporation 2018-2022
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

using ara::com::InstanceIdentifier;
using ara::core::Future;
using ara::core::Promise;
using ara::sm::stmStateManagementErrorType;
using ara::sm::update_request::OutputPrepareRollback;
using ara::sm::update_request::OutputPrepareUpdate;
using ara::sm::update_request::OutputResetMachine;

using ara::sm::update_request::OutputRequestUpdateSession;
using ara::sm::update_request::OutputStopUpdateSession;

using ara::sm::update_request::OutputVerifyUpdate;
using ara::sm::update_request::skeleton::UpdateRequestSkeleton;

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

// Return values of update methods.
static constexpr stmStateManagementErrorType STATUS_SUCCESS                              = 0;
static constexpr stmStateManagementErrorType STATUS_REJECTED                             = 5;
static constexpr stmStateManagementErrorType STATUS_VERIFY_UPDATE_FAILED                 = 6;
static constexpr stmStateManagementErrorType STATUS_PREPARE_UPDATE_FAILED                = 7;
static constexpr stmStateManagementErrorType STATUS_PREPARE_ROLLBACK_FAILED              = 8;
static constexpr stmStateManagementErrorType STATUS_NOT_ALLOWED_MULTIPLE_UPDATE_SESSIONS = 9;
static constexpr stmStateManagementErrorType STATUS_START_UPDATE_FAILED                  = 10;
static constexpr stmStateManagementErrorType STATUS_RESET_MACHINE_FAILED                 = 11;

// Data for a MachineFG reset request.
static constexpr char MACHINE_FG_RESET_DATA[] = "MachineFG;RestartOS";

// Unique name of the interface plugin
static constexpr const char* g_InterfacePluginName = "PLUGIN_UPDATE_REQUEST";

CUpdateRequestSkeletonImpl::CUpdateRequestSkeletonImpl(CIEventHandler&                    f_eh,
                                                       ecucfg::CIConfigManager&           f_ecucfg,
                                                       persistency::CIPersistencyHandler& f_persistency)
    : UpdateRequestSkeleton(InstanceIdentifier(ARACOM_INSTANCEID_UPDATE_REQUEST),
                            ara::com::MethodCallProcessingMode::kEventSingleThread)
    , m_eh(f_eh)
    , m_ecucfg(f_ecucfg)
    , m_persistency(f_persistency)
    , m_startupFinished(false)
    , m_reloadEcuCfgRequired(true)
    , m_requestStartThread("UpdateRequestSkeletonImpl_Ref", "UpdateRequestSkeletonImpl")
    , m_baseTimeout(f_ecucfg.getDuration(ecucfg::UPDATE_REQUEST_BASE_RESPONSE_TIMEOUT_PARAMETER_NAME,
                                         ecucfg::UPDATE_REQUEST_BASE_RESPONSE_TIMEOUT_DEFAULT_VALUE))
{
    static_cast<void>(LOG_DEBUG());

    if (EStdReturnType::NOT_OK != m_eh.intRegisterAtEventHandler(*this, std::string(g_InterfacePluginName), true))
    {
        LOG_VERBOSE() << "UpdateRequest Interface registered at EH";
    }
    else
    {
        LOG_ERROR() << "UpdateRequest Interface failed to register at EH";
    }

    // Start offering the ara::com service if persistency initialization is successful
    if (m_persistency.isInitPerSuccess())
    {
        LOG_INFO() << "Starting service for UpdateRequest interface with Instance ID "
                   << ARACOM_INSTANCEID_UPDATE_REQUEST;
        auto res = OfferService();
        if (res)
        {
            LOG_DEBUG() << "OfferService successful";
        }
        else
        {
            ara::core::ErrorCode error = res.Error();
            LOG_ERROR() << "OfferService failed: " << error.Message() << " [" << error.SupportData() << "]";
        }
    }
    else
    {
        LOG_ERROR() << "Not offering service for UpdateRequest, because persistency initialization was not successful";
    }

    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_persistency.isUpdateSessionActive())
    {
        LOG_INFO() << "Starting up with an already running update session.";
        m_updateRunning = true;
    }

    std::string rejectUpdateFGListString = std::string();
    if (m_ecucfg.getStmConfigParameter(rejectUpdateFGListString, ecucfg::REJECT_UPDATE_FG_LIST_PARAMETER_NAME,
                                       ecucfg::SHORTNAME_MACHINE, ecucfg::SHORTNAME_STM_MODULE_INSTANTIATION))
    {
        LOG_INFO() << "Read rejectUpdateFGList successfully: " << quote(rejectUpdateFGListString);
        m_rejectUpdateFGList = SplitString(rejectUpdateFGListString, SEMICOLON_DELIMITER);
    }
    else
    {
        LOG_ERROR() << "Read rejectUpdateFGList failed, using default value ("
                    << quote(ecucfg::REJECT_UPDATE_FG_LIST_DEFAULT_VALUE) << ")";
        m_rejectUpdateFGList = SplitString(ecucfg::REJECT_UPDATE_FG_LIST_DEFAULT_VALUE, SEMICOLON_DELIMITER);
    }
}

CUpdateRequestSkeletonImpl::~CUpdateRequestSkeletonImpl()
{
    static_cast<void>(LOG_DEBUG());

    if (m_requestStartThread.isRunning())
    {
        acceptEventFromEh(EV_OSM_START_UPDATE_REQ_NOK);  // Abort an ongoing request.
        m_requestStartThread.join();
    }

    // Since we're already dead, can't do much if deregistration fails.
    static_cast<void>(m_eh.intRemoveClientAtEventHandler(*this, std::string(g_InterfacePluginName), true));
}

void CUpdateRequestSkeletonImpl::acceptEventFromEh(const uint64_t f_event, const std::string& f_data)
{
    if (SM_STARTUP_FINISHED == f_event)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (!m_startupFinished)
        {
            onStartupFinished();
        }
    }
    else if (EV_SH_ALIVE_TOKEN == f_event)
    {
        m_eh.acceptEvent(EV_SH_ALIVE_TOKEN_RESPONSE, std::string(g_InterfacePluginName));
    }
    else
    {
        // Notify a waiting request thread.
        //
        // Details
        // The methods of this interface can send request events and
        // wait for responses. When a method is waiting for a response,
        // all events it is interested in are stored in 'm_response.expected'.
        // All other events can be ignored, as they are not waited for.
        std::unique_lock<std::mutex> lock(m_response.mutex);
        for (const auto& e : m_response.expected)
        {
            if ((e.id == f_event) && (e.data.empty() || e.data == f_data))
            {
                m_response.received = f_event;
                lock.unlock();
                m_response.condition.notify_all();
                break;
            }
        }
    }
}

Future<OutputRequestUpdateSession> CUpdateRequestSkeletonImpl::RequestUpdateSession()
{
    LOG_INFO() << "UpdateRequest::RequestUpdateSession() received"; /** \note Log used for QT */
    auto ret{STATUS_START_UPDATE_FAILED};

    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_startupFinished)
    {
        if (!m_updateRunning)
        {
            // Send EV_EH_START_UPDATE and wait for response.
            /* RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion,
            "False positive: vector initialization list, see PWI #39591", false);*/
            if (request(EV_EH_START_UPDATE, EV_OSM_START_UPDATE_OK, {EV_OSM_START_UPDATE_REQ_NOK}, m_baseTimeout))
            {
                m_updateRunning = true;
                m_persistency.clear(m_updateRunning);
                ret = STATUS_SUCCESS;
            }
        }
        else
        {
            LOG_ERROR() << "Update already running.";
            ret = STATUS_NOT_ALLOWED_MULTIPLE_UPDATE_SESSIONS;
        }
    }
    else
    {
        LOG_ERROR() << "Cannot start update before startup finished.";
        ret = STATUS_REJECTED;
    }

    LOG_INFO() << "UpdateRequest::RequestUpdateSession() result = "
               << std::to_string(int(ret)); /** \note Log used for QT */

    Promise<OutputRequestUpdateSession> promise;
    promise.set_value(OutputRequestUpdateSession{ret});
    return promise.get_future();
}

Future<OutputPrepareUpdate>
CUpdateRequestSkeletonImpl::PrepareUpdate(const ara::sm::FunctionGroupList f_functionGroupList)
{
    std::vector<std::string> fgs = toStdVector(f_functionGroupList);

    LOG_INFO() << "UpdateRequest::PrepareUpdate(" << JoinStrings(fgs, ',') << ") received"; /** \note Log used for QT */
    auto ret{STATUS_PREPARE_UPDATE_FAILED};

    for (auto rejectUpdateFG : m_rejectUpdateFGList)
    {
        if (std::find(fgs.begin(), fgs.end(), rejectUpdateFG) != fgs.end())
        {
            LOG_ERROR() << quote(rejectUpdateFG) << " is not allowed in PrepareUpdate FGList";
            ret = STATUS_REJECTED;
            break;
        }
    }
    if (ret != STATUS_REJECTED)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_startupFinished && m_updateRunning)
        {
            // Multiply timeout by number of function groups requested.
            std::chrono::milliseconds timeout = m_baseTimeout * (1 + fgs.size());

            // Send EV_EH_PREPARE_UPDATE and wait for response.
            /* RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion,
            "False positive: vector initialization list, see PWI #39591", false); */
            if (request({EV_EH_PREPARE_UPDATE, JoinStrings(fgs, FUNCTION_GROUP_LIST_DELIMITER)},
                        EV_EH_PREPARE_UPDATE_SUCCESS, {EV_EH_PREPARE_UPDATE_FAILURE}, timeout))
            {
                m_reloadEcuCfgRequired = true;
                ret                    = STATUS_SUCCESS;
            }
        }
        else
        {
            LOG_ERROR() << "Update not started.";
            ret = STATUS_REJECTED;
        }
    }

    LOG_INFO() << "UpdateRequest::PrepareUpdate() result = " << std::to_string(int(ret)); /** \note Log used for QT */

    Promise<OutputPrepareUpdate> promise;
    promise.set_value(OutputPrepareUpdate{ret});
    return promise.get_future();
}

Future<OutputVerifyUpdate>
CUpdateRequestSkeletonImpl::VerifyUpdate(const ara::sm::FunctionGroupList f_functionGroupList)
{
    std::vector<std::string> fgs = toStdVector(f_functionGroupList);

    LOG_INFO() << "UpdateRequest::VerifyUpdate(" << JoinStrings(fgs, ',') << ") received"; /** \note Log used for QT */
    auto ret{STATUS_VERIFY_UPDATE_FAILED};

    for (auto rejectUpdateFG : m_rejectUpdateFGList)
    {
        if (std::find(fgs.begin(), fgs.end(), rejectUpdateFG) != fgs.end())
        {
            LOG_ERROR() << quote(rejectUpdateFG) << " is not allowed in VerifyUpdate FGList";
            ret = STATUS_REJECTED;
            break;
        }
    }
    if (ret != STATUS_REJECTED)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_startupFinished && m_updateRunning)
        {
            if ((false == m_reloadEcuCfgRequired) || (m_ecucfg.reloadEcuCfg()))
            {
                m_reloadEcuCfgRequired = false;
                // Multiply timeout by number of function groups requested.
                std::chrono::milliseconds timeout = m_baseTimeout * (1 + fgs.size());
                // Send EV_EH_VERIFY_UPDATE and wait for response.
                /* RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion,
                "False positive: vector initialization list, see PWI #39591", false);*/
                if (request({EV_EH_VERIFY_UPDATE, JoinStrings(fgs, FUNCTION_GROUP_LIST_DELIMITER)},
                            EV_EH_VERIFY_UPDATE_SUCCESS, {EV_EH_VERIFY_UPDATE_FAILURE}, timeout))
                {
                    m_persistency.addVerifyUpdateFGs(fgs);
                    ret = STATUS_SUCCESS;
                }
            }
        }
        else
        {
            LOG_ERROR() << "Update not started.";
            ret = STATUS_REJECTED;
        }
    }

    LOG_INFO() << "UpdateRequest::VerifyUpdate() result = " << std::to_string(int(ret)); /** \note Log used for QT */

    Promise<OutputVerifyUpdate> promise;
    promise.set_value(OutputVerifyUpdate{ret});
    return promise.get_future();
}
Future<OutputStopUpdateSession> CUpdateRequestSkeletonImpl::StopUpdateSession(void)
{
    LOG_INFO() << "UpdateRequest::StopUpdateSession() received"; /** \note Log used for QT */

    auto ret{STATUS_REJECTED};

    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_startupFinished && m_updateRunning)
    {
        const auto& fgs = m_persistency.getVerifyUpdateFGs();

        // Multiply timeout by number of function groups requested.
        std::chrono::milliseconds timeout = m_baseTimeout * (1 + fgs.size());

        // Send EV_EH_STOP_UPDATE and wait for response.
        /* RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion,
        "False positive: vector initialization list, see PWI #39591", false);*/
        if (!request({EV_EH_STOP_UPDATE, JoinStrings(fgs, FUNCTION_GROUP_LIST_DELIMITER)}, EV_EH_STOP_UPDATE_SUCCESS,
                     {EV_EH_STOP_UPDATE_FAILURE}, timeout))
        {
            LOG_ERROR() << "UpdateRequest::StopUpdateSession() failed"; /** \note Log used for QT */
        }
        else
        {
            LOG_INFO() << "UpdateRequest::StopUpdateSession() successful"; /** \note Log used for QT */
            ret = STATUS_SUCCESS;
        }

        // We consider the update stopped in any case.
        m_updateRunning = false;
        m_persistency.clear(m_updateRunning);
    }
    else
    {
        LOG_ERROR() << "UpdateRequest::StopUpdateSession() rejected"; /** \note Log used for QT */
    }
    Promise<OutputStopUpdateSession> promise;
    promise.set_value(OutputStopUpdateSession{ret});
    return promise.get_future();
}

Future<OutputResetMachine> CUpdateRequestSkeletonImpl::ResetMachine()
{
    LOG_INFO() << "UpdateRequest::ResetMachine() received"; /** \note Log used for QT */

    auto ret{STATUS_RESET_MACHINE_FAILED};

    std::lock_guard<std::mutex> lock(m_mutex);
    if (m_startupFinished && m_updateRunning)
    {
        // Send EV_EH_RESET_MACHINE_SET_FG_STATE and wait for response.
        /* RULECHECKER_comment(1, 4, check_underlying_cvalue_conversion,
        "False positive: vector initialization list, see PWI #39591", false);*/
        if (request({EV_EH_RESET_MACHINE_SET_FG_STATE, MACHINE_FG_RESET_DATA},
                    {EV_FGM_SET_FG_STATE_SUCCESS, MACHINE_FG_RESET_DATA},
                    {{EV_FGM_SET_FG_STATE_FAIL, MACHINE_FG_RESET_DATA},
                     {EV_FGM_SET_FG_STATE_INVALID, MACHINE_FG_RESET_DATA}},
                    m_baseTimeout))
        {
            ret = STATUS_SUCCESS;
        }
    }
    else
    {
        LOG_ERROR() << "Update not started.";
        ret = STATUS_REJECTED;
    }

    LOG_INFO() << "UpdateRequest::ResetMachine() result = " << std::to_string(int(ret)); /** \note Log used for QT */

    Promise<OutputResetMachine> promise;
    promise.set_value(OutputResetMachine{ret});
    return promise.get_future();
}

Future<OutputPrepareRollback>
CUpdateRequestSkeletonImpl::PrepareRollback(const ara::sm::FunctionGroupList f_functionGroupList)
{
    std::vector<std::string> fgs = toStdVector(f_functionGroupList);
    LOG_INFO() << "UpdateRequest::PrepareRollback(" << JoinStrings(fgs, ',')
               << ") received"; /** \note Log used for QT */
    auto ret{STATUS_PREPARE_ROLLBACK_FAILED};

    for (auto rejectUpdateFG : m_rejectUpdateFGList)
    {
        if (std::find(fgs.begin(), fgs.end(), rejectUpdateFG) != fgs.end())
        {
            LOG_ERROR() << quote(rejectUpdateFG) << " is not allowed in PrepareRollback FGList";
            ret = STATUS_REJECTED;
            break;
        }
    }
    if (ret != STATUS_REJECTED)
    {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_startupFinished && m_updateRunning)
        {
            // Multiply timeout by number of function groups requested.
            std::chrono::milliseconds timeout = m_baseTimeout * (1 + fgs.size());

            // Send EV_EH_PREPARE_ROLLBACK and wait for response.
            /*RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion,
            "False positive: vector initialization list, see PWI #39591", false);*/
            if (request({EV_EH_PREPARE_ROLLBACK, JoinStrings(fgs, FUNCTION_GROUP_LIST_DELIMITER)},
                        EV_EH_PREPARE_ROLLBACK_UPDATE_SUCCESS, {EV_EH_PREPARE_ROLLBACK_UPDATE_FAILURE}, timeout))
            {
                m_reloadEcuCfgRequired = true;
                m_persistency.clear(m_updateRunning);
                ret = STATUS_SUCCESS;
            }
        }
        else
        {
            LOG_ERROR() << "Update not started.";
            ret = STATUS_REJECTED;
        }
    }

    LOG_INFO() << "UpdateRequest::PrepareRollback() result = " << std::to_string(int(ret)); /** \note Log used for QT */

    Promise<OutputPrepareRollback> promise;
    promise.set_value(OutputPrepareRollback{ret});
    return promise.get_future();
}

std::vector<std::string> CUpdateRequestSkeletonImpl::toStdVector(const ara::sm::FunctionGroupList& f_fgs)
{
    std::vector<std::string> ret;

    for (const auto& fg : f_fgs)
    {
        ret.push_back(std::string(fg.begin(), fg.end()));
    }

    return ret;
}

bool CUpdateRequestSkeletonImpl::request(Event                     f_request,
                                         Event                     f_successEvent,
                                         const std::vector<Event>& f_failureEvents,
                                         std::chrono::milliseconds f_timeout)
{
    auto ret{false};

    std::unique_lock<std::mutex> lock(m_response.mutex);

    m_response.expected = f_failureEvents;
    m_response.expected.push_back(f_successEvent);
    m_response.received = EV_INVALID;

    m_eh.acceptEvent(f_request.id, f_request.data);

    // wait_for() will release the mutex, allowing acceptEventEh to aquire it in order to set m_response.received.
    if (m_response.condition.wait_for(lock, f_timeout, [&]() { return m_response.received != EV_INVALID; }))
    {
        ret = (f_successEvent.id == m_response.received);
    }
    else
    {
        LOG_ERROR() << "Requesting " << m_eh.getEventInfo(f_request.id, f_request.data) << " timed out.";
    }

    // Reset m_response.expected, so that acceptEventFromEh() does not notify anymore.
    m_response.expected.clear();

    return ret;
}

void CUpdateRequestSkeletonImpl::onStartupFinished()
{
    // No need for locking m_mutex here, because the only caller (acceptEventFromEh) already locked it.
    m_startupFinished = true;

    // In case an update was running (we had a system reset), we shall request OSM to
    // go into UPDATE state now.
    if (m_updateRunning)
    {
        LOG_INFO() << "Update supposed to be running. Request StartUpdate.";
        /*RULECHECKER_comment(1, 2, check_underlying_cvalue_conversion,
        "False positive: vector initialization list, see PWI #39591", false);*/
        auto ret = m_requestStartThread.start([&]() {
            if (request(EV_EH_START_UPDATE, EV_OSM_START_UPDATE_OK, {EV_OSM_START_UPDATE_REQ_NOK}, m_startupTimeout))
            {
                std::unique_lock<std::mutex> lock(m_mutex);
                const auto&                  fgs = m_persistency.getVerifyUpdateFGs();
                lock.unlock();

                if (!fgs.empty())
                {
                    m_eh.acceptEvent(EV_EH_PERSISTED_VERIFY_UPDATE_FGS,
                                     JoinStrings(fgs, FUNCTION_GROUP_LIST_DELIMITER));
                }
            }
            else
            {
                LOG_ERROR() << "Start update session is ongoing, but the OSM could not set to state Update.";
                std::lock_guard<std::mutex> lock(m_mutex);
                m_updateRunning = false;
                m_persistency.clear(m_updateRunning);
            }
        });

        static_cast<void>(ret);
    }
}  // namespace eh

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
