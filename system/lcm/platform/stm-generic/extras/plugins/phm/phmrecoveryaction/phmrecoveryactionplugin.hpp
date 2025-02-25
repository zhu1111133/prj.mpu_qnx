#ifndef PHMRECOVERYACTIONPLUGIN_HPP_INCLUDED
#define PHMRECOVERYACTIONPLUGIN_HPP_INCLUDED

#include "ecucfg/iconfigmanager.hpp"
#include "pluginmanager/plugin.hpp"
#include "pluginmanager/pluginexternalinterface.hpp"
#include "utilitymacros.hpp"
#include "phmrecoveryaction.hpp"

#include <memory>

namespace stm
{
namespace eh
{

///@brief Plugin for CPhmRecoveryAction class
class CPhmRecoveryActionPlugin : public pluginmanager::CIPluginExternalInterfaceBase, public pluginmanager::CPlugin
{
public:
    /// @brief     Constructor
    CPhmRecoveryActionPlugin();
    ~CPhmRecoveryActionPlugin() noexcept override = default; 

    // Deleted copy and move constructors and assignment operators
    DELETE_COPY_MOVE_CONSTRUCTORS_AND_ASSIGNMENT_OPS(CPhmRecoveryActionPlugin);

    /// @brief     Overridden method to create external interface instance(s)
    void createExternalInterfaces(ecucfg::CIConfigManager&           f_ecucfg,
                                  persistency::CIPersistencyHandler& f_persistency) override;

    /// @brief     Overridden method to destroy external interfaces
    void destroyExternalInterfaces() override;

private:
    // External interface instance
    std::unique_ptr<CPhmRecoveryAction> m_impl;
};

}  // namespace eh
}  // namespace stm


#endif  // PHMRECOVERYACTIONPLUGIN_HPP_INCLUDED
