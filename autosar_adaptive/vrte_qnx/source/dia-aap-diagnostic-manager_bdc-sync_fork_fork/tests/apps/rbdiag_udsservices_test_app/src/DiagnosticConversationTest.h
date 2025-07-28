//! @copyright 2020-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef TESTS_RBDIAG_UDSSERVICES_TEST_APP_SRC_DIAGNOSTICCONVERSATIONTEST_H_
#define TESTS_RBDIAG_UDSSERVICES_TEST_APP_SRC_DIAGNOSTICCONVERSATIONTEST_H_

#include "IObserver.h"
#include "ISubject.h"
#include "LiFoRingbuffer.h"
#include "TestApps_fileParser.hpp"

#include <ara/diag/conversation.h>
#include <map>
#include <mutex>
#include <set>

constexpr uint8_t INVALID_BYTE { 0xeeu };

struct DiagnosticConversationValue
{
   std::uint8_t                 m_activityStatus { INVALID_BYTE };
   std::uint8_t                 m_currentDiagnosticSession { INVALID_BYTE };
   std::uint8_t                 m_activeDiagnosticSecLvl { INVALID_BYTE };
   std::uint8_t                 m_activityCounter { 0x00U };
   std::uint8_t                 m_inactivityCounter { 0x00U };
   LiFoRingbuffer<std::uint8_t> m_activityStatusFromCallbackRingbuffer { 10U, INVALID_BYTE };
   LiFoRingbuffer<std::uint8_t> m_diagSessionFromCallbackRingbuffer { 10U, INVALID_BYTE };
   LiFoRingbuffer<std::uint8_t> m_diagSecLvlFromCallbackRingbuffer { 10U, INVALID_BYTE };
};


