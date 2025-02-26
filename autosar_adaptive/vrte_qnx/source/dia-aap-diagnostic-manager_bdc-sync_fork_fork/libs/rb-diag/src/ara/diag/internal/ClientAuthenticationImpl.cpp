//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include "ClientAuthenticationImpl.h"
#include <ara/diag/diag_error_domain.h>
#include <ara/diag/internal/ClientAuthenticationHandleImplAuthenticate.h>
#include <ara/diag/internal/ClientAuthenticationHandleImplOverrideDefaultRoles.h>
#include <bosch/vrte/dia/code_annotation.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <bosch/vrte/dia/rb_diag_common/ara_com/CAraComProxyFactory.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/authentication/authentication_proxy.h>
#include <ara/core/instance_specifier.h>

#include <memory>

namespace ara {

namespace diag {

namespace {

constexpr std::chrono::milliseconds AUTHENTICATION_FUTURE_TIMEOUT { 500 };

}

ClientAuthentication::Impl::Impl( uint16_t f_clientSourceAddress, const ara::core::InstanceSpecifier& f_instanceSpecifier )
   : m_authStateNotifier{},
     m_clientSourceAddress( f_clientSourceAddress ),
     m_instanceSpecifier( f_instanceSpecifier ),
     m_authenticationProxy( bosch::vrte::dia::rb_diag_common::ara_com::CAraComProxyFactory::getSingleProxyHandle( f_instanceSpecifier ) )
{
}

ara::core::Result<ClientAuthenticationHandle> ClientAuthentication::Impl::Authenticate( ara::core::Vector<DiagnosticAuthRole>&& f_roles )
{
   auto future { m_authenticationProxy.authenticate( m_clientSourceAddress, std::move( f_roles ) ) };

   auto status { future.wait_for( AUTHENTICATION_FUTURE_TIMEOUT ) };

   if( status != ara::core::future_status::kReady )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": future.wait_for " << AUTHENTICATION_FUTURE_TIMEOUT.count() << " ms timeout";

      return ara::core::Result<ClientAuthenticationHandle>::FromError( ara::diag::DiagErrc::kBusy );
   }

   auto result { future.GetResult() };

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": result error";

      return ara::core::Result<ClientAuthenticationHandle>::FromError( ara::diag::DiagErrc::kGenericError );
   }

   if( result.Value().result != bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationResult::kSuccess )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": result not kSuccess";

      return ara::core::Result<ClientAuthenticationHandle>::FromError( ara::diag::DiagErrc::kGenericError );
   }

   // @dynmalloc
   ClientAuthenticationHandle clientAuthenticationHandle { std::make_shared<ClientAuthenticationHandleImplAuthenticate>( m_clientSourceAddress, m_instanceSpecifier ) };

   return ara::core::Result<ClientAuthenticationHandle>::FromValue( std::move( clientAuthenticationHandle ) );
}

ara::core::Result<ara::diag::ClientAuthentication::DiagnosticAuthState> ClientAuthentication::Impl::GetState()
{
   auto future { m_authenticationProxy.getState( m_clientSourceAddress ) };

   auto status { future.wait_for( AUTHENTICATION_FUTURE_TIMEOUT ) };

   if( status != ara::core::future_status::kReady )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": future.wait_for " << AUTHENTICATION_FUTURE_TIMEOUT.count() << " ms timeout";

      return ara::core::Result<ara::diag::ClientAuthentication::DiagnosticAuthState>::FromError( ara::diag::DiagErrc::kBusy );
   }

   auto result { future.GetResult() };

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": result error";

      return ara::core::Result<ara::diag::ClientAuthentication::DiagnosticAuthState>::FromError( ara::diag::DiagErrc::kGenericError );
   }

   return ara::core::Result<ara::diag::ClientAuthentication::DiagnosticAuthState>::FromValue( static_cast<ara::diag::ClientAuthentication::DiagnosticAuthState>( result.Value().state ) );
}

