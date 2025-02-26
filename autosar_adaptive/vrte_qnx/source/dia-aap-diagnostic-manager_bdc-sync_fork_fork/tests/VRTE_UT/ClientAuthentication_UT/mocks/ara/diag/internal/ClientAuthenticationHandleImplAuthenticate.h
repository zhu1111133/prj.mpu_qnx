//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_CLIENTAUTHENTICATION_UT_MOCKS_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONHANDLEIMPLAUTHENTICATE_H_INCLUDED
#define TESTS_VRTE_UT_CLIENTAUTHENTICATION_UT_MOCKS_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONHANDLEIMPLAUTHENTICATE_H_INCLUDED

#include "ClientAuthenticationHandleImpl.h"

namespace ara {

namespace diag {

class ClientAuthenticationHandleImplAuthenticate
   : public ClientAuthenticationHandle::Impl
{
public:
   ClientAuthenticationHandleImplAuthenticate( uint16_t f_clientAddress, const ara::core::InstanceSpecifier& f_instanceSpecifier )
      : Impl( f_clientAddress, f_instanceSpecifier )
   {
   }
};

} // namespace diag

} // namespace ara

#endif // TESTS_VRTE_UT_CLIENTAUTHENTICATION_UT_MOCKS_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONHANDLEIMPLAUTHENTICATE_H_INCLUDED
