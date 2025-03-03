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
 * \copyright  (c) 2010-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_PROPS_PROPERTY_BAG_RAM_H_INCLUDED
#define DIA_PLUGIN_PROPS_PROPERTY_BAG_RAM_H_INCLUDED
// project headers
#include "dia_PropertyBag.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace props {

class PropertyBagRAM
   : public PropertyBag
{
public:
   //! this is the only class constructor subclasses can use
   PropertyBagRAM();

   //! class destructor
   ~PropertyBagRAM() override;

   //
   // overloaded methods from dia_PropertyBag base class
   //

   tDiaResult getProperty( PropertyBagInfo& f_propertyBagInfo, uint64_t& f_propValue ) override;
   tDiaResult getProperty( PropertyBagInfo& f_propertyBagInfo, std::vector<uint8_t>& f_propValue ) override;
   tDiaResult getProperty( PropertyBagInfo& f_propertyBagInfo, std::string& f_propValue ) override;

   tDiaResult setProperty( PropertyBagInfo& f_propertyBagInfo, uint64_t const& f_propValue ) override;
   tDiaResult setProperty( PropertyBagInfo& f_propertyBagInfo, std::vector<uint8_t> const& f_propValue ) override;
   tDiaResult setProperty( PropertyBagInfo& f_propertyBagInfo, std::string const& f_propValue ) override;

private:
   tDiaResult initVectorProperty( PropertyBagInfo& f_propertyBagInfo );
   tDiaResult initStringProperty( PropertyBagInfo& f_propertyBagInfo );
};

} // namespace props

} // namespace dia

#endif // DIA_PLUGIN_PROPS_PROPERTY_BAG_RAM_H_INCLUDED
