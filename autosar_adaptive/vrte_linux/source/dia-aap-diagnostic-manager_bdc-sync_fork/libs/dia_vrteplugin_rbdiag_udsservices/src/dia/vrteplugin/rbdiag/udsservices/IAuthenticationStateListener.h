//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_IAUTHENTICATIONSTATELISTENER
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_IAUTHENTICATIONSTATELISTENER

#include <dia/vrteplugin/rbdiag/udsservices/DiagnosticAuthState.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

/// @brief Interface for listening the authentication state changes
class IAuthenticationStateListener
{
public:
   virtual ~IAuthenticationStateListener() = default;

   /// @brief This method is called when there is a change in the authentication state
   /// @param f_sourceAddress Address of the tester whose authentication state has changed
   /// @param f_state New authentication state
   virtual void onAuthenticationStateChange( uint16_t f_sourceAddress, DiagnosticAuthState f_state ) = 0;
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
