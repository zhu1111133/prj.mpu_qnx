#ifndef DIAGRESETREQUESTPLUGIN_HPP_INCLUDED
#define DIAGRESETREQUESTPLUGIN_HPP_INCLUDED

#include "pluginmanager/plugin.hpp"
#include "pluginmanager/pluginexternalinterface.hpp"

#include "diag_reset_request_impl.hpp"

#include <memory>


namespace stm
{
namespace eh
{

class CDiagResetRequestPlugin : public pluginmanager::CIPluginExternalInterfaceBase, public pluginmanager::CPlugin
{
public:
    /// @brief     Constructor
    CDiagResetRequestPlugin();
    ~CDiagResetRequestPlugin() noexcept override = default;

    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CDiagResetRequestPlugin);

    /// @brief see CIPluginExternalInterfaceBase for documentation
    void createExternalInterfaces(ecucfg::CIConfigManager&           f_ecucfg,
                                  persistency::CIPersistencyHandler& f_persistency) override;

    /// @brief see CIPluginExternalInterfaceBase for documentation
    void destroyExternalInterfaces() override;

private:
    // External interface implementation instance
    std::unique_ptr<CDiagResetRequestImpl> m_impl;
};

}  // namespace eh
}  // namespace stm


#endif  // ECURESETREQUESTPLUGIN_HPP_INCLUDED
