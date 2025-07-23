//! @copyright 2022-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "ConversationImpl.h"
#include <bosch/vrte/dia/code_annotation.h>
#include <bosch/vrte/dia/rb_diag_common/Logger.h>
#include <ara/diag/diag_error_domain.h>
#include <ara/diag/internal/diagnosticconversation_proxy.h>

namespace ara {

namespace diag {

constexpr std::chrono::milliseconds ARA_CORE_FUTURE_TIMEOUT { std::chrono::milliseconds( 500 ) };
constexpr size_t                    ARA_CORE_MAX_SAMPLE_COUNT { 3UL };

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
Conversation::Impl::Impl( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> f_flatBufferPtr )
   : proxy{ nullptr },
     isActivityStatusSubscribed{ false },
     activityStatusNotifier{},
     isDiagnosticSessionSubscribed{ false },
     diagnosticSessionNotifier{},
     isDiagnosticSecurityLevelSubscribed{ false },
     diagnosticSecurityLevelNotifier{},
     m_flatBufferPtr{ f_flatBufferPtr },
     interfaceObj{ *this }
{
}

Conversation::Impl::~Impl() noexcept = default;

Conversation& Conversation::Impl::getConversation()
{
   return interfaceObj;
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
void Conversation::Impl::setProxy( std::unique_ptr<ara::diag::internal::proxy::DiagnosticConversationProxy> newProxy )
{
   proxy = std::move( newProxy );
   // The three function calls explicitly discard return values using static_cast<void>, adhering to the exception in SCA rule A0-1-2.
   // Errors are already logged within the called functions, so no additional error handling is needed here.
   static_cast<void>( registerActivityStatusCallback() );
   static_cast<void>( registerDiagnosticSessionCallback() );
   static_cast<void>( registerDiagnosticSecurityLevelCallback() );
}

ara::diag::internal::proxy::DiagnosticConversationProxy* Conversation::Impl::getProxy() const
{
   return proxy.get();
}

ara::core::Result<ara::diag::ActivityStatusType> Conversation::Impl::implGetActivityStatus() const
{
   auto result { ara::core::Result<ara::diag::ActivityStatusType>::FromError( ara::diag::DiagErrc::kGenericError ) };

   if( proxy )
   {
      auto activityStatusFuture { proxy->ActivityStatus.Get() };

      auto futureStatus { activityStatusFuture.wait_for( ARA_CORE_FUTURE_TIMEOUT ) };

      if( futureStatus == ara::core::future_status::kReady )
      {
         auto activityStatusAraComResult { activityStatusFuture.GetResult() };

         if( activityStatusAraComResult.HasValue() )
         {
            auto activityStatus { ara::diag::ActivityStatusType::kInactive };

            if( activityStatusAraComResult.Value().ActivityStatus == ara::diag::internal::ActivityStatusEnumType::kActive )
            {
               activityStatus = ara::diag::ActivityStatusType::kActive;
            }
            result = ara::core::Result<ara::diag::ActivityStatusType>::FromValue( activityStatus );
         }
         else
         {
            result = ara::core::Result<ara::diag::ActivityStatusType>::FromError( activityStatusAraComResult.Error() );
         }
      }
   }

   return result;
}

void Conversation::Impl::activityStatusNotifierCallback() const
{
   // RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);

   auto result { proxy->ActivityStatus.GetNewSamples( [this]( ara::com::SamplePtr<ara::diag::internal::ActivityStatusType const> sample_ptr )
            {
               auto localActivityStatusNotifier { activityStatusNotifier };

               if( localActivityStatusNotifier )
               {
                  auto activityStatus { ara::diag::ActivityStatusType::kInactive };

                  if( sample_ptr->ActivityStatus == ara::diag::internal::ActivityStatusEnumType::kActive )
                  {
                     activityStatus = ara::diag::ActivityStatusType::kActive;
                  }
                  // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "false positive, see PWI #34303", false);
                  localActivityStatusNotifier( activityStatus );
               }
               else
               {
                  // do nothing
               }
            } ) };

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "Conversation::Impl::activityStatusNotifierCallback: GetNewSamples failed!";

      return;
   }
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Result<void> Conversation::Impl::implSetActivityNotifier( ActivityStatusNotifier notifier )
{
   activityStatusNotifier = notifier;

   if( proxy )
   {
      return registerActivityStatusCallback();
   }
   else
   {
      return ara::core::Result<void>::FromValue();
   }
}

ara::core::Result<ara::diag::SessionControlType> Conversation::Impl::implGetDiagnosticSession() const
{
   auto result { ara::core::Result<ara::diag::SessionControlType>::FromError( ara::diag::DiagErrc::kGenericError ) };

   if( proxy )
   {
      auto diagnosticSessionFuture { proxy->DiagnosticSession.Get() };

      auto futureStatus { diagnosticSessionFuture.wait_for( ARA_CORE_FUTURE_TIMEOUT ) };

      if( futureStatus == ara::core::future_status::kReady )
      {
         auto diagnosticSessionAraComResult { diagnosticSessionFuture.GetResult() };

         if( diagnosticSessionAraComResult.HasValue() )
         {
            auto diagnosticSession { static_cast<ara::diag::SessionControlType>( diagnosticSessionAraComResult.Value().DiagnosticSession ) };
            result = ara::core::Result<ara::diag::SessionControlType>::FromValue( std::move( diagnosticSession ) );
         }
         else
         {
            result = ara::core::Result<ara::diag::SessionControlType>::FromError( diagnosticSessionAraComResult.Error() );
         }
      }
   }

   return result;
}

void Conversation::Impl::diagnosticSessionNotifierCallback() const
{
   // RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);

   auto result { proxy->DiagnosticSession.GetNewSamples( [this]( ara::com::SamplePtr<internal::DiagnosticSessionType const> sample_ptr )
            {
               auto localDiagnosticSessionNotifier { diagnosticSessionNotifier };

               if( localDiagnosticSessionNotifier )
               {
                  auto diagnosticSession { static_cast<ara::diag::SessionControlType>( sample_ptr->DiagnosticSession ) };
                  // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "false positive, see PWI #34303", false);
                  localDiagnosticSessionNotifier( diagnosticSession );
               }
               else
               {
                  // do nothing
               }
            } ) };

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "Conversation::Impl::diagnosticSessionNotifierCallback: GetNewSamples failed!";

      return;
   }
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Result<void> Conversation::Impl::implSetDiagnosticSessionNotifier( DiagnosticSessionNotifier notifier )
{
   diagnosticSessionNotifier = notifier;

   if( proxy )
   {
      return registerDiagnosticSessionCallback();
   }
   else
   {
      return ara::core::Result<void>::FromValue();
   }
}

ara::core::Result<ara::diag::SecurityLevelType> Conversation::Impl::implGetDiagnosticSecurityLevel() const
{
   auto result { ara::core::Result<ara::diag::SecurityLevelType>::FromError( ara::diag::DiagErrc::kGenericError ) };

   if( proxy )
   {
      auto diagnosticSecurityLevelFuture { proxy->DiagnosticSecurityLevel.Get() };

      auto futureStatus { diagnosticSecurityLevelFuture.wait_for( ARA_CORE_FUTURE_TIMEOUT ) };

      if( futureStatus == ara::core::future_status::kReady )
      {
         auto diagnosticSecurityLevelAraComResult { diagnosticSecurityLevelFuture.GetResult() };

         if( diagnosticSecurityLevelAraComResult.HasValue() )
         {
            auto diagnosticSecurityLevel { static_cast<ara::diag::SecurityLevelType>( diagnosticSecurityLevelAraComResult.Value().DiagnosticSecurityLevel ) };
            result = ara::core::Result<ara::diag::SecurityLevelType>::FromValue( std::move( diagnosticSecurityLevel ) );
         }
         else
         {
            result = ara::core::Result<ara::diag::SecurityLevelType>::FromError( diagnosticSecurityLevelAraComResult.Error() );
         }
      }
   }

   return result;
}

ara::core::Result<ara::core::StringView> Conversation::Impl::implGetDiagnosticSecurityLevelShortName( SecurityLevelType securityLevel ) const
{
   auto errorResult { ara::core::Result<ara::core::StringView>::FromError( ara::diag::DiagErrc::kInvalidArgument ) };

   if( m_flatBufferPtr == nullptr )
   {
      return ara::core::Result<ara::core::StringView>::FromError( ara::diag::DiagErrc::kGenericError );
   }

   if( securityLevel == ara::diag::SecurityLevelType::kLocked )
   {
      return errorResult;
   }

   for( const auto& securityMapping : *m_flatBufferPtr->securityLevels() )
   {
      if( securityLevel == static_cast<ara::diag::SecurityLevelType>( securityMapping->securityLevelValue() ) )
      {
         auto shortName { securityMapping->securityLevelName() };

         if( shortName == nullptr )
         {
            bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "Conversation::Impl::implGetDiagnosticSecurityLevelShortName: The security level short name cannot be retrieved!";

            return errorResult;
         }
         else
         {
            return ara::core::StringView( shortName->str() );
         }
      }
   }

   return errorResult;
}

ara::core::Result<ara::core::StringView> Conversation::Impl::implGetDiagnosticSessionShortName( SessionControlType session ) const
{
   auto errorResult { ara::core::Result<ara::core::StringView>::FromError( ara::diag::DiagErrc::kInvalidArgument ) };

   if( m_flatBufferPtr == nullptr )
   {
      return ara::core::Result<ara::core::StringView>::FromError( ara::diag::DiagErrc::kGenericError );
   }

   for( auto sessionMapping : *m_flatBufferPtr->sessions() )
   {
      if( session == static_cast<ara::diag::SessionControlType>( sessionMapping->sessionId() ) )
      {
         auto shortName { sessionMapping->sessionName() };

         if( shortName == nullptr )
         {
            bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "Conversation::Impl::implGetDiagnosticSessionShortName: The session short name cannot be retrieved!";

            return errorResult;
         }
         else
         {
            return ara::core::StringView( shortName->str() );
         }
      }
   }

   return errorResult;
}

void Conversation::Impl::diagnosticSecurityLevelNotifierCallback() const
{
   // RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);

   auto result { proxy->DiagnosticSecurityLevel.GetNewSamples( [this]( ara::com::SamplePtr<internal::DiagnosticSecurityLevelType const> sample_ptr )
            {
               auto localDiagnosticSecurityLevelNotifier { diagnosticSecurityLevelNotifier };

               if( localDiagnosticSecurityLevelNotifier )
               {
                  auto diagnosticSecurityLevel { static_cast<ara::diag::SecurityLevelType>( sample_ptr->DiagnosticSecurityLevel ) };
                  // RULECHECKER_comment(1,1, check_enum_usage_overloaded_operator, "false positive, see PWI #34303", false);
                  localDiagnosticSecurityLevelNotifier( diagnosticSecurityLevel );
               }
               else
               {
                  // do nothing
               }
            } ) };

   if( !result.HasValue() )
   {
      bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "Conversation::Impl::diagnosticSecurityLevelNotifierCallback: GetNewSamples failed!";

      return;
   }
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
ara::core::Result<void> Conversation::Impl::implSetSecurityLevelNotifier( DiagnosticSecurityLevelNotifier notifier )
{
   diagnosticSecurityLevelNotifier = notifier;

   if( proxy )
   {
      return registerDiagnosticSecurityLevelCallback();
   }
   else
   {
      return ara::core::Result<void>::FromValue();
   }
}

ara::core::Result<ara::diag::Conversation::ConversationIdentifierType> Conversation::Impl::implGetConversationIdentifier() const
{
   auto result { ara::core::Result<ara::diag::Conversation::ConversationIdentifierType>::FromError( ara::diag::DiagErrc::kGenericError ) };

   if( proxy )
   {
      auto conversationIdentifierFuture { proxy->ConversationIdentifier.Get() };

      auto futureStatus { conversationIdentifierFuture.wait_for( ARA_CORE_FUTURE_TIMEOUT ) };

      if( futureStatus == ara::core::future_status::kReady )
      {
         auto conversationIdentifierAraComResult { conversationIdentifierFuture.GetResult() };

         if( conversationIdentifierAraComResult.HasValue() )
         {
            ara::diag::Conversation::ConversationIdentifierType conversationIdentifier {};
            conversationIdentifier.diagnosticProtocolKind  = conversationIdentifierAraComResult.Value().diagnosticProtocolKind;
            conversationIdentifier.diagnosticServerAddress = conversationIdentifierAraComResult.Value().diagnosticServerAddress;
            conversationIdentifier.testerAddress           = conversationIdentifierAraComResult.Value().testerAddress;
            result                                         = ara::core::Result<ara::diag::Conversation::ConversationIdentifierType>::FromValue( std::move( conversationIdentifier ) );
         }
         else
         {
            result = ara::core::Result<ara::diag::Conversation::ConversationIdentifierType>::FromError(
               conversationIdentifierAraComResult.Error() );
         }
      }
   }

   return result;
}

ara::core::Result<void> Conversation::Impl::registerActivityStatusCallback()
{
   if( activityStatusNotifier )
   {
      if( !isActivityStatusSubscribed )
      {
         auto result { proxy->ActivityStatus.SetReceiveHandler( [this]()
                  {
                     activityStatusNotifierCallback();
                  } ) };

         if( !result.HasValue() )
         {
            bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "Conversation::Impl::registerActivityStatusCallback: SetReceiveHandler failed!";

            return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );
         }

         result = proxy->ActivityStatus.Subscribe( ARA_CORE_MAX_SAMPLE_COUNT );

         if( !result.HasValue() )
         {
            bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "Conversation::Impl::registerActivityStatusCallback: Subscribe failed!";

            return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );
         }
         isActivityStatusSubscribed = true;
      }
   }
   else
   {
      if( isActivityStatusSubscribed )
      {
         isActivityStatusSubscribed = false;
         proxy->ActivityStatus.Unsubscribe();
      }
   }

   return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> Conversation::Impl::registerDiagnosticSessionCallback()
{
   if( diagnosticSessionNotifier )
   {
      if( !isDiagnosticSessionSubscribed )
      {
         auto result { proxy->DiagnosticSession.SetReceiveHandler( [this]()
                  {
                     diagnosticSessionNotifierCallback();
                  } ) };

         if( !result.HasValue() )
         {
            bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "Conversation::Impl::registerDiagnosticSessionCallback: SetReceiveHandler failed!";

            return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );
         }
         result = proxy->DiagnosticSession.Subscribe( ARA_CORE_MAX_SAMPLE_COUNT );

         if( !result.HasValue() )
         {
            bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "Conversation::Impl::registerDiagnosticSessionCallback: Subscribe failed!";

            return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );
         }
         isDiagnosticSessionSubscribed = true;
      }
   }
   else
   {
      if( isDiagnosticSessionSubscribed )
      {
         isDiagnosticSessionSubscribed = false;
         proxy->DiagnosticSession.Unsubscribe();
      }
   }

