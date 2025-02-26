/*!
 * \file
 *
 * \brief      UT for Cond Var Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>
#include <dia_CondVar.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

// C++ standard library headers
#include <chrono>
#include <thread>
#include <memory>


namespace dia {

namespace ukernel {

class CondVarTest
   : public CondVar
{
public:
   CondVarTest( const char* f_name_p, const uint32_t f_initMask = 0U )
      : CondVar( f_name_p, f_initMask )
   {
   }

   bool checkSignal( uint32_t const f_condMask ) const
   {
      return CondVar::checkSignal( f_condMask );
   }
};

class UTCondVar
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<CondVarTest> m_TestObj { nullptr };
};

void task1( std::shared_ptr<CondVarTest> f_condVar )
{
   f_condVar->wait( 4, 1000 );
}

// ------------------------------------------------------------------------------------------------

void UTCondVar::SetUp()
{
   m_TestObj.reset( new CondVarTest( "UT_CondVar" ) );
}

// ------------------------------------------------------------------------------------------------

void UTCondVar::TearDown()
{
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCondVar, waitTimeout )
{
   auto testObj1 = std::make_shared<CondVarTest>( "UT_CondVar", 0U );
   auto start    = std::chrono::high_resolution_clock::now();

   testObj1->wait( 0, 1000 );

   auto stop     = std::chrono::high_resolution_clock::now();
   auto duration = std::chrono::duration_cast<std::chrono::microseconds>( stop - start );
   auto timeInMs = duration.count() / 1000;

   // allow -20 ms as jitter
   EXPECT_LE( 980, timeInMs );
   // allow +40 ms as jitter for RTOS, otherwise +200 ms
#if defined ( __QNXNTO__ )
   EXPECT_GE( 1100, timeInMs );
#else
   EXPECT_GE( 1200, timeInMs );
#endif // defined ( __QNXNTO__ )
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCondVar, waitWithoutWaitingTime )
{
   auto testObj1 = std::make_shared<CondVarTest>( "UT_CondVar", 1U );
   auto start    = std::chrono::high_resolution_clock::now();

   // wait mask == init mask --> no waiting time
   testObj1->wait( 1, 1000 );

   auto stop     = std::chrono::high_resolution_clock::now();
   auto duration = std::chrono::duration_cast<std::chrono::microseconds>( stop - start );
   auto timeInMs = duration.count() / 1000;

   // allow 40 ms as jitter for RTOS, otherwise 200 ms
#if defined ( __QNXNTO__ )
   EXPECT_GE( 40, timeInMs );
#else
   EXPECT_GE( 200, timeInMs );
#endif // defined ( __QNXNTO__ )
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCondVar, waitWithSmallWaitingTime_CondMask0 )
{
   auto testObj1 = std::make_shared<CondVarTest>( "UT_CondVar", 1U );
   auto start    = std::chrono::high_resolution_clock::now();

   // wait mask == init mask --> 2 ms waiting time
   testObj1->wait( 0, 2 );

   auto stop     = std::chrono::high_resolution_clock::now();
   auto duration = std::chrono::duration_cast<std::chrono::microseconds>( stop - start );
   auto timeInMs = duration.count() / 1000;

   // allow 40 ms as jitter for RTOS, otherwise 200 ms
#if defined ( __QNXNTO__ )
   EXPECT_GE( 40, timeInMs );
#else
   EXPECT_GE( 200, timeInMs );
#endif // defined ( __QNXNTO__ )
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCondVar, signal )
{
   auto testObj1 = std::make_shared<CondVarTest>( "UT_CondVar", 0U );
   auto start    = std::chrono::high_resolution_clock::now();

   std::thread t1( task1, testObj1 );

   EXPECT_FALSE( testObj1->checkSignal( 3U ) );
   EXPECT_FALSE( testObj1->checkSignal( 4U ) );

   testObj1->signal( 3, true );

   std::this_thread::sleep_for( std::chrono::milliseconds( 100 ) );
   EXPECT_FALSE( testObj1->checkSignal( 4U ) );
   testObj1->signal( 4, true );
   EXPECT_TRUE( testObj1->checkSignal( 4U ) );
   t1.join();

   auto stop     = std::chrono::high_resolution_clock::now();
   auto duration = std::chrono::duration_cast<std::chrono::microseconds>( stop - start );
   auto timeInMs = duration.count() / 1000;

   // allow -20 ms as jitter
   EXPECT_LE( 80, timeInMs );
   // allow +40 ms as jitter for RTOS, otherwise +200 ms
#if defined ( __QNXNTO__ )
   EXPECT_GE( 140, timeInMs );
#else
   EXPECT_GE( 300, timeInMs );
#endif // defined ( __QNXNTO__ )
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCondVar, checkSignal )
{
   auto testObj1 = std::make_shared<CondVarTest>( "UT_CondVar", 0U );

   EXPECT_FALSE( testObj1->checkSignal( 1U ) );
   testObj1->signal( 2, true );
   EXPECT_FALSE( testObj1->checkSignal( 1U ) );
   EXPECT_TRUE( testObj1->checkSignal( 2U ) );
   testObj1->signal( 1, true );
   EXPECT_TRUE( testObj1->checkSignal( 1U ) );
   EXPECT_TRUE( testObj1->checkSignal( 2U ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCondVar, checkSignal_falseState )
{
   auto testObj1 = std::make_shared<CondVarTest>( "UT_CondVar", 0U );

   EXPECT_EQ( DIA_SUCCESS, testObj1->signal( 2, false ) );
   EXPECT_FALSE( testObj1->checkSignal( 255U ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCondVar, checkSignalInitialization )
{
   auto testObj2 = std::make_shared<CondVarTest>( "UT_CondVar", 7U );

   EXPECT_TRUE( testObj2->checkSignal( 1U ) );
   EXPECT_TRUE( testObj2->checkSignal( 2U ) );
   EXPECT_TRUE( testObj2->checkSignal( 3U ) );
   EXPECT_TRUE( testObj2->checkSignal( 4U ) );
   EXPECT_TRUE( testObj2->checkSignal( 5U ) );
   EXPECT_TRUE( testObj2->checkSignal( 6U ) );
   EXPECT_TRUE( testObj2->checkSignal( 7U ) );
   EXPECT_FALSE( testObj2->checkSignal( 8U ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCondVar, broadcast )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->broadcast() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCondVar, transformPthreadCondWaitResultIntoDiaResult_0 )
{
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->transformPthreadCondWaitResultIntoDiaResult( 0U ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCondVar, transformPthreadCondWaitResultIntoDiaResult_ETIMEDOUT )
{
   EXPECT_EQ( DIA_E_CONDVAR_TIMEOUT, m_TestObj->transformPthreadCondWaitResultIntoDiaResult( ETIMEDOUT ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCondVar, transformPthreadCondWaitResultIntoDiaResult_EINVAL )
{
   EXPECT_EQ( DIA_E_CONDVAR_FAILED, m_TestObj->transformPthreadCondWaitResultIntoDiaResult( EINVAL ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCondVar, transformPthreadCondWaitResultIntoDiaResult_EPERM )
{
   EXPECT_EQ( DIA_E_CONDVAR_FAILED, m_TestObj->transformPthreadCondWaitResultIntoDiaResult( EPERM ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTCondVar, transformPthreadCondWaitResultIntoDiaResult_unknown )
{
   EXPECT_EQ( DIA_E_CONDVAR_FAILED, m_TestObj->transformPthreadCondWaitResultIntoDiaResult( 255U ) );
}


// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
