//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
/// @copyright (c) 2019 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file   MachineStateManager.cpp
/// @brief  Definition of class MachineStateManager
//=============================================================================

#include "msm/MachineStateManager.hpp"

namespace exm {
namespace msm {

MachineStateManager::~MachineStateManager() {
}

MachineStateManager::MachineStateManager()
    : ISpecialStateTransitionCheck()
{
}

SpecialAction MachineStateManager::CheckTransition( const FuncGroupId&, const FuncGroupStateId&)
{
    return SpecialAction::NOTHING_SPECIAL;
}


} // namespace
} // namespace
