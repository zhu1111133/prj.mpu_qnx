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
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef TESTS_RBDIAG_UDSSERVICES_TEST_APP_SRC_CANCELLATIONHANDLERTEST_H_
#define TESTS_RBDIAG_UDSSERVICES_TEST_APP_SRC_CANCELLATIONHANDLERTEST_H_
#include "IObserver.h"
#include "ISubject.h"
#include "LiFoRingbuffer.h"
#include "TestApps_fileParser.hpp"
#include <ara/core/vector.h>
#include <map>
#include <set>

struct CancellationHandlerValue
{
   std::uint8_t m_IsCanceledStatus;
   std::uint8_t m_SetNotifierCalled;
};

class CancellationHandlerTest
   : public IObserver,
     public ISubject
{
public:
   CancellationHandlerTest( std::shared_ptr<ISubject> f_Subject )
      : m_Subject( f_Subject )
   {
      if( m_Subject )
      {
         m_Subject->attach( this );
      }
   }

   virtual ~CancellationHandlerTest()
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
         iterator->update( m_ObserverMessage, ara::diag::test::TEST_CANCELLATION_VALUES );
      }
   }

   void createMessage()
   {
      std::unique_lock<std::mutex> observerMutex { m_createMessageMutex };

      m_ObserverMessage.resize( m_IdMax * 2U );

      for( size_t i { 0U }; i < m_ObserverMessage.size(); ++i )
      {
         m_ObserverMessage[i] = m_InvalidByte;
      }

      for( size_t i { 0U }; i < ( m_ObserverMessage.size() / 2U ); ++i )
      {
         if( i < m_ObserveValues.size() )
         {
            m_ObserverMessage[( i * 2U )]      = m_ObserveValues[i].m_IsCanceledStatus;
            m_ObserverMessage[( i * 2U ) + 1U] = m_ObserveValues[i].m_SetNotifierCalled;
         }
      }

      notify();
   }

   void update( const std::string& f_MessageFromTestAppHelper ) override
   {
      if( f_MessageFromTestAppHelper == "RESET_CANCELLATION_STATUS" )
      {
         resetCancellationStatus();
      }
   }

   void resetCancellationStatus()
   {
      std::cout << " ########## Reset Cancellation Status ########## " << std::endl;
      m_ObserveValues.clear();
      m_AssignId = 0x00U;

      //notify
      createMessage();
   }

   uint8_t assignId();
   void setIsCanceled( uint8_t f_Id, bool f_IsCanceled );
   void callbackNotification( uint8_t f_Id );

private:
   uint8_t const             m_InvalidByte { 0xeeU };
   size_t const              m_IdMax { 0x05U };
   size_t                    m_AssignId { 0x00U };
   std::vector<uint8_t>      m_ObserverMessage;
   std::shared_ptr<ISubject> m_Subject;

   std::vector<struct CancellationHandlerValue> m_ObserveValues;
   std::mutex                                   m_createMessageMutex;
};

#endif // include protection
