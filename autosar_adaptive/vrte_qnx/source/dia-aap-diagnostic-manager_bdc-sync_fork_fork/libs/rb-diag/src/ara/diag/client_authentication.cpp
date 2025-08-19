//! @copyright 2023 ETAS GmbH. All rights reserved.

#include <ara/core/abort.h>
#include <ara/diag/client_authentication.h>
#include <ara/diag/diag_error_domain.h>
#include <ara/diag/internal/ClientAuthenticationImpl.h>
#include <bosch/vrte/dia/code_annotation.h>

namespace ara {

namespace diag {

// default definition for destructor
ClientAuthentication::~ClientAuthentication() = default;

ClientAuthentication::ClientAuthentication( std::shared_ptr<Impl> f_impl )
   : m_impl( f_impl )
{
}

ara::core::Result<ClientAuthenticationHandle> ClientAuthentication::Authenticate( ara::core::Vector<DiagnosticAuthRole> userRoles )
{
   if( nullptr == m_impl )
   {
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "ClientAuthentication object not initialized" );
   }

   return m_impl->Authenticate( std::move( userRoles ) );
}

ara::core::Result<void> ClientAuthentication::SetNotifier( std::function<void (DiagnosticAuthState)> notifier ) noexcept
{
   if( nullptr == m_impl )
   {
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "ClientAuthentication object not initialized" );
   }

   return m_impl->SetNotifier( notifier );
}

ara::core::Result<ara::diag::ClientAuthentication::DiagnosticAuthState> ClientAuthentication::GetState() const noexcept
{
   if( nullptr == m_impl )
   {
      WRITE_COVERAGE_DATA()
      ara::core::Abort( "ClientAuthentication object not initialized" );
   }

   return m_impl->GetState();
}

ara::core::Result<ClientAuthenticationHandle> ClientAuthentication::OverrideDefaultRoles( ara::core::Vector<DiagnosticAuthRole> defaultRoles,
                                                                                          std::chrono::milliseconds             timeout )
{
   return m_impl->OverrideDefaultRoles( std::move( defaultRoles ), timeout );
}

} // namespace diag

} // namespace ara
