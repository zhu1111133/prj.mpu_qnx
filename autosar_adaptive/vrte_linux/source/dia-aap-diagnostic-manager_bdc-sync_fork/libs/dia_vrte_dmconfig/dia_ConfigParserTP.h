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

#ifndef DIA_VRTE_DMCONFIG_CONFIG_PARSER_TP_H_INCLUDED
#define DIA_VRTE_DMCONFIG_CONFIG_PARSER_TP_H_INCLUDED

// ukernel
#include <dia_ConfigurationParser.h>
#include <dia_Configuration.h>

namespace dia {

class ConfigParserTP
   : public ukernel::ConfigurationParser
{
public:
   ConfigParserTP( std::string const& f_Name );

   ~ConfigParserTP() override
   {
   }

   //! This function will be called form uCore and will return a Configuration for DoIP
   tDiaResult parseConfiguration( std::unique_ptr<ukernel::Configuration>& f_pCfg ) override;
};

} // namespace dia

#endif // DIA_VRTE_DMCONFIG_CONFIG_PARSER_TP_H_INCLUDED
