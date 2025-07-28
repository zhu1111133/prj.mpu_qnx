/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dynamic_loader_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved
 *
 */
// project headers
#include "dia_MockCorePluginDynamicLoader.h"
#include <dia_MockDynamicLoaderManager.h>

// 3rd library headers

// C++ standard library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"


using namespace ::testing;

namespace dia {

namespace dynamic_loader {

class UTCorePluginDynamicLoader
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:
   std::shared_ptr<MockCorePluginDynamicLoader> m_testObj_sp;
};

void UTCorePluginDynamicLoader::SetUp()
{
   m_testObj_sp = std::make_shared<MockCorePluginDynamicLoader>();
}

void UTCorePluginDynamicLoader::TearDown()
{
}

//-----------------------------------------------------------------------------

TEST_F( UTCorePluginDynamicLoader, setDynamicLoaderManagerFunctionPointers )
{
   t_DynamicLoaderManagerFP pGetInstanceFunc     = g_getInstanceOfDynamicLoaderManagerFP;
   t_voidFP                 pReleaseInstanceFunc = g_releaseInstanceOfDynamicLoaderManagerFP;

   t_DynamicLoaderManagerFP pFakeGetInstanceFunc     = (t_DynamicLoaderManagerFP) 0x00004711;
   t_voidFP                 pFakeReleaseInstanceFunc = (t_voidFP) 0x00000815;

   dia::dynamic_loader::setDynamicLoaderManagerFunctionPointers( pFakeGetInstanceFunc, pFakeReleaseInstanceFunc );

   ASSERT_EQ( pFakeGetInstanceFunc, g_getInstanceOfDynamicLoaderManagerFP );
   ASSERT_EQ( pFakeReleaseInstanceFunc, g_releaseInstanceOfDynamicLoaderManagerFP );

   g_getInstanceOfDynamicLoaderManagerFP     = pGetInstanceFunc;
   g_releaseInstanceOfDynamicLoaderManagerFP = pReleaseInstanceFunc;
}

/// Description:
///    Test setup function
///
/// Expected result:
///    Function succeeds and returns DIA_SUCCESS
TEST_F( UTCorePluginDynamicLoader, setup )
{
   // correct order of plugin setup, install, activate, deactivate, deinstall, shutdown is not ensured by this UT
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );
}

//! Shutdown Plugin
TEST_F( UTCorePluginDynamicLoader, shutdown )
{
   // correct order of plugin setup, install, activate, deactivate, deinstall, shutdown is not ensured by this UT
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->shutdown() );
}

//! Install Plugin
TEST_F( UTCorePluginDynamicLoader, install )
{
   // correct order of plugin setup, install, activate, deactivate, deinstall, shutdown is not ensured by this UT
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->install() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodInstall( ctxtId ) );
}

//! Install Plugin
TEST_F( UTCorePluginDynamicLoader, install_Failed_NoSingleton )
{
   releaseInstanceOfDynamicLoaderManager();
   MockDynamicLoaderManager::preventSingletonCreation = true;
   MockDynamicLoaderManager::useMockSingleton         = true;

   // correct order of plugin setup, install, activate, deactivate, deinstall, shutdown is not ensured by this UT
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->install() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_sp->factoryMethodInstall( ctxtId ) );

   MockDynamicLoaderManager::preventSingletonCreation = false;
   MockDynamicLoaderManager::useMockSingleton         = false;
}

//! Deinstall Plugin
TEST_F( UTCorePluginDynamicLoader, deinstall )
{
   // correct order of plugin setup, install, activate, deactivate, deinstall, shutdown is not ensured by this UT
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->deinstall() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeinstall( ctxtId ) );
}

//! Activate Plugin
TEST_F( UTCorePluginDynamicLoader, activate )
{
   // correct order of plugin setup, install, activate, deactivate, deinstall, shutdown is not ensured by this UT
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodActivate( ctxtId ) );
}

//! Deactivate Plugin
TEST_F( UTCorePluginDynamicLoader, deactivate )
{
   // correct order of plugin setup, install, activate, deactivate, deinstall, shutdown is not ensured by this UT
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->deactivate() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeactivate( ctxtId ) );
}

} // namespace dynamic_loader

} // namespace dia
