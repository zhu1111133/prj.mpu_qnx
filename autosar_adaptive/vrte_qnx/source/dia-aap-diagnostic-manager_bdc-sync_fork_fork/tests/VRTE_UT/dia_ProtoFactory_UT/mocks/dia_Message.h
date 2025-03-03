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
#ifndef DIA_UKERNEL_DIA_MESSAGE_H_INCLUDED
#define DIA_UKERNEL_DIA_MESSAGE_H_INCLUDED

#include <map>
#include <string>
#include <dia_core.h>
#include <dia_ByteBuffer.h>

#include "gmock/gmock.h"

using testing::_;


namespace dia {

namespace ukernel {

class Message
{
public:
   Message()
   {
   }

   Message( const Message& )
   {
   }

   Message( Message&& )
   {
   }

   Message( std::shared_ptr<ByteBuffer> )
   {
   }

   Message( std::shared_ptr<Message> )
   {
   }

   // Message& operator =( const Message& )
   // {

   // }

   // Message& operator =( Message&& )
   // {
   // }

   virtual ~Message()
   {
   }

   MOCK_METHOD0( size, size_t() );
   MOCK_METHOD1( assignData, tDiaResult( std::shared_ptr<std::vector<uint8_t>> ) );

   MOCK_METHOD1( setProtocol, void ( const std::string& ) );
   MOCK_METHOD0( getProtocolUID, UID() );

   MOCK_METHOD2( setPropertyUInt64, void( std::string const, uint64_t ) );
   MOCK_METHOD2( setPropertyString, void( std::string const, std::string ) );

   MOCK_METHOD1( setInternal, void( bool ) );
   MOCK_METHOD0( isInternal, bool() );

   MOCK_METHOD0( isValidationSuppressed, bool() );
   MOCK_METHOD1( setSuppressValidation, void( bool ) );

   // void setCookie ( tCookieType const cookie ); // { m_cookie = cookie; }
   // tCookieType getCookie () const; // { return m_cookie; }

   // size_t size() const;

   // //! return the specified byte in the message buffer
   // virtual uint8_t getDataU8 ( uint32_t const pos ) const;
   // virtual const std::shared_ptr<std::vector<uint8_t>> getData () const;

   // tDiaResult assignData ( std::shared_ptr<std::vector<uint8_t>> f_data );

   // tDiaResult getPropertyBool ( const std::string f_propName, bool& prop );
   // void setPropertyBool ( const std::string f_propName, bool prop );
   // tDiaResult getPropertyUInt64 ( const std::string f_propName, uint64_t& prop );
   // void setPropertyUInt64 ( const std::string f_propName, uint64_t prop );
   // tDiaResult getPropertyString ( const std::string f_propName, std::string& prop );
   // void setPropertyString ( const std::string f_propName, const std::string prop );

   // void setInternal () { m_isInternal = true; }
   // bool isInternal () const { return m_isInternal; }
};

} // namespace ukernel

} // namespace dia

#endif /* DIA_UKERNEL_DIA_MESSAGE_H_INCLUDED */
