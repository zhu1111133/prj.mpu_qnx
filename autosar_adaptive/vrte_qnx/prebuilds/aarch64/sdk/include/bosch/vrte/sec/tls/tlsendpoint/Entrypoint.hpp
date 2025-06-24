/// @copyright (c) 2024 ETAS GmbH . All rights reserved.
/// @file
/// @brief VRTE TLS Library. Entry point to the TLS library

#ifndef TLS_INC_PUBLIC_ENTRYPOINT_HPP
#define TLS_INC_PUBLIC_ENTRYPOINT_HPP

#include "TlsContext.hpp"
#include "ara/core/optional.h"
#include "ara/core/result.h"

/// Bosch Namespace
namespace bosch
{
/// VRTE Namespace
namespace vrte
{
/// Security Namespace
namespace sec
{
/// TLS Namespace. Contains all interfaces related to TLS Secure communication
namespace tls
{

namespace tlsendpoint
{

/// @brief Entrypoint for the intialization of a TLS Context based on a TLS library
/// @return A unique pointer to the created context.
TlsContext::Uptr CreateTlsContext();

} // namespace tlsendpoint
} // namespace tls
} // namespace sec
} // namespace vrte
} // namespace bosch

#endif
