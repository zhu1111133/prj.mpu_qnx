/*
 * AraComConversationManager.cpp
 *
 *  Created on: 10.11.2020
 *      Author: SOG1WA3
 */

#include "AraComConversationManager.h"

#include <ara/diag/diag_error_domain.h>
#include <ara/diag/internal/ConversationImpl.h>

#include <bosch/vrte/dia/rb_diag_common/Logger.h>

namespace bosch {

namespace vrte {

namespace dia {

namespace rb_diag_udsservices {

namespace ara_com {

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
AraComConversationManager::AraComConversationManager( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> flatBufferPtr )
{
   // TODO for multiple conversation support
   // - get from the DiagnosticConversationManager ara::com service the instance identifiers of all possible conversations
   // - iterate over the list of instance identifiers and create the conversation impl classes
   (void) conversationImpls.emplace( std::piecewise_construct, std::forward_as_tuple( "1" ), std::forward_as_tuple( flatBufferPtr ) ); // the yet only existing one in core
}

// RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
AraComConversationManager& AraComConversationManager::getInstance( std::shared_ptr<const LIBARADIAGFlatBuffer::LIBARADIAGEcuCfg> flatBufferPtr )
{
   // RULECHECKER_comment(1, 1, check_static_object_dynamic_initialization, "analyzed with PWI #35645", true);
   static AraComConversationManager instance( flatBufferPtr );

   if( !instance.m_isFindServiceStarted.test_and_set() )
   {
      if( !instance.findService() )
      {
         auto result = ara::diag::internal::proxy::DiagnosticConversationProxy::StartFindService(
            []( const ara::core::Vector<ara::diag::internal::proxy::DiagnosticConversationProxy::HandleType>& serviceHandles,
                ara::com::FindServiceHandle findServiceHandle)->void
                        {
                           if( !serviceHandles.empty() )
                           {
                              bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << "AraComConversationManager::getInstance() handles size=" << serviceHandles.size();
                              instance.registerServiceProxy( serviceHandles );
                              ara::diag::internal::proxy::DiagnosticConversationProxy::StopFindService( findServiceHandle );
                           }
                           else
                           {
                              bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << "AraComConversationManager::getInstance() FindServiceHandler lambda called with empty handles";
                           }
                        }, instance.conversationImpls.begin()->first );

         if( !result.HasValue() )
         {
            instance.m_isFindServiceStarted.clear();
            bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogError() << "AraComConversationManager::getInstance: StartFindService failed!";
         }
      }
   }

   return instance;
}

bool AraComConversationManager::findService()
{
   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__;

   // call find service for all conversations
   auto handles_result = ara::diag::internal::proxy::DiagnosticConversationProxy::FindService(
      conversationImpls.begin()->first );

   if( handles_result.HasValue() )
   {
      auto handles = handles_result.Value();

      if( !handles.empty() )
      {
         registerServiceProxy( handles );

         return true;
      }
   }

   return false;
}

// TODO SCA: check_cheap_to_copy_in_parameter analyzed with WI #797
// RULECHECKER_comment(1, 1, check_parameter_name_match, "metaInfo not used here, see WI #27098", false);
ara::core::Result<ara::diag::Conversation::ConversationRef> AraComConversationManager::GetConversation( const ara::diag::MetaInfo& )
{
   // TODO adapt when support for multiple conversation is available
   // then instance identifier should be retrieved from the metaInfo
   auto instance_identifier = ara::com::InstanceIdentifier( "1" ); // the yet only existing one in core
   auto it                  = conversationImpls.find( instance_identifier );
   auto result              = ara::core::Result<ara::diag::Conversation::ConversationRef>::FromError( ara::diag::DiagErrc::kGenericError );

   if( it != conversationImpls.end() )
   {
      result = ara::core::Result<ara::diag::Conversation::ConversationRef>::FromValue( it->second.getConversation() );
   }

   return result;
}

ara::core::Vector<ara::diag::Conversation::ConversationRef> AraComConversationManager::GetAllConversations()
{
   ara::core::Vector<ara::diag::Conversation::ConversationRef> vec;

   for(auto& key_value : conversationImpls)
   {
      vec.push_back( static_cast<ara::diag::Conversation::ConversationRef>( key_value.second.getConversation() ) );
   }

   return vec;
}

ara::core::Vector<ara::diag::Conversation::ConversationRef> AraComConversationManager::GetCurrentActiveConversations()
{
   // TODO when support for multiple conversation is available get this information from the DiagnosticConversationManager ara::com service
   ara::core::Vector<ara::diag::Conversation::ConversationRef> vec;

   for(auto& key_value : conversationImpls)
   {
      auto result = key_value.second.implGetActivityStatus();

      if( ( result.HasValue() ) && ( result.Value() == ara::diag::ActivityStatusType::kActive ) )
      {
         vec.push_back( static_cast<ara::diag::Conversation::ConversationRef>( key_value.second.getConversation() ) );
      }
   }

   return vec;
}

void AraComConversationManager::registerServiceProxy(
   const ara::core::Vector<ara::diag::internal::proxy::DiagnosticConversationProxy::HandleType>& serviceHandles )
{
   auto handle = serviceHandles.begin();
   auto iid    = ( *handle ).GetInstanceId().ToString();
   auto id     = ara::core::String( iid.data(), iid.size() );

   bosch::vrte::dia::rb_diag_common::Logger::getLogger().LogDebug() << __func__ << " found instance: " << id;
   // creating proxy and assign it to conversation
   auto proxy = std::make_unique<ara::diag::internal::proxy::DiagnosticConversationProxy>( *handle );

   conversationImpls.begin()->second.setProxy( std::move( proxy ) );
}

} // namespace ara_com

} // namespace rb_diag_udsservices

} // namespace dia

} // namespace vrte

} // namespace bosch
