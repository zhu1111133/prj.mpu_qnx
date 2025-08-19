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
/// @file      extras/plugins/external_interfaces/update_request/updaterequestinterfaceimpl.hpp
/// @brief     UpdateRequest interface implementation header file
/// @copyright DENSO Corporation 2018-2024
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
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/thread.hpp"
#include "bosch/vrte/stm/timeout.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"
#include "updatepersistency.hpp"

#include <chrono>
#include <mutex>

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

using ara::sm::stmStateManagementErrorType;

class CIEventHandler;

/// @brief CUpdateRequestSkeletonImpl is the implementation class of the UpdateRequest
///        ara::com interface.
/*RULECHECKER_comment(2, 1, check_multiple_non_interface_bases,
 "False Positive, CIExternalInterface is an interface class ", false); */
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

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CUpdateRequestSkeletonImpl);

    /// @brief See description in CIExternalInterface
    ///
    /// @details: Make sure to call this method from a different thread context than the interface methods.
    ///           This will be the case in STM, as acceptEventFromEh() will be called by the EH handleEvent()
    ///           thread and the interface methods by ara:com threads.
    void acceptEventFromEh(const uint64_t f_event, const String& f_data = String()) override;

    /// --------------- service interface methods ---------------

    /// @brief      Has to be called by UCM after STM allowed to update.
    ///             STM will decline this request when StartUpdateSession was not called before successfully.
    /// @param[in]  FunctionGroupList The list of FunctionGroups within the SoftwareCluster to be prepared to be
    /// updated.
    /// @details    possible application errors:
    ///                 - kRejected[5] : Requested operation was rejected due to STM/machines internal state.
    ///                 - kPrepareFailed[7] : Preparation step of update failed.
    ara::core::Future<ara::sm::update_request::OutputPrepareUpdate>
    PrepareUpdate(const ara::sm::FunctionGroupList FunctionGroupList) override;

    /// @brief      Has to be called by UCM after STM allowed to update and
    ///             the update preparation has been done. STM will decline this request
    ///             when PrepareUpdate was not called before successfully.
    /// @param[in]  FunctionGroupList The list of FunctionGroups within the SoftwareCluster to be prepared to be
    /// updated.
    /// @details    possible application errors:
    ///                 - kRejected[5] : Requested operation was rejected due to STM/machines internal state.
    ///                 - kVerifyFailed[6] : Verification step of update failed.
    ara::core::Future<ara::sm::update_request::OutputVerifyUpdate>
    VerifyUpdate(const ara::sm::FunctionGroupList FunctionGroupList) override;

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
    /// @param[in]  FunctionGroupList The list of FunctionGroups within the SoftwareCluster to be prepared to be
    /// updated.
    /// @details    possible application errors:
    ///                 - kRejected[5] : Requested operation was rejected due to STM/machines internal state.
    ///                 - kRollbackFailed[8] : Rollback step of update failed.
    ara::core::Future<ara::sm::update_request::OutputPrepareRollback>
    PrepareRollback(const ara::sm::FunctionGroupList FunctionGroupList) override;

