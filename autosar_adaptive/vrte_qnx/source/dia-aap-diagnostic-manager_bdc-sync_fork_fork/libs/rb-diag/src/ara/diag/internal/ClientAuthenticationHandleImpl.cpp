//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include <ara/diag/diag_error_domain.h>
#include <ara/diag/internal/ClientAuthenticationHandleImpl.h>
#include <bosch/vrte/dia/rb_diag_common/ara_com/CAraComProxyFactory.h>

namespace ara {

namespace diag {

ClientAuthenticationHandle::Impl::Impl( uint16_t f_clientSourceAddress, const ara::core::InstanceSpecifier& f_instanceSpecifier )
   : m_clientSourceAddress( f_clientSourceAddress ),
     m_authenticationProxy( bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactory::getSingleProxyHandle( f_instanceSpecifier ) )
{
}

ClientAuthenticationHandle::Impl::~Impl() = default;

ara::core::Result<void> ClientAuthenticationHandle::Impl::Refresh()
{
   m_authenticationProxy.refresh( m_clientSourceAddress );

   return ara::core::Result<void> {};
}

ara::core::Result<void> ClientAuthenticationHandle::Impl::Revoke()
{
   m_authenticationProxy.revoke( m_clientSourceAddress );

   return ara::core::Result<void> {};
}

ara::core::Result<void> ClientAuthenticationHandle::Impl::Set( DiagnosticServiceDynamicAccessList )
{
   return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );
}

} // namespace diag

} // namespace ara
