#ifndef TRIGGEROUTPOWERSTATESKELETONPLUGIN_HPP_INCLUDED
#define TRIGGEROUTPOWERSTATESKELETONPLUGIN_HPP_INCLUDED

#include "pluginmanager/plugin.hpp"
#include "pluginmanager/pluginexternalinterface.hpp"
#include "utilitymacros.hpp"
#include "triggeroutpowerstateskeletonimpl.hpp"

#include <memory>

namespace stm
{
namespace eh
{

class CTriggerOutPowerStatePlugin : public pluginmanager::CIPluginExternalInterfaceBase, public pluginmanager::CPlugin
{
public:
    /// @brief     Constructor
    CTriggerOutPowerStatePlugin();

    ~CTriggerOutPowerStatePlugin() noexcept override = default;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CTriggerOutPowerStatePlugin);

    /// @brief see CIPluginExternalInterfaceBase for documentation
    void createExternalInterfaces(ecucfg::CIConfigManager&           f_ecucfg,
                                  persistency::CIPersistencyHandler& f_persistency) override;

    /// @brief see CIPluginExternalInterfaceBase for documentation
    void destroyExternalInterfaces() override;

private:
    // External interface instances
    std::unique_ptr<CTriggerOutPowerStateImpl> m_impl;
};

}  // namespace eh
}  // namespace stm


#endif  // TRIGGEROUTPOWERSTATESKELETONPLUGIN_HPP_INCLUDED
