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
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_PROPS_PROPERTY_BAG_H_INCLUDED
#define DIA_PLUGIN_PROPS_PROPERTY_BAG_H_INCLUDED
// project headers
#include <dia_core.h>
#include "dia_defsProps.h"
#include "dia_PropertyManager.h"

// 3rd library headers

// C++ standard library headers
#include <cstring>
#include <vector>

namespace dia {

namespace props {

//-----------------------------------------------------------------------------

class PropertyBag
   : public ukernel::ObjectWithUID
{
public:
   // we prevent everyone to use the default constructor
   PropertyBag() = delete;

   //! class destructor
   ~PropertyBag() override;

   //! open the property bag. must be provided by specific subclasses
   virtual tDiaResult open()
   {
      return DIA_SUCCESS;
   }

   //! open the property bag. must be provided by specific subclasses
   virtual tDiaResult close()
   {
      return DIA_SUCCESS;
   }

   //! open the property bag
   virtual bool bIsOpen();

   //! flush properties to persistent memory if required
   virtual tDiaResult flush()
   {
      return DIA_SUCCESS;
   }

   //! check if unsaved (volatile) properties exist
   virtual bool isDirty() const
   {
      return m_isDirty;
   }

   //! getter-interfaces
   virtual tDiaResult getProperty( PropertyBagInfo& f_propertyBagInfo, uint64_t& f_propValue )             = 0;
   virtual tDiaResult getProperty( PropertyBagInfo& f_propertyBagInfo, std::vector<uint8_t>& f_propValue ) = 0;
   virtual tDiaResult getProperty( PropertyBagInfo& f_propertyBagInfo, std::string& f_propValue )          = 0;

   template<class T>
   tDiaResult setPropertyWrapper( PropertyBagInfo& f_propertyBagInfo, T const& f_propValue )
   {
      tDiaResult diaResult { setProperty( f_propertyBagInfo, f_propValue ) };

      if( ( DIA_SUCCESS == diaResult ) && m_isSyncDisabled )
      {
         m_isDirty = true;
      }

      return diaResult;
   }

protected:
   //! setter interfaces
   virtual tDiaResult setProperty( PropertyBagInfo& f_propertyBagInfo, uint64_t const& f_propValue )             = 0;
   virtual tDiaResult setProperty( PropertyBagInfo& f_propertyBagInfo, std::vector<uint8_t> const& f_propValue ) = 0;
   virtual tDiaResult setProperty( PropertyBagInfo& f_propertyBagInfo, std::string const& f_propValue )          = 0;

   //! this is the only class constructor subclasses can use
   PropertyBag( const std::string& f_name );

private:
   // making members protect just for UTs is not a good approach
   //! flag to indicate if the property bag is opened or closed
   bool m_isOpen { false };
   //! dirty flag, indicate that the property-bag has been changed but not stored.
   bool m_isDirty { false };
   //! flag to disable sync
   bool m_isSyncDisabled { false };
};

class DefaultPropertyBag
   : public PropertyBag
{
public:
   DefaultPropertyBag();

   tDiaResult open() override;

   tDiaResult close() override;

   tDiaResult getProperty( PropertyBagInfo& /*f_propertyBagInfo*/, uint64_t& /*f_propValue*/ ) override;

   tDiaResult getProperty( PropertyBagInfo& /*f_propertyBagInfo*/, std::vector<uint8_t>& /*f_propValue*/ ) override;

   tDiaResult getProperty( PropertyBagInfo& /*f_propertyBagInfo*/, std::string& /*f_propValue*/ ) override;

   tDiaResult setProperty( PropertyBagInfo& /*f_propertyBagInfo*/, uint64_t const& /*f_propValue*/ ) override;

   tDiaResult setProperty( PropertyBagInfo& /*f_propertyBagInfo*/, std::vector<uint8_t> const& /*f_propValue*/ ) override;

   tDiaResult setProperty( PropertyBagInfo& /*f_propertyBagInfo*/, std::string const& /*f_propValue*/ ) override;
};

} // namespace props

} // namespace dia

#endif // DIA_PLUGIN_PROPS_PROPERTY_BAG_H_INCLUDED