   return ara::core::Result<void>::FromValue();
}

ara::core::Result<void> Conversation::Impl::registerDiagnosticSecurityLevelCallback()
{
   if( diagnosticSecurityLevelNotifier )
   {
      if( !isDiagnosticSecurityLevelSubscribed )
      {
         auto result { proxy->DiagnosticSecurityLevel.SetReceiveHandler( [this]()
                  {
                     diagnosticSecurityLevelNotifierCallback();
                  } ) };

         if( !result.HasValue() )
         {
            bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "Conversation::Impl::registerDiagnosticSecurityLevelCallback: SetReceiveHandler failed!";

            return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );
         }
         result = proxy->DiagnosticSecurityLevel.Subscribe( ARA_CORE_MAX_SAMPLE_COUNT );

         if( !result.HasValue() )
         {
            bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "Conversation::Impl::registerDiagnosticSecurityLevelCallback: Subscribe failed!";

            return ara::core::Result<void>::FromError( ara::diag::DiagErrc::kGenericError );
         }
         isDiagnosticSecurityLevelSubscribed = true;
      }
   }
   else
   {
      if( isDiagnosticSecurityLevelSubscribed )
      {
         isDiagnosticSecurityLevelSubscribed = false;
         proxy->DiagnosticSecurityLevel.Unsubscribe();
      }
   }

   return ara::core::Result<void>::FromValue();
}

} // namespace diag

} // namespace ara
