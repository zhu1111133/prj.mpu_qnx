/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2014-2021 Robert Bosch GmbH. All rights reserved.
 */

#include <limits.h>
#include <iostream>
#include <thread>
#include <atomic>

#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

#include <dia_core.h>
#include <dia_ActiveObject.h>
#include <dia_CondVar.h>
#include <dia_Queue.h>
#include <dia_Event.h>
#include <dia_DiagSession.h>

using namespace ::testing;

#define DIA_C_CONDVAR_SIGNAL_THREAD_STARTED   DIA_C_CONDVAR_EVENT_01

namespace dia {

namespace ukernel {

//-----------------------------------------------------------------------------

class dia_UTQueueImplForSharedPtr
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;
};

//-----------------------------------------------------------------------------

void dia_UTQueueImplForSharedPtr::SetUp( void )
{
}

//-----------------------------------------------------------------------------

void dia_UTQueueImplForSharedPtr::TearDown( void )
{
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTQueueImplForSharedPtr, addAndGetElementAsSharedPointer )
{
   // generate a message queue
   std::string                    queueName { "/test_queue" };
   Queue<std::shared_ptr<Event>>* pMsgQueue = new Queue<std::shared_ptr<Event>>( queueName, 10 );

   ASSERT_NE( nullptr, pMsgQueue );

   // open the queue
   pMsgQueue->open();

   // add one element
   std::shared_ptr<Event> pAddEvent { std::make_shared<Event>( std::string( "MyTestEvent" ), nullptr ) };

   pMsgQueue->addElement( pAddEvent );

   // get size
   EXPECT_EQ( 1U, pMsgQueue->getSize() );

   pAddEvent.reset();

   // get the element
   std::shared_ptr<Event> pGetEvent { std::make_shared<Event>( std::string( "emptyEvent" ), nullptr ) };

   ASSERT_EQ( DIA_SUCCESS, pMsgQueue->getElement( pGetEvent ) );
   // std::string name1 = pAddEvent->getName();
   std::string name2 = pGetEvent->getName();

   // EXPECT_EQ( pAddEvent->getName(), pGetEvent->getName());

   // close (implicit) and delete the queue
   delete pMsgQueue;
   pMsgQueue = nullptr;
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTQueueImplForSharedPtr, test_Queue )
{
   Queue<int> queue( "MyTestQueue", 5 );

   queue.addElement( 1 );
   queue.addElement( 2 );
   queue.addElement( 3 );

   int a = 0;
   int b = 0;
   int c = 0;

   queue.getElement( a );
   queue.getElement( b );
   queue.getElement( c );

   // int d = 0;
   // queue.pop(d); // should block

   queue.close();
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTQueueImplForSharedPtr, test_QueueWithSharedPtr )
{
   Queue<std::shared_ptr<ukernel::Event>> pMsgQueue( "MyTestQueue", 5 );

   // add one element
   std::shared_ptr<Event> pAddEvent { std::make_shared<Event>( std::string( "MyTestEvent" ), nullptr ) };

   pMsgQueue.addElement( pAddEvent );

   // get size
   EXPECT_EQ( 1U, pMsgQueue.getSize() );

   pAddEvent.reset();

   // get the element
   std::shared_ptr<Event> pGetEvent { std::make_shared<Event>( std::string( "emptyEvent" ), nullptr ) };

   ASSERT_EQ( DIA_SUCCESS, pMsgQueue.getElement( pGetEvent ) );
   // std::string name1 = pAddEvent->getName();
   std::string name2 = pGetEvent->getName();
   // EXPECT_EQ( pAddEvent->getName(), pGetEvent->getName());
}

//-----------------------------------------------------------------------------

// success criterion is that this test doesn't produce a deadlock
TEST_F( dia_UTQueueImplForSharedPtr, test_QueueStresstest )
{
   constexpr uint32_t numberOfThreads { 20 };
   constexpr uint32_t numberOfLoops { 10 };

   std::vector<std::thread> producers, consumers;
   Queue<int32_t>           queue { "MyTestQueue", 5 };
   std::atomic<int>         x { 0 };

   // Create producers.
   for( uint32_t producerThreadId { 0 }; producerThreadId < numberOfThreads; ++producerThreadId )
   {
      producers.push_back( std::thread( [&, producerThreadId]()
            {
               for( uint32_t indexOfCurrentAddElement{ 0 }; indexOfCurrentAddElement < numberOfLoops; ++indexOfCurrentAddElement )
               {
                  uint32_t const value = producerThreadId * numberOfThreads + indexOfCurrentAddElement;
                  DIA_TR_INF( "THREAD #%d addElement %d", producerThreadId, value );
                  queue.addElement( value );
               }
            } ) );
   }

   // Create consumers.
   for( uint32_t consumerThreadId { numberOfThreads }; consumerThreadId < ( 2 * numberOfThreads ); ++consumerThreadId )
   {
      consumers.push_back( std::thread( [&, consumerThreadId]()
            {
               int32_t value{ -1 };
               tDiaResult result = DIA_SUCCESS;

               while( ( result = queue.getElement( value ) ) != DIA_FAILED )
               {
                  DIA_TR_INF( "THREAD #%d got %d", consumerThreadId, value );
               }
               DIA_TR_INF( "THREAD #%d is done", consumerThreadId );
            } ) );
   }

   // Wait for producers.
   DIA_TR_INF( "Closing Queue." );

   for( auto& t : producers )
   {
      t.join();
   }

   // Close queue.
   DIA_TR_INF( "Closing Queue." );
   queue.close();
   // Wait for consumers.
   DIA_TR_INF( "Waiting for consumers..." );

   for( auto& t : consumers )
   {
      t.join();
   }
}

} // namespace ukernel

} // namespace dia
