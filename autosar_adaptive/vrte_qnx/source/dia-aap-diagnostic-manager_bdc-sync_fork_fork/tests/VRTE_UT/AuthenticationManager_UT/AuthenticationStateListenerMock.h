//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_AUTHENTICATIONMANAGER_UT_AUTHENTICATIONSTATELISTENERMOCK
#define TESTS_VRTE_UT_AUTHENTICATIONMANAGER_UT_AUTHENTICATIONSTATELISTENERMOCK

#include <dia/vrteplugin/rbdiag/udsservices/authentication/IAuthenticationStateListener.h>

#include <gmock/gmock.h>

class AuthenticationStateListenerMock
   : public dia::vrteplugin::rbdiag::udsservices::authentication::IAuthenticationStateListener
{
public:

   MOCK_METHOD( void, onAuthenticationStateChange, ( uint16_t, dia::vrteplugin::rbdiag::udsservices::authentication::DiagnosticAuthState ), ( override ) );
};

#endif // include protection
