#ifndef FSMHLAPPFGPLUGIN_HPP_INCLUDED
#define FSMHLAPPFGPLUGIN_HPP_INCLUDED

#include "fgm/ifunctiongroupplugin.hpp"
#include "pluginmanager/plugin.hpp"

#include <memory>

namespace stm
{

namespace fgm
{

static constexpr const char* FGM_FG_HLAPPFUNCTIONGROUP_FSM_LIB_NAME =
    "librb-sm-plugin-fgm-hlappfg.so"; 
static constexpr const uint32_t FGM_FG_HLAPPFUNCTIONGROUP_FSM_VERSION = 1;

class CFsmHlAppFgImpl;

class CFsmHlAppFgPlugin : public pluginmanager::CPlugin, public CIFunctionGroupPlugin 
{
public:
    CFsmHlAppFgPlugin();
    ~ CFsmHlAppFgPlugin() noexcept override = default;

    // See documentation in CIFunctionGroupPlugin
    void acceptEvent(const uint64_t f_event, const std::string& f_data) override;
    void create(msg_loop::EventHelper &event_helper, CIFunctionGroup& f_fg) override;
    void destroy() override;

private:
    std::unique_ptr<CFsmHlAppFgImpl> m_impl;
};

}  // namespace fgm
}  // namespace stm


#endif  // FSMHLAPPFGPLUGIN_HPP_INCLUDED
