/*!
 * \file
 *
 * \brief      UT for dia_DoIPThread Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <map>
#include <memory>
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <dia_DoIP.h>
#include <dia_CommChannelDoIP.h>
#include "doipserver/utests/dia_UTbasicSetup.h"
#include "doipserver/DoIP_IThread.h"
#include "doipserver/DoIP_IThread.h"
#include <dia_MockDoIP.h>
#include <chrono>
#include <thread>

namespace dia {

namespace doip {

class dia_DoIPThread_UT
   : public ::testing::Test
{
public:
   virtual void SetUp();
   virtual void TearDown();

public:
   std::shared_ptr<dia_DoIPThread> m_TestObj { nullptr };
};

void dia_DoIPThread_UT::SetUp()
{
   m_TestObj = std::make_shared<dia_DoIPThread>( "ThreadDoIP" );
   ASSERT_NE( nullptr, m_TestObj );
}

void dia_DoIPThread_UT::TearDown()
{
   m_TestObj = nullptr;
}

//dummy function for testing start function.
static int g_var;
void* ThreadFunc( void* /*arg*/ )
{
   // sleep some time that thread still exists when i.e. set name is done
   std::this_thread::sleep_for( std::chrono::milliseconds( 100 ) );

   return &g_var;
}

/// Description:
///    Test start of class Dia_DoIPThread.
///
/// Expected result:
///    verify that true is returned.
TEST_F( dia_DoIPThread_UT, start )
{
   ASSERT_EQ( true, m_TestObj->start( ThreadFunc, nullptr ) );
   m_TestObj->join();
}

/// Description:
///    Test join of class Dia_DoIPThread.
///
/// Expected result:
///    Verify that join of dia::ukernel::Thread is called
TEST_F( dia_DoIPThread_UT, join )
{
   m_TestObj->start( ThreadFunc, nullptr ); //setup
   m_TestObj->join();                       //test
}

/// Description:
///    Test setPriority of class Dia_DoIPThread.
///
/// Expected result:
///    Verify that setPriority of dia::ukernel::Thread is called
TEST_F( dia_DoIPThread_UT, setPriority )
{
   m_TestObj->setPriority( 0x01 );
}

/// Description:
///    Test setStackSize of class Dia_DoIPThread.
///
/// Expected result:
///    Verify that setStackSize of dia::ukernel::Thread is called
TEST_F( dia_DoIPThread_UT, setStackSize )
{
   m_TestObj->setStackSize( 0x01 );
}

/// Description:
///    Test setScheduler of class Dia_DoIPThread.
///
/// Expected result:
///    Verify that setScheduler of dia::ukernel::Thread is called
TEST_F( dia_DoIPThread_UT, setScheduler )
{
   m_TestObj->setScheduler( 0x01 );
}

/// Description:
///    Test setName of class Dia_DoIPThread.
///
/// Expected result:
///    Verify that setName of dia::ukernel::Thread is called
TEST_F( dia_DoIPThread_UT, setName )
{
   m_TestObj->start( ThreadFunc, nullptr ); //setup
   m_TestObj->setName( "ThreadDoIP" );      //Function under test.
   m_TestObj->join();
}

/// Description:
///    Test setDetached of class Dia_DoIPThread.
///
/// Expected result:
///    Verify that setDetached of dia::ukernel::Thread is called
TEST_F( dia_DoIPThread_UT, setDetached )
{
   m_TestObj->start( ThreadFunc, nullptr ); //setup
   m_TestObj->setDetached();                //Function under test
   m_TestObj->join();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_DoIPThread_UT, setDetached_firstDetachThenStart )
{
   m_TestObj->setDetached();
   m_TestObj->start( ThreadFunc, nullptr );
   m_TestObj->join();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_DoIPThread_UT, joinAndSetName_ThreadId_is_0 )
{
   m_TestObj->join();
   m_TestObj->setName( "TestName" );
}

/// Description:
///    Test getThreadID of class Dia_DoIPThread.
///
/// Expected result:
///    Verify that 0 is not returned.
TEST_F( dia_DoIPThread_UT, getThreadID )
{
   m_TestObj->start( ThreadFunc, nullptr );  //setup
   ASSERT_NE( 0, m_TestObj->getThreadID() ); //SUT
   m_TestObj->join();
}

/// Description:
///    Test getName of class Dia_DoIPThread.
///
/// Expected result:
///    Verify that ThreadDoIP is returned as a thread name.
TEST_F( dia_DoIPThread_UT, getName )
{
   m_TestObj->start( &ThreadFunc, nullptr );        //setup
   m_TestObj->setName( "ThreadDoIP" );              //setup
   ASSERT_EQ( "ThreadDoIP", m_TestObj->getName() ); //Function under test.
   m_TestObj->join();
}

} // namespace doip

} // namespace dia
