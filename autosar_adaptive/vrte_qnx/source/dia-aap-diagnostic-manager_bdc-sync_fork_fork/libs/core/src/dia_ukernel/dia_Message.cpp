/*!
 * \file
 *
 * \brief      General purpose message class with the ability to store meta
 *             information for a shared byte buffer resource. Each message has a
 *             unique serial number, even if we create a copy we will generate a
 *             <b>new</b> serial number.
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_Message.h>
#include <dia_HashCalculator.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

uint32_t Message::s_serial = 0U;

// ----------------------------------------------------------------------------

Message::Message()
   : m_serialNum{ s_serial++ }
{
   DIA_TR_SCOPE();
   setPropertyUInt64( "SerialNum", static_cast<uint64_t>( m_serialNum ) );
}

// ----------------------------------------------------------------------------

Message::Message( Message const& f_message )
   : m_protocol{ f_message.m_protocol },
     m_cookie( tCookieType( f_message.m_cookie ) ),
     m_isInternal{ f_message.m_isInternal },
     m_serialNum{ s_serial++ }
{
   DIA_TR_SCOPE();

   if( nullptr != f_message.m_data_sp )
   {
      m_data_sp = std::make_shared<ByteBuffer>( *( f_message.m_data_sp ) );
   }

   m_propsBool   = f_message.m_propsBool;
   m_propsUInt64 = f_message.m_propsUInt64;
   m_propsString = f_message.m_propsString;
   setPropertyUInt64( "SerialNum", static_cast<uint64_t>( m_serialNum ) );
}

// ----------------------------------------------------------------------------

Message::Message( Message&& f_message )
{
   DIA_TR_SCOPE();
   *this = std::move( f_message );
   setPropertyUInt64( "SerialNum", static_cast<uint64_t>( m_serialNum ) );
}

// ----------------------------------------------------------------------------

Message::Message( std::shared_ptr<Message> f_message_sp )
   : m_serialNum{ s_serial++ }
{
   DIA_TR_SCOPE();

   if( nullptr != f_message_sp )
   {
      m_protocol    = f_message_sp->m_protocol;
      m_data_sp     = f_message_sp->m_data_sp;
      m_cookie      = tCookieType( f_message_sp->m_cookie );
      m_propsBool   = f_message_sp->m_propsBool;
      m_propsUInt64 = f_message_sp->m_propsUInt64;
      m_propsString = f_message_sp->m_propsString;
      m_isInternal  = f_message_sp->m_isInternal;
      setPropertyUInt64( "SerialNum", static_cast<uint64_t>( m_serialNum ) );
   }
}

// ----------------------------------------------------------------------------

Message::Message( std::shared_ptr<ByteBuffer> f_buffer_sp )
   : m_data_sp{ f_buffer_sp },
     m_serialNum{ s_serial++ }
{
   DIA_TR_SCOPE();
   setPropertyUInt64( "SerialNum", static_cast<uint64_t>( m_serialNum ) );
}

// ----------------------------------------------------------------------------

Message::Message( std::shared_ptr<Message> const f_message_sp, std::shared_ptr<std::vector<uint8_t>> f_data_sp )
   : m_serialNum{ s_serial++ }
{
   DIA_TR_SCOPE();
   assignData( f_data_sp );

   if( nullptr != f_message_sp )
   {
      m_protocol               = f_message_sp->m_protocol;
      m_cookie                 = tCookieType( f_message_sp->m_cookie );
      m_propsBool              = f_message_sp->m_propsBool;
      m_propsUInt64            = f_message_sp->m_propsUInt64;
      m_propsString            = f_message_sp->m_propsString;
      m_isValidationSuppressed = f_message_sp->m_isValidationSuppressed;
      m_isInternal             = f_message_sp->m_isInternal;
   }
   setPropertyUInt64( "SerialNum", static_cast<uint64_t>( m_serialNum ) );
}

// ----------------------------------------------------------------------------

Message& Message::operator =( Message const& f_message )
{
   DIA_TR_SCOPE();

   if( this != &f_message )
   {
      m_serialNum = s_serial;
      ++s_serial;

      if( nullptr != f_message.m_data_sp )
      {
         m_data_sp = std::make_shared<ByteBuffer>( *( f_message.m_data_sp ) );
      }
      m_protocol    = f_message.m_protocol;
      m_cookie      = tCookieType( f_message.m_cookie );
      m_propsBool   = f_message.m_propsBool;
      m_propsUInt64 = f_message.m_propsUInt64;
      m_propsString = f_message.m_propsString;
      m_isInternal  = f_message.m_isInternal;
      setPropertyUInt64( "SerialNum", static_cast<uint64_t>( m_serialNum ) );
   }

   return *this;
}

// ----------------------------------------------------------------------------

Message& Message::operator =( Message&& f_message )
{
   DIA_TR_SCOPE();

   if( this != &f_message )
   {
      m_data_sp     = f_message.m_data_sp;
      m_protocol    = f_message.m_protocol;
      m_cookie      = tCookieType( f_message.m_cookie );
      m_propsBool   = f_message.m_propsBool;
      m_propsUInt64 = f_message.m_propsUInt64;
      m_propsString = f_message.m_propsString;
      m_isInternal  = f_message.m_isInternal;

      f_message.m_protocol = 0U;
      f_message.m_data_sp.reset();
      f_message.m_cookie = tCookieType( nullptr );
      f_message.m_propsBool.clear();
      f_message.m_propsUInt64.clear();
      f_message.m_propsString.clear();
   }

   return *this;
}

// ----------------------------------------------------------------------------

Message::~Message()
{
   if( nullptr != m_data_sp )
   {
      m_data_sp.reset();
   }

   m_cookie = tCookieType( nullptr );
}

// ----------------------------------------------------------------------------

void Message::setProtocol( std::string const& f_protocolName )
{
   DIA_TR_SCOPE();
   m_protocol = ukernel::getHashCodeFromString( f_protocolName );
}

// ----------------------------------------------------------------------------

void Message::setProtocolUid( UID const f_uid )
{
   m_protocol = f_uid;
}

// ----------------------------------------------------------------------------

UID Message::getProtocolUID() const
{
   return m_protocol;
}

// ----------------------------------------------------------------------------

void Message::setCookie( tCookieType const f_cookie )
{
   m_cookie = f_cookie;
}

// ----------------------------------------------------------------------------

tCookieType Message::getCookie() const
{
   return m_cookie;
}

// ----------------------------------------------------------------------------

tDiaResult Message::getPropertyBool( std::string const f_propertyName, bool& f_outProp )
{
   tDiaResult retCode { DIA_FAILED };

   if( m_propsBool.find( f_propertyName ) != m_propsBool.end() )
   {
      f_outProp = m_propsBool[f_propertyName];
      retCode   = DIA_SUCCESS;
   }

   return retCode;
}

// ----------------------------------------------------------------------------

tDiaResult Message::getPropertyUInt64( std::string const f_propertyName, uint64_t& f_outProp )
{
   tDiaResult retCode { DIA_FAILED };

   if( m_propsUInt64.find( f_propertyName ) != m_propsUInt64.end() )
   {
      f_outProp = m_propsUInt64[f_propertyName];
      retCode   = DIA_SUCCESS;
   }

   return retCode;
}

// ----------------------------------------------------------------------------

tDiaResult Message::getPropertyString( std::string const f_propertyName, std::string& f_outProp )
{
   tDiaResult retCode { DIA_FAILED };

   if( m_propsString.find( f_propertyName ) != m_propsString.end() )
   {
      f_outProp = m_propsString[f_propertyName];
      retCode   = DIA_SUCCESS;
   }

   return retCode;
}

// ----------------------------------------------------------------------------

void Message::setPropertyBool( std::string const f_propertyName, bool f_propertyValue )
{
   m_propsBool[f_propertyName] = f_propertyValue;
   DIA_TR_INF( "change property %s to value %d", f_propertyName, f_propertyValue );
}

// ----------------------------------------------------------------------------

void Message::setPropertyUInt64( std::string const f_propertyName, uint64_t f_propertyValue )
{
   m_propsUInt64[f_propertyName] = f_propertyValue;
   DIA_TR_INF( "change property %s to value %lu", f_propertyName, f_propertyValue );
}

// ----------------------------------------------------------------------------

void Message::setPropertyString( std::string const f_propertyName, const std::string f_propertyValue )
{
   m_propsString[f_propertyName] = f_propertyValue;
   DIA_TR_INF( "change property %s to value %s", f_propertyName, f_propertyValue );
}

// ----------------------------------------------------------------------------

tDiaResult Message::getPropertyMapOfStringPair( const std::string f_propertyName, std::map<std::string, std::string>& f_propertyReturnValue )
{
   tDiaResult retCode { DIA_FAILED };

   if( m_propsMapOfStringPair.find( f_propertyName ) != m_propsMapOfStringPair.end() )
   {
      f_propertyReturnValue = m_propsMapOfStringPair[f_propertyName];
      retCode               = DIA_SUCCESS;
   }

   return retCode;
}

// ----------------------------------------------------------------------------

void Message::setPropertyMapOfStringPair( const std::string f_propertyName, const std::map<std::string, std::string> f_propertyValue )
{
   m_propsMapOfStringPair[f_propertyName] = f_propertyValue;
   DIA_TR_INF( "change propertyMap %s", f_propertyName );
}

// ----------------------------------------------------------------------------

uint8_t Message::getDataU8( uint32_t const f_pos ) const
{
   DIA_ASSERT( f_pos < size() );

   uint8_t dataByte { 0U };

   if( nullptr != m_data_sp )
   {
      dataByte = m_data_sp->at( f_pos );
   }
   else
   {
      DIA_TR_WRN( "No data available. Returning 0!!" );
   }

   return dataByte;
}

// ----------------------------------------------------------------------------

std::shared_ptr<const std::vector<uint8_t>> Message::getData() const
{
   return ( m_data_sp ) ? m_data_sp->getRawData() : nullptr;
}

// ----------------------------------------------------------------------------

tDiaResult Message::assignData( std::shared_ptr<std::vector<uint8_t>> f_data_sp )
{
   tDiaResult retCode { DIA_SUCCESS };

   m_data_sp = std::make_shared<ByteBuffer>( f_data_sp );

   return retCode;
}

// ----------------------------------------------------------------------------

size_t Message::size() const
{
   return ( m_data_sp ) ? m_data_sp->size() : 0U;
}

// ----------------------------------------------------------------------------

void Message::setInternal( bool f_value )
{
   m_isInternal = f_value;
}

// ----------------------------------------------------------------------------

bool Message::isInternal() const
{
   return m_isInternal;
}

// ----------------------------------------------------------------------------

void Message::setSuppressValidation( bool f_value )
{
   m_isValidationSuppressed = f_value;
}

// ----------------------------------------------------------------------------

bool Message::isValidationSuppressed() const
{
   return m_isValidationSuppressed;
}

// ----------------------------------------------------------------------------

void Message::dumpProperties() const
{
   DIA_TR_SCOPE();

   if( !m_propsBool.empty() )
   {
      DIA_TR_INF( "Boolean properties:" );

      for(auto const& elem : m_propsBool)
      {
         DIA_TR_INF( "'%s' = '%u'", elem.first, elem.second );
      }
   }

   if( !m_propsUInt64.empty() )
   {
      DIA_TR_INF( "UInt64 properties:" );

      for(auto const& elem : m_propsUInt64)
      {
         DIA_TR_INF( "'%s' = '%u'", elem.first, elem.second );
      }
   }

   if( !m_propsString.empty() )
   {
      DIA_TR_INF( "String properties:" );

      for(auto const& elem : m_propsString)
      {
         DIA_TR_INF( "'%s' = '%s'", elem.first, elem.second );
      }
   }

   if( !m_propsMapOfStringPair.empty() )
   {
      DIA_TR_INF( "MapOfStringPair properties:" );

      for(auto const& elem : m_propsMapOfStringPair)
      {
         if( !elem.second.empty() )
         {
            DIA_TR_INF( "'%s' =", elem.first );

            for(auto const& innerElem : elem.second)
            {
               DIA_TR_INF( "\t'%s' = '%s'", innerElem.first, innerElem.second );
            }
         }
      }
   }
}

} // namespace ukernel

} // namespace dia
