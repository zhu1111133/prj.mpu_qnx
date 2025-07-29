//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2025 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      libs/common/include/bosch/vrte/stm/pluginmanager/iplugin.hpp
/// @brief     Plugin interface for STM
/// @copyright Robert Bosch GmbH 2018-2025
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_PLUGINMANAGER_IPLUGIN_HPP_INCLUDED
#define BOSCH_VRTE_STM_PLUGINMANAGER_IPLUGIN_HPP_INCLUDED

#include "bosch/vrte/stm/pluginmanager/types.hpp"

#include "bosch/vrte/stm/types.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace pluginmanager
{

/// @brief Plugin interface
class CIPlugin
{
public:
    /// @brief Destructor
    virtual ~CIPlugin() = default;

    /// @brief Get the plugin version string
    /// @return VersionString
    virtual const char* getVersionString() const = 0;

    /// @brief Return the list of version strings of the shared library dependencies
    /// @return dependency versions
    virtual ara::core::Vector<ara::core::String> getDependencyVersion() const = 0;

    /// @brief Get the name of plugin
    virtual const char* getName() const = 0;

    /// @brief Get the type of plugin
    virtual EPluginType getType() const = 0;

    /// @brief Get STM's subcomponent that this plugin is for (FGM, EH, etc.)
    virtual EServerPlugin getServer() const = 0;
};

}  // namespace pluginmanager
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_PLUGINMANAGER_IPLUGIN_HPP_INCLUDED
