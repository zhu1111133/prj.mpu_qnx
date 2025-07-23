/*!
 * \file       dia_MockMesssage.h
 *
 * \brief      Mock for Message
 *
 * \details    Mock for Message
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef TESTS_UT_MOCKS_DIA_MESSAGE_H_INCLUDED
#define TESTS_UT_MOCKS_DIA_MESSAGE_H_INCLUDED

#include "gmock/gmock.h"
#include <dia_Message.h>

using namespace dia::ukernel;
using namespace dia;

class MockMessage : public Message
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

std::shared_ptr<MockMessage> mockMessagePtr { nullptr };

#endif /* TESTS_UT_MOCKS_DIA_MESSAGE_H_INCLUDED */
