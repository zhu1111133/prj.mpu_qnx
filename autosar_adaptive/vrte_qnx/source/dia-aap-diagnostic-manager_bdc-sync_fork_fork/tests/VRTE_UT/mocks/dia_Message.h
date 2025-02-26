//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_DIA_MESSAGE_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_DIA_MESSAGE_H_INCLUDED

#include <map>
#include <string>
#include <dia_core.h>
#include <dia_ByteBuffer.h>

#include "gmock/gmock.h"
#include <mock_delegatee.h>

using testing::_;


namespace dia {

namespace ukernel {

class MessageMock
   : public MockDelegatee<MessageMock>
{
public:
   static inline const char* GetMockName()
   {
      return "MessageMock";
   }

   static MessageMock& GetDelegatee()
   {
      return MockDelegatee<MessageMock>::GetDelegatee();
   }

   MOCK_METHOD( void, setProtocol, ( const std::string& ) );


   MOCK_METHOD( UID, getProtocolUID, ( ) );
   MOCK_METHOD( void, setInternal, ( bool ) );
   MOCK_METHOD( bool, isInternal, ( ) );
   MOCK_METHOD( tCookieType, getCookie, ( ) );
   MOCK_METHOD( std::shared_ptr<std::vector<uint8_t>> const, getData, ( ) );

   MOCK_METHOD( tDiaResult, getPropertyBool, ( const std::string, bool& ) );
   MOCK_METHOD( tDiaResult, getPropertyUInt64, ( const std::string, uint64_t & ) );
   MOCK_METHOD( tDiaResult, setPropertyUInt64, ( const std::string, uint64_t ) );
   MOCK_METHOD( tDiaResult, getPropertyString, ( const std::string, std::string& ) );

   MOCK_METHOD( bool, isValidationSuppressed, ( ) );
   MOCK_METHOD( void, setSuppressValidation, ( bool ) );
};
class Message
{
public:
   Message()
   {
   }

   Message( const Message& /*f_msg*/ )
   {
   }

   Message( Message&& /*f_msg*/ )
   {
   }

   Message( std::shared_ptr<ByteBuffer> /*f_buffer*/ )
   {
   }

   Message( std::shared_ptr<Message> /*f_msg*/ )
   {
   }

   virtual ~Message()
   {
   }

   void setProtocol( const std::string& )
   {
   }

   UID getProtocolUID()
   {
      return MessageMock::GetDelegatee().getProtocolUID();
   }

   void setInternal( bool f_propValue )
   {
      return MessageMock::GetDelegatee().setInternal( f_propValue );
   }

   bool isInternal()
   {
      return MessageMock::GetDelegatee().isInternal();
   }

   tCookieType getCookie()
   {
      return MessageMock::GetDelegatee().getCookie();
   }

   std::shared_ptr<std::vector<uint8_t>> const getData()
   {
      return MessageMock::GetDelegatee().getData();
   }

   tDiaResult getPropertyBool( const std::string f_propertyName, bool& f_propertyReturnValue )
   {
      return MessageMock::GetDelegatee().getPropertyBool( f_propertyName, f_propertyReturnValue );
   }

   tDiaResult getPropertyUInt64( const std::string f_propertyName, uint64_t& f_propertyReturnValue )
   {
      return MessageMock::GetDelegatee().getPropertyUInt64( f_propertyName, f_propertyReturnValue );
   }

   tDiaResult setPropertyUInt64( const std::string f_propertyName, uint64_t f_propertyValue )
   {
      return MessageMock::GetDelegatee().setPropertyUInt64( f_propertyName, f_propertyValue );
   }

   tDiaResult getPropertyString( const std::string f_propertyName, std::string& f_propertyReturnValue )
   {
      return MessageMock::GetDelegatee().getPropertyString( f_propertyName, f_propertyReturnValue );
   }

   bool isValidationSuppressed()
   {
      return MessageMock::GetDelegatee().isValidationSuppressed();
   }

   void setSuppressValidation( bool f_value )
   {
      return MessageMock::GetDelegatee().setSuppressValidation( f_value );
   }
};

} // namespace ukernel

} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_DIA_MESSAGE_H_INCLUDED
