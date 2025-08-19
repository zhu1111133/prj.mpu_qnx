//! @copyright 2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONIMPL_H_INCLUDED
#define LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONIMPL_H_INCLUDED


#include <ara/diag/client_authentication.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/authentication_proxy.h>
#include <ara/core/instance_specifier.h>

namespace ara {

namespace diag {

class ClientAuthentication::Impl final
{
public:
   Impl( uint16_t f_clientSourceAddress, const ara::core::InstanceSpecifier& f_instanceSpecifier );

   ara::core::Result<ClientAuthenticationHandle> Authenticate( ara::core::Vector<DiagnosticAuthRole>&& f_roles );
   ara::core::Result<DiagnosticAuthState> GetState();
   ara::core::Result<void> SetNotifier( std::function<void (DiagnosticAuthState)> f_notifier );
   ara::core::Result<ClientAuthenticationHandle> OverrideDefaultRoles( ara::core::Vector<DiagnosticAuthRole>&& f_defaultRoles,
                                                                       std::chrono::milliseconds               f_timeout );

private:
   void authenticationStateCallbackHandler();

   std::function<void ( DiagnosticAuthState )>                                                m_authStateNotifier;
   std::uint16_t                                                                              m_clientSourceAddress;
   ara::core::InstanceSpecifier                                                               m_instanceSpecifier;
   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::proxy::AuthenticationProxy m_authenticationProxy;
};

} // namespace diag

} // namespace ara

#endif // LIBS_RB_DIAG_SRC_ARA_DIAG_INTERNAL_CLIENTAUTHENTICATIONIMPL_H_INCLUDED
