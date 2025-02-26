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

///  @file      IFuncGroupNotificator.hpp
///  @brief     Interface Definition: FGC <-> FGM FuncGroupNotificator
///  @copyright 2017-2024, Robert Bosch GmbH/ETAS GmbH & DENSO Corporation
///  @author    Christopher Schwager

#ifndef _IFUNCGROUPNOTIFICATOR_HPP_INCLUDED
#define _IFUNCGROUPNOTIFICATOR_HPP_INCLUDED

#include "bosch/vrte/exm/StateClientResult.hpp"
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"

namespace exm
{

/// @class    IFuncGroupNotificator
/// @brief    Abstract class which defines the acknowledgment of function group state change
class IFuncGroupNotificator
{
public:
    /// @brief Destructor
    virtual ~IFuncGroupNotificator() = default;

    // rule of five
    IFuncGroupNotificator() = default;
    IFuncGroupNotificator(const IFuncGroupNotificator&) = delete;
    IFuncGroupNotificator(IFuncGroupNotificator&&) = delete;
    IFuncGroupNotificator& operator=(const IFuncGroupNotificator&) = delete;
    IFuncGroupNotificator& operator=(IFuncGroupNotificator&&) = delete;

    /// @brief State of a function group is set
    /// @param[in]   group       Id of the Function Group
    /// @param[in]   state       Id of the new Function Group State
    virtual void FuncGroupStateChanged(const FuncGroupId group, const FuncGroupStateId state) = 0;

    /// @brief State of a function group is set
    /// @param[in]   group       Id of the Function Group
    /// @param[in]   state       Id of the new Function Group State
    /// @param[in]   cause       The cause if any for the failure
    virtual void
    FuncGroupStateChanged(const FuncGroupId group, const FuncGroupStateId state, ::bosch::vrte::exm::StateClientResult& cause) = 0;
};
} // namespace exm

#endif
