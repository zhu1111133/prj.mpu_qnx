/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_VRTE_UT
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef MOCKS_DIA_CONFIG_PARSER_VRTE_JSON_H_INCLUDED
#define MOCKS_DIA_CONFIG_PARSER_VRTE_JSON_H_INCLUDED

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

#endif // MOCKS_DIA_CONFIG_PARSER_VRTE_JSON_H_INCLUDED
