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
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */

#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

#include "dia_PluginManager.h"
#include "dia_MockPlugin.h"

namespace dia {

namespace ukernel {

static std::shared_ptr<dia::ukernel::PluginEntryObject> g_LibDiagExtensionsPluginEntryObjPtr { nullptr };
static std::shared_ptr<dia::ukernel::PluginManifest>    g_LibDiagExtensionsPluginManifestPtr { nullptr };

class UTPluginManager
   : public ::testing::Test
{
public:
   UTPluginManager() = default;

   ~UTPluginManager() = default;

   // ------------------------------------------------------------------

   static std::shared_ptr<dia::ukernel::PluginManifest> dia_myTest_makeManifest()
   {
      DIA_TR_SCOPE();

      // we want to create a new Plugin on each call, so we dont check if g_LibDiagExtensionsPluginManifestPtr is already
      // initialized
      std::vector<std::string> const plugin_libName { "libMyTest.so" };
      std::string const              plugin_version { "0.0.1" };
      std::vector<std::string> const plugin_dependencies {};

      // create Manifest for Plugin
      g_LibDiagExtensionsPluginManifestPtr =
         std::make_shared<dia::ukernel::PluginManifest>( "myTest", plugin_libName, plugin_version, plugin_dependencies );

      return g_LibDiagExtensionsPluginManifestPtr;
   }

   // ------------------------------------------------------------------

   static std::shared_ptr<dia::ukernel::PluginEntryObject> dia_myTest_makeEntryObject()
   {
      DIA_TR_SCOPE();

      // we want to create a new Plugin on each call, so we dont check if g_LibDiagExtensionsPluginEntryObjPtr is already
      // initialized
      g_LibDiagExtensionsPluginEntryObjPtr = std::make_shared<dia::ukernel::PluginEntryObject>( "libMyTest.so" );

      if( nullptr == g_LibDiagExtensionsPluginEntryObjPtr )
      {
         DIA_TR_WRN( "std::make_shared failed for g_LibDiagExtensionsPluginEntryObjPtr!" );
      }
      else
      {
         DIA_TR_INF( "g_LibDiagExtensionsPluginEntryObjPtr created." );
         g_LibDiagExtensionsPluginEntryObjPtr->m_pPlugin = std::make_unique<MockPlugin>();
      }

      return g_LibDiagExtensionsPluginEntryObjPtr;
   }

protected:
   void SetUp() override;
   void TearDown() override;

protected:
   PluginManager* m_TestObj { nullptr };
};

// ------------------------------------------------------------------

void UTPluginManager::SetUp()
{
   m_TestObj = getInstanceOfPluginManager();
   assert( nullptr != m_TestObj );
}

// ------------------------------------------------------------------

void UTPluginManager::TearDown()
{
   releaseInstanceOfPluginManager();
   m_TestObj = nullptr;
}

// ------------------------------------------------------------------

//! Call add and register new Plugins, but Plugin list is empty
//!
/// Description:
///    Call add and register new Plugins, but Plugin list is empty
///
/// Expected result:
///    DIA_SUCCESS
TEST_F( UTPluginManager, addNewRegisteredPluginsEmpty )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addNewRegisteredPlugins() );
}

// ------------------------------------------------------------------


/// Description:
///    Register a new Plugin and add and register it
///
/// Expected result:
///    Plugins will go through first stage of Pipeline.
TEST_F( UTPluginManager, addNewRegisteredPlugins )
{
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->registerPlugin( "myTest", dia_myTest_makeManifest, dia_myTest_makeEntryObject ) );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addNewRegisteredPlugins() );

   ASSERT_EQ( 1U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->resolveDependenciesForPlugins() );

   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 1U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );
}

// ------------------------------------------------------------------

