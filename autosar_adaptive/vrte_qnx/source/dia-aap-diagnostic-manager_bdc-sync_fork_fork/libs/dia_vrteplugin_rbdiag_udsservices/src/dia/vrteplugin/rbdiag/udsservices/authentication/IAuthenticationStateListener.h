//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATION_IAUTHENTICATIONSTATELISTENER
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATION_IAUTHENTICATIONSTATELISTENER

#include <dia/vrteplugin/rbdiag/udsservices/authentication/AuthenticationTypes.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

namespace authentication {

/// @brief Interface for listening the authentication state changes
class IAuthenticationStateListener
{
public:
   virtual ~IAuthenticationStateListener() = default;

   IAuthenticationStateListener() = default;                                                // default constructor

   IAuthenticationStateListener( const IAuthenticationStateListener& ) = delete;            // delete copy constructor

   IAuthenticationStateListener( IAuthenticationStateListener&& ) = delete;                 // delete move constructor

   IAuthenticationStateListener& operator=( const IAuthenticationStateListener& ) = delete; // delete copy-assignment operator
   IAuthenticationStateListener& operator=( IAuthenticationStateListener&& )      = delete; // delete move-assignment operator

   /// @brief This method is called when there is a change in the authentication state
   /// @param f_clientAddress Address of the tester whose authentication state has changed
   /// @param f_authState New authentication state
   virtual void onAuthenticationStateChange( uint16_t f_clientAddress, DiagnosticAuthState f_authState ) = 0;
};

} // namespace authentication

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
