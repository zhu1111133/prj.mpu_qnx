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
 * \copyright  (c) 2013-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_PROPS_PROPERTY_H_INCLUDED
#define DIA_PLUGIN_PROPS_PROPERTY_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_defsProps.h>

// 3rd library headers

// C++ standard library headers
#include <functional>


namespace dia {

namespace props {

struct PropertyInfo;
class PropertyBag;

class Property
{
public:
   //! default constructor
   Property();

   //! constructor
   Property( UID f_propId, PropertyInfo& f_propertyInfo, PropertyBag& f_propertyBag );

   //! copy constructor
   Property( const Property& f_prop );

   //! assignment operator
   Property& operator =( const Property& f_prop );

   //! destructor
   virtual ~Property();

   //! return the properties identifier
   UID getID() const;

   //! return the type of the property, e.g. boolean, uint8_t, uint16_t, uint32_t, string, ...
   dia_enPropType getType() const;

   //! return the fixed size of the property. will return 0 for properties with variable length
   virtual size_t getFixedSize() const;

   //! return the size of the property
   virtual size_t getSize() const;

   //! return the UID of the location where the property data is stored, e.g. KDS, registry, GPIO, ADC, ...
   UID getLocation() const;

   virtual tDiaResult get( uint64_t& f_propValue )             = 0;
   virtual tDiaResult get( std::vector<uint8_t>& f_propValue ) = 0;
   virtual tDiaResult get( std::string& f_propValue )          = 0;

   virtual tDiaResult set( uint64_t const& f_propValue )             = 0;
   virtual tDiaResult set( std::vector<uint8_t> const& f_propValue ) = 0;
   virtual tDiaResult set( std::string const& f_propValue )          = 0;

   static bool verifyPropertyInfo( PropertyInfo const& f_propertyInfo );

protected:
   tDiaResult formatGetVal( std::vector<uint8_t>& f_propValue );
   tDiaResult formatSetVal( std::vector<uint8_t>& f_propValue );

   bool isValidUIntLen( size_t f_len )
   {
      return f_len == sizeof( uint8_t ) ||
             f_len == sizeof( uint16_t ) ||
             f_len == sizeof( uint32_t ) ||
             f_len == sizeof( uint64_t );
   }

   static size_t numBytesNeeded( uint64_t f_val );

   bool doesNumberFit( uint64_t f_propVal );

   static size_t getUIntSize( PropertyInfo const& f_propertyInfo );

   template<typename T>
   tDiaResult getInternal( T& /* f_propValue */ );

   template<typename T>
   tDiaResult setInternal( T const& /* f_propValue */ );

   //! property identifier
   UID m_propId;
   //! property data item
   std::reference_wrapper<PropertyInfo> m_propertyInfo;
   //! property-bag for storage
   std::reference_wrapper<PropertyBag> m_PropertyBag;
};


class PropertyUInt
   : public Property
{
public:
   typedef uint64_t valType;
   //! default constructor
   PropertyUInt()
      : Property()
   {
   }

   //! constructor
   PropertyUInt( UID f_propId, PropertyInfo& f_propertyInfo, PropertyBag& f_propertyBag )
      : Property( f_propId, f_propertyInfo, f_propertyBag )
   {
   }

   tDiaResult get( uint64_t& f_propValue ) override;
   tDiaResult get( std::vector<uint8_t>& f_propValue ) override;
   tDiaResult get( std::string& f_propValue ) override;

   tDiaResult set( uint64_t const& f_propValue ) override;
   tDiaResult set( std::vector<uint8_t> const& f_propValue ) override;
   tDiaResult set( std::string const& f_propValue ) override;
};


class PropertyVector
   : public Property
{
public:
   typedef std::vector<uint8_t> valType;
   //! default constructor
   PropertyVector()
      : Property()
   {
   }

   //! constructor
   PropertyVector( UID f_propId, PropertyInfo& f_propertyInfo, PropertyBag& f_propertyBag )
      : Property( f_propId, f_propertyInfo, f_propertyBag )
   {
   }

   tDiaResult get( uint64_t& f_propValue ) override;
   tDiaResult get( std::vector<uint8_t>& f_propValue ) override;
   tDiaResult get( std::string& f_propValue ) override;

   tDiaResult set( uint64_t const& f_propValue ) override;
   tDiaResult set( std::vector<uint8_t> const& f_propValue ) override;
   tDiaResult set( std::string const& f_propValue ) override;
};


class PropertyString
   : public Property
{
public:
   typedef std::string valType;
   //! default constructor
   PropertyString()
      : Property()
   {
   }

   //! constructor
   PropertyString( UID f_propId, PropertyInfo& f_propertyInfo, PropertyBag& f_propertyBag )
      : Property( f_propId, f_propertyInfo, f_propertyBag )
   {
   }

   tDiaResult get( uint64_t& f_propValue ) override;
   tDiaResult get( std::vector<uint8_t>& f_propValue ) override;
   tDiaResult get( std::string& f_propValue ) override;

   tDiaResult set( uint64_t const& f_propValue ) override;
   tDiaResult set( std::vector<uint8_t> const& f_propValue ) override;
   tDiaResult set( std::string const& f_propValue ) override;
};

} // namespace props

} // namespace dia

#endif // DIA_PLUGIN_PROPS_PROPERTY_H_INCLUDED