//! Add a new Plugin and walk though complete pipeline and remove plugin afterwards.
/// Description:
///    Add a new Plugin directly. Setup, install activate and deactivate, deinstall and shutdown.
///
/// Expected result:
///    Plugin will go through complete pipeline.
TEST_F( UTPluginManager, addPlugins )
{
   std::shared_ptr<MockPlugin> l_plugin1 = std::make_shared<MockPlugin>( "myTest1" );
   std::shared_ptr<MockPlugin> l_plugin2 = std::make_shared<MockPlugin>( "myTest2" );
   std::shared_ptr<MockPlugin> l_plugin3 = std::make_shared<MockPlugin>( "myTest3" );
   std::shared_ptr<MockPlugin> l_plugin4 = std::make_shared<MockPlugin>( "myTest4" );
   std::shared_ptr<MockPlugin> l_plugin5 = std::make_shared<MockPlugin>( "myTest5" );
   std::shared_ptr<MockPlugin> l_plugin6 = std::make_shared<MockPlugin>( "myTest6" );

   std::list<std::shared_ptr<Plugin>> l_pluginList;

   l_pluginList.push_back( l_plugin1 );
   l_pluginList.push_back( l_plugin2 );
   l_pluginList.push_back( l_plugin3 );
   l_pluginList.push_back( l_plugin4 );
   l_pluginList.push_back( l_plugin5 );
   l_pluginList.push_back( l_plugin6 );

   ::testing::Sequence seq;

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( l_pluginList ) );
   // This Plugin should now be in the pending for resolve dependencies stage
   ASSERT_EQ( l_pluginList.size(), m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );

   // Since we are resolve dependencies, setup, install etc stages should be empty
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   EXPECT_CALL( *l_plugin1, setupPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin2, setupPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin3, setupPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin4, setupPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin5, setupPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin6, setupPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->resolveDependenciesForPlugins() );

   // This Plugin should now be in the pending for installation stage
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( l_pluginList.size(), m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   EXPECT_CALL( *l_plugin1, installPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin2, installPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin3, installPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin4, installPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin5, installPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin6, installPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->installPlugins() );

   // This Plugin should now be in the pending for activation stage
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( l_pluginList.size(), m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   EXPECT_CALL( *l_plugin1, activatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin2, activatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin3, activatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin4, activatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin5, activatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin6, activatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->activatePlugins() );

   // This Plugin should now be in the pending for activation stage
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( l_pluginList.size(), m_TestObj->getNumberOfActivatedPlugins() );

   // now we will perform the complete pipeline backwards.

   EXPECT_CALL( *l_plugin6, deactivatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin5, deactivatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin4, deactivatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin3, deactivatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin2, deactivatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin1, deactivatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->deactivatePlugins() );

   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( l_pluginList.size(), m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   EXPECT_CALL( *l_plugin6, deinstallPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin5, deinstallPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin4, deinstallPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin3, deinstallPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin2, deinstallPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin1, deinstallPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->deinstallPlugins() );

   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( l_pluginList.size(), m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   EXPECT_CALL( *l_plugin6, shutdownPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin5, shutdownPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin4, shutdownPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin3, shutdownPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin2, shutdownPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin1, shutdownPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->shutdownPlugins() );

   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( l_pluginList.size(), m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );
}

// ------------------------------------------------------------------

//! Add the same Plugin twice.
/// Description:
///    Add the same Plugin twice.
///
/// Expected result:
///    Only one plugin should be in the pipeline.
TEST_F( UTPluginManager, addPluginsTwice )
{
   // Creating 2 Plugins with the same name, therefore only of them should be added
   std::shared_ptr<MockPlugin> l_plugin1 = std::make_shared<MockPlugin>( "myTest" );
   std::shared_ptr<MockPlugin> l_plugin2 = std::make_shared<MockPlugin>( "myTest" );

   std::list<std::shared_ptr<Plugin>> l_pluginList;

   l_pluginList.push_back( l_plugin1 );
   l_pluginList.push_back( l_plugin2 );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( l_pluginList ) );
   // Only one Plugin should now be in the pending for resolve dependencies stage
   ASSERT_EQ( 1U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );

   // Since we are resolve dependencies, setup, install etc stages should be empty
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );
}

// ------------------------------------------------------------------

//! Add two nullptr Plugins.
/// Description:
///    Try to add a Plugin (nullptr).
///
/// Expected result:
///    No plugin shall be added and we shall return an Error.
TEST_F( UTPluginManager, addPluginsNullptr )
{
   // Creating 2 Plugins with the same name, therefore only of them should be added
   std::shared_ptr<MockPlugin> l_plugin1 { nullptr };
   std::shared_ptr<MockPlugin> l_plugin2 { nullptr };

   std::list<std::shared_ptr<Plugin>> l_pluginList;

   l_pluginList.push_back( l_plugin1 );
   l_pluginList.push_back( l_plugin2 );

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_TestObj->addPlugins( l_pluginList ) );
   // Only one Plugin should now be in the pending for resolve dependencies stage
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );

   // Since we are resolve dependencies, setup, install etc stages should be empty
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );
}

