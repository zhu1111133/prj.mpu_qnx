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
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_PluginManager.h"
#include "dia_MockPlugin.h"

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h" // Brings in Google Mock.

// C++ standard library headers
#include <memory>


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
   auto plugin1 = std::make_shared<MockPlugin>( "myTest1" );
   auto plugin2 = std::make_shared<MockPlugin>( "myTest2" );
   auto plugin3 = std::make_shared<MockPlugin>( "myTest3" );
   auto plugin4 = std::make_shared<MockPlugin>( "myTest4" );
   auto plugin5 = std::make_shared<MockPlugin>( "myTest5" );
   auto plugin6 = std::make_shared<MockPlugin>( "myTest6" );

   std::list<std::shared_ptr<Plugin>> pluginList;

   pluginList.push_back( plugin1 );
   pluginList.push_back( plugin2 );
   pluginList.push_back( plugin3 );
   pluginList.push_back( plugin4 );
   pluginList.push_back( plugin5 );
   pluginList.push_back( plugin6 );

   ::testing::Sequence seq;

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( pluginList ) );
   // This Plugin should now be in the pending for resolve dependencies stage
   ASSERT_EQ( pluginList.size(), m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );

   // Since we are resolve dependencies, setup, install etc stages should be empty
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   EXPECT_CALL( *plugin1, setupPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin2, setupPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin3, setupPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin4, setupPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin5, setupPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin6, setupPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->resolveDependenciesForPlugins() );

   // This Plugin should now be in the pending for installation stage
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( pluginList.size(), m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   EXPECT_CALL( *plugin1, installPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin2, installPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin3, installPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin4, installPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin5, installPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin6, installPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->installPlugins() );

   // This Plugin should now be in the pending for activation stage
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( pluginList.size(), m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   EXPECT_CALL( *plugin1, activatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin2, activatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin3, activatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin4, activatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin5, activatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin6, activatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->activatePlugins() );

   // This Plugin should now be in the pending for activation stage
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( pluginList.size(), m_TestObj->getNumberOfActivatedPlugins() );

   // now we will perform the complete pipeline backwards.

   EXPECT_CALL( *plugin6, deactivatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin5, deactivatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin4, deactivatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin3, deactivatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin2, deactivatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin1, deactivatePlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->deactivatePlugins() );

   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( pluginList.size(), m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   EXPECT_CALL( *plugin6, deinstallPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin5, deinstallPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin4, deinstallPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin3, deinstallPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin2, deinstallPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin1, deinstallPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->deinstallPlugins() );

   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( pluginList.size(), m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   EXPECT_CALL( *plugin6, shutdownPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin5, shutdownPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin4, shutdownPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin3, shutdownPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin2, shutdownPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin1, shutdownPlugin() ).Times( 1 ).InSequence( seq ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->shutdownPlugins() );

   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( pluginList.size(), m_TestObj->getNumberOfPluginRepoPendingForSetup() );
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
   auto plugin1 = std::make_shared<MockPlugin>( "myTest" );
   auto plugin2 = std::make_shared<MockPlugin>( "myTest" );

   std::list<std::shared_ptr<Plugin>> pluginList;

   pluginList.push_back( plugin1 );
   pluginList.push_back( plugin2 );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( pluginList ) );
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
   std::shared_ptr<MockPlugin> plugin1 { nullptr };
   std::shared_ptr<MockPlugin> plugin2 { nullptr };

   std::list<std::shared_ptr<Plugin>> pluginList;

   pluginList.push_back( plugin1 );
   pluginList.push_back( plugin2 );

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_TestObj->addPlugins( pluginList ) );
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
   auto plugin1 = std::make_shared<MockPlugin>( "myTest" );

   EXPECT_CALL( *plugin1, setupPlugin() ).Times( 1 ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   plugin1->addDependency( "Dummy" );
   plugin1->setDependenciesToResolved();

   std::list<std::shared_ptr<Plugin>> pluginList;

   pluginList.push_back( plugin1 );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( pluginList ) );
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
   auto plugin1 = std::make_shared<MockPlugin>( "myTest1" );
   auto plugin2 = std::make_shared<MockPlugin>( "myTest2" );

   plugin1->addDependency( "myTest2" );

   std::list<std::shared_ptr<Plugin>> pluginList1;

   pluginList1.push_back( plugin1 );
   pluginList1.push_back( plugin2 );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( pluginList1 ) );

   ASSERT_EQ( pluginList1.size(), m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   EXPECT_CALL( *plugin1, setupPlugin() ).Times( 1 );
   EXPECT_CALL( *plugin2, setupPlugin() ).Times( 1 );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->resolveDependenciesForPlugins() );

   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( pluginList1.size(), m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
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
   auto plugin1 = std::make_shared<MockPlugin>( "myTest1" );
   auto plugin2 = std::make_shared<MockPlugin>( "myTest2" );

   EXPECT_CALL( *plugin1, setupPlugin() ).Times( 1 ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );
   EXPECT_CALL( *plugin2, setupPlugin() ).Times( 1 ).WillRepeatedly( testing::Return( DIA_SUCCESS ) );

   plugin1->addDependency( "myTest2" );

   std::list<std::shared_ptr<Plugin>> pluginList1;
   std::list<std::shared_ptr<Plugin>> pluginList2;

   pluginList1.push_back( plugin1 );
   pluginList2.push_back( plugin2 );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( pluginList2 ) );

   ASSERT_EQ( 1U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->resolveDependenciesForPlugins() );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( pluginList1 ) );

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
   auto plugin1 = std::make_shared<MockPlugin>( "myTest1" );
   auto plugin2 = std::make_shared<MockPlugin>( "myTest2" );

   EXPECT_CALL( *plugin1, setupPlugin() ).Times( 1 );
   EXPECT_CALL( *plugin2, setupPlugin() ).Times( 1 );

   plugin1->addDependency( "myTest2" );

   std::list<std::shared_ptr<Plugin>> pluginList1;
   std::list<std::shared_ptr<Plugin>> pluginList2;

   pluginList1.push_back( plugin1 );
   pluginList2.push_back( plugin2 );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( pluginList1 ) );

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

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( pluginList2 ) );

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

