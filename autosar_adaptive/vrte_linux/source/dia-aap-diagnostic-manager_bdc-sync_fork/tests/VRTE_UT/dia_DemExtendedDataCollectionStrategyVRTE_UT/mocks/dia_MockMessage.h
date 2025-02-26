/*!
 * \file       dia_Message.h
 *
 * \brief      General purpose message class with the ability to store meta
 *             information for a shared byte buffer resource
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef TESTS_VRTE_UT_MOCKS_DIA_MESSAGE_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_DIA_MESSAGE_H_INCLUDED


#include "gmock/gmock.h"
#include <dia_Message.h>

class MockMessage
{
public:
   MOCK_METHOD1( setProtocol, void ( const std::string& ) );
   MOCK_METHOD0( getProtocolUID, UID() );
   MOCK_METHOD1( setCookie, void ( tCookieType const ) );
   MOCK_CONST_METHOD0( getCookie, tCookieType() );
   MOCK_CONST_METHOD0( size, size_t() );
   MOCK_CONST_METHOD1( getDataU8, uint8_t( uint32_t const ) );
   MOCK_CONST_METHOD0( getData, std::shared_ptr<const std::vector<uint8_t>>() );
   MOCK_METHOD1( assignData, tDiaResult( std::shared_ptr<std::vector<uint8_t>> ) );
   MOCK_METHOD2( getPropertyBool, tDiaResult( std::string const, bool& ) );
   MOCK_METHOD2( setPropertyBool, void ( std::string const, bool ) );
   MOCK_METHOD2( getPropertyUInt64, tDiaResult( const std::string, uint64_t& ) );
   MOCK_METHOD2( setPropertyUInt64, void ( const std::string, uint64_t ) );
   MOCK_METHOD2( getPropertyString, tDiaResult( const std::string, std::string& ) );
   MOCK_METHOD2( setPropertyString, void ( const std::string, const std::string ) );
   MOCK_METHOD1( setInternal, void ( bool ) );
   MOCK_METHOD0( isInternal, bool() );
   MOCK_METHOD1( setSuppressValidation, void ( bool ) );
   MOCK_CONST_METHOD0( isValidationSuppressed, bool() );
};

MockMessage* mockMessagePtr { nullptr };

namespace dia {

namespace ukernel {

Message::Message()
{
}

Message::Message( const Message& f_rMsg )
{
   (void) f_rMsg;
}

Message::Message( Message&& f_msg )
{
   (void) f_msg;
}

Message::Message( std::shared_ptr<ByteBuffer> f_spBuffer )
{
   (void) f_spBuffer;
}

Message::Message( std::shared_ptr<Message> f_msg )
{
   (void) f_msg;
}

Message::~Message()
{
}

void Message::setProtocol( std::string const& f_ProtocolName )
{
   if( !mockMessagePtr )
   {
      std::cerr << "Initialize mockMessagePtr!" << std::endl;

      return;
   }
   mockMessagePtr->setProtocol( f_ProtocolName );
}

UID Message::getProtocolUID() const
{
   if( !mockMessagePtr )
   {
      std::cerr << "Initialize mockMessagePtr!" << std::endl;
      return 0U;
   }
   return mockMessagePtr->getProtocolUID();
}

void Message::setCookie( tCookieType const f_Cookie )
{
   if( !mockMessagePtr )
   {
      std::cerr << "Initialize mockMessagePtr!" << std::endl;
      return;
   }
   mockMessagePtr->setCookie( f_Cookie );
}

tCookieType Message::getCookie() const
{
   if( !mockMessagePtr )
   {
      std::cerr << "Initialize mockMessagePtr!" << std::endl;
      return 0U;
   }
   return mockMessagePtr->getCookie();
}

tDiaResult Message::getPropertyBool( std::string const f_PropName, bool& f_outProp )
{
   if( !mockMessagePtr )
   {
      std::cerr << "Initialize mockMessagePtr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockMessagePtr->getPropertyBool( f_PropName, f_outProp );
}

tDiaResult Message::getPropertyUInt64( std::string const f_PropName, uint64_t& f_outProp )
{
   if( !mockMessagePtr )
   {
      std::cerr << "Initialize mockMessagePtr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockMessagePtr->getPropertyUInt64( f_PropName, f_outProp );
}

tDiaResult Message::getPropertyString( std::string const f_PropName, std::string& f_outProp )
{
   if( !mockMessagePtr )
   {
      std::cerr << "Initialize mockMessagePtr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockMessagePtr->getPropertyString( f_PropName, f_outProp );
}

void Message::setPropertyBool( std::string const f_PropName, bool f_Prop )
{
   if( !mockMessagePtr )
   {
      std::cerr << "Initialize mockMessagePtr!" << std::endl;
      return;
   }
   mockMessagePtr->setPropertyBool( f_PropName, f_Prop );
}

void Message::setPropertyUInt64( std::string const f_PropName, uint64_t f_Prop )
{
   if( !mockMessagePtr )
   {
      std::cerr << "Initialize mockMessagePtr!" << std::endl;
      return;
   }
   mockMessagePtr->setPropertyUInt64( f_PropName, f_Prop );
}

void Message::setPropertyString( std::string const f_PropName, const std::string f_Prop )
{
   if( !mockMessagePtr )
   {
      std::cerr << "Initialize mockMessagePtr!" << std::endl;
      return;
   }
   mockMessagePtr->setPropertyString( f_PropName, f_Prop );
}

uint8_t Message::getDataU8( uint32_t const f_Pos ) const
{
   if( !mockMessagePtr )
   {
      std::cerr << "Initialize mockMessagePtr!" << std::endl;
      return 0U;
   }
   return mockMessagePtr->getDataU8( f_Pos );
}

std::shared_ptr<const std::vector<uint8_t>> Message::getData() const
{
   if( !mockMessagePtr )
   {
      std::cerr << "Initialize mockMessagePtr!" << std::endl;
      return nullptr;
   }
   return mockMessagePtr->getData();
}

tDiaResult Message::assignData( std::shared_ptr<std::vector<uint8_t>> f_spData )
{
   if( !mockMessagePtr )
   {
      std::cerr << "Initialize mockMessagePtr!" << std::endl;
      return DIA_E_ERROR;
   }
   return mockMessagePtr->assignData( f_spData );
}

size_t Message::size() const
{
   if( !mockMessagePtr )
   {
      std::cerr << "Initialize mockMessagePtr!" << std::endl;
      return 0U;
   }
   return mockMessagePtr->size();
}

void Message::setInternal( bool f_Value )
{
   if( !mockMessagePtr )
   {
      std::cerr << "Initialize mockMessagePtr!" << std::endl;
      return;
   }
   mockMessagePtr->setInternal( f_Value );
}

bool Message::isInternal() const
{
   if( !mockMessagePtr )
   {
      std::cerr << "Initialize mockMessagePtr!" << std::endl;
      return false;
   }
   return mockMessagePtr->isInternal();
}

void Message::setSuppressValidation( bool f_Value )
{
   if( !mockMessagePtr )
   {
      std::cerr << "Initialize mockMessagePtr!" << std::endl;
      return;
   }
   mockMessagePtr->setSuppressValidation( f_Value );
}

bool Message::isValidationSuppressed() const
{
   if( !mockMessagePtr )
   {
      std::cerr << "Initialize mockMessagePtr!" << std::endl;
      return false;
   }
   return mockMessagePtr->isValidationSuppressed();
}

} // namespace ukernel

} // namespace dia

#endif /* TESTS_VRTE_UT_MOCKS_DIA_MESSAGE_H_INCLUDED */
