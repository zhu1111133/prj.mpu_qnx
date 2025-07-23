//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_AUTHENTICATION_AUTHENTICATION_PROXY_H_INCLUDED
#define TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_AUTHENTICATION_AUTHENTICATION_PROXY_H_INCLUDED

#include <stdint.h>
#include <stdio.h>
#include <vector>


#include "ara/core/result.h"
#include <ara/com/types.h>

#include "ara/com/ProxyEvent.hpp"
#include <com/Types.hpp>

#include "ara/core/future.h"
#include "ara/core/promise.h"

#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/impl_type_authenticationresult.h"
#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/impl_type_authenticationstate.h"
#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/impl_type_diagnosticauthroletype.h"
#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/impl_type_diagnosticauthstate.h"
#include "bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/impl_type_dynamicaccesslist.h"

#include "gmock/gmock.h"
#include "mock_delegatee.h"
#include <ara/core/exception.h>
namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

namespace authentication {

/**
 * Definition of output structures for methods.
 */

/** Output structure for authenticate. **/
using Outputauthenticate = struct Outputauthenticate
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationResult result;
};
/** Output structure for getState. **/
using OutputgetState = struct OutputgetState
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DiagnosticAuthState state;
};

// Output structure for overrideDefaultRoles.
using OutputoverrideDefaultRoles = struct OutputoverrideDefaultRoles
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationResult result;
};

// Output structure for setDynamicAccessList.
using OutputsetDynamicAccessList = struct OutputsetDynamicAccessList
{
   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationResult result;
};

namespace proxy {

namespace events {

using M_authenticationStateNotifier = ara::com::ProxyEvent<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationState>;

} // namespace events


class AuthenticationProxy
{
public:
   using HandleType = ::com::ServiceHandle;
   AuthenticationProxy()
   {
   }

   AuthenticationProxy( const HandleType& )
   {
   }

   ara::core::Future<Outputauthenticate> authenticate( const uint16_t input0, const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DiagnosticAuthRoleType input1 );
   ara::core::Future<OutputgetState> getState( const uint16_t input0 );
   void refresh( const uint16_t input0 );
   void revoke( const uint16_t input0 );
   ara::core::Future<OutputoverrideDefaultRoles> overrideDefaultRoles( const uint16_t input0, const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DiagnosticAuthRoleType input1, const int64_t input2 );
   ara::core::Future<OutputsetDynamicAccessList> setDynamicAccessList( const uint16_t f_clientAddress, const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessList f_accessList );

   events::M_authenticationStateNotifier m_authenticationStateNotifier {};
};

class AuthenticationProxyMock
   : public MockDelegatee<AuthenticationProxyMock>
{
public:
   static inline const char* GetMockName()
   {
      return "AuthenticationProxyMock";
   }

   static AuthenticationProxyMock& GetDelegatee()
   {
      return MockDelegatee<AuthenticationProxyMock>::GetDelegatee();
   }

   MOCK_METHOD( ara::core::Future<Outputauthenticate>, authenticate, ( const uint16_t, const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DiagnosticAuthRoleType ) );
   MOCK_METHOD( ara::core::Future<OutputgetState>, getState, ( const uint16_t ) );
   MOCK_METHOD( void, refresh, ( const uint16_t ) );
   MOCK_METHOD( void, revoke, ( const uint16_t ) );
   MOCK_METHOD( ara::core::Future<OutputoverrideDefaultRoles>, overrideDefaultRoles, ( const uint16_t, const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DiagnosticAuthRoleType, const int64_t ) );
   MOCK_METHOD( ara::core::Future<OutputsetDynamicAccessList>, setDynamicAccessList, ( const uint16_t, const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessList ) );
};

} // namespace proxy

} // namespace authentication

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch


#endif // TESTS_VRTE_UT_MOCK_EXTERNALS_BOSCH_VRTE_DIA_RB_DIAG_UDSSERVICES_ARA_COM_AUTHENTICATION_AUTHENTICATION_PROXY_H_INCLUDED
