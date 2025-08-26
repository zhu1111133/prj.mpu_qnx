/*!
 * \file
 *
 * \brief      General purpose message class with the ability to store meta
 *             information for a shared byte buffer resource
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    mock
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

   MOCK_METHOD1( setProtocol, void ( const std::string& ) );
   MOCK_METHOD0( getProtocolUID, UID() );

   MOCK_METHOD1( setInternal, void ( bool ) );
   MOCK_METHOD0( isInternal, bool() );

   MOCK_METHOD0( getCookie, tCookieType() );
   MOCK_METHOD0( getData, std::shared_ptr<std::vector<uint8_t>> const() );


   MOCK_METHOD2( getPropertyBool, tDiaResult(const std::string, bool&) );
   MOCK_METHOD2( getPropertyUInt64, tDiaResult(const std::string, uint64_t&) );
   MOCK_METHOD2( getPropertyString, tDiaResult(const std::string, std::string&) );

   MOCK_METHOD0( isValidationSuppressed, bool() );
   MOCK_METHOD1( setSuppressValidation, void( bool ) );
};

} // namespace ukernel

} // namespace dia

#endif /* DIA_UKERNEL_DIA_MESSAGE_H_INCLUDED */