private:
    /// @brief     Function to process stm events
    /// @param[in] f_event : Received stm event
    /// @param[in] f_data  : string containing the data for the event
    void handleEvent(const uint64_t f_event, const String& f_data = String());

    /// @brief     Function to process RequestUpdate response events
    /// @param[in] f_event : Received stm event
    /// @param[in] f_data  : string containing the data for the event
    void handleEventRequestUpdate(const uint64_t f_event, const String& f_data = String());

    /// @brief     Function to process RequestUpdate response events
    /// @param[in] f_event : Received stm event
    /// @param[in] f_data  : string containing the data for the event
    void handleEventRequestUpdateAfterReset(const uint64_t f_event, const String& f_data = String());

    /// @brief     Function to process PrepareUpdate response events
    /// @param[in] f_event : Received stm event
    /// @param[in] f_data  : string containing the data for the event
    void handleEventPrepareUpdate(const uint64_t f_event, const String& f_data = String());

    /// @brief     Function to process VerifyUpdate response events
    /// @param[in] f_event : Received stm event
    /// @param[in] f_data  : string containing the data for the event
    void handleEventVerifyUpdate(const uint64_t f_event, const String& f_data = String());

    /// @brief     Function to process StopUpdate response events
    /// @param[in] f_event : Received stm event
    /// @param[in] f_data  : string containing the data for the event
    void handleEventStopUpdate(const uint64_t f_event, const String& f_data = String());

    /// @brief     Function to process ResetMachine response events
    /// @param[in] f_event : Received stm event
    /// @param[in] f_data  : string containing the data for the event
    void handleEventResetMachine(const uint64_t f_event, const String& f_data = String());

    /// @brief     Function to process PrepareRollback response events
    /// @param[in] f_event : Received stm event
    /// @param[in] f_data  : string containing the data for the event
    void handleEventPrepareRollback(const uint64_t f_event, const String& f_data = String());

    /// @brief Convert ara FunctionGroupList to std::vector of String.
    ///
    /// @param f_fgs        FunctionGroupList
    /// @return             Vector of Strings
    static Vector<String> toStdVector(const ara::sm::FunctionGroupList& f_fgs);

    /// @brief  Verifies if an update session is ongoing already since startup phase.
    ///         This can happen if the UCM requested a ResetMachine() or if hard reset was
    ///         triggered, e.g. low voltage.
    void checkForOngoingUpdateSession();

    /// @brief Load the list of rejected FGs from configuration.
    void loadRejectedFgsList();

    /// @brief Check if one of the given FGs is in the list of rejected FGs.
    /// @param f_fgs        List of FGs
    /// @return             true, if one of the FGs in f_fgs is to be rejected.
    bool containsRejectedFgs(const Vector<String>& f_fgs) const;

    /// @brief Set all active promises to rejected.
    /// This method is used on timeout.
    void rejectAllPromises();

    CIEventHandler& m_eh;

    ecucfg::CIConfigManager& m_ecucfg;
    CEventLoop               m_events;
    CUpdatePersistency       m_persistency;

    enum class State : uint8_t
    {
        Startup = 0,
        StartupFinished,
        UpdateRunning,
        RequestUpdate,
        RequestUpdateAfterReset,
        PrepareUpdate,
        VerifyUpdate,
        PrepareRollback,
        ResetMachine,
        StopUpdate
    };

    State m_state = State::Startup;

    ara::core::Promise<ara::sm::update_request::OutputRequestUpdateSession> m_requestUpdateSessionPromise{};
    ara::core::Promise<ara::sm::update_request::OutputPrepareUpdate>        m_prepareUpdatePromise{};
    ara::core::Promise<ara::sm::update_request::OutputVerifyUpdate>         m_verifyUpdatePromise{};
    ara::core::Promise<ara::sm::update_request::OutputStopUpdateSession>    m_stopUpdatePromise{};
    ara::core::Promise<ara::sm::update_request::OutputResetMachine>         m_resetMachinePromise{};
    ara::core::Promise<ara::sm::update_request::OutputPrepareRollback>      m_prepareRollbackPromise{};

    // Flag to control the reloading of the EcuCfg
    bool m_reloadEcuCfgRequired = false;

    // Flag to control whether alive tokens should sent.
    bool m_stopAliveResponse = false;

    // This mutex protects prevents concurrent calls to the interface.
    std::mutex m_mutex;

    CTimeout m_timeoutThread;

    // Timeout for the whole update session.
    std::chrono::milliseconds m_updateTimeout;

    // Timeout to wait for responses EV_SMM_SM_STARTUP_FINISHED in case a persisted update
    // state was read.
    std::chrono::milliseconds m_startupTimeout;

    // Function group list that are not allowed to update.
    Vector<String> m_rejectUpdateFGList;

    const String m_interfacePluginName{"PLUGIN_UPDATE_REQUEST"};

    // We define a memory resource to be used for the allocator. Roughly, this is the memory location
    // where the data will be stored. 
    ara::core::pmr::safe_memory_resource promiseResource_{
        ara::core::pmr::get_storage_requirement_of_promise<ara::sm::update_request::OutputVerifyUpdate, 80>()};

    // We define an allocator used later to allocate the promise. 
    ara::core::pmr::polymorphic_allocator<ara::sm::update_request::OutputVerifyUpdate> promiseAllocatorVerifyupdate_{&promiseResource_};
    ara::core::pmr::polymorphic_allocator<ara::sm::update_request::OutputRequestUpdateSession> promiseAllocatorRequestUpdateSession_{&promiseResource_};
    ara::core::pmr::polymorphic_allocator<ara::sm::update_request::OutputPrepareUpdate> promiseAllocatorPrepareUpdate_{&promiseResource_};
    ara::core::pmr::polymorphic_allocator<ara::sm::update_request::OutputStopUpdateSession> promiseAllocatorStopUpdateSession_{&promiseResource_};
    ara::core::pmr::polymorphic_allocator<ara::sm::update_request::OutputPrepareRollback> promiseAllocatorPrepareRollback_{&promiseResource_};
    ara::core::pmr::polymorphic_allocator<ara::sm::update_request::OutputResetMachine> promiseAllocatorResetMachine_{&promiseResource_};
    

    // Return values of update methods.
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860, variable is used in cpp file
    static const stmStateManagementErrorType STATUS_SUCCESS{0U};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860, variable is used in cpp file
    static const stmStateManagementErrorType STATUS_REJECTED{5U};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860, variable is used in cpp file
    static const stmStateManagementErrorType STATUS_VERIFY_UPDATE_FAILED{6U};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860, variable is used in cpp file
    static const stmStateManagementErrorType STATUS_PREPARE_UPDATE_FAILED{7U};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860, variable is used in cpp file
    static const stmStateManagementErrorType STATUS_PREPARE_ROLLBACK_FAILED{8U};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860, variable is used in cpp file
    static const stmStateManagementErrorType STATUS_NOT_ALLOWED_MULTIPLE_UPDATE_SESSIONS{9U};
    // coverity[autosar_cpp14_a0_1_1_violation:FALSE] #49860, variable is used in cpp file
    static const stmStateManagementErrorType STATUS_RESET_MACHINE_FAILED{11U};

    // Data for a MachineFG reset request.
    /* RULECHECKER_comment(2, 1, check_c_style_array,
    "False positive: static constexpr data member of a C-style array type are an exception and allowed", false);*/
    const String MACHINE_FG_RESET_DATA{"MachineFG;RestartOS"};      // TODO remove this variable, since this plugin no longer has visibility about the Restart procedure
};  // class CUpdateRequestSkeletonImpl

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // UPDATEREQUESTINTERFACEIMPL_HPP_INCLUDED
