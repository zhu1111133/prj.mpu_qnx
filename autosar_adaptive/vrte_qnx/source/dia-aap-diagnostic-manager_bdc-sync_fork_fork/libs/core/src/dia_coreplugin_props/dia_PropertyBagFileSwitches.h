/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_props
 *
 * \copyright  (c) 2015-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_PROPS_PROPERTY_BAG_FILE_SWITCHES_H_INCLUDED
#define DIA_PLUGIN_PROPS_PROPERTY_BAG_FILE_SWITCHES_H_INCLUDED
// project headers
#include "dia_PropertyBag.h"

// 3rd library headers

// C++ standard library headers
#include <cstring>


namespace dia {

namespace props {

class PropertyBagFileSwitches
   : public PropertyBag
{
public:
   //! this is the only class constructor subclasses can use
   PropertyBagFileSwitches();

   //! class destructor
   ~PropertyBagFileSwitches() override;

   //
   // overloaded methods from dia_PropertyBag base class
   //

   tDiaResult getProperty( PropertyBagInfo& f_propertyBagInfo, uint64_t& f_propValue ) override;

   tDiaResult getProperty( PropertyBagInfo& /*f_propertyBagInfo*/, std::vector<uint8_t>& /* f_propValue */ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   tDiaResult getProperty( PropertyBagInfo& /*f_propertyBagInfo*/, std::string& /* f_propValue */ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   tDiaResult setProperty( PropertyBagInfo& f_propertyBagInfo, uint64_t const& f_propValue ) override;

   tDiaResult setProperty( PropertyBagInfo& /*f_propertyBagInfo*/, std::vector<uint8_t> const& /* f_propValue */ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }

   tDiaResult setProperty( PropertyBagInfo& /*f_propertyBagInfo*/, std::string const& /* f_propValue */ ) override
   {
      return DIA_E_NOT_IMPLEMENTED;
   }
};

} // namespace props

} // namespace dia

#endif // DIA_PLUGIN_PROPS_PROPERTY_BAG_FILE_SWITCHES_H_INCLUDED
