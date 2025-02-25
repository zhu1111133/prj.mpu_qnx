#define STM_LOG_CONTEXT ALL

#include "logging.hpp"

#include "fsmhlappfgimpl.hpp"
#include "fsmhlappfgplugin.hpp"

#ifndef STM_USES_STATIC_LINKING
// ASTREE_suppress(1,1,check_definition_duplicate)
STM_PLUGIN(stm::fgm::CFsmHlAppFgPlugin) /*PRQA S 2642 ++*/
#endif

namespace stm{
namespace fgm{

CFsmHlAppFgPlugin::CFsmHlAppFgPlugin()
    : CIPlugin()
    , CPlugin(FGM_FG_HLAPPFUNCTIONGROUP_FSM_VERSION,
              FGM_FG_HLAPPFUNCTIONGROUP_FSM_LIB_NAME,
              pluginmanager::EPluginType::stateMachine,
              pluginmanager::EServerPlugin::fgm)
    , CIFunctionGroupPlugin()
    , m_impl(nullptr)
{
}

void CFsmHlAppFgPlugin::acceptEvent(const uint64_t f_event, const std::string& f_data)
{
    if (m_impl)
    {
        m_impl->acceptEvent(f_event, f_data);
    }
}

void CFsmHlAppFgPlugin::create(msg_loop::EventHelper &event_helper, CIFunctionGroup& f_fg)
{
    m_impl = std::make_unique<CFsmHlAppFgImpl>(event_helper, f_fg);
}

void CFsmHlAppFgPlugin::destroy()
{
    m_impl.reset();
}

}  // namespace fgm
}  // namespace stm

