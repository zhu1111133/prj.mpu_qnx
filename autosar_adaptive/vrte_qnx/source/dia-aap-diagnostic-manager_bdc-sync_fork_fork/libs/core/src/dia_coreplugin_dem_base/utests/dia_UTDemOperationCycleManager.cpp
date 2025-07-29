/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h"

#include <dia_MockDemOperationCycle.h>
#include <dia_MockDemOperationCycleManager.h>
#include <dia_MockDemEventMemory.h>
#include <dia_MockDemEventMemoryConfiguration.h>
#include <dia_MockDemEventRecord.h>

#include <interfaces/dia_IMockDemOperationCycleListener.h>

#include "dia_InterfaceManager.h"
#include <interfaces/dia_MockIDem.h>

namespace dia {

namespace dem {

class UTDemOperationCycleManager
   : public ::testing::Test,
     public IMockDemOperationCycleListener
{
public:
   UTDemOperationCycleManager()
   {
      mTestObj = getInstanceOfDemOperationCycleManager();
      assert( nullptr != mTestObj );
   }

   ~UTDemOperationCycleManager()
   {
      mTestObj->resetInstance();
      releaseInstanceOfDemOperationCycleManager();
      mTestObj = nullptr;
   }

protected:
   void SetUp() override;
   void TearDown() override;

protected:
   DemOperationCycleManager* mTestObj = nullptr;
};


void UTDemOperationCycleManager::SetUp()
{
}

void UTDemOperationCycleManager::TearDown()
{
}

//! Add a new Operation Cycle (Operation Cycle should be added)
//!
TEST_F( UTDemOperationCycleManager, addOperationCycle )
{
   std::shared_ptr<DemOperationCycle> tmp;

   tmp = std::make_shared<DemOperationCycle>( "Test1" );

   ASSERT_EQ( DIA_SUCCESS, mTestObj->addOperationCycle( tmp ) );
   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );
}

//! Add a new Operation Cycle (Operation Cycle should be added)
//!
TEST_F( UTDemOperationCycleManager, addOperationCycleWithNumID )
{
   std::shared_ptr<DemOperationCycle> tmp;

   tmp = std::make_shared<DemOperationCycle>( 12 );

   ASSERT_EQ( DIA_SUCCESS, mTestObj->addOperationCycle( tmp ) );
   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );
}

//! Add a new empty/nullptr Operation Cycle (Operation Cycle should not be added)
//!
TEST_F( UTDemOperationCycleManager, add_nullptrOperationCycle )
{
   std::shared_ptr<DemOperationCycle> tmp = nullptr;

   ASSERT_EQ( DIA_FAILED, mTestObj->addOperationCycle( tmp ) );
   ASSERT_EQ( 0U, mTestObj->getNumberOfOperationCycles() );
}

//! Add a the same Operation Cycle twice (only one Operation Cycle should be added)
//!
TEST_F( UTDemOperationCycleManager, addOperationCycleTwice )
{
   std::shared_ptr<DemOperationCycle> tmp;

   tmp = std::make_shared<DemOperationCycle>( "Test1" );

   ASSERT_EQ( DIA_SUCCESS, mTestObj->addOperationCycle( tmp ) );
   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );
   ASSERT_EQ( DIA_E_ALREADY_EXISTS, mTestObj->addOperationCycle( tmp ) );
   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );
}

//! Add two Operation Cycles (2 Operation Cycles should be added)
//!
TEST_F( UTDemOperationCycleManager, addTwoOperationCycles )
{
   std::shared_ptr<DemOperationCycle> tmp;

   tmp = std::make_shared<DemOperationCycle>( "Test1" );

   std::shared_ptr<DemOperationCycle> tmp2;

   tmp2 = std::make_shared<DemOperationCycle>( "Test2" );

   ASSERT_EQ( DIA_SUCCESS, mTestObj->addOperationCycle( tmp ) );
   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->addOperationCycle( tmp2 ) );
   ASSERT_EQ( 2U, mTestObj->getNumberOfOperationCycles() );
}

//! Remove an Operation Cycle from an empty set (should not work)
//!
TEST_F( UTDemOperationCycleManager, removeOperationCycle_fromEmptySet )
{
   ASSERT_EQ( 0U, mTestObj->getNumberOfOperationCycles() );
   ASSERT_EQ( DIA_FAILED, mTestObj->removeOperationCycle( 5 ) );
   ASSERT_EQ( 0U, mTestObj->getNumberOfOperationCycles() );
}

