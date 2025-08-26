//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/phm/phmrecoveryaction/phmrecoveryaction.hpp
/// @brief     Header for CPhmRecoveryAction class
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef PHMRECOVERYACTION_HPP_INCLUDED
#define PHMRECOVERYACTION_HPP_INCLUDED

#include <map>

#include "ara/phm/recovery_action.h"
#include "ara/runtime.h"
#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/pluginmanager/plugin.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginexternalinterface.hpp"
#include "bosch/vrte/stm/types.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

/* RULECHECKER_comment(3, 1, check_multiple_non_interface_bases,
"Wrong detect from Astree, see PWI #48449", false); */
/// @brief class to get a connection to PHM recovery
class CPhmRecoveryAction : public CIExternalInterface, public ara::phm::RecoveryAction
{
public:
    /// @brief Creation of an RecoveryAction for STM
    /// @param [in] instance  Instance specifier to the PPortPrototype of a Phm RecoveryActionInterface for STM
    CPhmRecoveryAction(const ara::core::InstanceSpecifier& instance,
                       CIEventHandler&                     f_eh,
                       ecucfg::CIConfigManager&            f_ecucfg);

    /// @brief destructor
    ~CPhmRecoveryAction() override;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CPhmRecoveryAction);

    /// @brief RecoveryHandler for STM (obsolete)
    /// @param [in] executionError  Information on detected error, shall give further
    ///                             information for error recovery.
    /// @param [in] supervision     The type of local supervision which failed
    void RecoveryHandler(const ara::exec::ExecutionErrorEvent& executionError,
                         ara::phm::TypeOfSupervision           supervision) override;

    /// @brief Asynchronous RecoveryHandler for STM
    /// @param [in] executionError  Information on detected error, shall give further
    ///                             information for error recovery.
    /// @param [in] supervision     The type of local supervision which failed
    /// @return                     Future containing the result of the execution of the RecoveryHandler
    ara::phm::PmrFuture<bool> RecoveryHandlerAsync(const ara::exec::ExecutionErrorEvent& executionError,
                                                   ara::phm::TypeOfSupervision           supervision) override;

    /// @brief    Accept event from other stm components
    /// @param[in] f_event : Event sent by other component
    /// @param[in] f_data : Event payload
    void acceptEventFromEh(const uint64_t f_event, const String& f_data) override;

    /// @brief     Function to process incoming stm events
    /// @param[in] f_event : Received stm event
    /// @param[in] f_data  : Event payload
    void handleEvent(const uint64_t f_event, const String& f_data);

private:
    using WaitElement = ara::phm::PmrPromise<bool>;
    /// @brief     Add event to waiting list
    /// @param[in] f_eventString : event name
    ///@return     Pointer to added element
    std::shared_ptr<WaitElement> addToWaitList(const String& f_eventString);
    /// @brief     Find event from waiting list
    /// @param[in] f_eventString : event name
    ///@return     Pointer to found element
    std::shared_ptr<WaitElement> findInWaitList(const String& f_eventString);
    /// @brief     Remove event from waiting list
    /// @param[in] f_eventString : event name
    void                                      removeFromWaitList(const String& f_eventString);
    CIEventHandler&                           m_eh;
    const String                              m_InterfacePluginName;
    CEventLoop                                m_events;
    std::mutex                                m_wait_list_lock;
    Map<String, std::shared_ptr<WaitElement>> m_wait_list;
    List<std::shared_ptr<WaitElement>>        m_completed_list;  // workaround for PWI #61844
    const ecucfg::CIConfigManager&            m_ecucfg;
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // PHMRECOVERYACTION_HPP_INCLUDED
