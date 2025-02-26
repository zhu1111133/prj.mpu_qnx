//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_CLIENTAUTHENTICATION_UT_AUTHENTICATIONNOTIFIERMOCK_H_INCLUDED
#define TESTS_VRTE_UT_CLIENTAUTHENTICATION_UT_AUTHENTICATIONNOTIFIERMOCK_H_INCLUDED

#include <ara/diag/client_authentication.h>
#include <gmock/gmock.h>

class AuthenticationNotifier
{
public:
   MOCK_METHOD( void, onAuthStateChanged, ( ara::diag::ClientAuthentication::DiagnosticAuthState ) );
};

#endif // TESTS_VRTE_UT_CLIENTAUTHENTICATION_UT_AUTHENTICATIONNOTIFIERMOCK_H_INCLUDED
