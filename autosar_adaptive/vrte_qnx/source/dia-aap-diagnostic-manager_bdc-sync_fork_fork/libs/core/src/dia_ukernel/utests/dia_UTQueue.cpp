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
// project headers
#include <dia_core.h>
#include <dia_ActiveObject.h>
#include <dia_CondVar.h>
#include <dia_Queue.h>
#include <dia_Event.h>
#include <dia_DiagSession.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

// C++ standard library headers
#include <limits.h>
#include <iostream>
#include <thread>
#include <atomic>


using namespace ::testing;

#define DIA_C_CONDVAR_SIGNAL_THREAD_STARTED   DIA_C_CONDVAR_EVENT_01

namespace dia {

namespace ukernel {

// ------------------------------------------------------------------------------------------------

class UTQueueImplForSharedPtr
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;
};

// ------------------------------------------------------------------------------------------------

void UTQueueImplForSharedPtr::SetUp()
{
}

// ------------------------------------------------------------------------------------------------

void UTQueueImplForSharedPtr::TearDown()
{
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTQueueImplForSharedPtr, addAndGetElementAsSharedPointer )
{
   // generate a message queue
   std::string                    queueName { "/test_queue" };
   Queue<std::shared_ptr<Event>>* msgQueue_p = new Queue<std::shared_ptr<Event>>( queueName, 10U );

   ASSERT_NE( nullptr, msgQueue_p );

   // open the queue
   msgQueue_p->open();

   // add one element
   std::shared_ptr<Event> addEvent_sp { std::make_shared<Event>( std::string( "MyTestEvent" ), nullptr ) };

   EXPECT_EQ( DIA_SUCCESS, msgQueue_p->addElement( addEvent_sp ) );

   // get size
   EXPECT_EQ( 1U, msgQueue_p->getSize() );

   addEvent_sp.reset();

   // get the element
   std::shared_ptr<Event> getEvent_sp { std::make_shared<Event>( std::string( "emptyEvent" ), nullptr ) };

   ASSERT_EQ( DIA_SUCCESS, msgQueue_p->getElement( getEvent_sp ) );
   std::string name2 { getEvent_sp->getName() };

   // close (implicit) and delete the queue
   delete msgQueue_p;
   msgQueue_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTQueueImplForSharedPtr, test_Queue )
{
   Queue<int> queue( "MyTestQueue", 5U );

   int a0 { 1 };
   int b0 { 2 };
   int c0 { 3 };

   EXPECT_EQ( DIA_SUCCESS, queue.addElement( a0 ) );
   EXPECT_EQ( DIA_SUCCESS, queue.addElement( b0 ) );
   EXPECT_EQ( DIA_SUCCESS, queue.addElement( c0 ) );

   int a1 { 0 };
   int b1 { 0 };
   int c1 { 0 };

   EXPECT_EQ( DIA_SUCCESS, queue.getElement( a1 ) );
   EXPECT_EQ( a0, a1 );
   EXPECT_EQ( DIA_SUCCESS, queue.getElement( b1 ) );
   EXPECT_EQ( b0, b1 );
   EXPECT_EQ( DIA_SUCCESS, queue.getElement( c1 ) );
   EXPECT_EQ( c0, c1 );

   queue.close();
}

// ------------------------------------------------------------------------------------------------
TEST_F( UTQueueImplForSharedPtr, test_QueueAddVectorOfElements )
{
   Queue<int> queue( "MyTestQueue", 5U );

   int a0 { 1 };
   int b0 { 2 };
   int c0 { 3 };

   std::vector<int> vec { a0, b0, c0 };

   EXPECT_EQ( DIA_SUCCESS, queue.addVectorOfElements( vec ) );

   int a1 { 0 };
   int b1 { 0 };
   int c1 { 0 };

   EXPECT_EQ( DIA_SUCCESS, queue.getElement( a1 ) );
   EXPECT_EQ( a0, a1 );
   EXPECT_EQ( DIA_SUCCESS, queue.getElement( b1 ) );
   EXPECT_EQ( b0, b1 );
   EXPECT_EQ( DIA_SUCCESS, queue.getElement( c1 ) );
   EXPECT_EQ( c0, c1 );

   queue.close();
}

// ------------------------------------------------------------------------------------------------
TEST_F( UTQueueImplForSharedPtr, test_QueueAddVectorOfElementsToTooSmallQueue )
{
   Queue<int> queue( "MyTestQueue", 2U );

   int a0 { 1 };
   int b0 { 2 };
   int c0 { 3 };

   std::vector<int> vec { a0, b0, c0 };

   EXPECT_EQ( DIA_FAILED, queue.addVectorOfElements( vec ) );

   EXPECT_EQ( 0, queue.getSize() );

   queue.close();

   int a1 { 12345 };

   EXPECT_EQ( DIA_FAILED, queue.getElement( a1 ) );
   EXPECT_EQ( 12345, a1 );
}

// ------------------------------------------------------------------------------------------------
TEST_F( UTQueueImplForSharedPtr, test_QueueAddVectorOfElementsToCurrentlyTooSmallQueue )
{
   constexpr uint32_t numberOfThreads { 2U };

   std::vector<std::thread> producers, consumers;
   Queue<uint32_t>          queue { "MyTestQueue", 4U };

   std::vector<uint32_t> vec1 { 1U, 2U, 3U };
   std::vector<uint32_t> vec2 { 4U, 5U, 6U };
   std::vector<uint32_t> vec3 { 7U, 8U, 9U };

   // Create producers.
   for( uint32_t producerThreadId { 0U }; producerThreadId < numberOfThreads; ++producerThreadId )
   {
      producers.push_back( std::thread( [&, producerThreadId]()
            {
               DIA_TR_INF( "add first vec for thread %d", producerThreadId );
               queue.addVectorOfElements( vec1 );
               DIA_TR_INF( "add second vec for thread %d", producerThreadId );
               queue.addVectorOfElements( vec2 );
               DIA_TR_INF( "add third vec for thread %d", producerThreadId );
               queue.addVectorOfElements( vec3 );
            } ) );
   }

   // Create consumers.
   for( uint32_t consumerThreadId { numberOfThreads }; consumerThreadId < ( 2U * numberOfThreads ); ++consumerThreadId )
   {
      consumers.push_back( std::thread( [&, consumerThreadId]()
            {
               uint32_t value{ 0U };
               tDiaResult result { DIA_SUCCESS };

               while( ( result = queue.getElement( value ) ) != DIA_FAILED )
               {
                  DIA_TR_INF( "THREAD #%u got %u", consumerThreadId, value );
               }
               DIA_TR_INF( "THREAD #%u is done", consumerThreadId );
            } ) );
   }

   // Wait for producers.
   DIA_TR_INF( "Closing Queue." );

   for( auto& t : producers )
   {
      t.join();
   }

   // Close queue.
   DIA_TR_INF( "Closing Queue with size %u", queue.getSize() );
   queue.close();
   // Wait for consumers.
   DIA_TR_INF( "Waiting for consumers..." );

   for( auto& t : consumers )
   {
      DIA_TR_INF( "Queue has size %u", queue.getSize() );
      t.join();
   }
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTQueueImplForSharedPtr, test_QueueAddVectorOfElementsAtBeginToCurrentlyTooSmallQueue )
{
   constexpr uint32_t numberOfThreads { 2U };

   std::vector<std::thread> producers, consumers;
   Queue<uint32_t>          queue { "MyTestQueue", 4U };

   std::vector<uint32_t> vec1 { 1U, 2U, 3U };
   std::vector<uint32_t> vec2 { 4U, 5U, 6U };
   std::vector<uint32_t> vec3 { 7U, 8U, 9U };

   // Create producers.
   for( uint32_t producerThreadId { 0U }; producerThreadId < numberOfThreads; ++producerThreadId )
   {
      producers.push_back( std::thread( [&, producerThreadId]()
            {
               DIA_TR_INF( "add first vec for thread %u", producerThreadId );
               queue.addVectorOfElements( vec1, true );
               DIA_TR_INF( "add second vec for thread %u", producerThreadId );
               queue.addVectorOfElements( vec2, true );
               DIA_TR_INF( "add third vec for thread %u", producerThreadId );
               queue.addVectorOfElements( vec3, true );
            } ) );
   }

   // Create consumers.
   for( uint32_t consumerThreadId { numberOfThreads }; consumerThreadId < ( 2U * numberOfThreads ); ++consumerThreadId )
   {
      consumers.push_back( std::thread( [&, consumerThreadId]()
            {
               uint32_t value{ 0U };
               tDiaResult result { DIA_SUCCESS };

               while( ( result = queue.getElement( value ) ) != DIA_FAILED )
               {
                  DIA_TR_INF( "THREAD #%u got %u", consumerThreadId, value );
               }
               DIA_TR_INF( "THREAD #%u is done", consumerThreadId );
            } ) );
   }

   // Wait for producers.
   DIA_TR_INF( "Closing Queue." );

   for( auto& t : producers )
   {
      t.join();
   }

   // Close queue.
   DIA_TR_INF( "Closing Queue with size %u", queue.getSize() );
   queue.close();
   // Wait for consumers.
   DIA_TR_INF( "Waiting for consumers..." );

   for( auto& t : consumers )
   {
      DIA_TR_INF( "Queue has size %u", queue.getSize() );
      t.join();
   }
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTQueueImplForSharedPtr, test_QueueAddVectorOfSharedPointers )
{
   Queue<std::shared_ptr<int>> queue( "MyTestQueue", 5U );

   std::shared_ptr<int> a0_sp { std::make_shared<int>( 1 ) };
   std::shared_ptr<int> b0_sp { std::make_shared<int>( 2 ) };
   std::shared_ptr<int> c0_sp { std::make_shared<int>( 3 ) };

   std::vector<std::shared_ptr<int>> vec { a0_sp, b0_sp, c0_sp };

   queue.addVectorOfElements( vec );

   std::shared_ptr<int> a1_sp { nullptr };
   std::shared_ptr<int> b1_sp { nullptr };
   std::shared_ptr<int> c1_sp { nullptr };

   queue.getElement( a1_sp );
   EXPECT_EQ( a0_sp, a1_sp );
   queue.getElement( b1_sp );
   EXPECT_EQ( b0_sp, b1_sp );
   queue.getElement( c1_sp );
   EXPECT_EQ( c0_sp, c1_sp );

   queue.close();
}


// ------------------------------------------------------------------------------------------------

TEST_F( UTQueueImplForSharedPtr, test_QueueFront )
{
   Queue<int> queue( "MyTestQueue", 5U );

   int a0 { 1 };
   int b0 { 2 };
   int c0 { 3 };

   queue.addElement( a0, true );
   queue.addElement( b0, true );
   queue.addElement( c0, true );

   // | #0 | #1 | #2 |
   // +----+----+----+
   // | c0 | b0 | a0 |

   int c1 { 0 };
   int b1 { 0 };
   int a1 { 0 };

   queue.getElement( c1 );
   EXPECT_EQ( c0, c1 );
   queue.getElement( b1 );
   EXPECT_EQ( b0, b1 );
   queue.getElement( a1 );
   EXPECT_EQ( a0, a1 );

   queue.close();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTQueueImplForSharedPtr, test_QueueFrontWithVector )
{
   Queue<int> queue( "MyTestQueue", 5U );

   int a0 { 99 };

   queue.addElement( a0 );
   // | #0 |
   // +----+
   // | a0 |

   int              b0 { 1 };
   int              c0 { 2 };
   int              d0 { 3 };
   std::vector<int> vec { b0, c0, d0 };

   queue.addVectorOfElements( vec, true );
   // | #0 | #1 | #2 | #3 |
   // +----+----+----+----+
   // | b0 | c0 | d0 | a0 |

   int a1 { 0 };
   int b1 { 0 };
   int c1 { 0 };
   int d1 { 0 };

   queue.getElement( b1 );
   EXPECT_EQ( b0, b1 );
   queue.getElement( c1 );
   EXPECT_EQ( c0, c1 );
   queue.getElement( d1 );
   EXPECT_EQ( d0, d1 );
   queue.getElement( a1 );
   EXPECT_EQ( a0, a1 );

   queue.close();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTQueueImplForSharedPtr, test_QueueWithSharedPtr )
{
   Queue<std::shared_ptr<ukernel::Event>> msgQueue( "MyTestQueue", 5U );

   // add one element
   std::shared_ptr<Event> addEvent_sp { std::make_shared<Event>( std::string( "MyTestEvent" ), nullptr ) };

   msgQueue.addElement( addEvent_sp );

   // get size
   EXPECT_EQ( 1U, msgQueue.getSize() );

   addEvent_sp.reset();

   // get the element
   std::shared_ptr<Event> getEvent_sp { std::make_shared<Event>( std::string( "emptyEvent" ), nullptr ) };

   ASSERT_EQ( DIA_SUCCESS, msgQueue.getElement( getEvent_sp ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTQueueImplForSharedPtr, test_QueueWithSharedPtrRemove )
{
   Queue<std::shared_ptr<ukernel::Event>> msgQueue( "MyTestQueue", 10U );

   // add elements (we will use the name as key for removing call later)
   std::shared_ptr<Event> event01_sp { std::make_shared<Event>( std::string( "MyTestEvent_1" ), nullptr ) };
   std::shared_ptr<Event> event02_sp { std::make_shared<Event>( std::string( "MyTestEvent_2" ), nullptr ) };
   std::shared_ptr<Event> event03_sp { std::make_shared<Event>( std::string( "MyTestEvent_1" ), nullptr ) };
   std::shared_ptr<Event> event04_sp { std::make_shared<Event>( std::string( "MyTestEvent_3" ), nullptr ) };
   std::shared_ptr<Event> event05_sp { std::make_shared<Event>( std::string( "MyTestEvent_1" ), nullptr ) };
   std::shared_ptr<Event> event06_sp { std::make_shared<Event>( std::string( "MyTestEvent_4" ), nullptr ) };
   std::shared_ptr<Event> event07_sp { std::make_shared<Event>( std::string( "MyTestEvent_1" ), nullptr ) };

   msgQueue.addElement( event01_sp );
   msgQueue.addElement( event02_sp );
   msgQueue.addElement( event03_sp );
   msgQueue.addElement( event04_sp );
   msgQueue.addElement( event05_sp );
   msgQueue.addElement( event06_sp );
   msgQueue.addElement( event07_sp );

   // get size
   EXPECT_EQ( 7U, msgQueue.getSize() );

   event01_sp.reset();
   event02_sp.reset();
   event03_sp.reset();
   event04_sp.reset();
   event05_sp.reset();
   event06_sp.reset();
   event07_sp.reset();

   auto lambda1 = [] (std::shared_ptr<Event> f_element) -> bool
                  {
                     if( std::string( "MyTestEvent_NotAvailable" ) == f_element->getName() )
                     {
                        return true;
                     }

                     return false;
                  };
   auto lambda2 = [] (std::shared_ptr<Event> f_element) -> bool
                  {
                     if( std::string( "MyTestEvent_2" ) == f_element->getName() )
                     {
                        return true;
                     }

                     return false;
                  };
   auto lambda3 = [] (std::shared_ptr<Event> f_element) -> bool
                  {
                     if( std::string( "MyTestEvent_1" ) == f_element->getName() )
                     {
                        return true;
                     }

                     return false;
                  };

   // will not remove an element
   EXPECT_EQ( DIA_E_NOT_FOUND, msgQueue.removeElements( lambda1 ) );
   EXPECT_EQ( 7U, msgQueue.getSize() );
   // will remove a single element
   EXPECT_EQ( DIA_SUCCESS, msgQueue.removeElements( lambda2 ) );
   EXPECT_EQ( 6U, msgQueue.getSize() );
   // will not remove an element
   EXPECT_EQ( DIA_E_NOT_FOUND, msgQueue.removeElements( lambda2 ) );
   EXPECT_EQ( 6U, msgQueue.getSize() );
   // will remove 4 elements
   EXPECT_EQ( DIA_SUCCESS, msgQueue.removeElements( lambda3 ) );
   EXPECT_EQ( 2U, msgQueue.getSize() );

   // get the element
   auto getEvent_sp = std::make_shared<Event>( std::string( "emptyEvent" ), nullptr );

   ASSERT_EQ( DIA_SUCCESS, msgQueue.getElement( getEvent_sp ) );
   EXPECT_EQ( "MyTestEvent_3", getEvent_sp->getName() );

   ASSERT_EQ( DIA_SUCCESS, msgQueue.getElement( getEvent_sp ) );
   EXPECT_EQ( "MyTestEvent_4", getEvent_sp->getName() );
}

// ------------------------------------------------------------------------------------------------

// success criterion is that this test doesn't produce a deadlock
TEST_F( UTQueueImplForSharedPtr, test_QueueStressTest )
{
   constexpr uint32_t numberOfThreads { 20U };
   constexpr uint32_t numberOfLoops { 10U };

   std::vector<std::thread> producers, consumers;
   Queue<uint32_t>          queue { "MyTestQueue", 5U };

   // Create producers.
   for( uint32_t producerThreadId { 0U }; producerThreadId < numberOfThreads; ++producerThreadId )
   {
      producers.push_back( std::thread( [&, producerThreadId]()
            {
               for( uint32_t indexOfCurrentAddElement{ 0U }; indexOfCurrentAddElement < numberOfLoops; ++indexOfCurrentAddElement )
               {
                  uint32_t value { producerThreadId* numberOfThreads + indexOfCurrentAddElement };
                  DIA_TR_INF( "THREAD #%u addElement %u", producerThreadId, value );
                  queue.addElement( value );
               }
            } ) );
   }

   // Create consumers.
   for( uint32_t consumerThreadId { numberOfThreads }; consumerThreadId < ( 2U * numberOfThreads ); ++consumerThreadId )
   {
      consumers.push_back( std::thread( [&, consumerThreadId]()
            {
               uint32_t value{ 0U };
               tDiaResult result { DIA_SUCCESS };

               while( ( result = queue.getElement( value ) ) != DIA_FAILED )
               {
                  DIA_TR_INF( "THREAD #%u got %u", consumerThreadId, value );
               }
               DIA_TR_INF( "THREAD #%u is done", consumerThreadId );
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

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
