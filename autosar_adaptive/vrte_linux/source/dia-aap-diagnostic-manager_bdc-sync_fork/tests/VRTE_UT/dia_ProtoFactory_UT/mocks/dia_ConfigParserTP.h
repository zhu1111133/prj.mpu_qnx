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
#ifndef DIA_VRTE_DMCONFIG_CONFIG_PARSER_TP_H_INCLUDED
#define DIA_VRTE_DMCONFIG_CONFIG_PARSER_TP_H_INCLUDED

#include <dia_ConfigurationParser.h>
#include <dia_ConfigurationItem.h>


namespace dia {

class ConfigParserTP
   : public ukernel::ConfigurationParser
{
public:
   ConfigParserTP( std::string const& )
   {
   };
   ~ConfigParserTP() override
   {
   };

   MOCK_METHOD1( parseConfiguration, tDiaResult( std::unique_ptr<ukernel::Configuration>& f_upCfg ) );

private:
   std::unique_ptr<ukernel::Configuration>     mRootConfiguration;
   std::unique_ptr<ukernel::ConfigurationItem> mConfigurationItemDCM;
};

} // namespace dia

#endif // DIA_VRTE_DMCONFIG_CONFIG_PARSER_TP_H_INCLUDED
