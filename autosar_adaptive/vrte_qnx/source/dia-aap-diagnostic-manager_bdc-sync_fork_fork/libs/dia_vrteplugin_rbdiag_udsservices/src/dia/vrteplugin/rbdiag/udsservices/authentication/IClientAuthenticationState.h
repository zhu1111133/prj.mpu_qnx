//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATION_ICLIENTAUTHENTICATIONSTATE_H_INCLUDED
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATION_ICLIENTAUTHENTICATIONSTATE_H_INCLUDED

#include <dia/vrteplugin/rbdiag/udsservices/authentication/AuthenticationTypes.h>
#include <dia_IConversationListener.h>
#include <dia_types.h>

#include <cstdint>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

namespace authentication {

/// @brief This class maintains the authentication state of a tester as well as its assigned roles and timers.
class IClientAuthenticationState
{
public:
   virtual ~IClientAuthenticationState() = default;

   IClientAuthenticationState() = default;                                              // default constructor

   IClientAuthenticationState( const IClientAuthenticationState& ) = delete;            // delete copy constructor

   IClientAuthenticationState( IClientAuthenticationState&& ) = delete;                 // delete move constructor

   IClientAuthenticationState& operator=( const IClientAuthenticationState& ) = delete; // delete copy-assignment operator
   IClientAuthenticationState& operator=( IClientAuthenticationState&& )      = delete; // delete move-assignment operator

   /// @brief This function checks if the role passed as the argument is assigned to the client.
   /// @param f_role Requested role
   /// @return DIA_SUCCESS if the role is assigned, DIA_FAILED otherwise.
   virtual tDiaResult hasRole( DiagnosticAuthRoleType f_role ) const = 0;

   /// @brief This function assigns a dynamic access list to the client.
   /// @param f_dynamicAccessList Dynamic access list to be assigned
   virtual void assignDynamicAccessList( std::vector<DynamicAccessListType>&& f_dynamicAccessList ) = 0;

   /// @brief This function checks if the request is supported through dynamic access list.
   /// @param f_request UDS request
   /// @return DIA_SUCCESS if the request is supported, DIA_FAILED otherwise.
   virtual tDiaResult isRequestSupportedInDynamicList( uint32_t f_request ) const = 0;

   /// @brief This function sets the role on the client and sets the authentication state to "kAuthenticated".
   /// @param f_roles Roles to be set on client
   virtual void setRolesAndAuthenticate( DiagnosticAuthRoleType f_roles ) = 0;

   /// @brief This function deauthenticates the client. Roles are removed and the dynamic access list is cleared.
   virtual void executeDeauthentication() = 0;

   /// @brief This function overrides the role of client (supported in deauthenticated state).
   /// @param f_roles Roles to be set
   /// @param f_timeout The timeout until which the override request is active.
   virtual void overrideDefaultRoles( DiagnosticAuthRoleType f_roles, std::uint32_t f_timeout ) = 0;

   /// @brief This function revokes the previously overridden default roles.
   virtual void revokeOverriddenDefaultRoles() = 0;

   /// @brief This function gets the current authentication state of the client.
   /// @return Current authentication state of the client.
   virtual DiagnosticAuthState getState() const = 0;

   /// @brief This function creates a instance of class which implemented the IClientAuthenticationState interface.
   /// @param f_clientAddress: Source address of the client
   /// @param f_authenticationTimeoutInMs: Authentication timeout
   /// @return Instance of class which implemented the IClientAuthenticationState interface.
   static std::unique_ptr<IClientAuthenticationState> create( uint16_t f_clientAddress, uint32_t f_authenticationTimeoutInMs );

   /// @brief This function restarts the active timers (i.e. client inactivity timer and override default roles timer).
   virtual void refreshTimer() = 0;
};

} // namespace authentication

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATION_ICLIENTAUTHENTICATIONSTATE_H_INCLUDED