//! Add and remove an Operation Cycle from an empty set
//!
TEST_F( UTDemOperationCycleManager, andAndRemoveOperationCycle_1 )
{
   std::shared_ptr<DemOperationCycle> tmp;

   tmp = std::make_shared<DemOperationCycle>( "Test1" );
   ASSERT_NE( nullptr, tmp );

   ASSERT_EQ( DIA_SUCCESS, mTestObj->addOperationCycle( tmp ) );
   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );

   ASSERT_EQ( DIA_SUCCESS, mTestObj->removeOperationCycle( tmp->getUID() ) );
   ASSERT_EQ( 0U, mTestObj->getNumberOfOperationCycles() );
}

//! Add an Operation Cycle and remove an non existing one
//!
TEST_F( UTDemOperationCycleManager, andAndRemoveOperationCycle_2 )
{
   std::shared_ptr<DemOperationCycle> tmp;

   tmp = std::make_shared<DemOperationCycle>( "Test1" );

   ASSERT_EQ( DIA_SUCCESS, mTestObj->addOperationCycle( tmp ) );
   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );

   ASSERT_EQ( DIA_FAILED, mTestObj->removeOperationCycle( 42 ) );
   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );
}

//! Add an Operation Cycle and start -> stop this operation cycle
//!
TEST_F( UTDemOperationCycleManager, startStopOperationCycle )
{
   std::shared_ptr<DemOperationCycle> tmp;

   tmp = std::make_shared<DemOperationCycle>( "Test1" );
   ASSERT_NE( nullptr, tmp );

   ASSERT_EQ( DIA_SUCCESS, mTestObj->addOperationCycle( tmp ) );
   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );

   ukernel::MockIDem demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );

   ASSERT_EQ( DIA_SUCCESS, mTestObj->operationCycleStart( tmp->getUID() ) );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->operationCycleEnd( tmp->getUID() ) );

   // cleanup
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

//! Add an Operation Cycle and start -> stop this operation cycle multiple times
//!
TEST_F( UTDemOperationCycleManager, startStopOperationCycleMultipleTimes )
{
   std::shared_ptr<DemOperationCycle> tmp;

   tmp = std::make_shared<DemOperationCycle>( "Test1" );
   ASSERT_NE( nullptr, tmp );

   ASSERT_EQ( DIA_SUCCESS, mTestObj->addOperationCycle( tmp ) );
   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );

   ukernel::MockIDem demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->operationCycleStart( tmp->getUID() ) );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->operationCycleEnd( tmp->getUID() ) );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->operationCycleEnd( tmp->getUID() ) );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->operationCycleEnd( tmp->getUID() ) );

   // cleanup
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

//! Add an Operation Cycle and start this Operation Cycle multiple times and stop them
//!
TEST_F( UTDemOperationCycleManager, startOperationCycleMultipleTimes )
{
   std::shared_ptr<DemOperationCycle> tmp;

   tmp = std::make_shared<DemOperationCycle>( "Test1" );
   ASSERT_NE( nullptr, tmp );

   ASSERT_EQ( DIA_SUCCESS, mTestObj->addOperationCycle( tmp ) );
   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );

   ukernel::MockIDem demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->operationCycleStart( tmp->getUID() ) );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->operationCycleStart( tmp->getUID() ) );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->operationCycleStart( tmp->getUID() ) );
   mTestObj->handleOperationCycleStart( tmp->getUID() );
   mTestObj->handleOperationCycleStart( tmp->getUID() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->operationCycleEnd( tmp->getUID() ) );

   // cleanup
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

//! Add an Operation Cycle (autostart enabled)
//!
TEST_F( UTDemOperationCycleManager, addAutostartOperationCycle )
{
   std::shared_ptr<DemOperationCycle> tmp;

   tmp = std::make_shared<DemOperationCycle>( "Test1", true );

   ASSERT_EQ( DIA_SUCCESS, mTestObj->addOperationCycle( tmp ) );
   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );
}

//! Add an Operation Cycle (autostart enabled) and start them again
//!
TEST_F( UTDemOperationCycleManager, addAutostartOperationCycleAndStartAgain )
{
   std::shared_ptr<DemOperationCycle> tmp;

   tmp = std::make_shared<DemOperationCycle>( "Test1", true );
   ASSERT_NE( nullptr, tmp );

   ukernel::MockIDem demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );

   ASSERT_EQ( DIA_SUCCESS, mTestObj->addOperationCycle( tmp ) );
   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );
   // now we start the operation cycle which is already started (autostart)
   //    --> first end and then start operation cycle again

   ASSERT_EQ( DIA_SUCCESS, mTestObj->operationCycleStart( tmp->getUID() ) );
   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );

   // cleanup
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