// ------------------------------------------------------------------

//! Add the Plugin with dependencies
/// Description:
///    Add the Plugin with dependencies
///
/// Expected result:
///    Installation order will be ensured.
TEST_F( UTPluginManager, addPluginsWithDepsResolved )
{
   // Creating 2 Plugins with one depends on the other one
   std::shared_ptr<MockPlugin> l_plugin1 = std::make_shared<MockPlugin>( "myTest" );

   EXPECT_CALL( *l_plugin1, setupPlugin() ).Times( 1 ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   l_plugin1->addDependency( "Dummy" );
   l_plugin1->setDependenciesToResolved();

   std::list<std::shared_ptr<Plugin>> l_pluginList;

   l_pluginList.push_back( l_plugin1 );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( l_pluginList ) );
   // Only one Plugin should now be in the pending for resolve dependencies stage
   ASSERT_EQ( 1U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );

   // Since we are resolve dependencies, setup, install etc stages should be empty
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->resolveDependenciesForPlugins() );

   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 1U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );
}

// ------------------------------------------------------------------

//! Add two new Plugins but the first one depends on the second one.
//! Order: Plugin1 (depends on Plugin2), Plugin2
/// Description:
///    Add two new Plugins but the first one depends on the second one. Order: Plugin1 (depends on Plugin2), Plugin2
///
/// Expected result:
///    Add plugins in the correct order into the pipeline.
TEST_F( UTPluginManager, addPluginsWithDependenciesPluginOrder1 )
{
   std::shared_ptr<MockPlugin> l_plugin1 = std::make_shared<MockPlugin>( "myTest1" );
   std::shared_ptr<MockPlugin> l_plugin2 = std::make_shared<MockPlugin>( "myTest2" );

   l_plugin1->addDependency( "myTest2" );

   std::list<std::shared_ptr<Plugin>> l_pluginList1;

   l_pluginList1.push_back( l_plugin1 );
   l_pluginList1.push_back( l_plugin2 );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( l_pluginList1 ) );

   ASSERT_EQ( l_pluginList1.size(), m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   EXPECT_CALL( *l_plugin1, setupPlugin() ).Times( 1 );
   EXPECT_CALL( *l_plugin2, setupPlugin() ).Times( 1 );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->resolveDependenciesForPlugins() );

   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( l_pluginList1.size(), m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );
}

// ------------------------------------------------------------------

//! Add two new Plugins but the first one depends on the second one.
//! Order: Plugin2, Plugin1 (depends on Plugin2)
/// Description:
///    Add two new Plugins but the first one depends on the second one. Order: Plugin2, Plugin1 (depends on Plugin2)
///
/// Expected result:
///    Add plugins in the correct order into the pipeline.
TEST_F( UTPluginManager, addPluginsWithDependenciesPluginOrder2 )
{
   std::shared_ptr<MockPlugin> l_plugin1 = std::make_shared<MockPlugin>( "myTest1" );
   std::shared_ptr<MockPlugin> l_plugin2 = std::make_shared<MockPlugin>( "myTest2" );

   EXPECT_CALL( *l_plugin1, setupPlugin() ).Times( 1 ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *l_plugin2, setupPlugin() ).Times( 1 ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   l_plugin1->addDependency( "myTest2" );

   std::list<std::shared_ptr<Plugin>> l_pluginList1;
   std::list<std::shared_ptr<Plugin>> l_pluginList2;

   l_pluginList1.push_back( l_plugin1 );
   l_pluginList2.push_back( l_plugin2 );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( l_pluginList2 ) );

   ASSERT_EQ( 1U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->resolveDependenciesForPlugins() );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( l_pluginList1 ) );

   ASSERT_EQ( 1U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 1U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->resolveDependenciesForPlugins() );

   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 2U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );
}

