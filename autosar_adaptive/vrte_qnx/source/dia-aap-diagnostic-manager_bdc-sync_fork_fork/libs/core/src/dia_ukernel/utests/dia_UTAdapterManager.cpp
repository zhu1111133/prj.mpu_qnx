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
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_AdapterManager.h>
#include <dia_MockAdapter.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

// C++ standard library headers


namespace dia {

namespace ukernel {

// ------------------------------------------------------------------

// This class is needed to test the protected method logStatus( const std::string& f_operationType, bool f_isSuccess ) const
class AdapterManagerAdapter
   : public AdapterManager
{
public:
   AdapterManagerAdapter()
      : AdapterManager()
   {
   }

   void logStatus( const std::string& f_operationType, bool f_isSuccess ) const
   {
      AdapterManager::logStatus( f_operationType, f_isSuccess );
   }
};

// ------------------------------------------------------------------

class UTAdapterManager
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   AdapterManager* m_adapterManager_p;
};

// ------------------------------------------------------------------

void UTAdapterManager::SetUp()
{
   m_adapterManager_p = getInstanceOfAdapterManager();

   ASSERT_NE( nullptr, m_adapterManager_p );
}

// ------------------------------------------------------------------

void UTAdapterManager::TearDown()
{
   releaseInstanceOfAdapterManager();
}

// ------------------------------------------------------------------

TEST_F( UTAdapterManager, addAdapter_list1 )
{
   std::shared_ptr<Adapter> testAdapter_sp { std::make_shared<Adapter>( "UT_TestAdapter" ) };

   std::list<std::shared_ptr<Adapter>> adapterList;

   adapterList.push_back( testAdapter_sp );

   EXPECT_EQ( DIA_SUCCESS, m_adapterManager_p->addAdapters( adapterList ) );
}

// ------------------------------------------------------------------

TEST_F( UTAdapterManager, addAdapter_list2 )
{
   std::shared_ptr<Adapter> testAdapter1_sp { std::make_shared<Adapter>( "UT_TestAdapter_1" ) };
   std::shared_ptr<Adapter> testAdapter2_sp { std::make_shared<Adapter>( "UT_TestAdapter_2" ) };

   std::list<std::shared_ptr<Adapter>> adapterList;

   adapterList.push_back( testAdapter1_sp );
   adapterList.push_back( testAdapter2_sp );

   EXPECT_EQ( DIA_SUCCESS, m_adapterManager_p->addAdapters( adapterList ) );
}

// ------------------------------------------------------------------

TEST_F( UTAdapterManager, AdapterNormalPipeLine )
{
   std::shared_ptr<Adapter> testAdapter1_sp { std::make_shared<Adapter>( "UT_TestAdapter_1" ) };
   std::shared_ptr<Adapter> testAdapter2_sp { std::make_shared<Adapter>( "UT_TestAdapter_2" ) };

   std::list<std::shared_ptr<Adapter>> adapterList;

   adapterList.push_back( testAdapter1_sp );
   adapterList.push_back( testAdapter2_sp );

   EXPECT_EQ( DIA_SUCCESS, m_adapterManager_p->addAdapters( adapterList ) );
   EXPECT_EQ( DIA_SUCCESS, m_adapterManager_p->installAdapters() );
   EXPECT_EQ( DIA_SUCCESS, m_adapterManager_p->activateAdapters() );
   EXPECT_EQ( DIA_SUCCESS, m_adapterManager_p->deactivateAdapters() );
   EXPECT_EQ( DIA_SUCCESS, m_adapterManager_p->deinstallAdapters() );
}

// ------------------------------------------------------------------

// This test is for coverage of addAdapters( std::list<std::shared_ptr<Adapter>> const& f_adapters ) for the case that
// currentAdapter_sp within the method is a nullptr
TEST_F( UTAdapterManager, addAdapter_list3 )
{
   std::shared_ptr<Adapter> testAdapter1_sp { std::make_shared<Adapter>( "UT_TestAdapter_1" ) };
   std::shared_ptr<Adapter> testAdapter2_sp { nullptr };

   std::list<std::shared_ptr<Adapter>> adapterList;

   adapterList.push_back( testAdapter1_sp );
   adapterList.push_back( testAdapter2_sp );

   EXPECT_EQ( DIA_E_INVALID_POINTER, m_adapterManager_p->addAdapters( adapterList ) );
}

// ------------------------------------------------------------------

// This test is for coverage of addAdapters( std::list<std::shared_ptr<Adapter>> const& f_adapters ) for the case that currentAdapter_sp->isReadyForInstallation() is true
TEST_F( UTAdapterManager, addAdapter_list4 )
{
   std::shared_ptr<Adapter> testAdapter1_sp { std::make_shared<Adapter>( "UT_TestAdapter_1" ) };
   std::shared_ptr<Adapter> testAdapter2_sp { std::make_shared<Adapter>( "UT_TestAdapter_2" ) };

   testAdapter2_sp->readyForInstallation();

   std::list<std::shared_ptr<Adapter>> adapterList;

   adapterList.push_back( testAdapter1_sp );
   adapterList.push_back( testAdapter2_sp );

   EXPECT_EQ( DIA_SUCCESS, m_adapterManager_p->addAdapters( adapterList ) );
   EXPECT_EQ( DIA_SUCCESS, m_adapterManager_p->installAdapters() );
   EXPECT_EQ( DIA_SUCCESS, m_adapterManager_p->activateAdapters() );
   EXPECT_EQ( DIA_SUCCESS, m_adapterManager_p->deactivateAdapters() );
   EXPECT_EQ( DIA_SUCCESS, m_adapterManager_p->deinstallAdapters() );
}

// ------------------------------------------------------------------

// This test is for coverage of logStatus( const std::string& f_operationType, bool f_isSuccess ) const for the case that f_isSuccess is true
// No check possible for the log message, so only coverage is possible
TEST_F( UTAdapterManager, logStatus_true )
{
   std::string operationType { "Installation" };
   bool        isSuccess { true };

   static_cast<AdapterManagerAdapter*>( m_adapterManager_p )->logStatus( operationType, isSuccess );
}

// ------------------------------------------------------------------

// This test is for coverage of logStatus( const std::string& f_operationType, bool f_isSuccess ) const for the case that f_isSuccess is false
// No check possible for the log message, so only coverage is possible
TEST_F( UTAdapterManager, logStatus_false )
{
   std::string operationType { "Installation" };
   bool        isSuccess { false };

   static_cast<AdapterManagerAdapter*>( m_adapterManager_p )->logStatus( operationType, isSuccess );
}

// ------------------------------------------------------------------

// This test is for coverage of installAdapters() for the case that returnValue == DIA_FAILED
TEST_F( UTAdapterManager, installAdapters_failed )
{
   std::shared_ptr<MockAdapter>        testAdapter_sp { std::make_shared<MockAdapter>( "UT_TestAdapter_1" ) };
   std::list<std::shared_ptr<Adapter>> adapterList;

   adapterList.push_back( testAdapter_sp );

   EXPECT_CALL( *testAdapter_sp, install() ).WillOnce( ::testing::Return( DIA_FAILED ) );

   EXPECT_EQ( DIA_SUCCESS, m_adapterManager_p->addAdapters( adapterList ) );
   EXPECT_EQ( DIA_SUCCESS, m_adapterManager_p->installAdapters() );
}

} // namespace ukernel

} // namespace dia
