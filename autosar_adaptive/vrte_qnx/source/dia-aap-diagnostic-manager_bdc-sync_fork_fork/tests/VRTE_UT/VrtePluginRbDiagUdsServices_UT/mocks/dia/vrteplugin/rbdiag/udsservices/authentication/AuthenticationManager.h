//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONMANAGER_H_INCLUDED
#define RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONMANAGER_H_INCLUDED

#include "aradiagd_flatcfg_generated.h"
#include <dia_ConfigurationManager.h>
#include <dia_error.h>
#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/impl_type_authenticationstate.h"
#include <dia/vrteplugin/rbdiag/udsservices/authentication/IAuthenticationStateListener.h>
#include "gmock/gmock.h"
#include <map>
#include <vector>
#include <dia_types.h>
#include <ara/core/vector.h>
#include <ara/core/string.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

namespace authentication {

/// @brief Attributes of an authentication role
struct AuthenticationRole
{
   uint32_t m_bitPosition { 0U };      /// Bit position of the authentication role
   bool     m_isDefaultRole { false }; /// Flag to determine if the role is default or not
};

enum class AuthenticationLevel : uint8_t
{
   enServiceId       = 0x00U,
   enServiceInstance = 0x01U
};

class AuthenticationManager
{
public:

   AuthenticationManager( const ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices& )
   {
   }

   MOCK_METHOD( tDiaResult, assignRolesToClient, ( uint16_t, ara::core::Vector<ara::core::String> ) );
   MOCK_METHOD( void, deauthenticate, ( uint16_t ) );
   MOCK_METHOD( tDiaResult, validateRequest, ( uint16_t, uint32_t, AuthenticationLevel ), ( const ) );
   MOCK_METHOD( void, getState, ( uint16_t, DiagnosticAuthState & ), ( const ) );
   MOCK_METHOD( void, notifyState, ( uint16_t, const DiagnosticAuthState& ), ( const ) );
   MOCK_METHOD( void, registerAuthenticationStateListener, ( IAuthenticationStateListener* ) );
   MOCK_METHOD( void, unregisterAuthenticationStateListener, ( ) );
};

} // namespace authentication

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONMANAGER_H_INCLUDED
