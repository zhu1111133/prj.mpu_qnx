//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATION_IAUTHENTICATIONMANAGER
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATION_IAUTHENTICATIONMANAGER

#include <ara/core/string.h>
#include <ara/core/vector.h>

#include <dia/vrteplugin/rbdiag/udsservices/authentication/AuthenticationTypes.h>
#include <dia/vrteplugin/rbdiag/udsservices/authentication/IAuthenticationStateListener.h>

#include <dia_core.h>

#include <cstdint>


namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

namespace authentication {

enum class AuthenticationLevel : uint8_t
{
   enServiceId       = 0x00U,
   enServiceInstance = 0x01U
};

// GUID generated with https://www.guidgenerator.com/
// CRC32 Hash calculated with https://www.fileformat.info/tool/hash.htm
constexpr IID IID_AUTHENTICATION_MANAGER = 0xdc70ea4e; // {67930BFB-7B17-4B06-B9D9-C48107646202}

/// @brief Interface for the AuthenticationManager.
///        This interface is used to communicate with the concrete AuthenticationManager registered with InterfaceManager.
class IAuthenticationManager
{
public:

   DIA_DECL_INTERFACE_IID( IID_AUTHENTICATION_MANAGER )

   virtual ~IAuthenticationManager() = default;

   IAuthenticationManager() = default;

   IAuthenticationManager( const IAuthenticationManager& ) = delete;            // delete copy constructor

   IAuthenticationManager( IAuthenticationManager&& ) = delete;                 // delete move constructor

   IAuthenticationManager& operator=( const IAuthenticationManager& ) = delete; // delete copy assignment operator
   IAuthenticationManager& operator=( IAuthenticationManager&& )      = delete; // delete move assignment operator


   //! \brief Assign roles to a diagnostic client
   //!
   //! \param[in] f_clientAddress - Source Address of diagnostic client.
   //! \param[in] f_roles - Role(s) to be assigned to the client
   //!
   //! \details This method assigns the passed roles to the client.
   //! \return  DIA_FAILED if the role cannot be assigned to the client.
   virtual tDiaResult assignRolesToClient( uint16_t f_clientAddress, ara::core::Vector<ara::core::String> f_roles ) = 0;

   //! \brief Assign dynamic access to a diagnostic client
   //!
   //! \param[in] f_clientAddress - Source Address of diagnostic client
   //! \param[in] f_dynamicAccessList - Access list to be assigned to the client
   //!
   //! \details This method assigns the passed dynamic access list to the client.
   //! \return  DIA_FAILED if the role cannot be assigned to the client.
   virtual tDiaResult assignDynamicAccessListToClient( uint16_t f_clientAddress, ara::core::Vector<DynamicAccessListType>&& f_dynamicAccessList ) = 0;

   //! \brief De-authenticate a client.
   //!
   //! \param[in] f_clientAddress - Source Address of diagnostic client
   //!
   //! \details This method de-authenticates a client and stops all the timers.
   virtual void deauthenticate( uint16_t f_clientAddress ) = 0;

   //! \brief Validate a Diagnostic Request.
   //!
   //! \param[in] f_clientAddress - Source Address of diagnostic client
   //! \param[in] f_request - UDS Request
   //! \param[in] f_level - Authentication level: Either at service id level or at service with subfunction (service instance).
   //! \details This method validates, if the client has the required role to process a request.
   //! \return  DIA_FAILED if the client does not have the required roles to process the request.
   virtual tDiaResult validateRequest( uint16_t f_clientAddress, uint32_t f_request, AuthenticationLevel f_level ) const = 0;

   //! \brief Get current authentication state of a diagnostic client.
   //!
   //! \param[in] f_clientAddress - Source Address of the diagnostic client.
   //! \param[out] f_authState - Authentication state of the diagnostic client.
   //!
   //! \details This method returns the current authenticated state of a diagnostic client.
   virtual void getState( uint16_t f_clientAddress, DiagnosticAuthState& f_authState ) const = 0;

   //! \brief Notify current authentication state of the client
   //!
   //! \param[in] f_clientAddress - Source Address of diagnostic client
   //! \param[out] f_authState - Authentication state of the tester
   //!
   //! \details This method notifies the current authentication state to the application.
   virtual void notifyState( uint16_t f_clientAddress, const DiagnosticAuthState& f_authState ) const = 0;

   //! \brief Register a listener for changes in authentication state.
   //!
   //! \param[in] f_listener - Listener to be registered
   //!
   //! \details This method registers a listener for the changes in authentication state.
   //!          The listener is notified on authenticated state change of a diagnostic client.
   virtual void registerAuthenticationStateListener( IAuthenticationStateListener* f_listener ) = 0;

   //! \brief De-register listener for changes in authentication state
   //!
   //! \details This method de-registers the listener.
   virtual void unregisterAuthenticationStateListener() = 0;

   /// @brief This method revokes the authentication roles, clears dynamic list and resets the overridden default roles
   /// @param f_clientAddress Source Address of diagnostic client (Tester)
   virtual void revoke( const uint16_t f_clientAddress ) = 0;

   /// @brief This method restarts the Authentication timer and/or the override default roles timer
   /// @param f_clientAddress Source Address of diagnostic client (Tester)
   virtual void refresh( const uint16_t f_clientAddress ) = 0;

   //! \brief Assign overriden roles to a diagnostic client
   //!
   //! \param[in] f_clientAddress - Source Address of diagnostic client.
   //! \param[in] f_roles - Role(s) to be assigned to the client.
   //! \param[in] f_timeout - The timeout until which the override request is active.
   //!
   //! \details This method overrides the default role with passed roles to the client.
   //! \return  DIA_FAILED if the overriden role cannot be assigned to the client.
   virtual tDiaResult assignOverrideDefaultRolesToClient( uint16_t f_clientAddress, ara::core::Vector<ara::core::String> f_roles, const int64_t f_timeout ) = 0;
};

} // namespace authentication

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
