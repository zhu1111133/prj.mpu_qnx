/*!
 * \file
 *
 * \brief      UT for Singleton Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_File.h>
#include <dia_Singleton.h>

// 3rd library headers
#include <sys/types.h>
#include <grp.h>
#include "gtest/gtest.h"

// C++ standard library headers
#include <limits>
#include <iostream>
#include <cstdio>
#include <string>


namespace dia {

namespace ukernel {

//! Needed for creation step tests
class SingletonTestFailedSetup
   : public Singleton<SingletonTestFailedSetup>
{
   //! Singleton can create this Manager
   friend Singleton;
protected:
   explicit SingletonTestFailedSetup()
   {
   }

   virtual ~SingletonTestFailedSetup() noexcept
   {
   }

private:
   tDiaResult setupSingleton() override
   {
      DIA_TR_SCOPE();

      return DIA_FAILED;
   }

   tDiaResult tearDownSingleton() override
   {
      DIA_TR_SCOPE();

      return DIA_FAILED;
   }
};

class SingletonTest
   : public Singleton<SingletonTest>
{
   //! Singleton can create this Manager
   friend Singleton;

protected:
   explicit SingletonTest()
   {
   }

   virtual ~SingletonTest() noexcept
   {
   }

public:
   tDiaResult setupSingleton() override
   {
      if( m_setupWillFail )
      {
         return DIA_FAILED;
      }

      return DIA_SUCCESS;
   }

   tDiaResult tearDownSingleton() override
   {
      if( m_tearDownWillFail )
      {
         return DIA_FAILED;
      }

      return DIA_SUCCESS;
   }

   uint32_t    m_testVal { 42U };
   static bool m_setupWillFail;
   static bool m_tearDownWillFail;
};

bool SingletonTest::m_setupWillFail { false };
bool SingletonTest::m_tearDownWillFail { false };


//! Needed for creation step tests
class SingletonTestNoFuncsSetup
   : public Singleton<SingletonTestNoFuncsSetup>
{
   //! Singleton can create this Manager
   friend Singleton;
protected:
   explicit SingletonTestNoFuncsSetup()
   {
   }

   virtual ~SingletonTestNoFuncsSetup() noexcept
   {
   }
};

// ------------------------------------------------------------------------------------------------

class UTSingleton
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;
};

// ------------------------------------------------------------------------------------------------

void UTSingleton::SetUp()
{
}

// ------------------------------------------------------------------------------------------------

void UTSingleton::TearDown()
{
   SingletonTest::m_setupWillFail    = false;
   SingletonTest::m_tearDownWillFail = false;
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSingleton, createInstance )
{
   auto testObj_p = SingletonTest::createInstance();

   ASSERT_NE( nullptr, testObj_p );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSingleton, createAndResetInstance )
{
   auto testObj_0_p { SingletonTest::createInstance() };

   ASSERT_NE( nullptr, testObj_0_p );

   testObj_0_p->m_testVal = 99U;

   auto testObj_1_p { SingletonTest::createInstance() };

   ASSERT_NE( nullptr, testObj_1_p );

   EXPECT_EQ( testObj_0_p, testObj_1_p );

   EXPECT_EQ( 99U, testObj_1_p->m_testVal );

   SingletonTest::resetInstance();

   testObj_0_p->m_testVal = 21U;

   auto testObj_2_p { SingletonTest::getInstance() };

   EXPECT_EQ( testObj_0_p, testObj_2_p );
   EXPECT_EQ( 21U, testObj_0_p->m_testVal );
   EXPECT_EQ( 21U, testObj_1_p->m_testVal );
   EXPECT_EQ( 21U, testObj_2_p->m_testVal );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSingleton, createAndResetInstanceServalTimes )
{
   auto testObj_0_p = SingletonTest::createInstance();
   auto testObj_1_p = SingletonTest::getInstance();

   ASSERT_NE( nullptr, testObj_0_p );
   ASSERT_NE( nullptr, testObj_1_p );

   EXPECT_EQ( testObj_0_p, testObj_1_p );

   // change member of this instance
   testObj_0_p->m_testVal = 10;
   EXPECT_EQ( 10, testObj_0_p->m_testVal );
   EXPECT_EQ( 10, testObj_1_p->m_testVal );

   testObj_1_p->m_testVal = 11;

   EXPECT_EQ( 11, testObj_0_p->m_testVal );
   EXPECT_EQ( 11, testObj_1_p->m_testVal );

   auto const testObj_2_p = SingletonTest::getInstance();

   ASSERT_NE( nullptr, testObj_2_p );

   EXPECT_EQ( 11, testObj_2_p->m_testVal );
   EXPECT_EQ( testObj_2_p, testObj_0_p );

   // reset shall reset member to default value of 42
   SingletonTest::resetInstance();
   auto testObj_3_p = SingletonTest::createInstance();

   ASSERT_NE( nullptr, testObj_3_p );

   EXPECT_EQ( 42, testObj_0_p->m_testVal );
   EXPECT_EQ( 42, testObj_1_p->m_testVal );
   EXPECT_EQ( 42, testObj_2_p->m_testVal );
   EXPECT_EQ( 42, testObj_3_p->m_testVal );

   auto testObj_4_p = SingletonTest::getInstance();

   ASSERT_NE( nullptr, testObj_4_p );
   EXPECT_EQ( 42, testObj_4_p->m_testVal );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSingleton, shutdownFlag )
{
   auto testObj_0_p = SingletonTest::createInstance();

   ASSERT_NE( nullptr, testObj_0_p );

   testObj_0_p->setShutdownMode();

   auto testObj_1_p = SingletonTest::createInstance();

   ASSERT_EQ( nullptr, testObj_1_p );

   testObj_0_p->setShutdownMode( false );

   auto testObj_2_p = SingletonTest::createInstance();

   ASSERT_NE( nullptr, testObj_2_p );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSingleton, resetInstanceSetupAndTearDownFailed )
{
   auto testObj_0_p = SingletonTest::createInstance();

   ASSERT_NE( nullptr, testObj_0_p );
   SingletonTest::m_setupWillFail    = true;
   SingletonTest::m_tearDownWillFail = true;

   auto testObj_1_p = SingletonTest::resetInstance();

   ASSERT_NE( nullptr, testObj_1_p );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSingleton, createInstanceFailedSetup )
{
   auto testObj_0_p = SingletonTestFailedSetup::createInstance();

   ASSERT_EQ( nullptr, testObj_0_p );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSingleton, call_setup_resetInstance_and_teardown )
{
   auto testObj_p { SingletonTestNoFuncsSetup::createInstance() };

   ASSERT_NE( nullptr, testObj_p );
   EXPECT_EQ( DIA_SUCCESS, testObj_p->setupSingleton() );
   testObj_p->setShutdownMode( true );
   EXPECT_EQ( nullptr, testObj_p->resetInstance() );
   EXPECT_EQ( DIA_SUCCESS, testObj_p->tearDownSingleton() );
}

} // namespace ukernel

} // namespace dia
