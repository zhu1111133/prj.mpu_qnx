//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONHANDLEIMPLAUTHENTICATE_H_INCLUDED
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONHANDLEIMPLAUTHENTICATE_H_INCLUDED

#include <ara/diag/internal/ClientAuthenticationHandleImpl.h>

namespace ara {

namespace diag {

/// @brief: This class implements the APIs of ClientAuthenticationHandle class relevant for DynamicAccessList (Set and Append).
///         Instance of this class is returned by ara::diag::ClientAuthentication::Authenticate API.
class ClientAuthenticationHandleImplAuthenticate
   : public ClientAuthenticationHandle::Impl
{
public:
   /// @brief Constructor
   /// @param f_clientSourceAddress: Source Address of client
   /// @param f_instanceSpecifier: Instance specifier of ara::core interface.
   ClientAuthenticationHandleImplAuthenticate( uint16_t f_clientSourceAddress, const ara::core::InstanceSpecifier& f_instanceSpecifier );

   /// @brief Destructor
   ~ClientAuthenticationHandleImplAuthenticate() override;

   ClientAuthenticationHandleImplAuthenticate( const ClientAuthenticationHandleImplAuthenticate& ) = delete;

   ClientAuthenticationHandleImplAuthenticate( ClientAuthenticationHandle&& ) = delete;

   ClientAuthenticationHandleImplAuthenticate operator=( const ClientAuthenticationHandleImplAuthenticate& ) = delete;
   ClientAuthenticationHandleImplAuthenticate operator=( ClientAuthenticationHandleImplAuthenticate&& )      = delete;
   ara::core::Result<void> Set( DiagnosticServiceDynamicAccessList DynamicAccessList ) override;
};

} // namespace diag

} // namespace ara


#endif // LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONHANDLEIMPLAUTHENTICATE_H_INCLUDED
