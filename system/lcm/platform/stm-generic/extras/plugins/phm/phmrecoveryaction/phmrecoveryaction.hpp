#ifndef PHMRECOVERYACTION_HPP_INCLUDED
#define PHMRECOVERYACTION_HPP_INCLUDED

#include <map>
#include <string>

#include "ara/phm/recovery_action.h"
#include "ara/runtime.h"
#include "ecucfg/iconfigmanager.hpp"

#include "pluginmanager/plugin.hpp"
#include "pluginmanager/pluginexternalinterface.hpp"
#include "utilitymacros.hpp"

#include "EventHelper.hpp"
#include "evt/message_power_manager.hpp"

namespace stm
{
namespace eh
{

/// @brief class to get a connection to PHM recovery
class CPhmRecoveryAction : public ara::phm::RecoveryAction
{
public:
    /// @brief Creation of an RecoveryAction for STM
    /// @param [in] instance  Instance specifier to the PPortPrototype of a Phm RecoveryActionInterface for STM
    CPhmRecoveryAction(const ara::core::InstanceSpecifier& instance,
                       const ecucfg::CIConfigManager&            f_ecucfg);

    /// @brief destructor
    ~CPhmRecoveryAction() noexcept override
    {
        constexpr uint32_t unused = 0;
        if (unused >= 0)
        {
        }
    }

    void Stop();

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CPhmRecoveryAction);

#ifndef VRTE_R2408
    /// @brief RecoveryHandler for STM
    /// @param [in] executionError  Information on detected error, shall give further
    ///                             information for error recovery.
    /// @param [in] supervision     The type of local supervision which failed
    void RecoveryHandler(const ara::exec::ExecutionErrorEvent& f_executionError,
                         ara::phm::TypeOfSupervision           f_supervision) override;
#else
    /// @brief RecoveryHandler for STM
    /// @param [in] executionError  Information on detected error, shall give further
    ///                             information for error recovery.
    /// @param [in] supervision     The type of local supervision which failed
    void RecoveryHandler(const ara::exec::ExecutionErrorEvent& f_executionError,
                         ara::phm::TypeOfSupervision           f_supervision) override;
    /// @brief Asynchronous RecoveryHandler for STM
    /// @param [in] executionError  Information on detected error, shall give further
    ///                             information for error recovery.
    /// @param [in] supervision     The type of local supervision which failed
    /// @return                     Future containing the result of the execution of the RecoveryHandler
    ara::phm::PmrFuture<bool> RecoveryHandlerAsync(const ara::exec::ExecutionErrorEvent& executionError,
                                                   ara::phm::TypeOfSupervision           f_supervision) override;
#endif
private:
    msg_loop::EventHelper _event_helper;
};

}  // namespace eh
}  // namespace stm


#endif  // PHMRECOVERYACTION_HPP_INCLUDED