ara::core::Result<void> ClientAuthentication::Impl::SetNotifier( std::function<void ( DiagnosticAuthState )> f_notifier )
{
   constexpr size_t CLIENT_AUTH_MAX_SAMPLE_COUNT { 3U };

   if( !f_notifier )
   {
      static_cast<void>( m_authenticationProxy.m_authenticationStateNotifier.UnsetReceiveHandler() );

      return ara::core::Result<void>::FromValue();
   }

   m_authStateNotifier = f_notifier;

   auto result { m_authenticationProxy.m_authenticationStateNotifier.SetReceiveHandler( [this]()
            {
               authenticationStateCallbackHandler();
            } ) };

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "ClientAuthentication::Impl::SetNotifier: SetReceiveHandler failed!";

      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );
   }

   result = m_authenticationProxy.m_authenticationStateNotifier.Subscribe( CLIENT_AUTH_MAX_SAMPLE_COUNT );

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "ClientAuthentication::Impl::SetNotifier: Subscribe failed!";

      return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );
   }

   return ara::core::Result<void>::FromValue();
}

ara::core::Result<ClientAuthenticationHandle> ClientAuthentication::Impl::OverrideDefaultRoles( ara::core::Vector<DiagnosticAuthRole>&& f_defaultRoles,
                                                                                                std::chrono::milliseconds               f_timeout )
{
   if( f_defaultRoles.empty() )
   {
      return ara::core::Result<ClientAuthenticationHandle>::FromError( ara::diag::DiagErrc::kInvalidArgument );
   }

   constexpr std::chrono::milliseconds OVERRIDEDEFAULTROLES_FUTURE_TIMEOUT { 500 };

   auto future { m_authenticationProxy.overrideDefaultRoles( m_clientSourceAddress, f_defaultRoles, f_timeout.count() ) };

   auto status { future.wait_for( OVERRIDEDEFAULTROLES_FUTURE_TIMEOUT ) };

   if( status != ara::core::future_status::kReady )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError()
         << __func__ << ": future.wait_for " << OVERRIDEDEFAULTROLES_FUTURE_TIMEOUT.count() << " ms timeout";

      return ara::core::Result<ClientAuthenticationHandle>::FromError( ara::diag::DiagErrc::kBusy );
   }

   auto result { future.GetResult() };

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": result error";

      return ara::core::Result<ClientAuthenticationHandle>::FromError( ara::diag::DiagErrc::kGenericError );
   }

   if( result.Value().result != bosch::vrte::dia::rb_diag_udsservices::ara_com::authentication::AuthenticationResult::kSuccess )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": result not kSuccess";

      return ara::core::Result<ClientAuthenticationHandle>::FromError( ara::diag::DiagErrc::kGenericError );
   }

   ClientAuthenticationHandle clientAuthenticationHandle { std::make_shared<ClientAuthenticationHandleImplOverrideDefaultRoles>( m_clientSourceAddress, m_instanceSpecifier ) };

   return ara::core::Result<ClientAuthenticationHandle>::FromValue( std::move( clientAuthenticationHandle ) );
}

void ClientAuthentication::Impl::authenticationStateCallbackHandler()
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   auto result { m_authenticationProxy.m_authenticationStateNotifier.GetNewSamples( [this]( auto samplePtr )
            {
               if( !samplePtr )
               {
                  bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": invalid SamplePtr";

                  return;
               }

               if( !m_authStateNotifier )
               {
                  bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": invalid notifier";

                  return;
               }

               auto authStateChanged { *samplePtr };

               if( authStateChanged.clientAddress == m_clientSourceAddress )
               {
                  // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "false positive, see PWI #34303", false);
                  m_authStateNotifier( static_cast<ara::diag::ClientAuthentication::DiagnosticAuthState>( authStateChanged.state ) );
               }
            } ) };

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << __func__ << ": GetNewSample fail";
   }
}

} // namespace diag

} // namespace ara
