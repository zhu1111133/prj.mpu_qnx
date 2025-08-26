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
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */

#include <dia_Message.h>
#include <dia_HashCalculator.h>

namespace dia {

namespace ukernel {

uint32_t Message::s_serial = 0U;

// ----------------------------------------------------------------------------

Message::Message()
   : m_serialNum{ s_serial++ }
{
}

// ----------------------------------------------------------------------------

Message::Message( Message const& f_message )
   : m_protocol{ f_message.m_protocol },
     m_cookie( tCookieType( f_message.m_cookie ) ),
     m_isInternal{ f_message.m_isInternal },
     m_serialNum{ s_serial++ }
{
   if( nullptr != f_message.m_data_sp )
   {
      m_data_sp = std::make_shared<ByteBuffer>( *( f_message.m_data_sp ) );
   }

   m_propsBool   = f_message.m_propsBool;
   m_propsUInt64 = f_message.m_propsUInt64;
   m_propsString = f_message.m_propsString;
}

// ----------------------------------------------------------------------------

Message::Message( Message&& f_message )
{
   *this             = std::move( f_message );
   this->m_serialNum = s_serial++;
}

// ----------------------------------------------------------------------------

Message::Message( std::shared_ptr<Message> f_message_sp )
   : m_serialNum{ s_serial++ }
{
   if( nullptr != f_message_sp )
   {
      m_protocol    = f_message_sp->m_protocol;
      m_data_sp     = f_message_sp->m_data_sp;
      m_cookie      = tCookieType( f_message_sp->m_cookie );
      m_propsBool   = f_message_sp->m_propsBool;
      m_propsUInt64 = f_message_sp->m_propsUInt64;
      m_propsString = f_message_sp->m_propsString;
      m_isInternal  = f_message_sp->m_isInternal;
   }
}

// ----------------------------------------------------------------------------

Message::Message( std::shared_ptr<ByteBuffer> f_buffer_sp )
   : m_data_sp{ f_buffer_sp },
     m_serialNum{ s_serial++ }
{
}

// ----------------------------------------------------------------------------

Message::Message( std::shared_ptr<Message> const f_message_sp, std::shared_ptr<std::vector<uint8_t>> f_data_sp )
   : m_serialNum{ s_serial++ }
{
   assignData( f_data_sp );
   m_protocol               = f_message_sp->m_protocol;
   m_cookie                 = tCookieType( f_message_sp->m_cookie );
   m_propsBool              = f_message_sp->m_propsBool;
   m_propsUInt64            = f_message_sp->m_propsUInt64;
   m_propsString            = f_message_sp->m_propsString;
   m_isValidationSuppressed = f_message_sp->m_isValidationSuppressed;
   m_isInternal             = f_message_sp->m_isInternal;
}

// ----------------------------------------------------------------------------

Message& Message::operator =( Message const& f_message )
{
   if( this != &f_message )
   {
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
   }

   return *this;
}

// ----------------------------------------------------------------------------

Message& Message::operator =( Message&& f_message )
{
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
   m_protocol = ukernel::getHashCodeFromString( f_protocolName );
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
}

// ----------------------------------------------------------------------------

void Message::setPropertyUInt64( std::string const f_propertyName, uint64_t f_propertyValue )
{
   m_propsUInt64[f_propertyName] = f_propertyValue;
}

// ----------------------------------------------------------------------------

void Message::setPropertyString( std::string const f_PropName, const std::string f_propertyValue )
{
   m_propsString[f_PropName] = f_propertyValue;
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
   tDiaResult retCode { DIA_FAILED };

   m_data_sp = std::make_shared<ByteBuffer>( f_data_sp );

   if( nullptr != m_data_sp )
   {
      retCode = DIA_SUCCESS;
   }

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

} // namespace ukernel

} // namespace dia
