/*!
 * \file
 *
 * \brief      Manager class that is used to read/write properties from several resources
 *
 * \details    Manager class that is used to read/write properties from several resources
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_props
 *
 * \copyright  (c) 2012-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_PROPS_PROPERTY_MANAGER_H_INCLUDED
#define DIA_PLUGIN_PROPS_PROPERTY_MANAGER_H_INCLUDED
// project headers
#include <dia_core.h>
#include "dia_defsProps.h"
#include "dia_Property.h"
#include "dia_PropertyNotifier.h"

// 3rd library headers

// C++ standard library headers
#include <map>
#include <list>
#include <limits>


namespace dia {

namespace props {

class PropertyBag;

class PropertyManager
{
   friend class PropertyBag;

   DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( PropertyManager );

public:
   //! reworked interface
   //! retrieve the size of the given property
   virtual tDiaResult getPropertySize( UID f_propId, size_t& f_size );

   //! retrieve the fixed size of the given property
   virtual tDiaResult getPropertyFixedSize( UID f_propId, size_t& f_size );

   //! retrieve the size of the given property, 0 in case of error or empty property
   virtual size_t getSize( UID f_propId )
   {
      size_t size { 0u };

      (void) getPropertySize( f_propId, size );

      return size;
   }

   //! retrieve property
   virtual tDiaResult getProperty( UID f_propId, uint64_t& f_propValue );
   virtual tDiaResult getProperty( UID f_propId, std::vector<uint8_t>& f_propValue );
   virtual tDiaResult getProperty( UID f_propId, std::string& f_propValue );
   virtual tDiaResult getProperty( UID f_propId, bool& f_propValue );

   //! write a property
   virtual tDiaResult setProperty( UID f_propId, uint64_t const& f_propValue );
   virtual tDiaResult setProperty( UID f_propId, std::vector<uint8_t> const& f_propValue );
   virtual tDiaResult setProperty( UID f_propId, std::string const& f_propValue );
   virtual tDiaResult setProperty( UID f_propId, bool const& f_propValue );

   //! wrapper to retrieve property as arbitrary unsigned type
   template<typename T, class = typename std::enable_if<std::is_unsigned<T>::value>::type>
   tDiaResult getProperty( UID f_propId, T& f_propValue ) noexcept
   {
      uint64_t propValueU64;

      f_propValue = 0u;
      DIA_TR_INF( "getProperty<T> unsigned, valSize=%zu", sizeof( T ) );
      tDiaResult res { getProperty( f_propId, propValueU64 ) };

      if( DIA_SUCCESS != res )
      {
         return res;
      }

      if( propValueU64 > std::numeric_limits<T>::max() )
      {
         return DIA_E_INVALID_LENGTH;
      }
      f_propValue = static_cast<T>( propValueU64 );

      return res;
   }

   //! wrapper to retrieve property as arbitrary unsigned type
   template<typename T, class = typename std::enable_if<std::is_unsigned<T>::value>::type>
   tDiaResult setProperty( UID f_propId, T f_propValue ) noexcept
   {
      size_t     propSize { 0u };
      tDiaResult diaResult = getPropertySize( f_propId, propSize );

      DIA_TR_INF( "setProperty<T> unsigned, propSize=%zu valSize=%zu", propSize, sizeof( T ) );

      if( ( DIA_SUCCESS != diaResult ) || !propSize )
      {
         return DIA_E_INVALID_LENGTH;
      }

      return setProperty( f_propId, static_cast<uint64_t>( f_propValue ) );
   }

   //! configure the config manager with a given property bag (dependency inversion)
   tDiaResult addPropertyBag( PropertyBag* f_propBag_p );

   //! load a single property
   tDiaResult loadProperty( const PropertyInfo& f_propData );

   //! load a set of properties
   //! \deprecated obsolete method will be removed (use vector based version)!
   tDiaResult loadProperties( const PropertyInfo f_propData[], size_t f_numOfProps );

   //! load a set of properties
   tDiaResult loadProperties( std::vector<PropertyInfo> f_propData );

   //! retrieve the property information for a given property ID
   PropertyInfo* getPropertyInfo( UID f_propId );

   //! add a notifier
   tDiaResult addPropertyNotifier( PropertyNotifier* f_notifier_p );

   //! remove a notifier
   tDiaResult removePropertyNotifier( PropertyNotifier* f_notifier_p );

   //! remove a notifier
   tDiaResult clearPropertyNotifiers();

   //! notify all notifiers registered for the given property
   tDiaResult notifyPropertUpdate( UID f_propId );

   //force flush for all property bags
   tDiaResult forceFlush() const;

   //! retrieve an interface pointer via the facade
   tDiaResult queryPropertyBag( UID, PropertyBag** f_propBag_pp );

protected:
   //! protected class constructor
   PropertyManager();

   //! protected class destructor
   virtual ~PropertyManager();

   //! setup method for the application
   virtual tDiaResult setup();

   //! shutdown method for the application
   virtual tDiaResult tearDown();

   virtual Property*accessProperty( UID f_propId, tDiaResult& f_diaResult );
   virtual Property*allocateProperty( UID f_propId, PropertyInfo& f_propertyInfo, PropertyBag& f_propertyBag );

private:
   template<class T>
   tDiaResult getPropertyInternal( UID f_propId, T& f_propValue );

   template<class T>
   tDiaResult setPropertyInternal( UID f_propId, const T& f_propValue );

   // need override for unittesting
   virtual void releaseProperty( Property* f_property )
   {
      delete f_property;
   }

protected:
   friend class ScopedProperty;

   //! repository of property bags
   std::map<UID, PropertyBag*> m_PropertyBagRep;
   //! repository of properties
   std::map<uint32_t, PropertyInfo> m_PropertyRepository;
   //! repository of property notifiers
   std::map<uint32_t, std::set<PropertyNotifier*>> m_NotifierRepository;
};

PropertyManager* getInstanceOfPropertyManager();
void releaseInstanceOfPropertyManager();

//! reworked property-interface
//! get size of a property
tDiaResult getPropertySize( UID f_propId, size_t& f_size );
size_t getPropertySize( UID f_propId );

//! singleton-wrapper for all getProperty(propOd) calls
template<typename T>
tDiaResult getProperty( UID f_propId, T& f_propValue )
{
   auto propertyManager = getInstanceOfPropertyManager();

   if( nullptr == propertyManager )
   {
      f_propValue = T();

      return DIA_FAILED;
   }

   return propertyManager->getProperty( f_propId, f_propValue );
}

//! singleton-wrapper for all setProperty(propOd) calls
template<typename T>
tDiaResult setProperty( UID f_propId, T const& f_propValue )
{
   auto propertyManager = getInstanceOfPropertyManager();

   if( nullptr == propertyManager )
   {
      return DIA_FAILED;
   }

   return propertyManager->setProperty( f_propId, f_propValue );
}

//! singleton-wrapper for all getProperty(f_propName) calls
template<typename T>
tDiaResult getProperty( std::string const& f_propName, T& f_propValue )
{
   return getProperty( ukernel::getHashCodeFromString( f_propName ), f_propValue );
}

//! singleton-wrapper for all setProperty(f_propName) calls
template<typename T>
tDiaResult setProperty( std::string const& f_propName, T const& f_propValue )
{
   return setProperty( ukernel::getHashCodeFromString( f_propName ), f_propValue );
}

tDiaResult getProperty( UID f_propId, uint8_t* f_propValue, size_t f_size );

tDiaResult getProperty( UID f_propId, uint8_t* f_propValue, size_t* f_size );


tDiaResult setProperty( UID f_propId, uint8_t const* f_propValue, size_t f_size );


using t_PropertyManagerFP = PropertyManager * ( * ) ();
using t_voidFP            = void ( * ) ();
extern t_PropertyManagerFP g_getInstanceOfPropertyManagerFP;
extern t_voidFP            g_releaseInstanceOfPropertyManagerFP;

void setPropertyManagerFunctionPointers
(
   t_PropertyManagerFP getInstanceOfPropertyManager,
   t_voidFP            releaseInstanceOfPropertyManager
);

} // namespace props

} // namespace dia

#endif // DIA_PLUGIN_PROPS_PROPERTY_MANAGER_H_INCLUDED