//! Add five new Plugins where plugin i depends on all following added plugins.
//! Order: Plugin5, Plugin4, Plugin3, Plugin2, Plugin1 (inverse dependency order)
/// Description:
///    Add five new Plugins where plugin i depends on all following added plugins.
///
/// Expected result:
///    Add plugins in the correct order into the pipeline.
TEST_F( UTPluginManager, addPluginsWithDependenciesPluginInverse )
{
   auto plugin1_sp { std::make_shared<MockPlugin>( "myTest1" ) };
   auto plugin2_sp { std::make_shared<MockPlugin>( "myTest2" ) };
   auto plugin3_sp { std::make_shared<MockPlugin>( "myTest3" ) };
   auto plugin4_sp { std::make_shared<MockPlugin>( "myTest4" ) };
   auto plugin5_sp { std::make_shared<MockPlugin>( "myTest5" ) };

   EXPECT_CALL( *plugin1_sp, setupPlugin() ).Times( 1 );
   EXPECT_CALL( *plugin2_sp, setupPlugin() ).Times( 1 );
   EXPECT_CALL( *plugin3_sp, setupPlugin() ).Times( 1 );
   EXPECT_CALL( *plugin4_sp, setupPlugin() ).Times( 1 );
   EXPECT_CALL( *plugin5_sp, setupPlugin() ).Times( 1 );

   plugin1_sp->addDependency( "myTest2" );
   plugin1_sp->addDependency( "myTest3" );
   plugin1_sp->addDependency( "myTest4" );
   plugin1_sp->addDependency( "myTest5" );

   plugin2_sp->addDependency( "myTest3" );
   plugin2_sp->addDependency( "myTest4" );
   plugin2_sp->addDependency( "myTest5" );

   plugin3_sp->addDependency( "myTest4" );
   plugin3_sp->addDependency( "myTest5" );

   plugin4_sp->addDependency( "myTest5" );

   std::list<std::shared_ptr<Plugin>> pluginList1;

   pluginList1.push_back( plugin1_sp );
   pluginList1.push_back( plugin2_sp );
   pluginList1.push_back( plugin3_sp );
   pluginList1.push_back( plugin4_sp );
   pluginList1.push_back( plugin5_sp );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( pluginList1 ) );

   ASSERT_EQ( pluginList1.size(), m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForActivation() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfActivatedPlugins() );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->resolveDependenciesForPlugins() );

   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForDepResolve() );
   ASSERT_EQ( 0U, m_TestObj->getNumberOfPluginRepoPendingForSetup() );
   ASSERT_EQ( pluginList1.size(), m_TestObj->getNumberOfPluginRepoPendingForInstallation() );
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
   auto plugin1_sp { std::make_shared<MockPlugin>( "myTest1" ) };
   auto plugin2_sp { std::make_shared<MockPlugin>( "myTest2" ) };

   // since the dependency for plugin1 cannot be fullfilled, setup is not called for this
   EXPECT_CALL( *plugin1_sp, setupPlugin() ).Times( 0 );
   EXPECT_CALL( *plugin2_sp, setupPlugin() ).Times( 1 );

   plugin1_sp->addDependency( "myTest3" );

   std::list<std::shared_ptr<Plugin>> pluginList1;
   std::list<std::shared_ptr<Plugin>> pluginList2;

   pluginList1.push_back( plugin1_sp );
   pluginList2.push_back( plugin2_sp );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( pluginList1 ) );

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

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( pluginList2 ) );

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
   auto plugin1 = std::make_shared<MockPlugin>( "myTest1" );
   auto plugin2 = std::make_shared<MockPlugin>( "myTest2" );

   // since the dependency for plugin1 and plugin2 cannot be fullfilled, setup is not called for this
   EXPECT_CALL( *plugin1, setupPlugin() ).Times( 0 );
   EXPECT_CALL( *plugin2, setupPlugin() ).Times( 0 );

   plugin1->addDependency( "myTest2" );
   plugin2->addDependency( "myTest1" );

   std::list<std::shared_ptr<Plugin>> pluginList1;
   std::list<std::shared_ptr<Plugin>> pluginList2;

   pluginList1.push_back( plugin1 );
   pluginList2.push_back( plugin2 );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( pluginList1 ) );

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

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( pluginList2 ) );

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
   auto plugin = std::make_shared<MockPlugin>( "myTest" );

   std::list<std::shared_ptr<Plugin>> pluginList;

   pluginList.push_back( plugin );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( pluginList ) );

   EXPECT_CALL( *plugin, setupPlugin() ).Times( 2 ).WillOnce( testing::Return( DIA_FAILED ) )
   .WillOnce( testing::Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_FAILED, m_TestObj->resolveDependenciesForPlugins() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->resolveDependenciesForPlugins() );

   EXPECT_CALL( *plugin, installPlugin() ).Times( 2 ).WillOnce( testing::Return( DIA_FAILED ) )
   .WillOnce( testing::Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_FAILED, m_TestObj->installPlugins() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->installPlugins() );

   // now we will perform the complete pipeline backwards.

   EXPECT_CALL( *plugin, deinstallPlugin() ).Times( 2 ).WillOnce( testing::Return( DIA_FAILED ) )
   .WillOnce( testing::Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_FAILED, m_TestObj->deinstallPlugins() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->deinstallPlugins() );

   EXPECT_CALL( *plugin, shutdownPlugin() ).Times( 2 ).WillOnce( testing::Return( DIA_FAILED ) )
   .WillOnce( testing::Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_FAILED, m_TestObj->shutdownPlugins() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->shutdownPlugins() );
}

