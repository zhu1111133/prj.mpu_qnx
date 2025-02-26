//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_AUTHENTICATIONMANAGER_UT_CLIENTAUTHENTICATIONSTATEMOCK_H_INCLUDED
#define TESTS_VRTE_UT_AUTHENTICATIONMANAGER_UT_CLIENTAUTHENTICATIONSTATEMOCK_H_INCLUDED

#include <dia/vrteplugin/rbdiag/udsservices/authentication/IClientAuthenticationState.h>

#include <gmock/gmock.h>
#include <memory>

class ClientAuthenticationStateMock
   : public dia::vrteplugin::rbdiag::udsservices::authentication::IClientAuthenticationState
{
public:
   ClientAuthenticationStateMock( uint16_t, uint32_t )
   {
   };

   MOCK_METHOD( dia::tDiaResult, hasRole, ( dia::vrteplugin::rbdiag::udsservices::authentication::DiagnosticAuthRoleType f_role ), ( const, override ) );
   MOCK_METHOD( dia::tDiaResult, isRequestSupportedInDynamicList, ( uint32_t f_request ), ( const, override ) );
   MOCK_METHOD( void, setRolesAndAuthenticate, ( dia::vrteplugin::rbdiag::udsservices::authentication::DiagnosticAuthRoleType f_roles ), ( override ) );
   MOCK_METHOD( void, overrideDefaultRoles, ( dia::vrteplugin::rbdiag::udsservices::authentication::DiagnosticAuthRoleType f_roles, std::uint32_t f_timeout ), ( override ) );
   MOCK_METHOD( void, revokeOverriddenDefaultRoles, ( ), ( override ) );
   MOCK_METHOD( void, executeDeauthentication, ( ), ( override ) );
   MOCK_METHOD( dia::vrteplugin::rbdiag::udsservices::authentication::DiagnosticAuthState, getState, ( ), ( const, override ) );
   MOCK_METHOD( void, refreshTimer, ( ), ( override ) );
   MOCK_METHOD( void, assignDynamicAccessList, ( std::vector<dia::vrteplugin::rbdiag::udsservices::authentication::DynamicAccessListType> && f_dynamicAccessList ), ( override ) );
};

#endif // TESTS_VRTE_UT_AUTHENTICATIONMANAGER_UT_CLIENTAUTHENTICATIONSTATEMOCK_H_INCLUDED
