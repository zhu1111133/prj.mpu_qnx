/*!
 * \file
 *
 * \brief      Unit tests for class dia::ThreadMonitor
 *
 * \details    Unit tests for class dia::ThreadMonitor without usage of a Mock-Class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include <limits.h>

#include <dia_ThreadMonitor.h>
#include <dia_CondVar.h>
#include "gtest/gtest.h"

#include <unistd.h>
#include <pthread.h>

using namespace ::testing;

namespace dia {

namespace ukernel {

class UTThreadMonitorNoMock
   : public ::testing::Test
{
public:
   void SetUp() override
   {
   }

   void TearDown() override
   {
   }
};

//-----------------------------------------------------------------------------

TEST_F( UTThreadMonitorNoMock, test_getInstance )
{
   ThreadMonitor* threadMonitor_p { ThreadMonitor::createInstance() };

   ASSERT_NE( nullptr, threadMonitor_p->getInstance() );
   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->tearDown() );
   ThreadMonitor::shutdownInstance();
   EXPECT_EQ( nullptr, threadMonitor_p->getInstance() );

   // cleanup because following tests expect that threadMonitor is available
   EXPECT_NE( nullptr, threadMonitor_p->createInstance() );
}

// -----------------------------------------------------------------------------

// This test is to cover the case that the ThreadMonitor will be deleted a 2nd time
TEST_F( UTThreadMonitorNoMock, test_deleteInstance_ErrorAlreadyDeleted )
{
   ThreadMonitor* threadMonitor_p { ThreadMonitor::createInstance() };

   ASSERT_NE( nullptr, threadMonitor_p->getInstance() );
   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->tearDown() );
   ThreadMonitor::shutdownInstance();

   ThreadMonitor::deleteInstance(); // no error because of void method but the else case of the condition should be covered

   // cleanup because following tests expect that threadMonitor is available
   EXPECT_NE( nullptr, threadMonitor_p->createInstance() );
}

//-----------------------------------------------------------------------------

TEST_F( UTThreadMonitorNoMock, test_setup )
{
   ThreadMonitor* threadMonitor_p { ThreadMonitor::createInstance() };

   ASSERT_NE( nullptr, threadMonitor_p );
   ASSERT_NE( nullptr, threadMonitor_p->getInstance() );
   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->setup() );
   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->setup() ); // 2nd time for coverage of internal branch

   EXPECT_TRUE( threadMonitor_p->isSetup() );

   // cleanup because following tests expect that threadMonitor is available
   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->tearDown() );
   ThreadMonitor::shutdownInstance();
   EXPECT_EQ( nullptr, threadMonitor_p->getInstance() );
   EXPECT_NE( nullptr, threadMonitor_p->createInstance() );
}

//-----------------------------------------------------------------------------

TEST_F( UTThreadMonitorNoMock, test_registerThread )
{
   ThreadMonitor* threadMonitor_p { ThreadMonitor::createInstance() };

   ASSERT_NE( nullptr, threadMonitor_p );
   ASSERT_NE( nullptr, threadMonitor_p->getInstance() );
   EXPECT_TRUE( threadMonitor_p->isSetup() );
   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->setup() );
   EXPECT_TRUE( threadMonitor_p->isSetup() );
   EXPECT_EQ( 0U, threadMonitor_p->getNumberOfRegisteredThreads() );
   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->registerThread( "MyThread" ) );

   EXPECT_EQ( 1U, threadMonitor_p->getNumberOfRegisteredThreads() );

   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->unregisterThread( "MyThread" ) );
   EXPECT_EQ( 0U, threadMonitor_p->getNumberOfRegisteredThreads() );

   // cleanup because following tests expect that threadMonitor is available
   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->tearDown() );
   ThreadMonitor::shutdownInstance();
   EXPECT_EQ( nullptr, threadMonitor_p->getInstance() );
   EXPECT_NE( nullptr, threadMonitor_p->createInstance() );
}

//-----------------------------------------------------------------------------

TEST_F( UTThreadMonitorNoMock, test_registerThreadWithShortName )
{
   ThreadMonitor* threadMonitor_p { ThreadMonitor::createInstance() };

   ASSERT_NE( nullptr, threadMonitor_p );
   ASSERT_NE( nullptr, threadMonitor_p->getInstance() );
   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->setup() );
   EXPECT_EQ( 0U, threadMonitor_p->getNumberOfRegisteredThreads() );
   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->registerThread( "MyThreadWithShortName", "MyThreadShortName" ) );
   EXPECT_EQ( 1U, threadMonitor_p->getNumberOfRegisteredThreads() );
   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->unregisterThread( "MyThreadWithShortName" ) );
   EXPECT_EQ( 0U, threadMonitor_p->getNumberOfRegisteredThreads() );

   // cleanup because following tests expect that threadMonitor is available
   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->tearDown() );
   ThreadMonitor::shutdownInstance();
   EXPECT_EQ( nullptr, threadMonitor_p->getInstance() );
   EXPECT_NE( nullptr, threadMonitor_p->createInstance() );
}

//-----------------------------------------------------------------------------

TEST_F( UTThreadMonitorNoMock, test_registerThreadGlobalFunction )
{
   ThreadMonitor* threadMonitor_p { ThreadMonitor::createInstance() };

   ASSERT_NE( nullptr, threadMonitor_p );
   ASSERT_NE( nullptr, threadMonitor_p->getInstance() );
   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->setup() );
   ASSERT_EQ( DIA_SUCCESS, registerThread( "MyThreadGlobalFunction" ) );
   ASSERT_EQ( DIA_SUCCESS, registerThread( "MyThreadWithShortName", "MyThreadShortName" ) );
   EXPECT_EQ( 2U, threadMonitor_p->getNumberOfRegisteredThreads() );

   ASSERT_EQ( DIA_SUCCESS, unregisterThread( "MyThreadWithShortName" ) );
   ASSERT_EQ( DIA_SUCCESS, unregisterThread() );

   // cleanup because following tests expect that threadMonitor is available
   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->tearDown() );
   ThreadMonitor::shutdownInstance();
   EXPECT_EQ( nullptr, threadMonitor_p->getInstance() );
   EXPECT_NE( nullptr, threadMonitor_p->createInstance() );
}

// -----------------------------------------------------------------------------

TEST_F( UTThreadMonitorNoMock, test_registerThreadWithShortNameSecondTime )
{
   ThreadMonitor* threadMonitor_p { ThreadMonitor::createInstance() };

   ASSERT_NE( nullptr, threadMonitor_p );
   ASSERT_NE( nullptr, threadMonitor_p->getInstance() );
   EXPECT_TRUE( threadMonitor_p->isSetup() );
   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->setup() );
   EXPECT_TRUE( threadMonitor_p->isSetup() );
   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->registerThread( "MyThreadWithShortName", "MyThreadShortName" ) );

   // already registered version 1
   EXPECT_EQ( DIA_E_THREAD_ALREADY_REGISTERED, threadMonitor_p->registerThread( "MyThreadWithShortName", "MyThreadShortName" ) );
   // already registered version 2
   EXPECT_EQ( DIA_E_THREAD_ALREADY_REGISTERED, registerThread( "MyThreadWithShortName", "MyThreadShortName" ) );
   EXPECT_EQ( 1U, threadMonitor_p->getNumberOfRegisteredThreads() );

   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->unregisterThread( "MyThreadWithShortName" ) );

   // already unregistered version 1
   EXPECT_EQ( DIA_FAILED, threadMonitor_p->unregisterThread( "MyThreadWithShortName" ) );

   // already unregistered version 2
   EXPECT_EQ( DIA_FAILED, unregisterThread( "MyThreadWithShortName" ) );

   // cleanup because following tests expect that threadMonitor is available
   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->tearDown() );
   ThreadMonitor::shutdownInstance();
   EXPECT_EQ( nullptr, threadMonitor_p->getInstance() );
   EXPECT_NE( nullptr, threadMonitor_p->createInstance() );
}


//-----------------------------------------------------------------------------

TEST_F( UTThreadMonitorNoMock, test_unregisterThreadWithoutName )
{
   ThreadMonitor* threadMonitor_p { ThreadMonitor::createInstance() };

   ASSERT_NE( nullptr, threadMonitor_p );
   ASSERT_NE( nullptr, threadMonitor_p->getInstance() );
   EXPECT_TRUE( threadMonitor_p->isSetup() );
   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->setup() );
   EXPECT_TRUE( threadMonitor_p->isSetup() );
   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->registerThread( "MyThread" ) );
   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->unregisterThread() );

   // cleanup because following tests expect that threadMonitor is available
   ASSERT_EQ( DIA_SUCCESS, threadMonitor_p->tearDown() );
   ThreadMonitor::shutdownInstance();
   EXPECT_EQ( nullptr, threadMonitor_p->getInstance() );
   EXPECT_NE( nullptr, threadMonitor_p->createInstance() );
}

} // namespace ukernel

} // namespace dia}
