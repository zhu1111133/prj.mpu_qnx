/*!
 * \file
 *
 * \brief      Configuration Parser For TP
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_core.h>
#include "dia_ConfigParserTP.h"

namespace dia {

// ------------------------------------------------------------------

ConfigParserTP::ConfigParserTP( std::string const& f_Name )
   : ConfigurationParser( f_Name )
{
   DIA_TR_SCOPE();
}

// ------------------------------------------------------------------

// Create Configuration Tree for TP
tDiaResult ConfigParserTP::parseConfiguration( std::unique_ptr<ukernel::Configuration>& f_pCfg )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Parsing Configuration Transport Layer (Communication Channels)" );

   std::string const                       configName { "ROOT_Config" };
   std::unique_ptr<ukernel::Configuration> config { std::make_unique<ukernel::Configuration>( configName ) };
   // configuration for the transport layer
   std::unique_ptr<ukernel::ConfigurationItem> configItem_RootTPLayer { std::make_unique<ukernel::ConfigurationItem>( "TPLayer" ) };
   // we assume that a transport layer encompasses multiple communication channels like DoIP, INC between uC and uP, ...
   std::unique_ptr<ukernel::ConfigurationItem> configItem_CommChannels { std::make_unique<ukernel::ConfigurationItem>( "CommChannels" ) };
   std::unique_ptr<ukernel::ConfigurationItem> configItem_CommChannelDoIP { std::make_unique<ukernel::ConfigurationItem>( "CommChannelDoIP" ) };

   configItem_CommChannelDoIP->setAttributeByID( "TransportProtocol", std::string( "DoIP" ) );
   configItem_CommChannelDoIP->setAttributeByID( "FactoryMethod", std::string( "FactoryMethodCommChannelDoIP" ) );
   configItem_CommChannelDoIP->setAttributeByID( "InstanceIdentifier", std::string( "COMMCHANNEL_UDS_ENGINE" ) );

   configItem_CommChannels->addChild( configItem_CommChannelDoIP );
   configItem_RootTPLayer->addChild( configItem_CommChannels );

   config->addConfigItem( configItem_RootTPLayer );

   f_pCfg = std::move( config );

   return DIA_SUCCESS;
}

} // namespace dia
