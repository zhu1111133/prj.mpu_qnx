//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef TESTS_VRTE_UT_CLIENTAUTHENTICATION_UT_MOCKS_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONHANDLEIMPLOVERRIDEDEFAULTROLES_H_INCLUDED
#define TESTS_VRTE_UT_CLIENTAUTHENTICATION_UT_MOCKS_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONHANDLEIMPLOVERRIDEDEFAULTROLES_H_INCLUDED

#include "ClientAuthenticationHandleImpl.h"

namespace ara {

namespace diag {

/// @brief: Instance of this class is returned by ara::diag::ClientAuthentication::OverrideDefaultRoles API.
class ClientAuthenticationHandleImplOverrideDefaultRoles
   : public ClientAuthenticationHandle::Impl
{
public:
   /// @brief Constructor
   /// @param f_clientSourceAddress: Source Address of client
   /// @param f_instanceSpecifier: Instance Specifier of ara::core interface.
   ClientAuthenticationHandleImplOverrideDefaultRoles( uint16_t f_clientSourceAddress, const ara::core::InstanceSpecifier& f_instanceSpecifier )
      : Impl( f_clientSourceAddress, f_instanceSpecifier )
   {
   };

   /// @brief Destructor
   ~ClientAuthenticationHandleImplOverrideDefaultRoles() override = default;
};

} // namespace diag

} // namespace ara

#endif // TESTS_VRTE_UT_CLIENTAUTHENTICATION_UT_MOCKS_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONHANDLEIMPLOVERRIDEDEFAULTROLES_H_INCLUDED
