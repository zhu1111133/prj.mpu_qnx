//! @copyright 2024 ETAS GmbH. All rights reserved.

#include <ara/diag/internal/ClientAuthenticationHandleImplOverrideDefaultRoles.h>

namespace ara {

namespace diag {

ClientAuthenticationHandleImplOverrideDefaultRoles::ClientAuthenticationHandleImplOverrideDefaultRoles( uint16_t f_clientSourceAddress, const ara::core::InstanceSpecifier& f_instanceSpecifier )
   : ClientAuthenticationHandle::Impl( f_clientSourceAddress, f_instanceSpecifier )
{
}

ClientAuthenticationHandleImplOverrideDefaultRoles::~ClientAuthenticationHandleImplOverrideDefaultRoles() = default;

} // namespace diag

} // namespace ara
