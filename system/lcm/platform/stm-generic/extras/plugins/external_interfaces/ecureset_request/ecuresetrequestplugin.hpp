#ifndef ECURESETREQUESTPLUGIN_HPP_INCLUDED
#define ECURESETREQUESTPLUGIN_HPP_INCLUDED

#include "pluginmanager/plugin.hpp"
#include "pluginmanager/pluginexternalinterface.hpp"
#include "utilitymacros.hpp"
#include "ecuresetrequestimpl.hpp"

#include <memory>


namespace stm
{
namespace eh
{

class CEcuResetRequestPlugin : public pluginmanager::CIPluginExternalInterfaceBase, public pluginmanager::CPlugin
{
public:
    /// @brief     Constructor
    CEcuResetRequestPlugin();
    ~CEcuResetRequestPlugin() noexcept override = default;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CEcuResetRequestPlugin);

    /// @brief see CIPluginExternalInterfaceBase for documentation
    void createExternalInterfaces(ecucfg::CIConfigManager&           f_ecucfg,
                                  persistency::CIPersistencyHandler& f_persistency) override;

    /// @brief see CIPluginExternalInterfaceBase for documentation
    void destroyExternalInterfaces() override;

private:
    // External interface implementation instance
    std::unique_ptr<CEcuResetRequestImpl> m_impl;
};

}  // namespace eh
}  // namespace stm


#endif  // ECURESETREQUESTPLUGIN_HPP_INCLUDED
