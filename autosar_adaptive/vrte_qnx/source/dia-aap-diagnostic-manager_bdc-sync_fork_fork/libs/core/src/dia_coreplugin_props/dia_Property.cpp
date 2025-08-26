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
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_utilities.h>
#include "dia_Property.h"
#include "dia_PropertyBag.h"
#include "dia_PropertyManager.h"

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace utils = ukernel::utils;
namespace props {

//-----------------------------------------------------------------------------

DefaultPropertyBag::DefaultPropertyBag()
   : ukernel::Object(),
     PropertyBag( "DefaultPropertyBag" )
{
}

tDiaResult DefaultPropertyBag::open()
{
   return DIA_FAILED;
}

tDiaResult DefaultPropertyBag::close()
{
   return DIA_FAILED;
}

tDiaResult DefaultPropertyBag::getProperty( PropertyBagInfo& /*f_propertyBagInfo*/, uint64_t& /*f_propValue*/ )
{
   return DIA_FAILED;
}

tDiaResult DefaultPropertyBag::getProperty( PropertyBagInfo& /*f_propertyBagInfo*/, std::vector<uint8_t>& /*f_propValue*/ )
{
   return DIA_FAILED;
}

tDiaResult DefaultPropertyBag::getProperty( PropertyBagInfo& /*f_propertyBagInfo*/, std::string& /*f_propValue*/ )
{
   return DIA_FAILED;
}

tDiaResult DefaultPropertyBag::setProperty( PropertyBagInfo& /*f_propertyBagInfo*/, uint64_t const& /*f_propValue*/ )
{
   return DIA_FAILED;
}

tDiaResult DefaultPropertyBag::setProperty( PropertyBagInfo& /*f_propertyBagInfo*/, std::vector<uint8_t> const& /*f_propValue*/ )
{
   return DIA_FAILED;
}

tDiaResult DefaultPropertyBag::setProperty( PropertyBagInfo& /*f_propertyBagInfo*/, std::string const& /*f_propValue*/ )
{
   return DIA_FAILED;
}

static DefaultPropertyBag m_DefaultPropertyBag;
static PropertyInfo       m_DefaultPropertyInfo;

//-----------------------------------------------------------------------------

Property::Property( uint32_t f_propId, PropertyInfo& f_propertyInfo, PropertyBag& f_propertyBag )
   : m_propId( f_propId ),
     m_propertyInfo( f_propertyInfo ),
     m_PropertyBag( f_propertyBag )
{
}

//-----------------------------------------------------------------------------

Property::Property()
   : m_propId( DIA_PROP_INVALID_IDENTIFIER ),
     m_propertyInfo( m_DefaultPropertyInfo ),
     m_PropertyBag( m_DefaultPropertyBag )
{
}

//-----------------------------------------------------------------------------

Property::Property( const Property& f_prop )
   : m_propId( f_prop.m_propId ),
     m_propertyInfo( f_prop.m_propertyInfo ),
     m_PropertyBag( f_prop.m_PropertyBag )
{
}

//-----------------------------------------------------------------------------

Property& Property::operator =( const Property& f_prop )
{
   if( this != &f_prop )
   {
      m_propId       = f_prop.m_propId;
      m_propertyInfo = f_prop.m_propertyInfo;
      m_PropertyBag  = f_prop.m_PropertyBag;
   }

   return *this;
}

//-----------------------------------------------------------------------------

Property::~Property()
{
}

//-----------------------------------------------------------------------------

UID Property::getID() const
{
   DIA_TR_INF( "Property::getID(): %u", m_propId );

   return m_propId;
}

//-----------------------------------------------------------------------------

dia_enPropType Property::getType() const
{
   return m_propertyInfo.get().mPropType;
}

//-----------------------------------------------------------------------------

size_t Property::getUIntSize( PropertyInfo const& f_propertyInfo )
{
   switch( f_propertyInfo.mPropType )
   {
      case DIA_PROP_TYPE_UNKNOWN:
         return 0U;

      case DIA_PROP_TYPE_U8:
         return 1U;

      case DIA_PROP_TYPE_U16:
         return 2U;

      case DIA_PROP_TYPE_U32:
         return 4U;

      case DIA_PROP_TYPE_U64:
         return 8U;

      default:
         return 0U;
   }
}

//-----------------------------------------------------------------------------

size_t Property::getFixedSize() const
{
   size_t size { 0U };

   switch( m_propertyInfo.get().mPropType )
   {
      case DIA_PROP_TYPE_UNKNOWN:
         size = 0U;
         break;

      case DIA_PROP_TYPE_U8:
      case DIA_PROP_TYPE_U16:
      case DIA_PROP_TYPE_U32:
      case DIA_PROP_TYPE_U64:
         size = getUIntSize( m_propertyInfo.get() );
         break;

      case DIA_PROP_TYPE_STRING:
      case DIA_PROP_TYPE_VECTOR:
      {
         if( m_propertyInfo.get().mPropSize && ( 0U == ( m_propertyInfo.get().mStatusMask & SM_VAR_LEN ) ) )
         {
            size = m_propertyInfo.get().mPropSize;
         }
         break;
      }

      default:
         break;
   }
   DIA_TR_INF( "Property::getFixedSize( ): size=%zu", size );

   return size;
}

//-----------------------------------------------------------------------------

size_t Property::getSize() const
{
   size_t size { getFixedSize() };

   if( ( 0U == size ) &&
       ( ( m_propertyInfo.get().mPropType == DIA_PROP_TYPE_VECTOR ) ||
         ( m_propertyInfo.get().mPropType == DIA_PROP_TYPE_STRING ) ) &&
       ( 0U != ( m_propertyInfo.get().mStatusMask & SM_VAR_LEN ) ) )
   {
      std::vector<uint8_t> vecVal;

      if( DIA_SUCCESS == const_cast<Property*>( this )->get( vecVal ) )
      {
         DIA_TR_INF( "Property::getSize( ): DIA_PROP_TYPE_VECTOR/STRING: used get" );
         size = vecVal.size();
      }
   }
   DIA_TR_INF( "Property::getSize( ): size=%zu", size );

   return size;
}

//-----------------------------------------------------------------------------

UID Property::getLocation() const
{
   return m_propertyInfo.get().mPropLoc;
}

//-----------------------------------------------------------------------------

// check how many bytes are neede to store the given f_val
size_t Property::numBytesNeeded( uint64_t f_val )
{
   if( f_val <= std::numeric_limits<uint8_t>::max() )
   {
      return 1U;
   }

   if( f_val <= std::numeric_limits<uint16_t>::max() )
   {
      return 2U;
   }

   if( f_val <= std::numeric_limits<uint32_t>::max() )
   {
      return 4U;
   }

   return 8U;
}

//-----------------------------------------------------------------------------

// check if given value f_propValue fits into configured size of property.
// e.g. 0x100 does not fit into a property of size 1
bool Property::doesNumberFit( uint64_t f_propValue )
{
   size_t configSize { getSize() };
   size_t neededSize { numBytesNeeded( f_propValue ) };
   bool   res { ( neededSize <= configSize ) };

   DIA_TR_INF( "Property::doesNumberFit(uint64_t): propValue=%llu configSize=%zu neededSize=%zu res=%u", f_propValue, configSize, neededSize, res );

   return res;
}

//-----------------------------------------------------------------------------

bool Property::verifyPropertyInfo( const PropertyInfo& f_propInfo )
{
   bool res { true };

   switch( f_propInfo.mPropType )
   {
      case DIA_PROP_TYPE_U8:
      case DIA_PROP_TYPE_U16:
      case DIA_PROP_TYPE_U32:
      case DIA_PROP_TYPE_U64:
      {
         if( ( 0U != f_propInfo.mPropSize ) && ( f_propInfo.mPropSize != getUIntSize( f_propInfo ) ) )
         {
            DIA_TR_ERR( "invalid size for unsigned id=%016llx: want:%zu got:%u",
                        f_propInfo.mPropKey, getUIntSize( f_propInfo ), f_propInfo.mPropSize );
            res = false;
         }
         else if( 0U != ( f_propInfo.mStatusMask & ( SM_ZERO_PADDED | SM_VAR_LEN | SM_LEADING_ZERO ) ) )
         {
            DIA_TR_ERR( "invalid status-mask for unsigned id=%016llx: %04x",
                        f_propInfo.mPropKey, f_propInfo.mStatusMask );
            res = false;
         }
      }
      break;

      case DIA_PROP_TYPE_VECTOR:
      {
         if( !f_propInfo.mPropSize &&
             ( 0U != ( f_propInfo.mStatusMask & ( SM_ZERO_PADDED ) ) ) )
         {
            DIA_TR_ERR( "invalid property-info for VECTOR unsigned id=%016llx: no max len, but SM_ZERO_PADDED", f_propInfo.mPropKey );
            res = false;
         }
         else if( 0U != ( f_propInfo.mStatusMask & ( SM_NO_ZERO_TERM | SM_LEADING_ZERO ) ) )
         {
            DIA_TR_ERR( "invalid status-mask for VECTOR id=%016llx: %04x",
                        f_propInfo.mPropKey, f_propInfo.mStatusMask );
            res = false;
         }
      }
      break;

      case DIA_PROP_TYPE_STRING:
      {
         if( !f_propInfo.mPropSize &&
             ( 0U != ( f_propInfo.mStatusMask & ( SM_ZERO_PADDED | SM_LEADING_ZERO ) ) ) )
         {
            DIA_TR_ERR( "invalid status-mask for STRING without max-len id=%016llx: %04x",
                        f_propInfo.mPropKey, f_propInfo.mStatusMask );
            res = false;
         }
      }
      break;

      default:
         DIA_TR_ERR( "invalid propType for id=%016llx: %u",
                     f_propInfo.mPropKey, f_propInfo.mPropType );
         res = false;
   }

   return res;
}

//-----------------------------------------------------------------------------

// format vector accoding to uds
tDiaResult Property::formatGetVal( std::vector<uint8_t>& f_propValue )
{
   DIA_TR_SCOPE();
   tDiaResult diaResult { DIA_SUCCESS };

   if( 0U != ( m_propertyInfo.get().mStatusMask & SM_ZERO_PADDED ) )
   {
      // fill up with trailing zeros
      while( f_propValue.size() < m_propertyInfo.get().mPropSize )
      {
         f_propValue.push_back( 0U );
      }
   }

   if( m_propertyInfo.get().mPropSize )
   {
      if( 0U != ( m_propertyInfo.get().mStatusMask & SM_VAR_LEN ) )
      {
         // property has variable length
         if( f_propValue.size() > m_propertyInfo.get().mPropSize )
         {
            DIA_TR_ERR( "too large" );
            f_propValue.clear();
            diaResult = DIA_E_INVALID_LENGTH;
         }
      }
      else
      // property has fixed length
      if( f_propValue.size() != m_propertyInfo.get().mPropSize )
      {
         DIA_TR_ERR( "wrong size" );
         f_propValue.clear();
         diaResult = DIA_E_INVALID_LENGTH;
      }
   }

   return diaResult;
}

//-----------------------------------------------------------------------------

// check format when property is written from uds-data
tDiaResult Property::formatSetVal( std::vector<uint8_t>& f_propValue )
{
   DIA_TR_SCOPE();

   if( 0U != ( m_propertyInfo.get().mStatusMask & SM_ZERO_PADDED ) )
   {
      DIA_TR_INF( "SM_ZERO_PADDED" );

      // fill up with trailing zeros
      while( f_propValue.size() < m_propertyInfo.get().mPropSize )
      {
         f_propValue.push_back( 0U );
      }
   }

   if( m_propertyInfo.get().mPropSize && ( 0U == ( m_propertyInfo.get().mStatusMask & SM_VAR_LEN ) ) )
   {
      DIA_TR_INF( "fixed size" );

      // property has fixed length
      if( f_propValue.size() != m_propertyInfo.get().mPropSize )
      {
         return DIA_E_INVALID_LENGTH;
      }
   }

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

template<typename T>
tDiaResult Property::getInternal( T& f_propValue )
{
   return m_PropertyBag.get().getProperty( m_propertyInfo.get().mPropExtData, f_propValue );
}

//-----------------------------------------------------------------------------

template<typename T>
tDiaResult Property::setInternal( T const& f_propValue )
{
   if( 0U != ( m_propertyInfo.get().mStatusMask & SM_READ_ONLY ) )
   {
      return DIA_FAILED;
   }

   return m_PropertyBag.get().setPropertyWrapper( m_propertyInfo.get().mPropExtData, f_propValue );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyUInt::get( uint64_t& f_propValue )
{
   f_propValue = 0U;
   tDiaResult diaResult { getInternal<uint64_t>( f_propValue ) };

   DIA_TR_INF( "bagResult=%u propValue=%llu", diaResult, f_propValue );

   if( DIA_SUCCESS != diaResult )
   {
      f_propValue = 0U;

      return DIA_FAILED;
   }

   if( !doesNumberFit( f_propValue ) )
   {
      f_propValue = 0U;

      return DIA_E_INVALID_LENGTH;
   }

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult PropertyUInt::get( std::vector<uint8_t>& f_propValue )
{
   f_propValue.clear();
   uint64_t   u64Val { 0U };
   tDiaResult diaResult { get( u64Val ) };

   if( DIA_SUCCESS != diaResult )
   {
      return diaResult;
   }
   utils::addUxx( u64Val, getSize(), f_propValue );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult PropertyUInt::get( std::string& f_propValue )
{
   f_propValue.clear();
   uint64_t   u64Val { 0U };
   tDiaResult diaResult { get( u64Val ) };

   if( DIA_SUCCESS != diaResult )
   {
      return diaResult;
   }
   f_propValue = utils::toString( u64Val );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult PropertyUInt::set( uint64_t const& f_propValue )
{
   if( !doesNumberFit( f_propValue ) )
   {
      return DIA_E_INVALID_LENGTH;
   }

   return setInternal<uint64_t>( f_propValue );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyUInt::set( std::vector<uint8_t> const& f_propValue )
{
   size_t propValSize { f_propValue.size() };

   if( propValSize > getSize() )
   {
      return DIA_E_INVALID_LENGTH;
   }
   uint64_t u64Val = utils::getUxx( f_propValue.data(), f_propValue.size() );

   return set( u64Val );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyUInt::set( std::string const& f_propValue )
{
   uint64_t u64Val { 0U };

   if( !utils::strToU64( f_propValue, u64Val ) )
   {
      return DIA_E_INVALID_IDENTIFIER;
   }

   return set( u64Val );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyVector::get( uint64_t& f_propValue )
{
   DIA_TR_SCOPE();
   f_propValue = 0U;
   std::vector<uint8_t> vecVal;
   tDiaResult           diaResult { getInternal<std::vector<uint8_t>>( vecVal ) };

   if( DIA_SUCCESS != diaResult )
   {
      return DIA_FAILED;
   }

   if( !isValidUIntLen( m_propertyInfo.get().mPropSize ) )
   {
      return DIA_E_INVALID_LENGTH;
   }

   if( m_propertyInfo.get().mPropSize != vecVal.size() )
   {
      return DIA_E_INVALID_LENGTH;
   }

   f_propValue = utils::getUxx( vecVal.data(), vecVal.size() );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult PropertyVector::get( std::vector<uint8_t>& f_propValue )
{
   DIA_TR_SCOPE();
   tDiaResult diaResult { getInternal<std::vector<uint8_t>>( f_propValue ) };

   if( DIA_SUCCESS != diaResult )
   {
      f_propValue.clear();

      return DIA_FAILED;
   }

   return formatGetVal( f_propValue );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyVector::get( std::string& f_propValue )
{
   f_propValue.clear();
   std::vector<uint8_t> vecVal;

   tDiaResult diaResult { get( vecVal ) };

   if( DIA_SUCCESS != diaResult )
   {
      return DIA_FAILED;
   }
   f_propValue = utils::toString( vecVal );

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult PropertyVector::set( uint64_t const& f_propValue )
{
   if( !isValidUIntLen( m_propertyInfo.get().mPropSize ) )
   {
      return DIA_FAILED;
   }

   if( !doesNumberFit( f_propValue ) )
   {
      return DIA_E_INVALID_LENGTH;
   }
   std::vector<uint8_t> vecVal;

   utils::addUxx( f_propValue, m_propertyInfo.get().mPropSize, vecVal );

   return set( vecVal );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyVector::set( std::vector<uint8_t> const& f_propValue )
{
   std::vector<uint8_t> vecVal { f_propValue };
   tDiaResult           diaResult { formatSetVal( vecVal ) };

   if( DIA_SUCCESS != diaResult )
   {
      return diaResult;
   }

   return setInternal<std::vector<uint8_t>>( vecVal );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyVector::set( std::string const& f_propValue )
{
   std::vector<uint8_t> vecVal;

   if( DIA_SUCCESS != utils::hexstr2bin( f_propValue, vecVal ) )
   {
      return DIA_FAILED;
   }

   return set( vecVal );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyString::get( uint64_t& f_propValue )
{
   f_propValue = 0U;
   std::string strVal;
   tDiaResult  diaResult { getInternal<std::string>( strVal ) };

   if( DIA_SUCCESS != diaResult )
   {
      return DIA_FAILED;
   }

   if( !utils::strToU64( strVal, f_propValue ) )
   {
      return DIA_E_INVALID_SOURCE;
   }

   return DIA_SUCCESS;;
}

//-----------------------------------------------------------------------------

tDiaResult PropertyString::get( std::vector<uint8_t>& f_propValue )
{
   f_propValue.clear();
   std::string strVal;
   // read string from property-bag
   tDiaResult diaResult = getInternal<std::string>( strVal );

   if( DIA_SUCCESS != diaResult )
   {
      return DIA_FAILED;
   }
   // copy string to propValue without termination zero
   f_propValue.resize( strVal.size() );
   std::memcpy( f_propValue.data(), strVal.data(), strVal.size() );

   // apply formatting specific to strings
   if( 0U == ( m_propertyInfo.get().mStatusMask & SM_NO_ZERO_TERM ) )
   {
      // vector-representation needs termination zero:
      f_propValue.push_back( 0U );
   }

   if( 0U != ( m_propertyInfo.get().mStatusMask & SM_LEADING_ZERO ) )
   {
      // fill up string with leading '0'
      if( f_propValue.size() < m_propertyInfo.get().mPropSize )
      {
         auto tmpVec = std::vector<uint8_t>( m_propertyInfo.get().mPropSize, '0' );
         std::memcpy( tmpVec.data() + m_propertyInfo.get().mPropSize - f_propValue.size(),
                      f_propValue.data(),
                      f_propValue.size() );
         f_propValue = tmpVec;
      }
   }

   return formatGetVal( f_propValue );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyString::get( std::string& f_propValue )
{
   f_propValue.clear();
   tDiaResult diaResult { getInternal<std::string>( f_propValue ) };

   if( DIA_SUCCESS != diaResult )
   {
      return DIA_FAILED;
   }

   return DIA_SUCCESS;
}

//-----------------------------------------------------------------------------

tDiaResult PropertyString::set( uint64_t const& f_propValue )
{
   std::string strVal { utils::toString( f_propValue ) };

   return set( strVal );
}

//-----------------------------------------------------------------------------

// Want to set string-property from uds-vector.
tDiaResult PropertyString::set( std::vector<uint8_t> const& f_propValue )
{
   std::vector<uint8_t> propValueCopy { f_propValue };

   tDiaResult diaResult { formatSetVal( propValueCopy ) };

   if( DIA_SUCCESS != diaResult )
   {
      return diaResult;
   }

   if( 0U == ( m_propertyInfo.get().mStatusMask & SM_NO_ZERO_TERM ) )
   {
      // last byte must be 0
      if( 0U == propValueCopy.size() || propValueCopy.back() != 0U )
      {
         return DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;
      }
      propValueCopy.pop_back();
   }

   auto        iter = propValueCopy.begin();
   std::string strVal;

   while( iter != propValueCopy.end() && ( *iter ) )
   {
      strVal.push_back( *iter );
      ++iter;
   }

   return setInternal<std::string>( strVal );
}

//-----------------------------------------------------------------------------

tDiaResult PropertyString::set( std::string const& f_propValue )
{
   return setInternal<std::string>( f_propValue );
}

//-----------------------------------------------------------------------------

} // namespace props

} // namespace dia
