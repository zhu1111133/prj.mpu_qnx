#ifndef FSMPLATFORMFGPLUGIN_HPP_INCLUDED
#define FSMPLATFORMFGPLUGIN_HPP_INCLUDED

#include "fgm/ifunctiongroupplugin.hpp"
#include "pluginmanager/plugin.hpp"
#include "fsmplatformfgimpl.hpp"

#include <memory>

namespace stm
{

namespace fgm
{

static constexpr const char*    FGM_FG_PLATFORMFUNCTIONGROUP_FSM_LIB_NAME = "librb-sm-plugin-fgm-platformfg.so";
static constexpr const uint32_t FGM_FG_PLATFORMFUNCTIONGROUP_FSM_VERSION  = 1;

class CFsmPlatformFgPlugin : public pluginmanager::CPlugin, public CIFunctionGroupPlugin  
{
public:
    CFsmPlatformFgPlugin();

    ~CFsmPlatformFgPlugin() noexcept override = default;

    // See documentation in CIFunctionGroupPlugin
    void acceptEvent(const uint64_t f_event, const std::string& f_data) override;
    void create(msg_loop::EventHelper &event_helper, CIFunctionGroup& f_fg) override;
    void destroy() override;

private:
    std::unique_ptr<CFsmPlatformFgImpl> m_impl;
};

}  // namespace fgm
}  // namespace stm


#endif  // FSMPLATFORMFGPLUGIN_HPP_INCLUDED
