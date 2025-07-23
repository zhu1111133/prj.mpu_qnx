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
/// @file   MachineStateManager.cpp
/// @brief  Definition of class MachineStateManager
//====================================================================================

#include "msm/MachineStateManager.hpp"

namespace exm
{
namespace msm
{

MachineStateManager::MachineStateManager() : ISpecialStateTransitionCheck() {}

SpecialAction MachineStateManager::CheckTransition(const FuncGroupId&, const FuncGroupStateId&)
{
    return SpecialAction::NOTHING_SPECIAL;
}

} // namespace msm
} // namespace exm
