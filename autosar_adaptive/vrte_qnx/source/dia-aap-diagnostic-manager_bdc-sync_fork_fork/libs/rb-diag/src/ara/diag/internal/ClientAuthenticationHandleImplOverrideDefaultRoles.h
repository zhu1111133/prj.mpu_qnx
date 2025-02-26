//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONHANDLEIMPLOVERRIDEDEFAULTROLES_H_INCLUDED
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONHANDLEIMPLOVERRIDEDEFAULTROLES_H_INCLUDED

#include <ara/diag/internal/ClientAuthenticationHandleImpl.h>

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
   ClientAuthenticationHandleImplOverrideDefaultRoles( uint16_t f_clientSourceAddress, const ara::core::InstanceSpecifier& f_instanceSpecifier );

   /// @brief Destructor
   ~ClientAuthenticationHandleImplOverrideDefaultRoles() override;

   ClientAuthenticationHandleImplOverrideDefaultRoles( const ClientAuthenticationHandleImplOverrideDefaultRoles& ) = delete;

   ClientAuthenticationHandleImplOverrideDefaultRoles( ClientAuthenticationHandle&& ) = delete;

   ClientAuthenticationHandleImplOverrideDefaultRoles operator=( const ClientAuthenticationHandleImplOverrideDefaultRoles& ) = delete;
   ClientAuthenticationHandleImplOverrideDefaultRoles operator=( ClientAuthenticationHandleImplOverrideDefaultRoles&& )      = delete;
};

} // namespace diag

} // namespace ara

#endif // LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONHANDLEIMPLOVERRIDEDEFAULTROLES_H_INCLUDED
