//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2023 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/osm/include/bosch/vrte/stm/osm/ioperationalstateplugin.hpp
/// @brief     Interface for OSM plugins.
/// @copyright Robert Bosch GmbH 2018-2023
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_OSM_IOPERATIONALSTATEPLUGIN_HPP_INCLUDED
#define BOSCH_VRTE_STM_OSM_IOPERATIONALSTATEPLUGIN_HPP_INCLUDED

#include "bosch/vrte/stm/event.hpp"
#include "bosch/vrte/stm/pluginmanager/iplugin.hpp"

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

namespace ecucfg
{
class CIConfigManager;
}  // namespace ecucfg

namespace osm
{

class CIOperationalStateManager;

/// @brief Interface for OSM plugins
class CIOperationalStatePlugin : public virtual pluginmanager::CIPlugin, public CIEventAcceptor
{
public:
    /**
     * @brief Create the internal state machine.
     *
     * @param f_eh      EventHandler
     * @param f_osm     OperationalStateManager
     * @param f_ecufg   ConfigManager
     */
    virtual void
    create(eh::CIEventHandler& f_eh, CIOperationalStateManager& f_osm, const ecucfg::CIConfigManager& f_ecucfg) = 0;

    /**
     * @brief Destroy the internal state machine.
     */
    virtual void destroy() = 0;
};  // class CIOperationalStatePlugin

}  // namespace osm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_OSM_IOPERATIONALSTATEPLUGIN_HPP_INCLUDED
