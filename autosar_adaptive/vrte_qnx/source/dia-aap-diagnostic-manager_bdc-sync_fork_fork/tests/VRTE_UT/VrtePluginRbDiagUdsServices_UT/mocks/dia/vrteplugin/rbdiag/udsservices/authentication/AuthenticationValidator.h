//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONVALIDATOR_H_INCLUDED
#define RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONVALIDATOR_H_INCLUDED

#include "AuthenticationManager.h"
#include <vector>
#include <dia_types.h>
namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

namespace authentication {

class AuthenticationValidator
{
public:

   AuthenticationValidator()
   {
   }

   MOCK_METHOD( tDiaResult, validateAuthenticationService, ( uint16_t, uint8_t ) );
   MOCK_METHOD( tDiaResult, validateAuthenticationServiceAndSubfunction, ( uint16_t, uint8_t, uint8_t ) );
   MOCK_METHOD( tDiaResult, validateAuthenticationDataIdentifiers, ( uint16_t, uint8_t, std::vector<uint16_t> ) );
   MOCK_METHOD( tDiaResult, validateAuthenticationDataIdentifiersDynamicallyDefined, ( uint16_t, uint8_t, std::vector<uint16_t> ) );
   MOCK_METHOD( tDiaResult, validateAuthenticationRoutineControl, ( uint16_t, uint8_t, uint8_t, uint16_t ) );
   MOCK_METHOD( tDiaResult, validateAuthenticationReadDTC, ( uint16_t, uint8_t ) );
   MOCK_METHOD( tDiaResult, validateAuthenticationClearDTC, ( uint16_t, uint8_t ) );
};

} // namespace authentication

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONVALIDATOR_H_INCLUDED
