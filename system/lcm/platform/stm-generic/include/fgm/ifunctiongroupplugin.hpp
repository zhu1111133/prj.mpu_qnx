//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/fgm/include/bosch/vrte/stm/fgm/ifunctiongroupplugin.hpp
/// @brief     Interface for FGM plugins.
/// @copyright Robert Bosch GmbH 2018-2022
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_FGM_IFUNCTIONGROUPPLUGIN_HPP_INCLUDED
#define BOSCH_VRTE_STM_FGM_IFUNCTIONGROUPPLUGIN_HPP_INCLUDED

#include "EventHelper.hpp"
#include "pluginmanager/iplugin.hpp"

namespace stm
{

namespace eh
{

}  // namespace eh

namespace fgm
{

class CIFunctionGroup;

/// @brief Interface for FGM plugins
class CIFunctionGroupPlugin : public virtual pluginmanager::CIPlugin    /*PRQA S 2650*/
{
public:
    /**
     * @brief Create the internal state machine.
     *
     * @param f_fg      FunctionGroup
     */
    virtual void create(msg_loop::EventHelper &event_helper, CIFunctionGroup& f_fg) = 0;

    virtual void acceptEvent(const uint64_t f_event, const std::string& f_data = std::string()) = 0;

    /**
     * @brief Destroy the internal state machine.
     */
    virtual void destroy() = 0;
};  // class CIFunctionGroupPlugin

}  // namespace fgm
}  // namespace stm

#endif  // BOSCH_VRTE_STM_FGM_IFUNCTIONGROUPPLUGIN_HPP_INCLUDED
