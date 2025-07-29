/*!
 * \file       dia_MockMessage.h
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
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_MOCK_DIA_MESSAGE_H_INCLUDED
#define DIA_UCORE_MOCK_DIA_MESSAGE_H_INCLUDED
// project headers
#include <dia_Message.h>

// 3rd library headers
#include "gmock/gmock.h"

// C++ standard library headers
#include <vector>
#include <memory>

using namespace dia::ukernel;
using namespace dia;

namespace dia {

namespace ukernel {

class MockMessage
   : public Message
{
public:
   MOCK_METHOD( void, setProtocol, ( const std::string& ) );
   MOCK_METHOD( UID, getProtocolUID, ( ) );
   MOCK_METHOD( void, setCookie, ( tCookieType const ) );
   MOCK_METHOD( tCookieType, getCookie, ( ), ( const ) );
   MOCK_METHOD( size_t, size, ( ), ( const ) );
   MOCK_METHOD( uint8_t, getDataU8, ( uint32_t const ), ( const ) );
   MOCK_METHOD( std::shared_ptr<const std::vector<uint8_t>>, getData, ( ), ( const ) );
   MOCK_METHOD( tDiaResult, assignData, ( std::shared_ptr<std::vector<uint8_t>> ) );
   MOCK_METHOD( tDiaResult, getPropertyBool, ( std::string const, bool& ) );
   MOCK_METHOD( void, setPropertyBool, ( std::string const, bool ) );
   MOCK_METHOD( tDiaResult, getPropertyUInt64, ( const std::string, uint64_t & ) );
   MOCK_METHOD( void, setPropertyUInt64, ( const std::string, uint64_t ) );
   MOCK_METHOD( tDiaResult, getPropertyString, ( const std::string, std::string& ) );
   MOCK_METHOD( void, setPropertyString, ( const std::string, const std::string ) );
   MOCK_METHOD( void, setInternal, ( bool ) );
   MOCK_METHOD( bool, isInternal, ( ) );
   MOCK_METHOD( void, setSuppressValidation, ( bool ) );
   MOCK_METHOD( bool, isValidationSuppressed, ( ), ( const ) );
};

std::shared_ptr<MockMessage> mockMessagePtr { nullptr };

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_MOCK_DIA_MESSAGE_H_INCLUDED
