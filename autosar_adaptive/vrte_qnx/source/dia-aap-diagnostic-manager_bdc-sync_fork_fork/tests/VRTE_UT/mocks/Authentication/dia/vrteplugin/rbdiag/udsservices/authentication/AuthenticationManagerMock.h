//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_MOCKS_AUTHENTICATION_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONMANAGERMOCK_H_INCLUDED
#define TESTS_VRTE_UT_MOCKS_AUTHENTICATION_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONMANAGERMOCK_H_INCLUDED

#include "mock_delegatee.h"
#include <dia/vrteplugin/rbdiag/udsservices/authentication/IAuthenticationManager.h>


namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

namespace authentication {

class AuthenticationManagerMock
   : public MockDelegatee<AuthenticationManagerMock>,
     public IAuthenticationManager
{
public:
   static inline const char* GetMockName()
   {
      return "AuthenticationManagerMock";
   }

   static AuthenticationManagerMock& GetDelegatee()
   {
      return MockDelegatee<AuthenticationManagerMock>::GetDelegatee();
   }

   MOCK_METHOD( tDiaResult, assignRolesToClient, ( uint16_t, ara::core::Vector<ara::core::String> ), ( override ) );
   MOCK_METHOD( void, deauthenticate, ( uint16_t ), ( override ) );
   MOCK_METHOD( tDiaResult, validateRequest, ( uint16_t, uint32_t, AuthenticationLevel ), ( override, const ) );
   MOCK_METHOD( void, getState, ( uint16_t, DiagnosticAuthState & ), ( override, const ) );
   MOCK_METHOD( void, notifyState, ( uint16_t, const DiagnosticAuthState& ), ( override, const ) );
   MOCK_METHOD( void, registerAuthenticationStateListener, ( IAuthenticationStateListener* ), ( override ) );
   MOCK_METHOD( void, unregisterAuthenticationStateListener, ( ), ( override ) );
   MOCK_METHOD( void, refresh, ( const uint16_t ), ( override ) );
   MOCK_METHOD( void, revoke, ( const uint16_t ), ( override ) );
   MOCK_METHOD( tDiaResult, assignOverrideDefaultRolesToClient, ( uint16_t, ara::core::Vector<ara::core::String>, const int64_t ), ( override ) );
   MOCK_METHOD( tDiaResult, assignDynamicAccessListToClient, ( uint16_t, ara::core::Vector<DynamicAccessListType> && ), ( override ) );
};

} // namespace authentication

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // TESTS_VRTE_UT_MOCKS_AUTHENTICATION_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONMANAGERMOCK_H_INCLUDED
