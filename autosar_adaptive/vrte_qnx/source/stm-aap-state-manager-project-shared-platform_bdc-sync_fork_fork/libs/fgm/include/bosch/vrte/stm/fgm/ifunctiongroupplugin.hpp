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
/// @file      libs/fgm/include/bosch/vrte/stm/fgm/ifunctiongroupplugin.hpp
/// @brief     Interface for FGM plugins.
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_FGM_IFUNCTIONGROUPPLUGIN_HPP_INCLUDED
#define BOSCH_VRTE_STM_FGM_IFUNCTIONGROUPPLUGIN_HPP_INCLUDED

#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/pluginmanager/iplugin.hpp"
#include "bosch/vrte/stm/utilitymacros.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

namespace eh
{
class CIEventHandler;
}  // namespace eh

namespace fgm
{

class CIFunctionGroup;

/* RULECHECKER_comment(3, 1, check_multiple_non_interface_bases,
"Wrong detect from Astree, see PWI #48449", false); */
/// @brief Interface for FGM plugins
class CIFunctionGroupPlugin : public virtual pluginmanager::CIPlugin, public CIEventAcceptor
{
public:
    ~CIFunctionGroupPlugin() override = default;
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CIFunctionGroupPlugin);

    /**
     * @brief Create the internal state machine.
     *
     * @param f_eh      EventHandler
     * @param f_fg      FunctionGroup
     */
    virtual void create(eh::CIEventHandler& f_eh, CIFunctionGroup& f_fg) = 0;

    /**
     * @brief Destroy the internal state machine.
     */
    virtual void destroy() = 0;

protected:
    CIFunctionGroupPlugin() = default;
};  // class CIFunctionGroupPlugin

}  // namespace fgm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_FGM_IFUNCTIONGROUPPLUGIN_HPP_INCLUDED
