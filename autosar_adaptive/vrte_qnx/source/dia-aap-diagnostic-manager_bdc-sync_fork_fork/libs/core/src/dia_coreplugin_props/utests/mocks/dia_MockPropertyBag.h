/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_props_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_PROPS_MOCK_PROPERTY_BAG_H_INCLUDED
#define DIA_PLUGIN_PROPS_MOCK_PROPERTY_BAG_H_INCLUDED

#include <dia_PropertyBag.h>

#include <gmock/gmock.h>


namespace dia {

namespace props {

class MockPropertyBag
   : public PropertyBag
{
public:
   //! this is the only class constructor subclasses can use
   MockPropertyBag( std::string const& f_name = "MockPropertyBag" )
      : PropertyBag( f_name )
   {
   }

   //! getter-interfaces
   MOCK_METHOD2( getProperty, tDiaResult( PropertyBagInfo & f_propertyBagInfo, uint64_t & f_propValue ) );
   MOCK_METHOD2( getProperty, tDiaResult( PropertyBagInfo & f_propertyBagInfo, std::vector<uint8_t>& f_propValue ) );
   MOCK_METHOD2( getProperty, tDiaResult( PropertyBagInfo & f_propertyBagInfo, std::string& f_propValue ) );


   //! setter interfaces
   MOCK_METHOD2( setProperty, tDiaResult( PropertyBagInfo & f_propertyBagInfo, uint64_t const& f_propValue ) );
   MOCK_METHOD2( setProperty, tDiaResult( PropertyBagInfo & f_propertyBagInfo, std::vector<uint8_t> const& f_propValue ) );
   MOCK_METHOD2( setProperty, tDiaResult( PropertyBagInfo & f_propertyBagInfo, std::string const& f_propValue ) );

   MOCK_CONST_METHOD0( isDirty, bool() );
};

} // namespace props

} // namespace dia


#endif // DIA_PLUGIN_PROPS_MOCK_PROPERTY_BAG_H_INCLUDED
