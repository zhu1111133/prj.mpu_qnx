/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup
 *
 * \copyright  (c) 2018-2020 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef DIA_CONFIG_PARSER_VRTE_JSON_H_INCLUDED
#define DIA_CONFIG_PARSER_VRTE_JSON_H_INCLUDED

#include <dia_ConfigurationParser.h>
#include <dia_ConfigurationItem.h>


namespace dia {

class ConfigParserVrteJson
   : public ukernel::ConfigurationParser
{
public:
   ConfigParserVrteJson( std::string const&, std::string const )
   {
   }

   virtual ~ConfigParserVrteJson()
   {
   }

   MOCK_METHOD1( parseConfiguration, tDiaResult( std::unique_ptr<ukernel::Configuration>& f_upCfg ) );
   MOCK_METHOD1( parseDcmConfiguration, tDiaResult( std::unique_ptr<ukernel::Configuration>& ) );
   MOCK_METHOD1( parseDemConfiguration, tDiaResult( std::unique_ptr<ukernel::Configuration>& ) );
   MOCK_METHOD1( parseVrtePluginDcmConfig, tDiaResult( std::unique_ptr<ukernel::ConfigurationItem>& ) );

private:
   std::unique_ptr<ukernel::Configuration>     mRootConfiguration;
   std::unique_ptr<ukernel::ConfigurationItem> mConfigurationItemDCM;
};

} // namespace dia

#endif // DIA_CONFIG_PARSER_VRTE_JSON_H_INCLUDED
