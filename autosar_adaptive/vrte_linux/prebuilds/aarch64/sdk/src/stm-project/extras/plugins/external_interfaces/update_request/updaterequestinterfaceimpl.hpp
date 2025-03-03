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
/// @file      extras/plugins/external_interfaces/update_request/updaterequestinterfaceimpl.hpp
/// @brief     UpdateRequest interface implementation header file
/// @copyright DENSO Corporation 2018-2022
/// @author    PiNTeam EM/STM Team
//
//=============================================================================
// Header for implementation of Service Interface UpdateRequest for Skeleton.
// This interface is based on the SWS StateManagement 20-11. The interface
// shall provided several methods in order tht the UCM can perform an
// update of a Software Package.

#ifndef UPDATEREQUESTINTERFACEIMPL_HPP_INCLUDED
#define UPDATEREQUESTINTERFACEIMPL_HPP_INCLUDED

#include "ara/sm/update_request/updaterequest_skeleton.h"

#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventconstants.hpp"
#include "bosch/vrte/stm/thread.hpp"
#include "updatepersistency.hpp"

#include <atomic>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <string>
#include <vector>

namespace bosch
{
namespace vrte
{
namespace stm
{

namespace ecucfg
{
class CIConfigManager;
}

namespace persistency
{
class CIPersistencyHandler;
}

namespace eh
{

class CIEventHandler;

/// @brief CUpdateRequestSkeletonImpl is the implementation class of the UpdateRequest
///        ara::com interface.
class CUpdateRequestSkeletonImpl : public ara::sm::update_request::skeleton::UpdateRequestSkeleton,
                                   public CIExternalInterface
{
public:
    /// @brief Constructor
    ///
    /// @param f_eh             Reference to EH
    /// @param f_ecucfg         Reference to ConfigManager
    /// @param f_persistency    Reference to PersistencyHandler
    CUpdateRequestSkeletonImpl(CIEventHandler&                    f_eh,
                               ecucfg::CIConfigManager&           f_ecucfg,
                               persistency::CIPersistencyHandler& f_persistency);

    /// @brief Destructor
    ~CUpdateRequestSkeletonImpl() override;

    /// @brief See description in CIExternalInterface
    ///
    /// @details: Make sure to call this method from a different thread context than the interface methods.
    ///           This will be the case in STM, as acceptEventFromEh() will be called by the EH handleEvent()
    ///           thread and the interface methods by ara:com threads.
    void acceptEventFromEh(const uint64_t f_event, const std::string& f_data = std::string()) override;

    /// --------------- service interface methods ---------------

    /// @brief      Has to be called by UCM after STM allowed to update.
    ///             STM will decline this request when StartUpdateSession was not called before successfully.
    /// @param[in]  The list of FunctionGroups within the SoftwareCluster to be prepared to be updated.
    /// @details    possible application errors:
    ///                 - kRejected[5] : Requested operation was rejected due to STM/machines internal state.
    ///                 - kPrepareFailed[7] : Preparation step of update failed.
    ara::core::Future<ara::sm::update_request::OutputPrepareUpdate>
    PrepareUpdate(const ara::sm::FunctionGroupList f_functionGroupList) override;

    /// @brief      Has to be called by UCM after STM allowed to update and
    ///             the update preparation has been done. STM will decline this request
    ///             when PrepareUpdate was not called before successfully.
    /// @param[in]  The list of FunctionGroups within the SoftwareCluster to be prepared to be updated.
    /// @details    possible application errors:
    ///                 - kRejected[5] : Requested operation was rejected due to STM/machines internal state.
    ///                 - kVerifyFailed[6] : Verification step of update failed.
    ara::core::Future<ara::sm::update_request::OutputVerifyUpdate>
    VerifyUpdate(const ara::sm::FunctionGroupList f_functionGroupList) override;

    /// @brief      Has to be called by UCM once it has to start interaction with STM.
    ///             STM might decline this request when machine is not in a state to be updated.
    /// @details    possible application errors:
    ///                 - kRejected[5] : Requested operation was rejected due to STM/machines internal state.
    ///                 - kNotAllowedMultipleUpdateSessions[9] : Request for new session was rejected as only
    ///                   single active (update) session is allowed
    ara::core::Future<ara::sm::update_request::OutputRequestUpdateSession> RequestUpdateSession() override;

    /// @brief      Has to be called by UCM once the update is finished to let STM know that update
    ///             is done and Machine is in a stable state.
    ///             Request will be rejected when RequestUpdateSession was not called successfully before.
    /// @details    possible application errors:
    ///                 - kRejected[5] : Requested operation was rejected due to STM/machines internal state.
    ara::core::Future<ara::sm::update_request::OutputStopUpdateSession> StopUpdateSession(void) override;

    /// @brief      Requests a reset of the machine.
    ///             Before the reset is performed all information within the machine shall be persisted.
    ///             Request will be rejected when StartUpdateSession was not called successfully before.
    /// @details    possible application errors:
    ///                 - kRejected[5] : Requested operation was rejected due to STM/machines internal state.
    ara::core::Future<ara::sm::update_request::OutputResetMachine> ResetMachine() override;

    /// @brief      Has to be called by UCM after STM allowed to update.
    /// @param[in]  The list of FunctionGroups within the SoftwareCluster to be prepared to be updated.
    /// @details    possible application errors:
    ///                 - kRejected[5] : Requested operation was rejected due to STM/machines internal state.
    ///                 - kRollbackFailed[8] : Rollback step of update failed.
    ara::core::Future<ara::sm::update_request::OutputPrepareRollback>
    PrepareRollback(const ara::sm::FunctionGroupList f_functionGroupList) override;

protected:
    /// @brief Convert ara FunctionGroupList to std::vector of std::string.
    ///
    /// @param f_fgs        FunctionGroupList
    /// @return             std::vector of std::strings
    static std::vector<std::string> toStdVector(const ara::sm::FunctionGroupList& f_fgs);

    // Combining event ID with data.
    class Event
    {
    public:
        Event(uint64_t f_id)
            : id(f_id)
        {
        }
        Event(uint64_t f_id, const std::string& f_data)
            : id(f_id)
            , data(f_data)
        {
        }

        uint64_t    id;
        std::string data;
    };

    /// @brief Send a request to the STM and wait for success or failure event.
    ///
    /// @param f_requestEvent   Event to be sent as request.
    /// @param f_successEvent   Response event to consider as success.
    /// @param f_failureEvents  Response events to consider as failure.
    /// @param f_timeout        Timeout, after which the request is considered failed.
    ///
    /// @return                 false, when failure event arrives or request times out.
    ///                         true, when success event arrives in time.
    bool request(Event                     f_request,
                 Event                     f_successEvent,
                 const std::vector<Event>& f_failureEvents,
                 std::chrono::milliseconds f_timeout);

    /// @brief Called, when SM_STARTUP_FINISHED is received.
    ///
    /// @details In case a persisted update flag was found, this method
    ///          will request a StartUpdate.
    void onStartupFinished();

    CIEventHandler& m_eh;

    ecucfg::CIConfigManager& m_ecucfg;
    CUpdatePersistency       m_persistency;

    // Whether a start update was called.
    bool m_updateRunning = false;

    // Whether StartupManager sent SM_STARTUP_FINISHED
    bool m_startupFinished = false;

    // Flag to control the reloading of the EcuCfg
    bool m_reloadEcuCfgRequired;

    // This mutex protects m_updateRunning, m_startupFinished, and m_persistency.
    std::mutex m_mutex;

    // Mutex, queue, and thread condition for received events.
    struct
    {
        std::mutex              mutex;
        std::vector<Event>      expected;
        uint64_t                received = EV_INVALID;
        std::condition_variable condition;
    } m_response;

    // Thread to be used to switch thread context when requesting a StartUpdate
    // from within the acceptEventFromEh() method.
    CThread m_requestStartThread;

    // Timeout to wait for responses.
    // It is called a base timeout, because it will be multiplied with the number
    // of function groups for PrepareUpdate, VerifyUpdate, PrepareRollback, and StopUpdate.
    std::chrono::milliseconds m_baseTimeout;

    // Timeout to wait for responses SM_STARTUP_FINISHED in case a persisted update
    // state was read.
    std::chrono::milliseconds m_startupTimeout = std::chrono::seconds(30);

    // Function group list that are not allowed to update.
    std::vector<std::string> m_rejectUpdateFGList;
};  // class CUpdateRequestSkeletonImpl

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // UPDATEREQUESTINTERFACEIMPL_HPP_INCLUDED
