//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONMANAGER_H_INCLUDED
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONMANAGER_H_INCLUDED

#include "aradiagd_flatcfg_generated.h"
#include <dia/vrteplugin/rbdiag/udsservices/authentication/IAuthenticationManager.h>
#include <dia/vrteplugin/rbdiag/udsservices/authentication/IClientAuthenticationState.h>
#include <dia_ConfigurationManager.h>
#include <dia_error.h>

#include <map>
#include <vector>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

namespace authentication {

/// @brief Attributes of an authentication role
struct AuthenticationRole
{
   uint32_t m_bitPosition { 0U };      /// Bit position of the authentication role
   bool     m_isDefaultRole { false }; /// Flag to determine if the role is default or not
};

class AuthenticationManager
   : public IAuthenticationManager
{
public:

   /// @brief Constructor
   AuthenticationManager( const ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices& f_diaVrtePluginUdsservices );

   /// @brief Default destructor
   ~AuthenticationManager() override;

   AuthenticationManager( const AuthenticationManager& ) = delete;            // delete copy constructor

   AuthenticationManager( AuthenticationManager&& ) = delete;                 // delete move constructor

   AuthenticationManager& operator=( const AuthenticationManager& ) = delete; // delete copy-assignment operator
   AuthenticationManager& operator=( AuthenticationManager&& )      = delete; // delete move-assignment operator


   //! \brief Assign role to a diagnostic client
   //!
   //! \param[in] f_clientAddress - Source Address of diagnostic client
   //! \param[in] f_roles - Role(s) to be assigned to the client
   //!
   //! \details This method assigns the passed roles to the client.
   //! \return  DIA_FAILED if the role cannot be assigned to the client.
   tDiaResult assignRolesToClient( uint16_t f_clientAddress, ara::core::Vector<ara::core::String> f_roles ) override;

   //! \brief Assign dynamic access to a diagnostic client
   //!
   //! \param[in] f_clientAddress - Source Address of diagnostic client
   //! \param[in] f_dynamicAccessList - Access list to be assigned to the client
   //!
   //! \details This method assigns the passed dynamic access list to the client.
   //! \return  DIA_FAILED if the role cannot be assigned to the client.
   tDiaResult assignDynamicAccessListToClient( uint16_t f_clientAddress, ara::core::Vector<DynamicAccessListType>&& f_dynamicAccessList ) override;

   //! \brief De-authenticate a client
   //!
   //! \param[in] f_clientAddress - Source Address of diagnostic client
   //!
   //! \details This method de-authenticates a client and stops all the timers.
   void deauthenticate( uint16_t f_clientAddress ) override;

   //! \brief Validate a Diagnostic Request.
   //!
   //! \param[in] f_clientAddress - Source Address of diagnostic client
   //! \param[in] f_request - UDS Request
   //! \param[in] f_level - Authentication level: Either at service id level or at service with subfunction (service instance).
   //! \details This method validates, if the client has the required role to process a request.
   //! \return  DIA_FAILED if the client does not have the required roles to process the request..
   tDiaResult validateRequest( uint16_t f_clientAddress, uint32_t f_request, AuthenticationLevel f_level ) const override;

   //! \brief Get current authentication state of the client
   //!
   //! \param[in] f_clientAddress - Source Address of diagnostic client
   //! \param[out] f_authState - Authentication state of the tester
   //!
   //! \details This method returns the current authenticated state of the client.
   void getState( uint16_t f_clientAddress, DiagnosticAuthState& f_authState ) const override;

   //! \brief Notify current authentication state of the client
   //!
   //! \param[in] f_clientAddress - Source Address of diagnostic client
   //! \param[in] f_authState - Authentication state of the tester
   //!
   //! \details This method notifies the current authentication state to the application.
   void notifyState( uint16_t f_clientAddress, const DiagnosticAuthState& f_authState ) const override;

   //! \brief Register a listener for changes in authentication state
   //!
   //! \param[in] f_listener - Listener to be registered
   //!
   //! \details This method registers a listener for the changes in authentication state.
   //!          The listener is notified on authenticated state change of a tester.
   void registerAuthenticationStateListener( IAuthenticationStateListener* f_listener ) override;

   //! \brief De-register listener for changes in authentication state
   //!
   //! \details This method de-registers the listener.
   void unregisterAuthenticationStateListener() override;

   /// @brief This method revokes the authentication roles and resets the overridden default roles
   /// @param f_clientAddress Source Address of diagnostic client (Tester)
   void revoke( const uint16_t f_clientAddress ) override;

   /// @brief This method restarts the client inactivity timer and/or the override default roles timer
   /// @param f_clientAddress Source Address of diagnostic client (Tester)
   void refresh( const uint16_t f_clientAddress ) override;

   //! \brief Assign overriden role to a diagnostic client
   //!
   //! \param[in] f_clientAddress - Source Address of diagnostic client
   //! \param[in] f_roles - Role(s) to be assigned to the client.
   //! \param[in] f_timeout - The timeout until which the override request is active.
   //!
   //! \details This method overrides the default role with passed roles to the client.
   //! \return  DIA_FAILED if the overriden role cannot be assigned to the client.
   tDiaResult assignOverrideDefaultRolesToClient( uint16_t f_clientAddress, ara::core::Vector<ara::core::String> f_roles, const int64_t f_timeout ) override;

private:

   /// @brief This function reads the flatbuffer config and creates the maps for validator.
   void parseRolesAndRights( const ARADIAGDFlatBuffer::DiaVrtepluginRbdiagUdsservices& f_diaVrtePluginUdsservices );

   /// @brief This function returns the handle for the passed the client address.
   IClientAuthenticationState& getClientHandle( uint16_t f_clientAddress );

   /// @brief This function converts the list of user roles to its bit representation according to configuration.
   /// @param f_userRoles List of roles to be encoded.
   /// @param f_authRoles Encoded roles.
   /// @return DIA_FAILED if role is not found in configuration, DIA_SUCCESS otherwise.
   tDiaResult createAuthRolesInBitFormat( const ara::core::Vector<ara::core::String>& f_roles, DiagnosticAuthRoleType& f_encodedRoles ) const;

   /// @brief This map contains the roles required for all the service instances.
   std::map<uint32_t, DiagnosticAuthRoleType> m_mapServiceInstanceToRequiredRoles {};

   /// @brief This map contains the roles required at the service id level.
   std::map<uint32_t, DiagnosticAuthRoleType> m_mapServiceIdToRequiredRoles {};

   /// @brief This map contains the configured authentication roles and its attributes.
   std::map<ara::core::String, AuthenticationRole> m_authenticationRoles {};

   /// @brief This variable contains all the default roles.
   DiagnosticAuthRoleType m_defaultRoles {};

   /// @brief This map contains authentication status and roles of all the clients.
   std::map<uint16_t, std::unique_ptr<IClientAuthenticationState>> m_clients {};

   /// @brief This stores the listener object for IAuthenticationStateListener
   IAuthenticationStateListener* m_authenticationStateListener_p { nullptr };

   /// @brief This stores the the time that the authentication state is maintained in default-session if there is no communication from the authenticated client.
   uint32_t m_authenticationTimeout {};
};

} // namespace authentication

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONMANAGER_H_INCLUDED