// ------------------------------------------------------------------

//! Add two new Plugins separately but the first one depends on the second one.
//! Order: Plugin2, Plugin1 (depends on Plugin2)
/// Description:
///    Add two new Plugins separately but the first one depends on the second one. Order: Plugin2, Plugin1 (depends on Plugin2)
///
/// Expected result:
///    Add plugins in the correct order into the pipeline.
TEST_F( UTPluginManager, addPluginsWithDependenciesPluginOrder3 )
{
   std::shared_ptr<MockPlugin> l_plugin1 = std::make_shared<MockPlugin>( "myTest1" );
   std::shared_ptr<MockPlugin> l_plugin2 = std::make_shared<MockPlugin>( "myTest2" );

   EXPECT_CALL( *l_plugin1, setupPlugin() ).Times( 1 );
   EXPECT_CALL( *l_plugin2, setupPlugin() ).Times( 1 );

   l_plugin1->addDependency( "myTest2" );

   std::list<std::shared_ptr<Plugin>> l_pluginList1;
   std::list<std::shared_ptr<Plugin>> l_pluginList2;

   l_pluginList1.push_back( l_plugin1 );
   l_pluginList2.push_back( l_plugin2 );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( l_pluginList1 ) );

   ASSERT_EQ( 1U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->resolveDependenciesForPlugins() );

   ASSERT_EQ( 1U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( l_pluginList2 ) );

   ASSERT_EQ( 2U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->resolveDependenciesForPlugins() );

   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 2U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );
}

// ------------------------------------------------------------------

/// Description:
///    Add Plugins but dependencies cannot be resolved for all plugins.
///
/// Expected result:
///    Only plugin with resolved dependencies should be in the pipeline.
TEST_F( UTPluginManager, addPluginsWithDependenciesFailed )
{
   std::shared_ptr<MockPlugin> l_plugin1 = std::make_shared<MockPlugin>( "myTest1" );
   std::shared_ptr<MockPlugin> l_plugin2 = std::make_shared<MockPlugin>( "myTest2" );

   // since the dependency for l_plugin1 cannot be fullfilled, setup is not called for this
   EXPECT_CALL( *l_plugin1, setupPlugin() ).Times( 0 );
   EXPECT_CALL( *l_plugin2, setupPlugin() ).Times( 1 );

   l_plugin1->addDependency( "myTest3" );

   std::list<std::shared_ptr<Plugin>> l_pluginList1;
   std::list<std::shared_ptr<Plugin>> l_pluginList2;

   l_pluginList1.push_back( l_plugin1 );
   l_pluginList2.push_back( l_plugin2 );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( l_pluginList1 ) );

   ASSERT_EQ( 1U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->resolveDependenciesForPlugins() );

   ASSERT_EQ( 1U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( l_pluginList2 ) );

   ASSERT_EQ( 2U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->resolveDependenciesForPlugins() );

   ASSERT_EQ( 1U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 1U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );
}

// ------------------------------------------------------------------

/// Description:
///    Add Plugins with cyclic dependencies.
///
/// Expected result:
///    No plugin should be in the pipeline.
TEST_F( UTPluginManager, addPluginsWithCyclicDependencies )
{
   std::shared_ptr<MockPlugin> l_plugin1 = std::make_shared<MockPlugin>( "myTest1" );
   std::shared_ptr<MockPlugin> l_plugin2 = std::make_shared<MockPlugin>( "myTest2" );

   // since the dependency for l_plugin1 and l_plugin2 cannot be fullfilled, setup is not called for this
   EXPECT_CALL( *l_plugin1, setupPlugin() ).Times( 0 );
   EXPECT_CALL( *l_plugin2, setupPlugin() ).Times( 0 );

   l_plugin1->addDependency( "myTest2" );
   l_plugin2->addDependency( "myTest1" );

   std::list<std::shared_ptr<Plugin>> l_pluginList1;
   std::list<std::shared_ptr<Plugin>> l_pluginList2;

   l_pluginList1.push_back( l_plugin1 );
   l_pluginList2.push_back( l_plugin2 );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( l_pluginList1 ) );

   ASSERT_EQ( 1U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->resolveDependenciesForPlugins() );

   ASSERT_EQ( 1U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( l_pluginList2 ) );

   ASSERT_EQ( 2U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->resolveDependenciesForPlugins() );

   ASSERT_EQ( 2U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );
}

