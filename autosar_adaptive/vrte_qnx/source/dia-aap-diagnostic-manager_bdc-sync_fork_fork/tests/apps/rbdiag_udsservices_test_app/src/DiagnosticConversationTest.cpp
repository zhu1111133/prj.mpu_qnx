//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#include "DiagnosticConversationTest.h"
#include <thread>
#include <ara/diag/diag_error_domain.h>

void DiagnosticConversationTest::getDiagnosticSessionName( ara::diag::SessionControlType f_sessionId ) const
{
   std::string sessionName;

   auto conversations = ara::diag::Conversation::GetAllConversations();

   if( !conversations.empty() )
   {
      auto sessionShortNameResult = conversations[0U].get().GetDiagnosticSessionShortName( f_sessionId );

      if( sessionShortNameResult )
      {
         sessionName = std::string( sessionShortNameResult.Value().begin(), sessionShortNameResult.Value().end() );
      }
      else
      {
         sessionName = "kInvalidArgument";
      }
   }
   else
   {
      std::cout << "No Conversation Available" << std::endl;
      sessionName = "kGenericError";
   }

   // Notify the observer.
   for( auto iterator : m_SetOfObservers )
   {
      iterator->update( sessionName, ara::diag::test::TEST_CONVERSATION_SESSION_NAME );
   }
}

void DiagnosticConversationTest::getConversationIdentifier( uint32_t const f_convId ) const
{
   std::stringstream conversationIdentifierStr {};
   auto              convVector = ara::diag::Conversation::GetAllConversations();

   if( !convVector.empty() )
   {
      auto conversationIdentifierResult = convVector[f_convId].get().GetConversationIdentifier();

      if( conversationIdentifierResult.HasValue() )
      {
         auto identifierValue = conversationIdentifierResult.Value();

         conversationIdentifierStr
            << std::string( identifierValue.diagnosticProtocolKind.begin(), identifierValue.diagnosticProtocolKind.end() ) << ","
            << "0x" << std::hex << identifierValue.diagnosticServerAddress << ","
            << "0x" << std::hex << identifierValue.testerAddress;
      }
      else
      {
         std::cout << "Error: Could not get conversation identifier for conversationId: " << std::to_string( f_convId + 1U ) << std::endl;
         conversationIdentifierStr << "kRequestFailed";
      }
   }
   else
   {
      std::cout << "Error: No conversations available" << std::endl;
      conversationIdentifierStr << "kGenericError";
   }

   // Notify the observer.
   for( auto iterator : m_SetOfObservers )
   {
      iterator->update( conversationIdentifierStr.str(), ara::diag::test::TEST_CONVERSATION_IDENTIFIER );
   }
}

void DiagnosticConversationTest::getConversationStatus( uint32_t const f_convId )
{
   std::lock_guard<std::mutex> lock { m_observedValuesMutex };

   ara::core::Vector<ara::diag::Conversation::ConversationRef> convVector;

   convVector = ara::diag::Conversation::GetAllConversations();

   if( convVector.empty() )
   {
      std::cout << "conversations vector is empty!!!" << std::endl;
      m_ObserveValuesMap.clear();

      return;
   }

   auto activityStatusTemp = convVector[f_convId].get().GetActivityStatus();

   if( activityStatusTemp.HasValue() )
   {
      m_ObserveValuesMap[f_convId].m_activityStatus = ( ( activityStatusTemp.Value() == ara::diag::ActivityStatusType::kActive ) ? 0x00U : 0x01U );
   }

   auto diagSecurityLevel = convVector[f_convId].get().GetDiagnosticSecurityLevel();

   if( diagSecurityLevel.HasValue() )
   {
      m_ObserveValuesMap[f_convId].m_activeDiagnosticSecLvl = static_cast<uint8_t>( diagSecurityLevel.Value() );
   }
   auto diagSessionType = convVector[f_convId].get().GetDiagnosticSession();

   if( diagSessionType.HasValue() )
   {
      m_ObserveValuesMap[f_convId].m_currentDiagnosticSession = static_cast<uint8_t>( diagSessionType.Value() );
   }

   createMessage( f_convId );
}

void DiagnosticConversationTest::setDiagnosticConversationNotifiers()
{
   ara::core::Vector<ara::diag::Conversation::ConversationRef> convVector;

   convVector = ara::diag::Conversation::GetAllConversations();

   if( !convVector.empty() )
   {
      for(uint32_t id { 0U }; id < convVector.size(); ++id)
      {
         // register activity status notifier
         convVector[id].get().SetActivityNotifier( [this, id]( ara::diag::ActivityStatusType f_activityStatus )
         {
            std::lock_guard<std::mutex> lock { m_observedValuesMutex };
            std::cout << "activityStatusCallback::called for conversation: " << std::to_string( id + 1U ) << " status is: " << ( ( f_activityStatus == ara::diag::ActivityStatusType::kActive ) ? "kActive" : "kInactive" ) << std::endl;

            m_ObserveValuesMap[id].m_activityStatusFromCallbackRingbuffer.add( static_cast<uint8_t>( f_activityStatus ) );

            if( f_activityStatus == ara::diag::ActivityStatusType::kActive )
            {
               m_ObserveValuesMap[id].m_activityCounter++;
            }
            else
            {
               m_ObserveValuesMap[id].m_inactivityCounter++;
            }
         } );

         // register session notifier
         convVector[id].get().SetDiagnosticSessionNotifier( [this, id](ara::diag::SessionControlType f_session)
         {
            std::lock_guard<std::mutex> lock { m_observedValuesMutex };
            std::cout << "diagSessionCallback::called for conversation: " << std::to_string( id + 1U ) << " session is: " << static_cast<int>( f_session ) << std::endl;

            m_ObserveValuesMap[id].m_diagSessionFromCallbackRingbuffer.add( static_cast<uint8_t>( f_session ) );
         } );

         // register security level notifier
         convVector[id].get().SetSecurityLevelNotifier( [this, id](ara::diag::SecurityLevelType f_securityLevel)
         {
            std::lock_guard<std::mutex> lock { m_observedValuesMutex };
            std::cout << "diagSecLvlCallback::called for conversation: " << std::to_string( id + 1U ) << " security level is: " << static_cast<int>( f_securityLevel ) << std::endl;

            m_ObserveValuesMap[id].m_diagSecLvlFromCallbackRingbuffer.add( static_cast<uint8_t>( f_securityLevel ) );
         } );
      }
   }
   else
   {
      std::cout << "No Conversation Available" << std::endl;
   }
}
