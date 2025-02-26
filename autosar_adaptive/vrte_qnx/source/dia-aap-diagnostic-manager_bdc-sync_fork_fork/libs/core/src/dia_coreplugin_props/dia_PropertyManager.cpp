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
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_utilities.h>
#include <dia_PropertyManager.h>
#include <dia_PropertyBag.h>

// 3rd library headers

// C++ standard library headers
#include <string.h>
#include <algorithm>
#include <memory>


namespace dia {

namespace utils = ukernel::utils;
namespace props {

//-----------------------------------------------------------------------------

DIA_IMPL_SINGLETON_WITH_SETUP_AND_TEARDOWN( PropertyManager )


//-----------------------------------------------------------------------------

t_PropertyManagerFP g_getInstanceOfPropertyManagerFP { PropertyManager::getInstance };
t_voidFP g_releaseInstanceOfPropertyManagerFP { PropertyManager::deleteInstance };

//-----------------------------------------------------------------------------

void setPropertyManagerFunctionPointers
(
   t_PropertyManagerFP getInstanceOfPropertyManager,
   t_voidFP            releaseInstanceOfPropertyManager
)
{
   g_getInstanceOfPropertyManagerFP     = getInstanceOfPropertyManager;
   g_releaseInstanceOfPropertyManagerFP = releaseInstanceOfPropertyManager;
}

//-----------------------------------------------------------------------------

PropertyManager* getInstanceOfPropertyManager()
{
   return g_getInstanceOfPropertyManagerFP();
}

//-----------------------------------------------------------------------------

void releaseInstanceOfPropertyManager()
{
   g_releaseInstanceOfPropertyManagerFP();
}

//-----------------------------------------------------------------------------

PropertyManager::PropertyManager()
{
}

//-----------------------------------------------------------------------------

PropertyManager::~PropertyManager()
{
}

//-----------------------------------------------------------------------------

tDiaResult PropertyManager::setup()
{
   DIA_TR_SCOPE();

   return DIA_SUCCESS;
   //! creation of ConfigManager was successful so we can load the common properties now
   // todo: add loading of common properties to project-factory
   //   return loadProperties( aCommonPropData );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyManager::tearDown()
{
   for( auto iter = m_PropertyBagRep.begin(); iter != m_PropertyBagRep.end(); ++iter )
   {
      PropertyBag* propBag_p { iter->second };

      if( propBag_p )
      {
         // close the property bag if it is currently opened
         if( propBag_p->bIsOpen() )
         {
            DIA_M_RETURNCODE_INTENTIONALLY_IGNORED( propBag_p->close() );
         }

         // now delete the property bag
         delete propBag_p;
         propBag_p = nullptr;
         (void) propBag_p;
      }
   }
   m_PropertyBagRep.clear();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult PropertyManager::forceFlush() const
{
   tDiaResult retCode { DIA_SUCCESS };

   for( auto iter = m_PropertyBagRep.begin(); iter != m_PropertyBagRep.end(); ++iter )
   {
      PropertyBag* propBag_p { iter->second };

      if( propBag_p && propBag_p->isDirty() )
      {
         tDiaResult flushResult { propBag_p->flush() };

         switch( flushResult )
         {
            case DIA_E_NOT_IMPLEMENTED:
            case DIA_SUCCESS:
               break;

            default:
               retCode = DIA_FAILED;
               break;
         }

         DIA_TR_INF( "(Bag-UID=0x%08x, retCode==0x%08x", propBag_p->getUID(), flushResult );
      }
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult PropertyManager::addPropertyBag( PropertyBag* f_propBag_p )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_FAILED };

   if( nullptr != f_propBag_p )
   {
      // retrieve the type of properties handle by the property bag
      UID uid { f_propBag_p->getUID() };
      DIA_TR_INF( "UID = 0x%08x", uid );
      m_PropertyBagRep[uid] = f_propBag_p;
      retCode               = DIA_SUCCESS;
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult PropertyManager::loadProperty( const PropertyInfo& f_propData )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "PropertyManager::loadProperty propId=%llx", f_propData.mPropKey );
   tDiaResult diaResult { DIA_SUCCESS };

   m_PropertyRepository[f_propData.mPropKey] = f_propData;

   if( !Property::verifyPropertyInfo( m_PropertyRepository[f_propData.mPropKey] ) )
   {
      DIA_TR_INF( "PropertyManager::loadProperty failed" );
      m_PropertyRepository.erase( f_propData.mPropKey );
      diaResult = DIA_FAILED;
   }

   return diaResult;
}

//-----------------------------------------------------------------------------

tDiaResult PropertyManager::loadProperties( const PropertyInfo f_propData[], size_t f_numOfProps )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   if( f_propData )
   {
      for( size_t i { 0U }; i < f_numOfProps; ++i )
      {
         DIA_DBG_TR_INF( "PropertyManager::loadProperties [%d] mPropKey=0x%08X", i, f_propData[i].mPropKey );

         if( DIA_SUCCESS != loadProperty( f_propData[i] ) )
         {
            retCode = DIA_FAILED;
         }
      }
   }

   return retCode;
}

//-----------------------------------------------------------------------------

tDiaResult PropertyManager::loadProperties( std::vector<PropertyInfo> f_propData )
{
   DIA_TR_SCOPE();

   return loadProperties( f_propData.data(), f_propData.size() );
}

//------------------------------------------------------------------------------

tDiaResult PropertyManager::addPropertyNotifier( PropertyNotifier* f_notifier_p )
{
   DIA_TR_SCOPE();

   if( !f_notifier_p )
   {
      return DIA_E_INVALID_POINTER;
   }

   std::vector<UID> properties;

   f_notifier_p->getProperties( properties );

   for( auto propId : properties)
   {
      m_NotifierRepository[propId].insert( f_notifier_p );
      DIA_TR_INF( "add prop %08x to notifier %s", propId, f_notifier_p->getName().c_str() );
   }

   return DIA_SUCCESS;;
}

//------------------------------------------------------------------------------

tDiaResult PropertyManager::removePropertyNotifier( PropertyNotifier* f_notifier_p )
{
   DIA_TR_SCOPE();

   if( !f_notifier_p )
   {
      return DIA_E_INVALID_POINTER;
   }

   std::vector<UID> properties;

   f_notifier_p->getProperties( properties );

   for( size_t i { 0U }; i < properties.size(); i++ )
   {
      UID   propId { properties[i] };
      auto& notifierSet { m_NotifierRepository[propId] };
      notifierSet.erase( f_notifier_p );

      if( notifierSet.empty() )
      {
         m_NotifierRepository.erase( propId );
         DIA_TR_INF( "remove prop %08x from notifier %s", propId, f_notifier_p->getName().c_str() );
      }
   }

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult PropertyManager::clearPropertyNotifiers()
{
   for( auto iter = m_NotifierRepository.begin(); iter != m_NotifierRepository.end(); ++iter )
   {
      iter->second.clear();
   }
   m_NotifierRepository.clear();

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult PropertyManager::notifyPropertUpdate( UID f_propId )
{
   DIA_TR_SCOPE();

   auto iter = m_NotifierRepository.find( f_propId );

   if( iter != m_NotifierRepository.end() )   // && iter->second )
   {
      for( auto listIter = iter->second.begin(); listIter != iter->second.end(); listIter++ )
      {
         if( !( *listIter ) )
         {
            continue;
         }

         if( ( *listIter )->onPropertyUpdate( f_propId ) != DIA_SUCCESS )
         {
            DIA_TR_ERR( "UPDATE VIA CONFIG NOTIFIER \"%s\" FOR PROPERTY 0x%08x FAILED", ( *listIter )->getName().c_str(), f_propId );
         }
         else
         {
            DIA_TR_INF( "PropertyManager::notifyPropertUpdate \"%s\" for property 0x%08x successfully", ( *listIter )->getName().c_str(), f_propId );
         }
      }
   }
   else
   {
      DIA_TR_INF( "##### PropertyManager::notifyPropertUpdate PROPERTY 0x%08x NOT FOUND #####", f_propId );
   }

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult getPropertySize( UID f_propId, size_t& f_size )
{
   auto propertyManager_p { getInstanceOfPropertyManager() };

   if( nullptr == propertyManager_p )
   {
      f_size = 0U;

      return DIA_FAILED;
   }

   return propertyManager_p->getPropertySize( f_propId, f_size );
}

//-----------------------------------------------------------------------------

size_t getPropertySize( UID f_propId )
{
   size_t size { 0U };

   (void) getPropertySize( f_propId, size );

   return size;
}

//-----------------------------------------------------------------------------

PropertyInfo* PropertyManager::getPropertyInfo( UID f_propId )
{
   DIA_TR_SCOPE();

   PropertyInfo* propInfo_p { nullptr };

   auto iter = m_PropertyRepository.find( f_propId );

   if( iter != m_PropertyRepository.end() )
   {
      propInfo_p = &( m_PropertyRepository[f_propId] );
   }

   return propInfo_p;
}

//-----------------------------------------------------------------------------

Property* PropertyManager::allocateProperty( UID f_propId, PropertyInfo& f_propertyInfo, PropertyBag& f_propertyBag )
{
   Property* resProperty_p { nullptr };

   switch( f_propertyInfo.mPropType )
   {
      case DIA_PROP_TYPE_U8:
      case DIA_PROP_TYPE_U16:
      case DIA_PROP_TYPE_U32:
      case DIA_PROP_TYPE_U64:
         // todo: use placement-new to avoid heap-allocation
         resProperty_p = new PropertyUInt( f_propId, f_propertyInfo, f_propertyBag );
         break;

      case DIA_PROP_TYPE_VECTOR:
         resProperty_p = new PropertyVector( f_propId, f_propertyInfo, f_propertyBag );
         break;

      case DIA_PROP_TYPE_STRING:
         resProperty_p = new PropertyString( f_propId, f_propertyInfo, f_propertyBag );
         break;

      default:
         break;
   }

   return resProperty_p;
}

//-----------------------------------------------------------------------------

Property* PropertyManager::accessProperty( UID f_propId, tDiaResult& f_diaResult )
{
   DIA_TR_SCOPE();
   f_diaResult = DIA_FAILED;
   auto iter = m_PropertyRepository.find( f_propId );

   if( iter == m_PropertyRepository.end() )
   {
      f_diaResult = DIA_E_CONFMGR_INV_PROPID;

      return nullptr;
   }
   PropertyInfo& propertyInfo { iter->second };
   PropertyBag*  propertyBag_p { nullptr };

   DIA_TR_INF( "accessProperty: propId=0x%08x propLoc=0x%08x", f_propId, propertyInfo.mPropLoc );
   (void) queryPropertyBag( propertyInfo.mPropLoc, &propertyBag_p );

   if( nullptr == propertyBag_p )
   {
      DIA_TR_ERR( "accessProperty: propLoc=0x%08x not found", propertyInfo.mPropLoc );
      f_diaResult = DIA_E_CONFMGR_INV_PROPBAG;

      return nullptr;
   }
   Property* resProperty_p { allocateProperty( f_propId, propertyInfo, *propertyBag_p ) };

   f_diaResult = ( nullptr != resProperty_p ) ? DIA_SUCCESS : DIA_E_CONFMGR_INV_TYPE;

   return resProperty_p;
}

//-----------------------------------------------------------------------------

tDiaResult PropertyManager::getPropertySize( UID f_propId, size_t& f_size )
{
   DIA_TR_SCOPE();
   f_size = 0U;
   tDiaResult diaResult { DIA_FAILED };

   // we could also do a lazy initialization by storing the property-pointer to PropertyInfo
   // and delete all properties in ~PropertyManager
   DIA_TR_INF( "PropertyManager::getPropertySize: create unique" );
   Property* property_p { accessProperty( f_propId, diaResult ) };

   if( nullptr == property_p )
   {
      DIA_TR_ERR( "unable to accessProperty for Property %u", f_propId );
   }
   else
   {
      f_size = property_p->getSize();
      DIA_TR_INF( "PropertyManager::getPropertySize: getSize() done" );
      releaseProperty( property_p );

      if( diaResult != DIA_SUCCESS )
      {
         DIA_TR_ERR( "accessProperty failed for Property %u with %u", f_propId, diaResult );
      }
      else
      {
         DIA_TR_INF( "accessProperty succeded for Property %u", f_propId );
      }
   }

   return diaResult;
}

//-----------------------------------------------------------------------------

tDiaResult PropertyManager::getPropertyFixedSize( UID f_propId, size_t& f_size )
{
   DIA_TR_SCOPE();
   f_size = 0U;
   tDiaResult diaResult { DIA_FAILED };
   Property*  property_p { accessProperty( f_propId, diaResult ) };

   if( nullptr == property_p )
   {
      DIA_TR_ERR( "unable to accessProperty for Property %u", f_propId );
   }
   else
   {
      f_size = property_p->getFixedSize();
      releaseProperty( property_p );

      if( diaResult != DIA_SUCCESS )
      {
         DIA_TR_ERR( "accessProperty failed for Property %u with %u", f_propId, diaResult );
      }
      else
      {
         DIA_TR_INF( "accessProperty succeded for Property %u", f_propId );
      }
   }

   return diaResult;
}

//-----------------------------------------------------------------------------

tDiaResult PropertyManager::getProperty( UID f_propId, uint64_t& f_propValue )
{
   DIA_TR_SCOPE();

   return getPropertyInternal( f_propId, f_propValue );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyManager::getProperty( UID f_propId, std::vector<uint8_t>& f_propValue )
{
   DIA_TR_SCOPE();

   return getPropertyInternal( f_propId, f_propValue );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyManager::getProperty( UID f_propId, std::string& f_propValue )
{
   DIA_TR_SCOPE();

   return getPropertyInternal( f_propId, f_propValue );
}

//----------------------------------------------------------------------------

tDiaResult PropertyManager::getProperty( UID f_propId, bool& f_propValue )
{
   DIA_TR_SCOPE();
   uint64_t   u64Val { 0U };
   tDiaResult diaResult { getPropertyInternal( f_propId, u64Val ) };

   f_propValue = ( 0U != u64Val );

   return diaResult;
}

//----------------------------------------------------------------------------

tDiaResult PropertyManager::setProperty( UID f_propId, const uint64_t& f_propValue )
{
   DIA_TR_SCOPE();

   return setPropertyInternal( f_propId, f_propValue );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyManager::setProperty( UID f_propId, const std::vector<uint8_t>& f_propValue )
{
   DIA_TR_SCOPE();

   return setPropertyInternal( f_propId, f_propValue );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyManager::setProperty( UID f_propId, const std::string& f_propValue )
{
   DIA_TR_SCOPE();

   return setPropertyInternal( f_propId, f_propValue );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyManager::setProperty( UID f_propId, const bool& f_propValue )
{
   DIA_TR_SCOPE();
   uint64_t u64Val { ( f_propValue ? 1U : 0U ) };

   return setPropertyInternal( f_propId, u64Val );
}

//-----------------------------------------------------------------------------

template<class T>
tDiaResult PropertyManager::getPropertyInternal( UID f_propId, T& f_propValue )
{
   DIA_TR_SCOPE();
   tDiaResult diaResult { DIA_FAILED };
   Property*  property_p { accessProperty( f_propId, diaResult ) };

   if( nullptr == property_p )
   {
      DIA_TR_INF( "PropertyManager::getPropertyInternal() propId=%llx not found diaResult=%u",
                  f_propId, diaResult );
      f_propValue = T();

      return diaResult;
   }

   diaResult = property_p->get( f_propValue );
   DIA_TR_INF( "PropertyManager::getPropertyInternal() DONE propId=%llx diaResult=%u",
               f_propId, diaResult );

   if( DIA_SUCCESS != diaResult )
   {
      f_propValue = T();
   }
   releaseProperty( property_p );

   return diaResult;
}

//-----------------------------------------------------------------------------

template<class T>
tDiaResult PropertyManager::setPropertyInternal( UID f_propId, const T& f_propValue )
{
   DIA_TR_SCOPE();
   tDiaResult diaResult { DIA_FAILED };
   Property*  property_p { accessProperty( f_propId, diaResult ) };

   if( nullptr == property_p )
   {
      DIA_TR_ERR( "PropertyManager::setPropertyInternal() propId=%llx not found diaResult=%u",
                  f_propId, diaResult );

      return diaResult;
   }

   diaResult = property_p->set( f_propValue );
   DIA_TR_INF( "PropertyManager::setPropertyInternal() DONE propId=%llx diaResult=%u",
               f_propId, diaResult );
   releaseProperty( property_p );

   return diaResult;
}

//------------------------------------------------------------------------------

tDiaResult getProperty( UID f_propId, uint8_t* f_propValue_p, size_t f_size )
{
   DIA_TR_SCOPE();

   if( nullptr == f_propValue_p )
   {
      return DIA_FAILED;
   }
   std::memset( f_propValue_p, 0, f_size );
   std::vector<uint8_t> vecVal;
   tDiaResult           diaResult { getProperty( f_propId, vecVal ) };

   if( DIA_SUCCESS != diaResult )
   {
      return diaResult;
   }

   if( vecVal.size() != f_size )
   {
      return DIA_FAILED;
   }
   std::memcpy( f_propValue_p, vecVal.data(), vecVal.size() );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult getProperty( UID f_propId, uint8_t* f_propValue_p, size_t* f_size_p )
{
   DIA_TR_SCOPE();

   if( nullptr == f_size_p )
   {
      return DIA_FAILED;
   }

   if( nullptr == f_propValue_p )
   {
      *f_size_p = 0U;

      return DIA_FAILED;
   }
   std::memset( f_propValue_p, 0, *f_size_p );
   size_t maxSize { *f_size_p };

   *f_size_p = 0U;
   std::vector<uint8_t> vecVal;
   tDiaResult           diaResult { getProperty( f_propId, vecVal ) };

   if( DIA_SUCCESS != diaResult )
   {
      return diaResult;
   }

   if( vecVal.size() > maxSize )
   {
      return DIA_FAILED;
   }

   DIA_TR_INF( "vecVal.size()=%zu", vecVal.size() );
   *f_size_p = vecVal.size();
   std::memcpy( f_propValue_p, vecVal.data(), vecVal.size() );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult setProperty( UID f_propId, uint8_t const* f_propValue_p, size_t f_size )
{
   if( nullptr == f_propValue_p )
   {
      return DIA_FAILED;
   }
   std::vector<uint8_t> vecVal( f_propValue_p, f_propValue_p + f_size );

   return setProperty( f_propId, vecVal );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyManager::queryPropertyBag( UID f_uid, PropertyBag** f_propBag_pp )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "UID=0x%08x", f_uid );
   tDiaResult retCode { DIA_E_NOT_FOUND };

   if( !f_propBag_pp )
   {
      return DIA_E_INVALID_POINTER;
   }

   ( *f_propBag_pp ) = nullptr;

   auto iter = m_PropertyBagRep.find( f_uid );

   if( iter != m_PropertyBagRep.end() )
   {
      ( *f_propBag_pp ) = iter->second;
      retCode           = DIA_SUCCESS;
   }

   return retCode;
}

//-----------------------------------------------------------------------------

} // namespace props

} // namespace dia
