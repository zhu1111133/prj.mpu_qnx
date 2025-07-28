//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#ifndef RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONSTATEHANDLER_H_INCLUDED
#define RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONSTATEHANDLER_H_INCLUDED

#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/authentication_skeleton.h>

#include <ara/core/future.h>
#include <ara/core/string.h>
#include <aradiagd_flatcfg_generated.h>

#include <dia/vrteplugin/rbdiag/udsservices/authentication/IAuthenticationManager.h>
#include <dia/vrteplugin/rbdiag/udsservices/authentication/IAuthenticationStateListener.h>

#include <ara/com/types.h>
#include <ara/core/instance_specifier.h>


namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

namespace authentication {

class AuthenticationStateHandler
   : private bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::skeleton::AuthenticationSkeleton,
     public IAuthenticationStateListener
{
public:

   /// @brief
   AuthenticationStateHandler( const ara::core::String f_mappingShortName );

   /// @brief Default destructor
   ~AuthenticationStateHandler() override;

   AuthenticationStateHandler( const AuthenticationStateHandler& ) = delete;            // delete copy constructor

   AuthenticationStateHandler( AuthenticationStateHandler&& ) = delete;                 // delete move constructor

   AuthenticationStateHandler& operator=( const AuthenticationStateHandler& ) = delete; // delete copy-assignment operator
   AuthenticationStateHandler& operator=( AuthenticationStateHandler&& )      = delete; // delete move-assignment operator

   /// @brief This method receives the roles to be assigned to the client.
   /// @param f_clientAddress Source Address of diagnostic client (Tester)
   /// @param f_roles Role(s) to be assigned to the client
   /// @return returns the authentication result (Success or Failure)
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::Outputauthenticate> authenticate( const uint16_t f_clientAddress, const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DiagnosticAuthRoleType f_roles ) override;

   /// @brief This method fetches the current authentication state of the client.
   /// @param f_clientAddress Source Address of diagnostic client (Tester)
   /// @return returns the current authentication state of the client.
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::OutputgetState> getState( const uint16_t f_clientAddress )  override;


   /// @brief This method is called when there is a change in the authentication state.
   /// @param f_clientAddress Address of the tester whose authentication state has changed
   /// @param f_authState New authentication state
   void onAuthenticationStateChange( uint16_t f_clientAddress, DiagnosticAuthState f_authState ) override;

   /// @brief This method receives the default roles to be overridden for the client
   /// @param f_clientAddress Source Address of diagnostic client (Tester)
   /// @param f_timeout The timeout until which the override request is active
   /// @return returns the result (Success or Failure)
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::OutputoverrideDefaultRoles> overrideDefaultRoles( const uint16_t f_clientAddress, const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DiagnosticAuthRoleType f_roles, const int64_t f_timeout ) override;

   /// @brief This method revokes the authentication roles, clears dynamic list and resets the overridden default roles
   /// @param f_clientAddress Source Address of diagnostic client (Tester)
   void revoke( const uint16_t f_clientAddress ) override;

   /// @brief This method restarts the Authentication timer and/or the override default roles timer
   /// @param f_clientAddress Source Address of diagnostic client (Tester)
   void refresh( const uint16_t f_clientAddress ) override;

   /// @brief This method sets the requested pattern to the DynamicAccessList of the client
   /// @param f_clientAddress Source Address of diagnostic client (Tester)
   /// @param f_accessList Request Patterns
   /// @return returns the result (Success or Failure)
   ara::core::Future<bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::OutputsetDynamicAccessList> setDynamicAccessList( const uint16_t f_clientAddress, const bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessList f_accessList ) override;

private:

   /// @brief This stores the manager object for IAuthenticationStateListener.
   IAuthenticationManager* m_authenticationManager_p { nullptr };
};

} // namespace authentication

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONSTATEHANDLER_H_INCLUDED