class DiagnosticConversationTest
   : public IObserver,
     public ISubject
{
public:
   DiagnosticConversationTest( std::shared_ptr<ISubject> f_Subject )
      : m_Subject( f_Subject )
   {
      if( m_Subject )
      {
         m_Subject->attach( this );
      }
   }

   virtual ~DiagnosticConversationTest()
   {
      if( m_Subject )
      {
         m_Subject->detach( this );
      }
   }

   void notify() override
   {
      for( auto iterator : m_SetOfObservers )
      {
         iterator->update( m_ObserverMessage, ara::diag::test::TEST_CONVERSATION_VALUES );
      }
   }

   void createMessage( uint32_t const f_convId )
   {
      std::unique_lock<std::mutex> lock { m_createMessageMutex };

      m_ObserverMessage.resize( 14U );

      for( size_t i { 0U }; i < m_ObserverMessage.size(); ++i )
      {
         m_ObserverMessage[i] = INVALID_BYTE;
      }

      auto it = m_ObserveValuesMap.find( f_convId );

      if( it == m_ObserveValuesMap.end() )
      {
         std::cout << "Error: could not find conversationId: " << std::to_string( f_convId + 1U ) << "in m_ObserveValuesMap!" << std::endl;

         return;
      }

      m_ObserverMessage[0U] = it->second.m_activityStatus;
      m_ObserverMessage[1U] = it->second.m_currentDiagnosticSession;
      m_ObserverMessage[2U] = it->second.m_activeDiagnosticSecLvl;
      m_ObserverMessage[3U] = it->second.m_activityCounter;
      m_ObserverMessage[4U] = it->second.m_inactivityCounter;

      std::vector<std::uint8_t> values;

      it->second.m_activityStatusFromCallbackRingbuffer.getLast_n( values, 3U );

      if( values.size() > 2U )
      {
         m_ObserverMessage[5U] = values[0U];
         m_ObserverMessage[6U] = values[1U];
         m_ObserverMessage[7U] = values[2U];
      }

      it->second.m_diagSessionFromCallbackRingbuffer.getLast_n( values, 3U );

      if( values.size() > 2U )
      {
         m_ObserverMessage[8U]  = values[0U];
         m_ObserverMessage[9U]  = values[1U];
         m_ObserverMessage[10U] = values[2U];
      }

      it->second.m_diagSecLvlFromCallbackRingbuffer.getLast_n( values, 3U );

      if( values.size() > 2U )
      {
         m_ObserverMessage[11U] = values[0U];
         m_ObserverMessage[12U] = values[1U];
         m_ObserverMessage[13U] = values[2U];
      }

      notify();
   }

   void setDiagnosticConversationNotifiers();

   void getDiagnosticSessionName( ara::diag::SessionControlType f_sessionId ) const;

   void getConversationIdentifier( uint32_t const f_convId ) const;

   void getConversationStatus( uint32_t const f_convId );

   std::uint8_t getActivityStatusFromCallback( uint32_t const f_convId )
   {
      std::lock_guard<std::mutex> lock { m_observedValuesMutex };

      auto it = m_ObserveValuesMap.find( f_convId );

      if( it != m_ObserveValuesMap.end() )
      {
         std::vector<uint8_t> values;

         it->second.m_activityStatusFromCallbackRingbuffer.getLast_n( values, 1U );

         if( !values.empty() )
         {
            return values[0U];
         }
      }

      return INVALID_BYTE;
   }

   std::uint8_t getActivityStatus( uint32_t const f_convId )
   {
      std::lock_guard<std::mutex> lock { m_observedValuesMutex };

      auto it = m_ObserveValuesMap.find( f_convId );

      if( it != m_ObserveValuesMap.end() )
      {
         return it->second.m_activityStatus;
      }

      return INVALID_BYTE;
   }

   std::uint8_t getDiagSecLvlFromCallback( uint32_t const f_convId )
   {
      std::lock_guard<std::mutex> lock { m_observedValuesMutex };

      auto it = m_ObserveValuesMap.find( f_convId );

      if( it != m_ObserveValuesMap.end() )
      {
         std::vector<uint8_t> values;

         it->second.m_diagSecLvlFromCallbackRingbuffer.getLast_n( values, 1U );

         if( !values.empty() )
         {
            return values[0U];
         }
      }

      return INVALID_BYTE;
   }

   std::uint8_t getDiagSecLvl( uint32_t const f_convId )
   {
      std::lock_guard<std::mutex> lock { m_observedValuesMutex };

      auto it = m_ObserveValuesMap.find( f_convId );

      if( it != m_ObserveValuesMap.end() )
      {
         return it->second.m_activeDiagnosticSecLvl;
      }

      return INVALID_BYTE;
   }

   std::uint8_t getDiagSessionFromCallback( uint32_t const f_convId )
   {
      std::lock_guard<std::mutex> lock { m_observedValuesMutex };

      auto it = m_ObserveValuesMap.find( f_convId );

      if( it != m_ObserveValuesMap.end() )
      {
         std::vector<uint8_t> values;

         it->second.m_diagSessionFromCallbackRingbuffer.getLast_n( values, 1U );

         if( !values.empty() )
         {
            return values[0U];
         }
      }

      return INVALID_BYTE;
   }

   std::uint8_t getDiagSession( uint32_t const f_convId )
   {
      std::lock_guard<std::mutex> lock { m_observedValuesMutex };

      auto it = m_ObserveValuesMap.find( f_convId );

      if( it != m_ObserveValuesMap.end() )
      {
         return it->second.m_currentDiagnosticSession;
      }

      return INVALID_BYTE;
   }

   std::uint8_t getActivityCounter( uint32_t const f_convId )
   {
      std::lock_guard<std::mutex> lock { m_observedValuesMutex };

      auto it = m_ObserveValuesMap.find( f_convId );

      if( it != m_ObserveValuesMap.end() )
      {
         return it->second.m_activityCounter;
      }

      return INVALID_BYTE;
   }

   std::uint8_t getInactivityCounter( uint32_t const f_convId )
   {
      std::lock_guard<std::mutex> lock { m_observedValuesMutex };

      auto it = m_ObserveValuesMap.find( f_convId );

      if( it != m_ObserveValuesMap.end() )
      {
         return it->second.m_inactivityCounter;
      }

      return INVALID_BYTE;
   }

   void update( const std::string& f_MessageFromTestAppHelper, uint32_t f_convId ) override
   {
      {
         std::lock_guard<std::mutex> lock { m_observedValuesMutex };

         auto it = m_ObserveValuesMap.find( f_convId );

         if( it == m_ObserveValuesMap.end() )
         {
            std::cout << "Error: could not find conversationId: " << std::to_string( f_convId + 1U ) << std::endl;

            return;
         }

         std::cout << "update called for conversationID: " << std::to_string( f_convId + 1U ) << std::endl;
      }

      if( f_MessageFromTestAppHelper == "RESET_ACTIVITY_COUNTER" )
      {
         resetActivityCounter( f_convId );
      }

      if( f_MessageFromTestAppHelper == "RESET_RINGBUFFERS" )
      {
         resetRingBuffers( f_convId );
      }

      if( f_MessageFromTestAppHelper == "GET_DIAGNOSTIC_SESSION" )
      {
         getDiagnosticSessionName( ara::diag::SessionControlType::kDefaultSession );
      }

      if( f_MessageFromTestAppHelper == "GET_CONVERSATION_IDENTIFIER" )
      {
         getConversationIdentifier( f_convId );
      }

      if( f_MessageFromTestAppHelper == "GET_CURRENT_CONVERSATION_VALUES" )
      {
         getConversationStatus( f_convId );
      }
   }

   void resetActivityCounter( uint32_t const f_convId )
   {
      std::lock_guard<std::mutex> lock { m_observedValuesMutex };

      std::cout << "\n\n########## Reset Activity Counter ##########\n\n" << std::endl;
      m_ObserveValuesMap[f_convId].m_activityCounter   = 0x00U;
      m_ObserveValuesMap[f_convId].m_inactivityCounter = 0x00U;
   }

   void resetRingBuffers( uint32_t const f_convId )
   {
      std::lock_guard<std::mutex> lock { m_observedValuesMutex };

      std::cout << "\n\n########## Reset all RingBuffers ##########\n\n" << std::endl;
      m_ObserveValuesMap[f_convId].m_activityStatusFromCallbackRingbuffer.reset();
      m_ObserveValuesMap[f_convId].m_diagSessionFromCallbackRingbuffer.reset();
      m_ObserveValuesMap[f_convId].m_diagSecLvlFromCallbackRingbuffer.reset();
   }

private:
   std::vector<uint8_t>                            m_ObserverMessage;
   std::shared_ptr<ISubject>                       m_Subject;
   std::map<uint32_t, DiagnosticConversationValue> m_ObserveValuesMap;

   std::mutex m_createMessageMutex;
   std::mutex m_observedValuesMutex;
};

#endif // include protection