//! Add install and deinstall Plugin (cover failed part as well)
TEST_F( UTPluginManager, activateAndDeactivatePlugins )
{
   auto plugin = std::make_shared<MockPlugin>( "myTest" );

   std::list<std::shared_ptr<Plugin>> pluginList;

   pluginList.push_back( plugin );

   ASSERT_EQ( DIA_SUCCESS, m_TestObj->addPlugins( pluginList ) );

   EXPECT_CALL( *plugin, setupPlugin() ).Times( 2 ).WillOnce( testing::Return( DIA_FAILED ) )
   .WillOnce( testing::Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_FAILED, m_TestObj->resolveDependenciesForPlugins() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->resolveDependenciesForPlugins() );

   EXPECT_CALL( *plugin, installPlugin() ).Times( 2 ).WillOnce( testing::Return( DIA_FAILED ) )
   .WillOnce( testing::Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_FAILED, m_TestObj->installPlugins() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->installPlugins() );

   EXPECT_CALL( *plugin, activatePlugin() ).Times( 2 ).WillOnce( testing::Return( DIA_FAILED ) )
   .WillOnce( testing::Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_FAILED, m_TestObj->activatePlugins() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->activatePlugins() );

   // now we will perform the complete pipeline backwards.

   EXPECT_CALL( *plugin, deactivatePlugin() ).Times( 2 ).WillOnce( testing::Return( DIA_FAILED ) )
   .WillOnce( testing::Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_FAILED, m_TestObj->deactivatePlugins() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->deactivatePlugins() );

   EXPECT_CALL( *plugin, deinstallPlugin() ).Times( 2 ).WillOnce( testing::Return( DIA_FAILED ) )
   .WillOnce( testing::Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_FAILED, m_TestObj->deinstallPlugins() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->deinstallPlugins() );

   EXPECT_CALL( *plugin, shutdownPlugin() ).Times( 2 ).WillOnce( testing::Return( DIA_FAILED ) )
   .WillOnce( testing::Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_FAILED, m_TestObj->shutdownPlugins() );
   ASSERT_EQ( DIA_SUCCESS, m_TestObj->shutdownPlugins() );
}

