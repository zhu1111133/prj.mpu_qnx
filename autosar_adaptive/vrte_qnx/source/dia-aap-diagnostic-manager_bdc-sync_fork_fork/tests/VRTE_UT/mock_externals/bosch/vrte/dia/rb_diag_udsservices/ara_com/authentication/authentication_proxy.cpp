//! @copyright 2023 ETAS GmbH. All rights reserved.

#include "authentication_proxy.h"

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

namespace authentication {

namespace proxy {

ara::core::Future<Outputauthenticate> AuthenticationProxy::authenticate( const uint16_t input0, const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DiagnosticAuthRoleType input1 )
{
   return AuthenticationProxyMock::GetDelegatee().authenticate( input0, input1 );
}

ara::core::Future<OutputgetState> AuthenticationProxy::getState( const uint16_t input0 )
{
   return AuthenticationProxyMock::GetDelegatee().getState( input0 );
}

void AuthenticationProxy::refresh( const uint16_t input0 )
{
   AuthenticationProxyMock::GetDelegatee().refresh( input0 );
}

void AuthenticationProxy::revoke( const uint16_t input0 )
{
   AuthenticationProxyMock::GetDelegatee().revoke( input0 );
}

ara::core::Future<OutputoverrideDefaultRoles> AuthenticationProxy::overrideDefaultRoles( const uint16_t input0, const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DiagnosticAuthRoleType input1, const int64_t input2 )
{
   return AuthenticationProxyMock::GetDelegatee().overrideDefaultRoles( input0, input1, input2 );
}

ara::core::Future<OutputsetDynamicAccessList> AuthenticationProxy::setDynamicAccessList( const uint16_t f_clientAddress, const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessList f_accessList )
{
   return AuthenticationProxyMock::GetDelegatee().setDynamicAccessList( f_clientAddress, f_accessList );
}

} // namespace proxy

} // namespace authentication

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch
