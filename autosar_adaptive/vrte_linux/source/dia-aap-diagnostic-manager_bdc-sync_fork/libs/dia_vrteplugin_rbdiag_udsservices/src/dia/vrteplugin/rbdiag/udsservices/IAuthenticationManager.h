//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_IAUTHENTICATIONMANAGER
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_IAUTHENTICATIONMANAGER

#include <dia/vrteplugin/rbdiag/udsservices/DiagnosticAuthState.h>
#include <dia/vrteplugin/rbdiag/udsservices/IAuthenticationStateListener.h>

#include <dia_types.h>

#include <cstdint>
#include <string>
#include <vector>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

/// @brief Interface for the authentication manager.
///        This interface is used to communicate with the concrete AuthenticationManager registered with InterfaceManager.
class IAuthenticationManager
{
public:

   virtual ~IAuthenticationManager() = default;

   //! \brief Assign roles to a tester
   //!
   //! \param[in] f_testerAddr - Source Address of the tester
   //! \param[in] f_roles - Role(s) to be assigned to the tester
   //!
   //! \details This method assigns the passed roles to the tester.
   //! \return  DIA_FAILED if the role cannot be assigned to the tester.
   virtual tDiaResult assignRolesToTester( uint16_t f_testerAddr, std::vector<std::string> f_roles ) = 0;

   //! \brief De-authenticate a tester
   //!
   //! \param[in] f_testerAddr - Source Address of the tester
   //!
   //! \details This method de-authenticates a tester and stops all the timers.
   virtual void deauthenticateTester( uint16_t f_testerAddr ) = 0;

   //! \brief Validate a Diagnostic Request
   //!
   //! \param[in] f_testerAddr - Source Address of the tester
   //! \param[in] f_request - UDS Request
   //!
   //! \details This method validates if the tester has required roles to process a request.
   //! \return  DIA_FAILED if the tester does not have the required roles to process the request.
   virtual tDiaResult validateRequest( uint16_t f_testerAddr, uint64_t f_request ) = 0;

   //! \brief Refresh authentication timers of a tester
   //!
   //! \param[in] f_testerAddr - Source Address of the tester
   //!
   //! \details This method refreshes the running authentication timers of the tester
   virtual void refreshTimeout( uint16_t f_testerAddr ) = 0;

   //! \brief Get current authentication state of the tester
   //!
   //! \param[in] f_testerAddr - Source Address of the tester
   //! \param[out] f_authState - Authentication state of the tester
   //!
   //! \details This method returns the current authenticated state of the tester.
   virtual void getState( uint16_t f_testerAddr, DiagnosticAuthState& f_authState ) = 0;

   //! \brief Register a listener for changes in authentication state
   //!
   //! \param[in] f_listener - Listener to be registered
   //!
   //! \details This method registers a listener for the changes in authentication state.
   //!          The listener is notified on authenticated state change of a tester.
   virtual void registerAuthenticationStateListener( IAuthenticationStateListener* f_listener ) = 0;

   //! \brief De-register listener for changes in authentication state
   //!
   //! \details This method de-registers the listener.
   virtual void unregisterAuthenticationStateListener() = 0;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
