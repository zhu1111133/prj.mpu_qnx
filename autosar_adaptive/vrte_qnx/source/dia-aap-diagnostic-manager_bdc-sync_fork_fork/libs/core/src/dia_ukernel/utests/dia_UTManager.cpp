/*!
 * \file
 *
 * \brief      UT for Manager Class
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

#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

#include "dia_MockPlugin.h"
#include <dia_Manager.h>

namespace dia {

namespace ukernel {

class UTManager
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<Manager<MockPlugin, UID>> m_TestObj { nullptr };
};

// ------------------------------------------------------------------

void UTManager::SetUp()
{
   m_TestObj = std::make_shared<Manager<MockPlugin, UID>>( "myManager" );
}

// ------------------------------------------------------------------

void UTManager::TearDown()
{
   m_TestObj = nullptr;
}

// ------------------------------------------------------------------

TEST_F( UTManager, getName )
{
   EXPECT_EQ( "myManager", m_TestObj->getName() );
}

// ------------------------------------------------------------------

TEST_F( UTManager, getNumberOfPlugins )
{
   EXPECT_EQ( 0U, m_TestObj->getNumberOfPlugins() );
}

// ------------------------------------------------------------------

TEST_F( UTManager, addPlugin )
{
   std::shared_ptr<MockPlugin> l_Plugin { std::make_shared<MockPlugin>( "testPlugin" ) };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addPlugin( l_Plugin ) );

   EXPECT_EQ( 1U, m_TestObj->getNumberOfPlugins() );
}

// ------------------------------------------------------------------

TEST_F( UTManager, addPluginTwiceNoOverwrite )
{
   std::shared_ptr<MockPlugin> l_Plugin { std::make_shared<MockPlugin>( "testPlugin" ) };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addPlugin( l_Plugin ) );
   EXPECT_EQ( 1U, m_TestObj->getNumberOfPlugins() );
   EXPECT_EQ( DIA_E_ALREADY_EXISTS, m_TestObj->addPlugin( l_Plugin ) );
   EXPECT_EQ( 1U, m_TestObj->getNumberOfPlugins() );
}

// ------------------------------------------------------------------

TEST_F( UTManager, addPluginTwiceTestOverwrite )
{
   std::shared_ptr<MockPlugin> l_Plugin { std::make_shared<MockPlugin>( "testPlugin" ) };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addPlugin( l_Plugin ) );
   EXPECT_EQ( 1U, m_TestObj->getNumberOfPlugins() );
   EXPECT_EQ( DIA_E_ALREADY_EXISTS, m_TestObj->addPlugin( l_Plugin, false ) );
   EXPECT_EQ( 1U, m_TestObj->getNumberOfPlugins() );
   EXPECT_EQ( DIA_E_ALREADY_EXISTS, m_TestObj->addPlugin( l_Plugin ) );
   EXPECT_EQ( 1U, m_TestObj->getNumberOfPlugins() );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addPlugin( l_Plugin, true ) );
   EXPECT_EQ( 1U, m_TestObj->getNumberOfPlugins() );
}

// ------------------------------------------------------------------

TEST_F( UTManager, addPluginRemovePlugin )
{
   std::shared_ptr<MockPlugin> l_Plugin { std::make_shared<MockPlugin>( "testPlugin" ) };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addPlugin( l_Plugin ) );

   EXPECT_EQ( 1U, m_TestObj->getNumberOfPlugins() );

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->removePlugin( l_Plugin->getUID() ) );

   EXPECT_EQ( 0U, m_TestObj->getNumberOfPlugins() );
}

// ------------------------------------------------------------------

TEST_F( UTManager, setupAndShutdown )
{
   std::shared_ptr<MockPlugin> l_Plugin { std::make_shared<MockPlugin>( "testPlugin" ) };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addPlugin( l_Plugin ) );

   EXPECT_EQ( 1U, m_TestObj->getNumberOfPlugins() );

   EXPECT_CALL( *l_Plugin, setup() ).Times( 1 ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->setup() );

   EXPECT_CALL( *l_Plugin, shutdown() ).Times( 1 ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_EQ( DIA_SUCCESS, m_TestObj->shutdown() );
}

// ------------------------------------------------------------------

TEST_F( UTManager, setupAndShutdown_failed )
{
   std::shared_ptr<MockPlugin> l_Plugin { std::make_shared<MockPlugin>( "testPlugin" ) };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addPlugin( l_Plugin ) );

   EXPECT_EQ( 1U, m_TestObj->getNumberOfPlugins() );

   EXPECT_CALL( *l_Plugin, setup() ).Times( 1 ).WillRepeatedly( testing::Return( DIA_FAILED ) );
   EXPECT_EQ( DIA_FAILED, m_TestObj->setup() );

   EXPECT_CALL( *l_Plugin, shutdown() ).Times( 1 ).WillRepeatedly( testing::Return( DIA_FAILED ) );
   EXPECT_EQ( DIA_FAILED, m_TestObj->shutdown() );
}

// ------------------------------------------------------------------

TEST_F( UTManager, queryPluginByKey )
{
   std::shared_ptr<MockPlugin> l_Plugin { std::make_shared<MockPlugin>( "testPlugin" ) };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addPlugin( l_Plugin ) );

   EXPECT_EQ( 1U, m_TestObj->getNumberOfPlugins() );

   std::shared_ptr<MockPlugin> outPlugin { nullptr };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->queryPluginByKey( l_Plugin->getUID(), outPlugin ) );

   EXPECT_EQ( "testPlugin", outPlugin->getName() );
}

// ------------------------------------------------------------------

// This test is for coverage of std::map<_Key, std::shared_ptr<_Plugin>>& getPlugins( void )
TEST_F( UTManager, getPlugins )
{
   std::shared_ptr<MockPlugin> plugin { std::make_shared<MockPlugin>( "testPlugin" ) };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addPlugin( plugin ) );

   EXPECT_EQ( 1U, m_TestObj->getNumberOfPlugins() );

   auto& plugins = m_TestObj->getPlugins();

   EXPECT_EQ( 1U, plugins.size() );
}

// This test is for coverage of  Manager<_Plugin, _Key>::setup( void ) for the case that
// m_pluginRep contains an element where second is a nullptr.
TEST_F( UTManager, setupWithNullptr )
{
   class MockManager
      : public Manager<MockPlugin, UID>
   {
public:
      MockManager( std::string f_name )
         : Manager( f_name )
      {
      }

      MockManager()
         : Manager( "MockManager" )
      {
      }

      void generateElementWithNullptr()
      {
         m_pluginRep.emplace( std::make_pair( UID( 0U ), nullptr ) );
      }
   };

   MockManager myMockmanager( "myMockmanager" );

   myMockmanager.generateElementWithNullptr();
   EXPECT_EQ( DIA_E_INVALID_POINTER, myMockmanager.setup() );
}

// ------------------------------------------------------------------

// This test is for coverage of Manager<_Plugin, _Key>::removePlugin( _Key f_Key ) for the case
// that the plugin is not found.
TEST_F( UTManager, test_removePluginNotFound )
{
   std::shared_ptr<MockPlugin> plugin { std::make_shared<MockPlugin>( "testPlugin" ) };

   EXPECT_EQ( DIA_SUCCESS, m_TestObj->addPlugin( plugin ) );

   EXPECT_EQ( 1U, m_TestObj->getNumberOfPlugins() );

   EXPECT_EQ( DIA_E_NOT_FOUND, m_TestObj->removePlugin( UID( 0U ) ) );

   EXPECT_EQ( 1U, m_TestObj->getNumberOfPlugins() );
}

} // namespace ukernel

} // namespace dia
