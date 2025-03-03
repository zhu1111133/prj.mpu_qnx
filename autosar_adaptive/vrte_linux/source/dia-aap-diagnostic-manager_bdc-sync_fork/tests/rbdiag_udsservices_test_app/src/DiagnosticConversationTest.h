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

class DiagnosticConversationTest
   : public IObserver,
     public ISubject
{
public:
   DiagnosticConversationTest( std::shared_ptr<ISubject> f_Subject )
      : m_Subject( f_Subject ),
        activityStatusFromCallbackRingbuffer( 10u, m_InvalidByte ),
        diagSessionFromCallbackRingbuffer( 10u, m_InvalidByte ),
        diagSecLvlFromCallbackRingbuffer( 10u, m_InvalidByte )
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

   void createMessage()
   {
      std::unique_lock<std::mutex> lock { m_createMessageMutex };

      m_ObserverMessage.resize( 14 );

      for( size_t i { 0 }; i < m_ObserverMessage.size(); ++i )
      {
         m_ObserverMessage[i] = m_InvalidByte;
      }

      m_ObserverMessage[0] = m_activityStatus;
      m_ObserverMessage[1] = m_currentDiagnosticSession;
      m_ObserverMessage[2] = m_activeDiagnosticSecLvl;
      m_ObserverMessage[3] = activityCounter;
      m_ObserverMessage[4] = inactivityCounter;

      std::vector<std::uint8_t> values;

      activityStatusFromCallbackRingbuffer.getLast_n( values, 3u );

      if( values.size() > 2 )
      {
         m_ObserverMessage[5] = values[0];
         m_ObserverMessage[6] = values[1];
         m_ObserverMessage[7] = values[2];
      }

      diagSessionFromCallbackRingbuffer.getLast_n( values, 3u );

      if( values.size() > 2 )
      {
         m_ObserverMessage[8]  = values[0];
         m_ObserverMessage[9]  = values[1];
         m_ObserverMessage[10] = values[2];
      }

      diagSecLvlFromCallbackRingbuffer.getLast_n( values, 3u );

      if( values.size() > 2 )
      {
         m_ObserverMessage[11] = values[0];
         m_ObserverMessage[12] = values[1];
         m_ObserverMessage[13] = values[2];
      }

      notify();
   }

   void setDiagnosticConversationNotifiers();
   void activityStatusCallback( ara::diag::ActivityStatusType diagSession );
   void diagSessionCallback( ara::diag::SessionControlType session );
   void diagSecLvlCallback( ara::diag::SecurityLevelType securityLevel );

   void getDiagnosticSessionName( ara::diag::SessionControlType f_sessionId );
   void getCurrentConversationStatus();

   std::uint8_t getActivityStatusFromCallback() const
   {
      std::vector<uint8_t> values;

      activityStatusFromCallbackRingbuffer.getLast_n( values, 1 );

      if( !values.empty() )
      {
         return values[0];
      }

      return m_InvalidByte;
   }

   std::uint8_t getActivityStatus() const
   {
      return m_activityStatus;
   }

   std::uint8_t getDiagSecLvlFromCallback() const
   {
      std::vector<uint8_t> values;

      diagSecLvlFromCallbackRingbuffer.getLast_n( values, 1 );

      if( !values.empty() )
      {
         return values[0];
      }

      return m_InvalidByte;
   }

   std::uint8_t getDiagSecLvl() const
   {
      return m_activeDiagnosticSecLvl;
   }

   std::uint8_t getDiagSessionFromCallback() const
   {
      std::vector<uint8_t> values;

      diagSessionFromCallbackRingbuffer.getLast_n( values, 1 );

      if( !values.empty() )
      {
         return values[0];
      }

      return m_InvalidByte;
   }

   std::uint8_t getDiagSession() const
   {
      return m_currentDiagnosticSession;
   }

   std::uint8_t getActivityCounter() const
   {
      return activityCounter;
   }

   std::uint8_t getInactivityCounter() const
   {
      return inactivityCounter;
   }

   void update( const std::string& f_MessageFromTestAppHelper ) override
   {
      if( f_MessageFromTestAppHelper == "RESET_ACTIVITY_COUNTER" )
      {
         resetActivityCounter();
      }

      if( f_MessageFromTestAppHelper == "RESET_RINGBUFFERS" )
      {
         resetRingBuffers();
      }

      if( f_MessageFromTestAppHelper == "GET_DIAGNOSTIC_SESSION" )
      {
         getDiagnosticSessionName( ara::diag::SessionControlType::kDefaultSession );
      }

      if( f_MessageFromTestAppHelper == "GET_CURRENT_CONVERSATION_VALUES" )
      {
         getCurrentConversationStatus();
      }
   }

   void resetActivityCounter()
   {
      std::cout << "\n\n########## Reset Activity Counter ##########\n\n" << std::endl;
      activityCounter   = 0x00u;
      inactivityCounter = 0x00u;
   }

   void resetRingBuffers()
   {
      std::cout << "\n\n########## Reset all RingBuffers ##########\n\n" << std::endl;
      activityStatusFromCallbackRingbuffer.reset();
      diagSessionFromCallbackRingbuffer.reset();
      diagSecLvlFromCallbackRingbuffer.reset();
   }

private:
   uint8_t const             m_InvalidByte { 0xeeu };
   std::vector<uint8_t>      m_ObserverMessage;
   std::shared_ptr<ISubject> m_Subject;

   std::uint8_t                 m_activityStatus { m_InvalidByte };
   std::uint8_t                 m_currentDiagnosticSession { m_InvalidByte };
   std::uint8_t                 m_activeDiagnosticSecLvl { m_InvalidByte };
   std::uint8_t                 activityCounter { 0x00u };
   std::uint8_t                 inactivityCounter { 0x00u };
   LiFoRingbuffer<std::uint8_t> activityStatusFromCallbackRingbuffer;
   LiFoRingbuffer<std::uint8_t> diagSessionFromCallbackRingbuffer;
   LiFoRingbuffer<std::uint8_t> diagSecLvlFromCallbackRingbuffer;

   std::mutex m_createMessageMutex;
};

#endif // include protection
