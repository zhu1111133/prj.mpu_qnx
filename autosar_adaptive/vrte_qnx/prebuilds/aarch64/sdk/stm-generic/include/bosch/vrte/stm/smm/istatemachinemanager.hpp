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
/// @file      libs/smm/include/bosch/vrte/stm/smm/istatemachinemanager.hpp
/// @brief     Base class for State Machine Manager subcomponent
/// @copyright DENSO Corporation 2018-2024
/// @author    PiNTeam
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_SMM_ISTATEMACHINEMANAGER_HPP_INCLUDED
#define BOSCH_VRTE_STM_SMM_ISTATEMACHINEMANAGER_HPP_INCLUDED

#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/types.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace smm
{

class CIStateMachineManager : public CIEventAcceptor
{
public:
    virtual ~CIStateMachineManager() = default;
};

}  // namespace smm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_SMM_ISTATEMACHINEMANAGER_HPP_INCLUDED
