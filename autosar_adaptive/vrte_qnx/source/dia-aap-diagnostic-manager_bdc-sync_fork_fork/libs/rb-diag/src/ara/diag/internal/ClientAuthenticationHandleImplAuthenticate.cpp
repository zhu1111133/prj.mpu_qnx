//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include "ClientAuthenticationHandleImplAuthenticate.h"

#include <ara/diag/diag_error_domain.h>
#include <ara/diag/internal/DiagnosticServiceDynamicAccessListImpl.h>
#include <ara/diag/internal/PrivateApi.h>
#include <bosch/vrte/dia/code_annotation.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>

namespace ara {

namespace diag {

ClientAuthenticationHandleImplAuthenticate::ClientAuthenticationHandleImplAuthenticate( uint16_t f_clientSourceAddress, const ara::core::InstanceSpecifier& f_instanceSpecifier )
   : ClientAuthenticationHandle::Impl( f_clientSourceAddress, f_instanceSpecifier )
{
}

ara::core::Result<void> ClientAuthenticationHandleImplAuthenticate::Set( DiagnosticServiceDynamicAccessList DynamicAccessList )
{
   auto impl { DynamicAccessList.getImpl( ara::diag::internal::s_privateApi ) };

   if( !impl )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": dynamic access list has no implementation";

      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );
   }

   bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::DynamicAccessList dynamicList { impl->getDynamicAccessList() };

   auto future { m_authenticationProxy.setDynamicAccessList( m_clientSourceAddress, std::move( dynamicList ) ) };

   constexpr std::chrono::milliseconds AUTHENTICATION_FUTURE_TIMEOUT { 500 };

   auto status { future.wait_for( AUTHENTICATION_FUTURE_TIMEOUT ) };

   if( status != ara::core::future_status::kReady )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": future.wait_for " << AUTHENTICATION_FUTURE_TIMEOUT.count() << " ms timeout";

      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kBusy );
   }

   auto result { future.GetResult() };

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": result error";

      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );
   }

   return ara::core::Result<void> {};
}

ClientAuthenticationHandleImplAuthenticate::~ClientAuthenticationHandleImplAuthenticate() = default;

} // namespace diag

} // namespace ara
