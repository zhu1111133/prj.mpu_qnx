#ifndef TRIGGEROUTOSMSTATESKELETONPLUGIN_HPP_INCLUDED
#define TRIGGEROUTOSMSTATESKELETONPLUGIN_HPP_INCLUDED

#include "pluginmanager/plugin.hpp"
#include "pluginmanager/pluginexternalinterface.hpp"
#include "utilitymacros.hpp"
#include "triggeroutosmstateskeletonimpl.hpp"

#include <memory>

namespace stm
{
namespace eh
{

class CTriggerOutOsmStatePlugin : public pluginmanager::CIPluginExternalInterfaceBase, public pluginmanager::CPlugin
{
public:
    /// @brief     Constructor
    CTriggerOutOsmStatePlugin();

    ~CTriggerOutOsmStatePlugin() noexcept override = default;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CTriggerOutOsmStatePlugin);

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


#endif  // TRIGGEROUTOSMSTATESKELETONPLUGIN_HPP_INCLUDED
