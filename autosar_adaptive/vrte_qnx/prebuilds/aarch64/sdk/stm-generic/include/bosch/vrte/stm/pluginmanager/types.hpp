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
/// @file      libs/common/include/bosch/vrte/stm/pluginmanager/types.hpp
/// @brief     Plugin enums and other types
/// @copyright Robert Bosch GmbH 2018-2025
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_PLUGINMANAGER_TYPES_HPP_INCLUDED
#define BOSCH_VRTE_STM_PLUGINMANAGER_TYPES_HPP_INCLUDED

#include <cstdint>

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace pluginmanager
{
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
static constexpr const char* PLUGIN_INIT_SYMBOL{"plugin_init"};
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
// coverity[autosar_cpp14_a0_1_1_violation:FALSE] variable is used, but Coverity does not detect all references
static constexpr const char* DEFAULT_LOAD_PLUGINS_PATH{"/opt/vrte/stm-aap-state-manager/lib"};
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
static constexpr const char* PLUGIN_STM_SIGNATURE{"rb-sm-plugin"};

//! Enum for plugin types
enum class EPluginType : uint8_t
{
    //! state machine plugin
    stateMachine = 0,
    //! external interfce plugins loaded by default
    externalInterfaceDefault,
    //! external interface plugins loaded based on config
    externalInterfaceConfig,
    //! debug plugin
    debug,
    max  // must be last
};

enum class EServerPlugin : uint8_t
{
    fgm = 0,
    eh,
    stm,
    max  // must be last
};

class CIPlugin;
// coverity[autosar_cpp14_m3_4_1_violation] project's configuration, should be defined in global scope.
using plugin_init_func = CIPlugin* (*)();

#define STM_PLUGIN(class_plugin_name)                                                                                  \
    extern "C"                                                                                                         \
    {                                                                                                                  \
        bosch::vrte::stm::pluginmanager::CIPlugin* plugin_init()                                                       \
        {                                                                                                              \
            return new (std::nothrow) class_plugin_name;                                                               \
        }                                                                                                              \
    }

}  // namespace pluginmanager
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_PLUGINMANAGER_TYPES_HPP_INCLUDED
