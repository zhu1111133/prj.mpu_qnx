/*!
 * \file
 *
 * \brief      Golden example how to mock MicroCore
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#define protected   public
#include "dia_MicroCore.h"
#undef protected
#include <dia_MockMicroCore.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

// C++ standard library headers
#include <chrono>
#include <thread>

using namespace ::testing;

namespace dia {

namespace ukernel {

class UTMockMicroCore
   : public ::testing::Test
{
protected:
   void SetUp() override
   {
   };
   void TearDown() override
   {
   };

   MockMicroCoreHelper m_mockMicroCoreHelper;
};

// ----------------------------------------------------------------------------

TEST_F( UTMockMicroCore, setup_shutdown )
{
   m_mockMicroCoreHelper.initNecessaryMocks();

   int loops { 2 };

   for( int i = 0; i < loops; ++i )
   {
      m_mockMicroCoreHelper.initExpectCalls();

      // init
      MockFactory* mockFactory_p { (ukernel::MockFactory*) getInstanceOfFactory() };
      ASSERT_NE( nullptr, mockFactory_p );

      ukernel::MicroCore* microCore_p { ukernel::createInstanceOfMicroCore( *mockFactory_p ) };
      ASSERT_NE( nullptr, microCore_p );

      // setup microCore
      ASSERT_EQ( DIA_SUCCESS, microCore_p->setup() );

      // wait for 200ms to let the ActiveObject thread start completely
      std::this_thread::sleep_for( std::chrono::milliseconds( 200 ) );

      // teardown microCore
      ASSERT_EQ( DIA_SUCCESS, microCore_p->tearDown() );

      // cleanup
      microCore_p = nullptr;
      releaseInstanceOfMicroCore();

      m_mockMicroCoreHelper.cleanupExpectCalls();
   }

   m_mockMicroCoreHelper.restoreNecessaryMocks();
}

} // namespace ukernel

} // namespace dia