//! Add an Operation Cycle (autoended enabled)
//!
TEST_F( UTDemOperationCycleManager, addAutoendOperationCycle )
{
   std::shared_ptr<DemOperationCycle> tmp;

   tmp = std::make_shared<DemOperationCycle>( "Test1", false, true );
   ASSERT_NE( nullptr, tmp );

   ASSERT_EQ( DIA_SUCCESS, mTestObj->addOperationCycle( tmp ) );
   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );
}

//! Add an Operation Cycle (autoended enabled) start this operation cycle, should end automatically
//!
TEST_F( UTDemOperationCycleManager, addAutoendOperationCycleAndStart )
{
   std::shared_ptr<DemOperationCycle> tmp;

   tmp = std::make_shared<DemOperationCycle>( "Test1", false, true );
   ASSERT_NE( nullptr, tmp );

   ASSERT_EQ( DIA_SUCCESS, mTestObj->addOperationCycle( tmp ) );
   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );

   ukernel::MockIDem demInterfaceMock;

   ukernel::setInterface<dia::IDem>( &demInterfaceMock );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->operationCycleStart( tmp->getUID() ) );

   // cleanup
   ukernel::unsetInterface<dia::IDem>( &demInterfaceMock );
}

//! Add an Operation Cycle (autostart and autoended)
//!
TEST_F( UTDemOperationCycleManager, addAutostartAutoendOperationCycle )
{
   std::shared_ptr<DemOperationCycle> tmp;

   tmp = std::make_shared<DemOperationCycle>( "Test1", true, true );
   ASSERT_NE( nullptr, tmp );

   ASSERT_EQ( DIA_SUCCESS, mTestObj->addOperationCycle( tmp ) );
   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );
}

// ------------------------------------------------------------------------------------------------

//! Try to stop an non existing Operation Cycle
//!
TEST_F( UTDemOperationCycleManager, endOperationCycle_notExists )
{
   // use an unknown ID
   mTestObj->handleOperationCycleEnd( 4321 );
   ASSERT_EQ( DIA_FAILED, mTestObj->operationCycleEnd( 4321 ) );
}

// ------------------------------------------------------------------------------------------------

//! Call operationCycleStart without args
//!
TEST_F( UTDemOperationCycleManager, operationCycleStart_noArgs )
{
   // TODO since this method does nothing we cannot check if it is working
   // only for codeCoverage
   mTestObj->operationCycleStart();
}

// ------------------------------------------------------------------------------------------------

//! Add a nullptr Listener
//!
TEST_F( UTDemOperationCycleManager, addListener_nullptr )
{
   IMockDemOperationCycleListener* pListener { nullptr };

   // add nullptr Listener via Interface
   ASSERT_EQ( DIA_FAILED, mTestObj->addListener( pListener ) );
}

//! Add an Operation Cycle, start and stop them
//!
TEST_F( UTDemOperationCycleManager, handleOperationCycleStartAndEnd )
{
   std::shared_ptr<DemOperationCycle> tmp;

   tmp = std::make_shared<DemOperationCycle>( "Test1", false, true );
   ASSERT_NE( nullptr, tmp );

   ASSERT_EQ( DIA_SUCCESS, mTestObj->addOperationCycle( tmp ) );
   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );

   mTestObj->handleOperationCycleStart( tmp->getUID() );
   ASSERT_TRUE( mTestObj->isOperationCycleActive( tmp->getUID() ) );
   EXPECT_TRUE( mTestObj->isSetupDoneForOperationCycle( tmp->getUID() ) );

   mTestObj->handleOperationCycleEnd( tmp->getUID() );
   ASSERT_FALSE( mTestObj->isOperationCycleActive( tmp->getUID() ) );
}

