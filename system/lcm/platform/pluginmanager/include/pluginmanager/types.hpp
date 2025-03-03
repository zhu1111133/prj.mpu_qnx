#ifndef BOSCH_VRTE_STM_PLUGINMANAGER_TYPES_HPP_INCLUDED
#define BOSCH_VRTE_STM_PLUGINMANAGER_TYPES_HPP_INCLUDED

#include <cstdint>


namespace stm
{
namespace pluginmanager
{

static constexpr const char* PLUGIN_INIT_SYMBOL        = "plugin_init";
static constexpr const char* DEFAULT_LOAD_PLUGINS_PATH = "/opt/vrte/stm-project/lib";
static constexpr const char* PLUGIN_STM_SIGNATURE      = "rb-sm-plugin";

//! Enum for plugin types
enum class EPluginType : uint8_t
{
    //! state machine plugin
    stateMachine = 0,
    //! external interfce plugins loaded by default
    externalInterfaceDefault,
    //! external interface plugins loaded based on config
    externalInterfaceConfig,
};

enum class EServerPlugin : uint8_t
{
    osm = 0,
    fgm,
    eh,
};

class CIPlugin;

using plugin_init_func = CIPlugin* (*)();

}  // namespace pluginmanager
}  // namespace stm

#define STM_PLUGIN(class_plugin_name)                                                                                  \
    extern "C"                                                                                                         \
    {                                                                                                                  \
        stm::pluginmanager::CIPlugin* plugin_init()                                                       \
        {                                                                                                              \
            return new (std::nothrow) class_plugin_name;                                                               \
        }                                                                                                              \
    }

#endif  // BOSCH_VRTE_STM_PLUGINMANAGER_TYPES_HPP_INCLUDED