// ----------------------------------------------------------------------------------------------------------------- //

class MyMockPluginManager
   : public PluginManager
{
public:
   MyMockPluginManager() = default;

   virtual ~MyMockPluginManager() = default;

   bool isPluginInList( std::list<std::shared_ptr<Plugin>> const& f_PluginList, UID const f_UID ) const override
   {
      return PluginManager::isPluginInList( f_PluginList, f_UID );
   }

   bool isPluginInList( std::list<std::shared_ptr<Plugin>> const& f_PluginList, std::string const& f_Name ) const override
   {
      return PluginManager::isPluginInList( f_PluginList, f_Name );
   }

   tDiaResult resolveDependencies( std::shared_ptr<Plugin> f_spPlugin ) override
   {
      return PluginManager::resolveDependencies( f_spPlugin );
   }

   void addPluginDirectly( std::shared_ptr<Plugin> const& f_plugin_sp )
   {
      m_pluginRep[1U] = f_plugin_sp;
      (void) m_PluginRepo.find( f_plugin_sp->getUID() );
   }
};

// This test is for coverage of bool PluginManager::isPluginInList( std::list<std::shared_ptr<Plugin>> const& f_PluginList, UID const f_UID ) const
// for the case that f_PluginList contains a nullptr element
TEST_F( UTPluginManager, isPluginInListWithNullptr )
{
   MyMockPluginManager                myMockPluginManager;
   std::shared_ptr<MockPlugin>        plugin_sp { std::make_shared<MockPlugin>( "myTest1" ) };
   std::list<std::shared_ptr<Plugin>> pluginList;

   pluginList.push_back( nullptr );
   ASSERT_FALSE( myMockPluginManager.isPluginInList( pluginList, plugin_sp->getUID() ) );
}