//! Set an Operation Cycle active
//!
TEST_F( UTDemOperationCycleManager, setOperationCycleActive )
{
   std::shared_ptr<DemOperationCycle> tmp;

   // use an unknown ID
   mTestObj->setOperationCycleActive( 4321 );

   tmp = std::make_shared<DemOperationCycle>( "Test1" );
   ASSERT_NE( nullptr, tmp );

   ASSERT_EQ( DIA_SUCCESS, mTestObj->addOperationCycle( tmp ) );
   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );

   // use a valid ID
   mTestObj->setOperationCycleActive( tmp->getUID() );
   EXPECT_TRUE( mTestObj->isOperationCycleActive( tmp->getUID() ) );
}

// ------------------------------------------------------------------------------------------------

//! Add a Listener and check calls
//!
TEST_F( UTDemOperationCycleManager, addListener )
{
   // register Notifier
   ukernel::assignNotifier<IDemOperationCycleListener, IDemOperationCycleNotifier>();

   // add Listener via Interface
   ASSERT_EQ( DIA_SUCCESS, mTestObj->addListener( this ) );

   // create Operation Cycle
   auto opCycle = std::make_shared<DemOperationCycle>( "Test1", false, true );

   ASSERT_NE( nullptr, opCycle );

   ASSERT_EQ( DIA_SUCCESS, mTestObj->addOperationCycle( opCycle ) );
   // check if added
   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );

   // we expect this calls
   EXPECT_CALL( *this, onOperationCycleStart( opCycle->getUID() ) ).Times( 1 );
   // 0U == start
   EXPECT_CALL( *this, onOperationStateChange( opCycle->getUID(), 0U ) ).Times( 1 );
   mTestObj->handleOperationCycleStart( opCycle->getUID() );

   // we expect this calls
   EXPECT_CALL( *this, onOperationCycleEnd( opCycle->getUID() ) ).Times( 1 );
   // 0U == start
   EXPECT_CALL( *this, onOperationStateChange( opCycle->getUID(), 1U ) ).Times( 1 );
   mTestObj->handleOperationCycleEnd( opCycle->getUID() );

   // remove listener
   ASSERT_EQ( DIA_SUCCESS, mTestObj->removeListener( this ) );
}

//-----------------------------------------------------------------------------

/// Description:
///    Add a Listener and check if hiding notification on function call with Notify
///    parameter is working
///
/// Expected result:
///    No listener is notified
TEST_F( UTDemOperationCycleManager, addListenerTestNotificationHiding )
{
   // register Notifier
   ukernel::assignNotifier<IDemOperationCycleListener, IDemOperationCycleNotifier>();

   // add Listener via Interface
   ASSERT_EQ( DIA_SUCCESS, mTestObj->addListener( this ) );

   // create Operation Cycle
   auto opCycle = std::make_shared<DemOperationCycle>( "Test1", false, true );

   ASSERT_NE( nullptr, opCycle );

   ASSERT_EQ( DIA_SUCCESS, mTestObj->addOperationCycle( opCycle ) );
   // check if added
   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );

   // we start the op cycle first time (is not running)
   // we expect this calls
   EXPECT_CALL( *this, onOperationCycleStart( opCycle->getUID() ) ).Times( 0 );
   mTestObj->handleOperationCycleStart( opCycle->getUID(), Notify::None );
   //
   // 1U == end
   EXPECT_CALL( *this, onOperationCycleEnd( opCycle->getUID() ) ).Times( 1 );
   EXPECT_CALL( *this, onOperationStateChange( opCycle->getUID(), 1U ) ).Times( 1 );
   mTestObj->handleOperationCycleStart( opCycle->getUID(), Notify::End );

   // we expect this calls
   EXPECT_CALL( *this, onOperationCycleEnd( opCycle->getUID() ) ).Times( 0 );
   // 1U == end
   EXPECT_CALL( *this, onOperationStateChange( opCycle->getUID(), 1U ) ).Times( 0 );
   mTestObj->handleOperationCycleEnd( opCycle->getUID(), Notify::None );
   mTestObj->handleOperationCycleEnd( opCycle->getUID(), Notify::Start );

   // remove listener
   ASSERT_EQ( DIA_SUCCESS, mTestObj->removeListener( this ) );
}

//-----------------------------------------------------------------------------

