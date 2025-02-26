/*!
 * \file
 *
 * \brief      UT for AdapterManager Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2020 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

#include <dia_AdapterManager.h>

namespace dia {

namespace ukernel {

// ------------------------------------------------------------------

class UTAdapterManager
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   AdapterManager* m_pManagerPtr;
};

// ------------------------------------------------------------------

void UTAdapterManager::SetUp()
{
   m_pManagerPtr = getInstanceOfAdapterManager();

   ASSERT_NE( nullptr, m_pManagerPtr );
}

// ------------------------------------------------------------------

void UTAdapterManager::TearDown()
{
   releaseInstanceOfAdapterManager();
}

// ------------------------------------------------------------------

TEST_F( UTAdapterManager, addAdapter_list1 )
{
   std::shared_ptr<Adapter> l_TestAdapter { new Adapter( "UT_TestAdapter" ) };

   std::list<std::shared_ptr<Adapter>> l_AdapterList;

   l_AdapterList.push_back( l_TestAdapter );

   EXPECT_EQ( DIA_SUCCESS, m_pManagerPtr->addAdapters( l_AdapterList ) );
}

// ------------------------------------------------------------------

TEST_F( UTAdapterManager, addAdapter_list2 )
{
   std::shared_ptr<Adapter> l_TestAdapter1 { new Adapter( "UT_TestAdapter_1" ) };
   std::shared_ptr<Adapter> l_TestAdapter2 { new Adapter( "UT_TestAdapter_2" ) };

   std::list<std::shared_ptr<Adapter>> l_AdapterList;

   l_AdapterList.push_back( l_TestAdapter1 );
   l_AdapterList.push_back( l_TestAdapter2 );

   EXPECT_EQ( DIA_SUCCESS, m_pManagerPtr->addAdapters( l_AdapterList ) );
}

// ------------------------------------------------------------------

TEST_F( UTAdapterManager, AdapterNormalPipeLine )
{
   std::shared_ptr<Adapter> l_TestAdapter1 { new Adapter( "UT_TestAdapter_1" ) };
   std::shared_ptr<Adapter> l_TestAdapter2 { new Adapter( "UT_TestAdapter_2" ) };

   std::list<std::shared_ptr<Adapter>> l_AdapterList;

   l_AdapterList.push_back( l_TestAdapter1 );
   l_AdapterList.push_back( l_TestAdapter2 );

   EXPECT_EQ( DIA_SUCCESS, m_pManagerPtr->addAdapters( l_AdapterList ) );
   EXPECT_EQ( DIA_SUCCESS, m_pManagerPtr->installAdapters() );
   EXPECT_EQ( DIA_SUCCESS, m_pManagerPtr->activateAdapters() );
   EXPECT_EQ( DIA_SUCCESS, m_pManagerPtr->deactivateAdapters() );
   EXPECT_EQ( DIA_SUCCESS, m_pManagerPtr->deinstallAdapters() );
}

// ------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
