/*!
 * \file
 *
 * \brief      Core Plugin: DoIP
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_COREPLUGIN_DOIP_COREPLUGIN_DOIP_H_INCLUDED
#define DIA_COREPLUGIN_DOIP_COREPLUGIN_DOIP_H_INCLUDED

#include <dia_core.h>
#include <dia_DoIPFeatureToggle.h>

#include <dia_Plugin.h>
#include <dia_Lock.h>

#include <dia_DoIPStack.h>
#include <dia_DoIP.h>

#include <functional>
#include <type_traits>
#include <memory> // for shared pointer

namespace dia {

namespace doip {

class CommChannelDoIP;

typedef std::conditional
   <FeatureToggle::FEATURE_STATIC_TARGETSA_TO_ROUTING_ACTIVATION_TARGET,
    DoIPCfg,
    DoIPConfig
   >::type GenericDoIPCfg;


class CorePluginDoIP
   : public ukernel::Plugin
{
public:
   CorePluginDoIP( std::string const f_name );

   ~CorePluginDoIP() override;

   //! Setup Plugin stuff (will be called automatically by PluginManager)
   //! This method reads the Configuration from ConfigTree (need a configurable Path.)
   tDiaResult setup() override;

   //! Shutdown Plugin stuff (will be called automatically by PluginManager)
   tDiaResult shutdown() override;

protected:
   tDiaResult factoryMethodActivate( UID f_ctxtId ) override;

   //! Use registered Factory Method to create DoIP configuration.
   virtual tDiaResult makeChannelDoIP();

   tDiaResult shutdownChannelDoIP();

   //!
   tDiaResult readConfigurationForDoIP();

   //! Read Configuration Tree from ConfigurationManager
   //!
   //! \param[in] f_ConfigPath -- Path to the ConfigSubTree for DoIP
   //!
   //! \return GenericDoIPCfg
   GenericDoIPCfg readDataFromConfigurationTree( std::vector<std::string> const& f_ConfigPath );

   //! register the DoIP communication channel for all configured engine instances
   void registerCommunicationChannels( CommChannelDoIP* f_pCommChannelDoIP );

protected:
   //! DoIP Configuration
   GenericDoIPCfg m_DoIP_Cfg;

   //! Lock object for syncthing
   ukernel::Lock m_SyncObj;

   //! Pointer to DoIP Stack
   std::unique_ptr<DoIPStack> m_DoIPStack;

   //! name of the custom factory method
   //! can be overwritten by ConfigurationTree
   std::string m_FactoryMethod { "DoIP_FactoryCfg" };
};

} // namespace doip

} // namespace dia

#endif // DIA_COREPLUGIN_DOIP_COREPLUGIN_DOIP_H_INCLUDED
