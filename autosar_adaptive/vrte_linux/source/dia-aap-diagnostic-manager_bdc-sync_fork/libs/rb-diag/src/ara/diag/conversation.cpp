/// @file
/// @copyright 2022 Robert Bosch GmbH. All rights reserved.

#include <ara/diag/conversation.h>
#include <ara/diag/internal/ConversationImpl.h>
#include <bosch/vrte/dia/rb_diag_udsservices/ara_com/AraComConversationManager.h>
#include <bosch/vrte/dia/rb_diag_common/FlatCfgFactory.h>
#include <ara/diag/diag_error_domain.h>

namespace ara {

namespace diag {

Conversation::Conversation( Impl& f_impl )
   : m_impl( f_impl )
{
}

Conversation::~Conversation()
{
}

// TODO SCA: check_cheap_to_copy_in_parameter analyzed with PWI #797
ara::core::Result<Conversation::ConversationRef> Conversation::GetConversation( const ara::diag::MetaInfo& metaInfo )
{
   auto  flatBufferPtr       = bosch::vrte::dia::rb_diag_common::FlatCfgFactory::getFlatCfg();
   auto& conversationManager = bosch::vrte::dia::rb_diag_udsservices::ara_com::AraComConversationManager::getInstance( flatBufferPtr );

   return conversationManager.GetConversation( metaInfo );
}

ara::core::Vector<Conversation::ConversationRef> Conversation::GetAllConversations()
{
   auto  flatBufferPtr       = bosch::vrte::dia::rb_diag_common::FlatCfgFactory::getFlatCfg();
   auto& conversationManager = bosch::vrte::dia::rb_diag_udsservices::ara_com::AraComConversationManager::getInstance( flatBufferPtr );

   return conversationManager.GetAllConversations();
}

ara::core::Vector<Conversation::ConversationRef> Conversation::GetCurrentActiveConversations()
{
   auto  flatBufferPtr       = bosch::vrte::dia::rb_diag_common::FlatCfgFactory::getFlatCfg();
   auto& conversationManager = bosch::vrte::dia::rb_diag_udsservices::ara_com::AraComConversationManager::getInstance( flatBufferPtr );

   return conversationManager.GetCurrentActiveConversations();
}

ara::core::Result<ActivityStatusType> Conversation::GetActivityStatus() const
{
   return m_impl.implGetActivityStatus();
}

// RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
// RULECHECKER_comment(1, 1, check_clean_global_namespace, "false positive, see PWI #27172", false);
ara::core::Result<void> Conversation::SetActivityNotifier( std::function<void (ActivityStatusType)> notifier ) const
{
   return m_impl.implSetActivityNotifier( notifier );
}

ara::core::Result<SessionControlType> Conversation::GetDiagnosticSession() const
{
   return m_impl.implGetDiagnosticSession();
}

// RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
// RULECHECKER_comment(1, 1, check_clean_global_namespace, "false positive, see PWI #27172", false);
ara::core::Result<void> Conversation::SetDiagnosticSessionNotifier( std::function<void (SessionControlType)> notifier ) const
{
   return m_impl.implSetDiagnosticSessionNotifier( notifier );
}

ara::core::Result<SecurityLevelType> Conversation::GetDiagnosticSecurityLevel() const
{
   return m_impl.implGetDiagnosticSecurityLevel();
}

ara::core::Result<ara::core::StringView> Conversation::GetDiagnosticSecurityLevelShortName( SecurityLevelType securityLevel ) const
{
   return m_impl.implGetDiagnosticSecurityLevelShortName( securityLevel );
}

ara::core::Result<ara::core::StringView> Conversation::GetDiagnosticSessionShortName( SessionControlType session ) const
{
   return m_impl.implGetDiagnosticSessionShortName( session );
}

// RULECHECKER_comment(2, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
// RULECHECKER_comment(1, 1, check_clean_global_namespace, "false positive, see PWI #27172", false);
ara::core::Result<void> Conversation::SetSecurityLevelNotifier( std::function<void (SecurityLevelType)> notifier ) const
{
   return m_impl.implSetSecurityLevelNotifier( notifier );
}

ara::core::Result<ara::diag::Conversation::ConversationIdentifierType> Conversation::GetConversationIdentifier() const
{
   return m_impl.implGetConversationIdentifier();
}

} // namespace diag

} // namespace ara
