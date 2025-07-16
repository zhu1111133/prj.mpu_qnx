//==============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2023 by Robert Bosch GmbH. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//==============================================================================

#ifndef PHMRECOVERYACTION_HPP_INCLUDED
#define PHMRECOVERYACTION_HPP_INCLUDED

#include <map>
#include <string>

#include "ara/phm/recovery_action.h"
#include "ara/runtime.h"
#include "bosch/vrte/stm/ecucfg/iconfigmanager.hpp"
#include "bosch/vrte/stm/eh/ieventhandler.hpp"
#include "bosch/vrte/stm/eh/iexternalinterface.hpp"
#include "bosch/vrte/stm/eventloop.hpp"
#include "bosch/vrte/stm/pluginmanager/plugin.hpp"
#include "bosch/vrte/stm/pluginmanager/pluginexternalinterface.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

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

    /// @brief RecoveryHandler for STM
    /// @param [in] executionError  Information on detected error, shall give further
    ///                             information for error recovery.
    /// @param [in] supervision     The type of local supervision which failed
    void RecoveryHandler(const ara::exec::ExecutionErrorEvent& f_executionError,
                         ara::phm::TypeOfSupervision           f_supervision) override;

    /// @brief:    Accept event from other stm components
    /// @param[in] f_event : Event sent by other component
    /// @param[in] f_data : Event payload
    void acceptEventFromEh(const uint64_t f_event, const std::string& f_data) override;

    /// @brief     Function to process incoming stm events
    /// @param[in] f_event : Received stm event
    /// @param[in] f_data  : Event payload
    void handleEvent(const uint64_t f_event, const std::string& f_data);

private:
    std::shared_ptr<std::timed_mutex>                        addToWaitList(const std::string& f_eventString);
    std::shared_ptr<std::timed_mutex>                        findInWaitList(const std::string& f_eventString);
    void                                                     removeFromWaitList(const std::string& f_eventString);
    CIEventHandler&                                          m_eh;
    CEventLoop                                               m_events;
    std::mutex                                               m_wait_list_lock;
    std::map<std::string, std::shared_ptr<std::timed_mutex>> m_wait_list;
    const ecucfg::CIConfigManager&                           m_ecucfg;
};

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // PHMRECOVERYACTION_HPP_INCLUDED
