//! @copyright 2023 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_DIAGNOSTICAUTHSTATE
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_DIAGNOSTICAUTHSTATE

#include <cstdint>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

/// @brief : Authentication states of tester
enum class DiagnosticAuthState : std::uint8_t
{
   kDeAuthenticated = 0x00, /// No Diagnostic Clients are currently authenticated
   kAuthenticated   = 0x01  /// A Diagnostic Client is currently authenticated
};

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // include protection
