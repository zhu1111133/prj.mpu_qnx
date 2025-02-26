//====================================================================================
// C O P Y R I G H T
//------------------------------------------------------------------------------------
// © 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation. All rights reserved.
//
// The reproduction, distribution and utilization of this file as
// well as the communication of its contents to others without express
// authorization is prohibited. Offenders will be held liable for the
// payment of damages. All rights reserved in the event of the grant
// of a patent, utility model or design.
//====================================================================================
//
/// @file   MachineStateManager.hpp
/// @brief  Definition of class MachineStateManager
//====================================================================================

#ifndef _MSM_MACHINESTATEMANAGER_HPP_
#define _MSM_MACHINESTATEMANAGER_HPP_

#include "ISpecialStateTransitionCheck.hpp"

namespace exm
{
namespace msm
{

/// @brief This class handles machine shutdown and restart requests
class MachineStateManager : public ISpecialStateTransitionCheck
{
public:
    ~MachineStateManager() override = default; ///< destructor
    MachineStateManager();                     ///< constructor

    /// @brief No copy constructor needed.
    MachineStateManager(const MachineStateManager&) = delete;

    /// @brief No copy assignment operator needed.
    MachineStateManager& operator=(const MachineStateManager&) = delete;

    // rule of five
    MachineStateManager(MachineStateManager&&) = delete;
    MachineStateManager& operator=(MachineStateManager&&) = delete;

    /// @brief request for machine shutdown or restart
    /// @param[in] fgid = typically MachineState
    /// @param[in] fgsid = typically SHUTDOWN or RESTART
    /// @retval NOTHING_SPECIAL = Shutdown Manager is disabled or some other non-significant error
    /// @retval IGNORE_REQUEST = Shutdown initiated, ignore further requests
    SpecialAction CheckTransition(const FuncGroupId&, const FuncGroupStateId&) override;
};

} // namespace msm
} // namespace exm

#endif /* header include protection */
