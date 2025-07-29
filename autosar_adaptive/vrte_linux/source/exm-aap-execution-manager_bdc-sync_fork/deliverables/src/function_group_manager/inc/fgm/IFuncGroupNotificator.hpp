//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2017 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

///  @file      IFuncGroupNotificator.hpp
///  @brief     Interface Definition: FGC <-> FGM FuncGroupNotificator
///  @copyright Robert Bosch GmbH  2018
///  @author    Christopher Schwager


#ifndef _IFUNCGROUPNOTIFICATOR_HPP_INCLUDED
#define _IFUNCGROUPNOTIFICATOR_HPP_INCLUDED

#include <stdint.h>
#include "utils/FuncGroupId.hpp"
#include "utils/FuncGroupStateId.hpp"
#include "../../../../inc/bosch/vrte/exm/StateClientResult.hpp" // SPONGE temporary for build

namespace exm
{

/// @class    IFuncGroupNotificator
///  @brief    Abstract class which defines the acknowledgment of function group state change

class IFuncGroupNotificator
{
public:
    /// @brief Destructor
    virtual ~IFuncGroupNotificator()
    {
    };

    // rule of five
    IFuncGroupNotificator() = default;
    IFuncGroupNotificator(const IFuncGroupNotificator&) = delete;
    IFuncGroupNotificator(IFuncGroupNotificator&&) = delete;
    IFuncGroupNotificator& operator=(const IFuncGroupNotificator&) = delete;
    IFuncGroupNotificator& operator=(IFuncGroupNotificator&&) = delete;

    /// @brief State of a function group is set
    /// @param[in]   group       Id of the Function Group
    /// @param[in]   state       Id of the new Function Group State

    virtual void FuncGroupStateChanged(
            const FuncGroupId &group,
            const FuncGroupStateId &state) = 0;

    /// @brief State of a function group is set
    /// @param[in]   group       Id of the Function Group
    /// @param[in]   state       Id of the new Function Group State
    /// @param[in]   cause       The cause if any for the failure
    virtual void FuncGroupStateChanged(
        const FuncGroupId &group,
        const FuncGroupStateId &state,
        ::bosch::vrte::exm::StateClientResult& cause) = 0;
};
}

#endif
