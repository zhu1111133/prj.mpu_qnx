/*!
 * \file
 *
 * \brief
 *
 * \details    -
 *
 * \component  rbdiag_udsservices_test_app
 *
 * \ingroup
 *
 * \copyright  (c) 2020 - 2021 Robert Bosch GmbH. All rights reserved.
 */
#include "DiagnosticConversationTest.h"
#include <thread>
#include <ara/diag/diag_error_domain.h>

void DiagnosticConversationTest::activityStatusCallback( ara::diag::ActivityStatusType activityStatus )
{
   std::cout << "activityStatusCallback::called: status is: " << ( ( activityStatus == ara::diag::ActivityStatusType::kActive ) ? "kActive" : "kInactive" ) << std::endl;
   activityStatusFromCallbackRingbuffer.add( static_cast<uint8_t>( activityStatus ) );

   if( activityStatus == ara::diag::ActivityStatusType::kActive )
   {
      ++activityCounter;
   }
   else
   {
      ++inactivityCounter;
   }
   createMessage();
}

void DiagnosticConversationTest::diagSessionCallback( ara::diag::SessionControlType session )
{
   std::cout << "diagSessionCallback::called: session is: " << static_cast<int>( session ) << std::endl;
   diagSessionFromCallbackRingbuffer.add( static_cast<uint8_t>( session ) );
   createMessage();
}

void DiagnosticConversationTest::diagSecLvlCallback( ara::diag::SecurityLevelType securityLevel )
{
   std::cout << "diagSecLvlCallback::called: security level is: " << static_cast<int>( securityLevel ) << std::endl;
   diagSecLvlFromCallbackRingbuffer.add( static_cast<uint8_t>( securityLevel ) );
   createMessage();
}

void DiagnosticConversationTest::getDiagnosticSessionName( ara::diag::SessionControlType f_sessionId )
{
   std::string sessionName;

   auto conversations = ara::diag::Conversation::GetAllConversations();

   if( !conversations.empty() )
   {
      auto sessionShortNameResult = conversations[0].get().GetDiagnosticSessionShortName( f_sessionId );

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

   // Notify the  observer.
   for( auto iterator : m_SetOfObservers )
   {
      iterator->update( sessionName );
   }
}

void DiagnosticConversationTest::getCurrentConversationStatus()
{
   ara::core::Vector<ara::diag::Conversation::ConversationRef> convVector;

   convVector = ara::diag::Conversation::GetAllConversations();

   if( convVector.empty() )
   {
      m_activityStatus           = m_InvalidByte;
      m_activeDiagnosticSecLvl   = m_InvalidByte;
      m_currentDiagnosticSession = m_InvalidByte;

      return;
   }

   for( const ara::diag::Conversation& conversation : convVector )
   {
      auto activityStatusTemp = conversation.GetActivityStatus();

      if( activityStatusTemp.HasValue() )
      {
         m_activityStatus = ( ( activityStatusTemp.Value() == ara::diag::ActivityStatusType::kActive ) ? 0x00 : 0x01 );
      }
      auto diagSecurityLevel = conversation.GetDiagnosticSecurityLevel();

      if( diagSecurityLevel.HasValue() )
      {
         m_activeDiagnosticSecLvl = static_cast<uint8_t>( diagSecurityLevel.Value() );
      }
      auto diagSessionType = conversation.GetDiagnosticSession();

      if( diagSessionType.HasValue() )
      {
         m_currentDiagnosticSession = static_cast<uint8_t>( diagSessionType.Value() );
      }
   }
   createMessage();
}

void DiagnosticConversationTest::setDiagnosticConversationNotifiers()
{
   ara::core::Vector<ara::diag::Conversation::ConversationRef> convVector;

   convVector = ara::diag::Conversation::GetAllConversations();

   if( !convVector.empty() )
   {
      convVector[0].get().SetActivityNotifier( std::bind( &DiagnosticConversationTest::activityStatusCallback, this, std::placeholders::_1 ) );
      convVector[0].get().SetDiagnosticSessionNotifier( std::bind( &DiagnosticConversationTest::diagSessionCallback, this, std::placeholders::_1 ) );
      convVector[0].get().SetSecurityLevelNotifier( std::bind( &DiagnosticConversationTest::diagSecLvlCallback, this, std::placeholders::_1 ) );
   }
   else
   {
      std::cout << "No Conversation Available" << std::endl;
   }
}
