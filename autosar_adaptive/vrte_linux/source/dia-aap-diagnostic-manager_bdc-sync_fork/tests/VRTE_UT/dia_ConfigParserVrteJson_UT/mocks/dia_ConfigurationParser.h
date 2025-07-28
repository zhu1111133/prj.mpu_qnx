/*!
 * \file
 *
 * \brief
 *
 * \details    UT
 *
 * \component
 *
 * \ingroup
 *
 * \copyright  (c) 2018 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */
#ifndef DIA_UKERNEL_CONFIGURATION_PARSER_H_INCLUDED
#define DIA_UKERNEL_CONFIGURATION_PARSER_H_INCLUDED

#include "dia_Configuration.h"

namespace dia {

namespace ukernel {

class ConfigurationParser
{
public:
   //! constructor
   ConfigurationParser( std::string const& )
   {
   }

   ConfigurationParser()
   {
   };
   //! Parser handler for configurations
   virtual tDiaResult parseConfiguration( std::unique_ptr<Configuration>& f_upCfg ) = 0;

   //! virtual base class destructor
   virtual ~ConfigurationParser()
   {
   };
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UKERNEL_CONFIGURATION_PARSER_H_INCLUDED