// This test is for coverage of bool PluginManager::isPluginInList( std::list<std::shared_ptr<Plugin>> const& f_PluginList, std::string const& f_Name ) const
// for the case that f_PluginList contains a nullptr element
TEST_F( UTPluginManager, isPluginInListWithNullptr2 )
{
   MyMockPluginManager                myMockPluginManager;
   std::shared_ptr<MockPlugin>        plugin_sp { std::make_shared<MockPlugin>( "myTest1" ) };
   std::list<std::shared_ptr<Plugin>> pluginList;

   pluginList.push_back( nullptr );
   ASSERT_FALSE( myMockPluginManager.isPluginInList( pluginList, plugin_sp->getName() ) );
}

// This test is for coverage of tDiaResult PluginManager::resolveDependencies( std::shared_ptr<Plugin> f_spPlugin )
// for the case that f_spPlugin is a nullptr
TEST_F( UTPluginManager, resolveDependenciesWithNullptr )
{
   MyMockPluginManager         myMockPluginManager;
   std::shared_ptr<MockPlugin> plugin_sp { nullptr };

   ASSERT_EQ( DIA_E_INVALID_POINTER, myMockPluginManager.resolveDependencies( plugin_sp ) );
}

// This test is for coverage of tDiaResult PluginManager::resolveDependencies( std::shared_ptr<Plugin> f_spPlugin )
// for the case that f_spPlugin->hasDependencies() returns false
TEST_F( UTPluginManager, resolveDependenciesWithNoDependencies )
{
   MyMockPluginManager myMockPluginManager;
   auto                plugin_sp = std::make_shared<MockPlugin>( "myTest1" );

   ASSERT_EQ( DIA_SUCCESS, myMockPluginManager.resolveDependencies( plugin_sp ) );
}

// This test is for coverage of tDiaResult PluginManager::resolveDependencies( std::shared_ptr<Plugin> f_spPlugin )
// for the case that resolveDependenciesForPlugins() is called a second time with the same f_spPlugin
TEST_F( UTPluginManager, resolveDependenciesForPluginsWithSamePlugin )
{
   MyMockPluginManager myMockPluginManager;
   auto                plugin_sp = std::make_shared<MockPlugin>( "myTest1" );

   // add plugin directly (only for this test)
   myMockPluginManager.addPluginDirectly( plugin_sp );

   ASSERT_EQ( DIA_SUCCESS, myMockPluginManager.resolveDependencies( plugin_sp ) );
}

// This test is for coverage of tDiaResult PluginManager::resolveDependencies( std::shared_ptr<Plugin> f_spPlugin )
// for the case that f_spPlugin is already part of m
TEST_F( UTPluginManager, resolveDependenciesForExistingElement )
{
   MyMockPluginManager myMockPluginManager;

   auto plugin1_sp { std::make_shared<MockPlugin>( "myTest1" ) };
   auto plugin2_sp { std::make_shared<MockPlugin>( "myTest2" ) };

   std::list<std::shared_ptr<Plugin>> pluginList;

   pluginList.push_back( plugin1_sp );
   pluginList.push_back( plugin2_sp );

   ASSERT_EQ( DIA_SUCCESS, myMockPluginManager.addPlugins( pluginList ) );
   ASSERT_EQ( DIA_SUCCESS, myMockPluginManager.resolveDependenciesForPlugins() );
   ASSERT_EQ( DIA_SUCCESS, myMockPluginManager.installPlugins() );
   ASSERT_EQ( DIA_SUCCESS, myMockPluginManager.activatePlugins() );

   ASSERT_EQ( DIA_SUCCESS, myMockPluginManager.resolveDependencies( plugin1_sp ) );

   // now we will perform the complete pipeline backwards.
   ASSERT_EQ( DIA_SUCCESS, myMockPluginManager.deactivatePlugins() );
   ASSERT_EQ( DIA_SUCCESS, myMockPluginManager.deinstallPlugins() );
   ASSERT_EQ( DIA_SUCCESS, myMockPluginManager.shutdownPlugins() );
}

}    // namespace ukernel

}    // namespace dia
