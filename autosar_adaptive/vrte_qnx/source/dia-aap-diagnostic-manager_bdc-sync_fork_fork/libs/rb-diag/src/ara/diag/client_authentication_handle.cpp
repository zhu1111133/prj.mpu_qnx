//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include <ara/core/abort.h>
#include <ara/diag/client_authentication_handle.h>
#include <ara/diag/diag_error_domain.h>
#include <ara/diag/internal/ClientAuthenticationHandleImpl.h>
#include <bosch/vrte/dia/code_annotation.h>
namespace ara {

namespace diag {

ClientAuthenticationHandle::ClientAuthenticationHandle( std::shared_ptr<Impl> f_impl )
   : m_impl{ f_impl }
{
}

ara::core::Result<void> ClientAuthenticationHandle::Refresh() noexcept
{
   if( nullptr == m_impl )
   {
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "ClientAuthenticationHandle object not initialized" );
   }

   return m_impl->Refresh();
}

ara::core::Result<void> ClientAuthenticationHandle::Revoke() noexcept
{
   if( nullptr == m_impl )
   {
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "ClientAuthenticationHandle object not initialized" );
   }

   return m_impl->Revoke();
}

ara::core::Result<void> ClientAuthenticationHandle::Set( DiagnosticServiceDynamicAccessList list ) noexcept
{
   if( nullptr == m_impl )
   {
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "ClientAuthenticationHandle object not initialized" );
   }

   return m_impl->Set( std::move( list ) );
}

} // namespace diag

} // namespace ara
