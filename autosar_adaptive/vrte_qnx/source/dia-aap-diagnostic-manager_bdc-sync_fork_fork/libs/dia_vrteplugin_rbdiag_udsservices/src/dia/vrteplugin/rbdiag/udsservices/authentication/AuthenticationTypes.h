//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#ifndef LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONTYPES
#define LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONTYPES

#include <cstdint>
#include <ara/core/array.h>
#include <ara/core/vector.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

namespace authentication {

/// @brief : Authentication states of client.
enum class DiagnosticAuthState : std::uint8_t
{
   kDeAuthenticated = 0x00, /// No Diagnostic Clients are currently authenticated
   kAuthenticated   = 0x01  /// A Diagnostic Client is currently authenticated
};

/// @brief : Typedef for diagnostic authentication roles.
using DiagnosticAuthRoleType = uint64_t;

/// @brief : Type to store status of individual Byte match pattern.
using ByteMatchOperationType = enum class ByteMatchOperationType:uint8_t
{
   enMatch   = 0x00U, /// Match received service request byte against the dynamic access list.
   enIgnore  = 0x01U, /// Ignore received service request byte.
   enInvalid = 0x02U  /// Invalid.
};

/// @brief : Structure of the Dynamic Access List.
struct DynamicAccessListType
{
   ara::core::Array<uint8_t, 4>                bytePattern;               /// Variable to store the access list pattern.
   ara::core::Array<ByteMatchOperationType, 4> byteMatchOperationPattern; /// Variable to store the aceess list matching pattern.
};

/// @brief : Typedef for Dynamic Access List.
using DynamicAccessList = ara::core::Vector<DynamicAccessListType>;

} // namespace authentication

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia

#endif // LIBS_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_SRC_DIA_VRTEPLUGIN_RBDIAG_UDSSERVICES_AUTHENTICATION_AUTHENTICATIONTYPES