/// Description:
///    Add a Listener and check if hiding notification on function call with Notify
///    parameter is working
///
/// Expected result:
///    No listener is notified
TEST_F( UTDemOperationCycleManager, addListenerTestNotificationHidingOnRestart )
{
   // register Notifier
   ukernel::assignNotifier<IDemOperationCycleListener, IDemOperationCycleNotifier>();

   // add Listener via Interface
   ASSERT_EQ( DIA_SUCCESS, mTestObj->addListener( this ) );

   // create Operation Cycle
   auto opCycle = std::make_shared<DemOperationCycle>( "Test1", false, true );

   ASSERT_NE( nullptr, opCycle );

   ASSERT_EQ( DIA_SUCCESS, mTestObj->addOperationCycle( opCycle ) );
   // check if added
   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );

   // we expect this calls
   EXPECT_CALL( *this, onOperationCycleStart( opCycle->getUID() ) ).Times( 1 );
   // 0U == start
   EXPECT_CALL( *this, onOperationStateChange( opCycle->getUID(), 0U ) ).Times( 1 );
   mTestObj->handleOperationCycleStart( opCycle->getUID(), Notify::Start );

   // we expect this calls
   EXPECT_CALL( *this, onOperationCycleEnd( opCycle->getUID() ) ).Times( 1 );
   // 1U == end
   EXPECT_CALL( *this, onOperationStateChange( opCycle->getUID(), 1U ) ).Times( 1 );
   EXPECT_CALL( *this, onOperationCycleStart( opCycle->getUID() ) ).Times( 1 );
   // 0U == start
   EXPECT_CALL( *this, onOperationStateChange( opCycle->getUID(), 0U ) ).Times( 1 );
   mTestObj->handleOperationCycleStart( opCycle->getUID(), Notify::StartEnd );

   // we expect this calls
   EXPECT_CALL( *this, onOperationCycleStart( opCycle->getUID() ) ).Times( 1 );
   // 0U == start
   EXPECT_CALL( *this, onOperationStateChange( opCycle->getUID(), 0U ) ).Times( 1 );
   mTestObj->handleOperationCycleStart( opCycle->getUID(), Notify::Start );

   // we expect this calls
   EXPECT_CALL( *this, onOperationCycleEnd( opCycle->getUID() ) ).Times( 1 );
   // 1U == end
   EXPECT_CALL( *this, onOperationStateChange( opCycle->getUID(), 1U ) ).Times( 1 );
   mTestObj->handleOperationCycleStart( opCycle->getUID(), Notify::End );


   // remove listener
   ASSERT_EQ( DIA_SUCCESS, mTestObj->removeListener( this ) );
}

// ------------------------------------------------------------------------------------------------

//! Check a non existing Operation Cycle for setup is done
//!
TEST_F( UTDemOperationCycleManager, isSetupDoneForOperationCycle_noOperationCycle )
{
   // check if for Operation Cycle Setup is done
   ASSERT_FALSE( mTestObj->isSetupDoneForOperationCycle( 4321U ) );
}

// ------------------------------------------------------------------------------------------------

//! Check a non existing Operation Cycle Id for isOperationCycleActive
//!
TEST_F( UTDemOperationCycleManager, isOperationCycleActive_noOperationCycle )
{
   ASSERT_FALSE( mTestObj->isOperationCycleActive( 4321U ) );
}

// ------------------------------------------------------------------------------------------------

// This UT is for coverage of handleOperationCycleStart only, since it is a void function
//!
TEST_F( UTDemOperationCycleManager, handleOperationCycleStart_noOperationCycle )
{
   Notify notifyMe { Notify::Start };

   mTestObj->handleOperationCycleStart( 4321U, notifyMe );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of DemOperationCycleManager::getNumberOfOperationCycles()
TEST_F( UTDemOperationCycleManager, getNumberOfOperationCycles )
{
   ASSERT_EQ( 0U, mTestObj->getNumberOfOperationCycles() );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of DemOperationCycleManager::getOperationCycle()
// for the case that the result is 0
TEST_F( UTDemOperationCycleManager, getOperationCycle_1 )
{
   std::shared_ptr<DemOperationCycle> tmp { std::make_shared<DemOperationCycle>( "Test1" ) };

   ASSERT_EQ( DIA_SUCCESS, mTestObj->addOperationCycle( tmp ) );

   ASSERT_EQ( 1U, mTestObj->getNumberOfOperationCycles() );
}

// ------------------------------------------------------------------------------------------------

// This test is for coverage of DemOperationCycleManager::removeListener()
// where the function parameter is nullptr
TEST_F( UTDemOperationCycleManager, removeListener_nullptrArgument )
{
   ASSERT_EQ( DIA_FAILED, mTestObj->removeListener( nullptr ) );
}

// ------------------------------------------------------------------------------------------------

} // namespace dia

} // namespace dem
