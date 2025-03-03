/*!
 * \file
 *
 * \brief      Configuration Manager Class
 *
 * \details    Manager will handle different parser to add new items to uCore Configuration
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_CONFIGURATION_PARSER_H_INCLUDED
#define DIA_UCORE_CONFIGURATION_PARSER_H_INCLUDED
// project headers
#include "dia_Configuration.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

/// @brief ConfigurationParser class
/// @version ConfigurationParser_MAJOR_1
/// @version ConfigurationParser_MINOR_0
class ConfigurationParser
   : public ObjectWithUID
{
   ConfigurationParser() = delete;

   ConfigurationParser( ObjectWithUID const& f_obj ) = delete;

   ConfigurationParser& operator=( ObjectWithUID const& f_obj ) = delete;

public:
   //! constructor
   ConfigurationParser( std::string const& f_name )
      : ObjectWithUID( f_name )
   {
   }

   //! Parser handler for configurations
   virtual tDiaResult parseConfiguration( std::unique_ptr<Configuration>& f_cfg_up ) = 0;

protected:
   //! virtual base class destructor
   ~ConfigurationParser() override
   {
   }
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_CONFIGURATION_PARSER_H_INCLUDED
