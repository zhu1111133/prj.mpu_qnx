#define STM_LOG_CONTEXT ALL
#include "logging.hpp"

#include "phmrecoveryactionplugin.hpp"

#include "ara/phm/recovery_action/InstanceSpecifiers/sern_rb_stm.h"

#ifndef STM_USES_STATIC_LINKING
// define the plugin
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(stm::eh::CPhmRecoveryActionPlugin); /*PRQA S 2642 ++*/
#endif


namespace stm
{
namespace eh
{

CPhmRecoveryActionPlugin::CPhmRecoveryActionPlugin()
    : CIPlugin()
    , CIPluginExternalInterfaceBase()
    , CPlugin(1,
              "PhmRecoveryAction",
              stm::pluginmanager::EPluginType::externalInterfaceDefault,
              stm::pluginmanager::EServerPlugin::eh)
    , m_impl(nullptr)
{
}

void CPhmRecoveryActionPlugin::createExternalInterfaces(ecucfg::CIConfigManager&           f_ecucfg,
                                                        persistency::CIPersistencyHandler& f_persistency)
{
    std::ignore = f_persistency;

    if (m_impl == nullptr)
    {
        // because of the wrong generated code. we cannot use "psp_portInstance" directly. We have to reinitialise it
        // again.
#ifndef VRTE_R2408
         m_impl = std::make_unique<CPhmRecoveryAction>(ara::phm::recovery_action::rb_stm::rootswcomponentprototype_stm::
                                                          swcomponentprototype_stm_phm::psp_portInstance,
                                                          f_ecucfg);
#else
        m_impl = std::make_unique<CPhmRecoveryAction>(ara::phm::recovery_action::rb_stm::rootswcomponentprototype_stm::
                                                         swcomponentprototype_stm_phm::getInstanceSpecifier_PSP_Port(),
                                                      f_ecucfg);
#endif
    }
}

void CPhmRecoveryActionPlugin::destroyExternalInterfaces()
{
    m_impl->Stop();
    m_impl.reset();
}

}  // namespace eh
}  // namespace stm
