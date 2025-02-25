#ifndef TRIGGERINOUT_HLAPPFGPLUGIN_HPP_INCLUDED
#define TRIGGERINOUT_HLAPPFGPLUGIN_HPP_INCLUDED

#include "pluginmanager/plugin.hpp"
#include "pluginmanager/pluginexternalinterface.hpp"
#include "utilitymacros.hpp"

#include "ara/sm/hlapp_fg/triggerinout_statehlappfg_skeleton.h"
#include "triggerinoutwrapper.hpp"

#include <memory>
#include <vector>

namespace stm
{
namespace eh
{
// Instantiate the triggerinout template
using CTriggerInOutWrapper_HlAppFG =
    CTriggerInOutWrapper<ara::sm::hlapp_fg::skeleton::TriggerInOut_StateHlAppFGSkeleton,
                         ara::sm::FunctionGroupStateResultType,
                         ara::sm::FunctionGroupStateType>;
class CHlAppFgPlugin : public pluginmanager::CIPluginExternalInterfaceBase, public pluginmanager::CPlugin
{
public:
    CHlAppFgPlugin();
    ~CHlAppFgPlugin() noexcept override = default;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CHlAppFgPlugin);

    /// @brief see CIPluginExternalInterfaceBase for documentation
    void createExternalInterfaces(ecucfg::CIConfigManager&           f_ecucfg,
                                  persistency::CIPersistencyHandler& f_persistency) override;

    /// @brief see CIPluginExternalInterfaceBase for documentation
    void destroyExternalInterfaces() override;

private:
    // External interface implementation instance
    std::unique_ptr<CTriggerInOutWrapper_HlAppFG> m_impl;
};

}  // namespace eh
}  // namespace stm

#endif  // TRIGGERINOUT_DEFAULTFGPLUGIN_HPP_INCLUDED