// ----------------------------------------------------------------------------------------------------------------- //

//! Add install and deinstall Plugin (inclusive failed part as well)
/// Description:
///    Add install and deinstall Plugin (inclusive failed part as well)
///
/// Expected result:
///    Move Plugin through complete pipeline.
TEST_F( UTPluginManager, installAndDeinstallPlugins )
{
   std::shared_ptr<MockPlugin> l_plugin = std::make_shared<MockPlugin>( "myTest" );

   std::list<std::shared_ptr<Plugin>> l_pluginList;

   l_pluginList.push_back( l_plugin );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( l_pluginList ) );

   EXPECT_CALL( *l_plugin, setupPlugin() ).Times( 2 ).WillOnce( testing::Return( DIA_FAILED ) )
   .WillOnce( testing::Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_FAILED, m_TestObj->resolveDependenciesForPlugins() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->resolveDependenciesForPlugins() );

   EXPECT_CALL( *l_plugin, installPlugin() ).Times( 2 ).WillOnce( testing::Return( DIA_FAILED ) )
   .WillOnce( testing::Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_FAILED, m_TestObj->installPlugins() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->installPlugins() );

   // now we will perform the complete pipeline backwards.

   EXPECT_CALL( *l_plugin, deinstallPlugin() ).Times( 2 ).WillOnce( testing::Return( DIA_FAILED ) )
   .WillOnce( testing::Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_FAILED, m_TestObj->deinstallPlugins() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->deinstallPlugins() );

   EXPECT_CALL( *l_plugin, shutdownPlugin() ).Times( 2 ).WillOnce( testing::Return( DIA_FAILED ) )
   .WillOnce( testing::Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_FAILED, m_TestObj->shutdownPlugins() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->shutdownPlugins() );
}

//! Add install and deinstall Plugin (cover failed part as well)
TEST_F( UTPluginManager, activateAndDeactivatePlugins )
{
   std::shared_ptr<MockPlugin> l_plugin = std::make_shared<MockPlugin>( "myTest" );

   std::list<std::shared_ptr<Plugin>> l_pluginList;

   l_pluginList.push_back( l_plugin );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( l_pluginList ) );

   EXPECT_CALL( *l_plugin, setupPlugin() ).Times( 2 ).WillOnce( testing::Return( DIA_FAILED ) )
   .WillOnce( testing::Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_FAILED, m_TestObj->resolveDependenciesForPlugins() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->resolveDependenciesForPlugins() );

   EXPECT_CALL( *l_plugin, installPlugin() ).Times( 2 ).WillOnce( testing::Return( DIA_FAILED ) )
   .WillOnce( testing::Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_FAILED, m_TestObj->installPlugins() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->installPlugins() );

   EXPECT_CALL( *l_plugin, activatePlugin() ).Times( 2 ).WillOnce( testing::Return( DIA_FAILED ) )
   .WillOnce( testing::Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_FAILED, m_TestObj->activatePlugins() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->activatePlugins() );

   // now we will perform the complete pipeline backwards.

   EXPECT_CALL( *l_plugin, deactivatePlugin() ).Times( 2 ).WillOnce( testing::Return( DIA_FAILED ) )
   .WillOnce( testing::Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_FAILED, m_TestObj->deactivatePlugins() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->deactivatePlugins() );

   EXPECT_CALL( *l_plugin, deinstallPlugin() ).Times( 2 ).WillOnce( testing::Return( DIA_FAILED ) )
   .WillOnce( testing::Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_FAILED, m_TestObj->deinstallPlugins() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->deinstallPlugins() );

   EXPECT_CALL( *l_plugin, shutdownPlugin() ).Times( 2 ).WillOnce( testing::Return( DIA_FAILED ) )
   .WillOnce( testing::Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_FAILED, m_TestObj->shutdownPlugins() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->shutdownPlugins() );
}

} // namespace ukernel

} // namespace dia
