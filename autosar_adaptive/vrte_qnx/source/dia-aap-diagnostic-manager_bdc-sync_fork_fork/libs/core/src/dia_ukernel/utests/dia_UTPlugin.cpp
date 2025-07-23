/*!
 * \file
 *
 * \brief      UT for Plugin Class
 *
 * \details    UT for Plugin Class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_MockPlugin.h"
#include "dia_Profiler.h"
#include "dia_MockContextManager.h"

// 3rd library headers
#include "gtest/gtest.h"

// C++ standard library headers


namespace dia {

namespace ukernel {

class UTPlugin
   : public ::testing::Test
{
public:
   UTPlugin()
   {
   }

   ~UTPlugin()
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

   // protected:
   std::shared_ptr<Plugin> mTestObj { nullptr };
};

void UTPlugin::SetUp()
{
   std::string l_Name { "mTestObj" };

   mTestObj = std::make_shared<Plugin>( l_Name );
   ASSERT_NE( nullptr, mTestObj );
   ASSERT_EQ( l_Name, mTestObj->getName() );
}

void UTPlugin::TearDown()
{
   mTestObj = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

//! Perform default install and deinstall deps for the main plugin
//!
/// Description:
///    Call default methods in correct order.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTPlugin, callDefaultMethods )
{
   ASSERT_EQ( DIA_SUCCESS, mTestObj->setupCheckBefore() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->setup() );
   mTestObj->setupSetStateAfter();

   ASSERT_EQ( DIA_SUCCESS, mTestObj->installCheckBefore() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->install() );
   mTestObj->installSetStateAfter();

   ASSERT_EQ( DIA_SUCCESS, mTestObj->activateCheckBefore() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->activate() );
   mTestObj->activateSetStateAfter();

   ASSERT_EQ( DIA_SUCCESS, mTestObj->deactivateCheckBefore() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->deactivate() );
   mTestObj->deactivateSetStateAfter();

   ASSERT_EQ( DIA_SUCCESS, mTestObj->deinstallCheckBefore() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->deinstall() );
   mTestObj->deinstallSetStateAfter();

   ASSERT_EQ( DIA_SUCCESS, mTestObj->shutdownCheckBefore() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->shutdown() );
   mTestObj->shutdownSetStateAfter();
}

// ----------------------------------------------------------------------------------------------------------------- //

//! Add a single dependency to the main plugin (vector)
//!
/// Description:
///    Add a dependency to Plugin which are not resolved.
///
/// Expected result:
///    Test functions return FALSE.
TEST_F( UTPlugin, addDependency )
{
   std::string             l_Name { "test_plugin_dep" };
   std::shared_ptr<Plugin> t_Plugin { std::make_shared<Plugin>( l_Name ) };

   ASSERT_NE( nullptr, t_Plugin );

   // check name
   ASSERT_EQ( l_Name, t_Plugin->getName() );

   mTestObj->addDependency( l_Name );

   ASSERT_FALSE( mTestObj->areDependenciesResolved() );

   std::list<std::string> l_retDeps = mTestObj->getDependencies();

   ASSERT_EQ( l_Name, l_retDeps.begin()->c_str() );
}

// ----------------------------------------------------------------------------------------------------------------- //

//! Add dependencies to the main plugin (vector)
//!
/// Description:
///    Add multiple dependencies to Plugin which are not resolved.
///
/// Expected result:
///    Test functions return FALSE.
TEST_F( UTPlugin, addDependencyVector )
{
   std::string l_Name1 { "test_plugin_dep" };
   std::string l_Name2 { "test_plugin_dep" };

   std::vector<std::string> l_PluginDepRepo;

   l_PluginDepRepo.push_back( l_Name1 );
   l_PluginDepRepo.push_back( l_Name2 );

   mTestObj->addDependency( l_PluginDepRepo );

   ASSERT_FALSE( mTestObj->areDependenciesResolved() );
}

// ----------------------------------------------------------------------------------------------------------------- //

//! Add dependencies to the main plugin and resolve dependency.
//!
/// Description:
///    Add a dependecy to Plugin and resolve.
///
/// Expected result:
///    Test functions return TRUE.
TEST_F( UTPlugin, addDependencyAndResolve )
{
   std::string                 l_Name { "test_plugin_dep" };
   std::shared_ptr<MockPlugin> t_Plugin = std::make_shared<MockPlugin>( l_Name );

   ASSERT_NE( nullptr, t_Plugin );

   // check name
   ASSERT_EQ( l_Name, t_Plugin->getName() );

   mTestObj->addDependency( l_Name );

   // check deps and set to resolve
   ASSERT_FALSE( mTestObj->areDependenciesResolved() );
   mTestObj->setDependenciesToResolved();
   ASSERT_TRUE( mTestObj->areDependenciesResolved() );
}

// ----------------------------------------------------------------------------------------------------------------- //

//! Test order of states for Plugin
//!
/// Description:
///    Walk through states of the Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS if state change can be performed, otherwise DIA_FAILED.
TEST_F( UTPlugin, stateTestForSetup )
{
   ASSERT_EQ( DIA_SUCCESS, mTestObj->setupCheckBefore() );
   ASSERT_EQ( DIA_FAILED, mTestObj->installCheckBefore() );
   mTestObj->setupSetStateAfter();

   ASSERT_EQ( DIA_FAILED, mTestObj->setupCheckBefore() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->installCheckBefore() );
   ASSERT_EQ( DIA_FAILED, mTestObj->activateCheckBefore() );
   ASSERT_EQ( DIA_FAILED, mTestObj->deactivateCheckBefore() );
   ASSERT_EQ( DIA_FAILED, mTestObj->deinstallCheckBefore() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->shutdownCheckBefore() );
}

// ----------------------------------------------------------------------------------------------------------------- //

//! Test order of states for Plugin
//!
/// Description:
///    Walk through states of the Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS if state change can be performed, otherwise DIA_FAILED.
TEST_F( UTPlugin, stateTestForInstall )
{
   ASSERT_EQ( DIA_SUCCESS, mTestObj->setupCheckBefore() );
   mTestObj->setupSetStateAfter();
   ASSERT_EQ( DIA_SUCCESS, mTestObj->installCheckBefore() );
   mTestObj->installSetStateAfter();
   ASSERT_EQ( DIA_SUCCESS, mTestObj->activateCheckBefore() );
   ASSERT_EQ( DIA_FAILED, mTestObj->deactivateCheckBefore() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->deinstallCheckBefore() );
   ASSERT_EQ( DIA_FAILED, mTestObj->shutdownCheckBefore() );
}

// ----------------------------------------------------------------------------------------------------------------- //

//! Test order of states for Plugin
//!
/// Description:
///    Walk through states of the Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS if state change can be performed, otherwise DIA_FAILED.
TEST_F( UTPlugin, stateTestForActivation )
{
   ASSERT_EQ( DIA_SUCCESS, mTestObj->setupCheckBefore() );
   mTestObj->setupSetStateAfter();
   ASSERT_EQ( DIA_SUCCESS, mTestObj->installCheckBefore() );
   mTestObj->installSetStateAfter();
   ASSERT_EQ( DIA_SUCCESS, mTestObj->activateCheckBefore() );
   mTestObj->activateSetStateAfter();
   ASSERT_EQ( DIA_SUCCESS, mTestObj->deactivateCheckBefore() );
   ASSERT_EQ( DIA_FAILED, mTestObj->deinstallCheckBefore() );
   ASSERT_EQ( DIA_FAILED, mTestObj->shutdownCheckBefore() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTPlugin, installAndActivateRegisterFactoryMethods_ContextManager_nullptr )
{
   bool preventSingletonCreation { MockContextManager::preventSingletonCreation };
   bool useMockSingleton { MockContextManager::useMockSingleton };

   MockContextManager::useMockSingleton         = true;
   MockContextManager::preventSingletonCreation = true;

   MockContextManager* mockContextManager_p { static_cast<MockContextManager*>( getInstanceOfContextManager() ) };

   ASSERT_EQ( nullptr, mockContextManager_p );

   ASSERT_EQ( DIA_E_INVALID_POINTER, mTestObj->installRegisterFactoryMethods() );
   ASSERT_EQ( DIA_E_INVALID_POINTER, mTestObj->activateRegisterFactoryMethods() );

   MockContextManager::useMockSingleton         = useMockSingleton;
   MockContextManager::preventSingletonCreation = preventSingletonCreation;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTPlugin, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   bool measuringActive { Profiler::isActivated() };

   ASSERT_EQ( DIA_SUCCESS, mTestObj->setupPlugin() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->shutdownPlugin() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->installPlugin() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->deinstallPlugin() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->activatePlugin() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->deactivatePlugin() );

   if( measuringActive )
   {
      Profiler::deactivate();
   }
   else
   {
      Profiler::activate();
   }

   ASSERT_EQ( DIA_SUCCESS, mTestObj->setupPlugin() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->shutdownPlugin() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->installPlugin() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->deinstallPlugin() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->activatePlugin() );
   ASSERT_EQ( DIA_SUCCESS, mTestObj->deactivatePlugin() );

   // set to original values
   if( measuringActive )
   {
      Profiler::activate();
   }
   else
   {
      Profiler::deactivate();
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace ukernel

} // namespace dia
