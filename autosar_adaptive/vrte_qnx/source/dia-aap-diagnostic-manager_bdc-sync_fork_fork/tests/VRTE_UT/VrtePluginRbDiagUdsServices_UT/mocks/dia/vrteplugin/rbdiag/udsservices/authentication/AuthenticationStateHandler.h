//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONSTATEHANDLER_H_INCLUDED
#define RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONSTATEHANDLER_H_INCLUDED

#include <ara/core/future.h>
#include <ara/core/string.h>
#include <aradiagd_flatcfg_generated.h>
#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/impl_type_diagnosticauthroletype.h"
#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/impl_type_authenticationstate.h"
#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/authentication_skeleton.h"

#include <dia_types.h>
#include <ara/core/instance_specifier.h>
#include <ara/com/types.h>
#include "gmock/gmock.h"


namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

namespace authentication {

class AuthenticationStateHandler
{
public:

   AuthenticationStateHandler( const ara::core::String )
   {
   }

   MOCK_METHOD( ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::Outputauthenticate>, authenticate, ( const uint16_t, const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DiagnosticAuthRoleType ) );
   MOCK_METHOD( ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::OutputgetState>, getState, ( const uint16_t ) );
   MOCK_METHOD( void, onAuthenticationStateChange, ( uint16_t, DiagnosticAuthState ) );
};

} // namespace authentication

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONSTATEHANDLER_H_INCLUDED
