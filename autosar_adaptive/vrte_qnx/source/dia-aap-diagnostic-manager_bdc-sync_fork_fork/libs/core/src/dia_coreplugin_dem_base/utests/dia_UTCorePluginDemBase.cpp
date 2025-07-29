/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_base_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_MockDemEngine.h>
#include <dia_MockCorePluginDemBase.h>
#include <dia_CorePluginDemBase.h>
#include <dia_MockDemEngineManager.h>
#include <dia_MockDemOperationCycleManager.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers

using namespace ::testing;

namespace dia {

namespace dem {

class UTCorePluginDemBase
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:

   std::shared_ptr<MockCorePluginDemBase> m_mockCorePluginDemBase_sp { nullptr };
   MockDemEngine*                         m_mockDemEngine_p { nullptr };
   MockDemEngineManager*                  m_mockDemEngineManager_p { nullptr };
};

void UTCorePluginDemBase::SetUp()
{
   m_mockCorePluginDemBase_sp = std::make_shared<MockCorePluginDemBase>();
   m_mockDemEngine_p          = new MockDemEngine( "MockDemEngine", nullptr );
   m_mockDemEngineManager_p   = new MockDemEngineManager();

   ASSERT_NE( nullptr, m_mockCorePluginDemBase_sp );
   ASSERT_NE( nullptr, m_mockDemEngine_p );
   ASSERT_NE( nullptr, m_mockDemEngineManager_p );
}

void UTCorePluginDemBase::TearDown()
{
   delete m_mockDemEngine_p;
   m_mockDemEngine_p = nullptr;

   delete m_mockDemEngineManager_p;
   m_mockDemEngineManager_p = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call setup on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTCorePluginDemBase, demBaseSetup )
{
   ASSERT_EQ( DIA_SUCCESS, m_mockCorePluginDemBase_sp->CorePluginDemBase::setup() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call shutdown on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTCorePluginDemBase, demBaseShutdown )
{
   ASSERT_EQ( DIA_SUCCESS, m_mockCorePluginDemBase_sp->CorePluginDemBase::shutdown() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call install on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTCorePluginDemBase, demBaseInstall )
{
   ASSERT_EQ( DIA_SUCCESS, m_mockCorePluginDemBase_sp->setup() );
   ASSERT_EQ( DIA_SUCCESS, m_mockCorePluginDemBase_sp->CorePluginDemBase::install() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_mockCorePluginDemBase_sp->factoryMethodInstall( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //
TEST_F( UTCorePluginDemBase, factoryMethodInstall_Failed )
{
   ASSERT_EQ( DIA_SUCCESS, m_mockCorePluginDemBase_sp->setup() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_E_MEMALLOC_FAILED, m_mockCorePluginDemBase_sp->factoryMethodInstall( ctxtId ) );
}


// ----------------------------------------------------------------------------------------------------------------- //
TEST_F( UTCorePluginDemBase, demBaseInstall_Failed )
{
   m_mockCorePluginDemBase_sp->mock_setDemEngineManager( m_mockDemEngineManager_p );
   EXPECT_CALL( *m_mockDemEngineManager_p, addDemEngine( _, _ ) ).WillOnce( Return( DIA_FAILED ) );
   ASSERT_EQ( DIA_SUCCESS, m_mockCorePluginDemBase_sp->setup() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_FAILED, m_mockCorePluginDemBase_sp->factoryMethodInstall( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call activate on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTCorePluginDemBase, demBaseActivate )
{
   ASSERT_EQ( DIA_SUCCESS, m_mockCorePluginDemBase_sp->activate() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_mockCorePluginDemBase_sp->factoryMethodActivate( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call deactive on this Plugin.
///
/// Expected result:
///    Test functions return DIA_SUCCESS.
TEST_F( UTCorePluginDemBase, demBaseDeactivate )
{
   m_mockCorePluginDemBase_sp->mock_setDemEngineManager( m_mockDemEngineManager_p );

   EXPECT_CALL( *m_mockDemEngineManager_p, stopControl() ).WillRepeatedly( Return( DIA_SUCCESS ) );

   ASSERT_EQ( DIA_SUCCESS, m_mockCorePluginDemBase_sp->deactivate() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_mockCorePluginDemBase_sp->factoryMethodDeactivate( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call factoryMethodDeactive when m_pEngine is nullptr
///
/// Expected result:
///    Test functions return DIA_E_INVALID_POINTER.
TEST_F( UTCorePluginDemBase, demBase_factoryMethodDeactivate_withEngineBeingNullptr )
{
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_mockCorePluginDemBase_sp->factoryMethodDeactivate( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call shutdown on this Plugin but without an active DemEngineManager.
///
/// Expected result:
///    Test functions return DIA_E_INVALID_POINTER since no DemEngineManager is available.
TEST_F( UTCorePluginDemBase, factoryMethodDeinstall_invalidPointer )
{
   // deinstall without an DemEngine
   ASSERT_EQ( DIA_SUCCESS, m_mockCorePluginDemBase_sp->CorePluginDemBase::deinstall() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_mockCorePluginDemBase_sp->factoryMethodDeinstall( ctxtId ) );
}

/// Description:
///    Call shutdown on this Plugin ,when DemEngineManager fails to shutdown.
///
/// Expected result:
///    Test functions return DIA_FAILED since  DemEngineManager fails to shutdown.
TEST_F( UTCorePluginDemBase, factoryMethodDeinstall_shutdownfail )
{
   m_mockCorePluginDemBase_sp->mock_setDemEngineManager( m_mockDemEngineManager_p );

   EXPECT_CALL( *m_mockDemEngineManager_p, shutdown() ).WillRepeatedly( Return( DIA_FAILED ) );

   // deinstall without an DemEngine
   ASSERT_EQ( DIA_SUCCESS, m_mockCorePluginDemBase_sp->CorePluginDemBase::deinstall() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_FAILED, m_mockCorePluginDemBase_sp->factoryMethodDeinstall( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

// This test is for coverage of method install()
// for the case that getInstanceOfDemEngineManager() returns a nullptr
TEST_F( UTCorePluginDemBase, install_getInstanceOfDemEngineManager_returns_nullptr )
{
   // prepare
   t_DemEngineManagerFP org_getInstanceOfDemEngineManager { nullptr };
   t_voidFP             org_releaseInstanceOfDemEngineManager { nullptr };

   getEngineManagerFunctionPointers( org_getInstanceOfDemEngineManager, org_releaseInstanceOfDemEngineManager );
   setEngineManagerFunctionPointers( UTgetInstanceOfDemEngineManager, UTreleaseInstanceOfDemEngineManager );
   bool org_useMockSingleton { MockDemEngineManager::useMockSingleton };
   bool org_preventSingletonCreation { MockDemEngineManager::preventSingletonCreation };

   MockDemEngineManager::useMockSingleton         = true;
   MockDemEngineManager::preventSingletonCreation = true;

   // test
   EXPECT_EQ( DIA_E_INVALID_POINTER, m_mockCorePluginDemBase_sp->install() );

   // cleanup
   MockDemEngineManager::useMockSingleton         = org_useMockSingleton;
   MockDemEngineManager::preventSingletonCreation = org_preventSingletonCreation;
   setEngineManagerFunctionPointers( org_getInstanceOfDemEngineManager, org_releaseInstanceOfDemEngineManager );
}

TEST_F( UTCorePluginDemBase, factoryMethodInstall_m_factory_sp_is_nullptr )
{
   // test
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_E_INVALID_POINTER, m_mockCorePluginDemBase_sp->factoryMethodInstall( ctxtId ) );
}

// This test is for coverage of CorePluginDemBase::factoryMethodInstall() for the case that m_demEngine_p->setup() returns DIA_FAILED
TEST_F( UTCorePluginDemBase, factoryMethodInstall_m_demEngine_p_setup_returns_failed )
{
   class MyMockDemEngine
      : public DemEngine
   {
public:

      MyMockDemEngine( std::string const& f_name, DemEngineManager* f_demEngineMgr_p )
         : DemEngine( f_name, f_demEngineMgr_p )
      {
      }

      tDiaResult setup() override
      {
         return DIA_FAILED;
      }
   };

   class MyMockDemEngineFactory
      : public DemEngineFactory
   {
public:
      virtual DemEngine* create( std::string const& f_name, DemEngineManager* f_demEngineMgr_p )
      {
         return new MyMockDemEngine( f_name, f_demEngineMgr_p );
      }
   };

   class MyMockCorePluginDemBase
      : public CorePluginDemBase
   {
public:
      MyMockCorePluginDemBase()
         : CorePluginDemBase( "dia_coreplugin_dem_base_UT_mocks" )
      {
      }

      tDiaResult factoryMethodInstall( UID f_ctxtId ) override
      {
         return CorePluginDemBase::factoryMethodInstall( f_ctxtId );
      }

      void mock_setDemEngineManager( DemEngineManager* f_demEngineManager_p )
      {
         m_demEngineMgr_p = f_demEngineManager_p;
      }

      tDiaResult setup()
      {
         m_factory_sp = std::make_shared<MyMockDemEngineFactory>();

         return DIA_SUCCESS;
      }
   };

   // prepare
   MyMockCorePluginDemBase myMockCorePluginDemBase;

   myMockCorePluginDemBase.mock_setDemEngineManager( m_mockDemEngineManager_p );
   myMockCorePluginDemBase.setup();

   // test
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_FAILED, myMockCorePluginDemBase.factoryMethodInstall( ctxtId ) );
}

// m_opMgr_p is nullptr
TEST_F( UTCorePluginDemBase, factoryMethodInstall_m_opMgr_p_is_nullptr )
{
   // prepare
   bool org_preventSingletonCreation = MockDemOperationCycleManager::preventSingletonCreation;

   MockDemOperationCycleManager::preventSingletonCreation = true;
   m_mockCorePluginDemBase_sp->mock_setDemEngineManager( m_mockDemEngineManager_p );
   m_mockCorePluginDemBase_sp->setup();

   EXPECT_CALL( *m_mockDemEngineManager_p, addDemEngine( _, _ ) ).WillOnce( Return( DIA_SUCCESS ) );

   // test
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_E_INVALID_POINTER, m_mockCorePluginDemBase_sp->factoryMethodInstall( ctxtId ) );

   // cleanup
   MockDemOperationCycleManager::preventSingletonCreation = org_preventSingletonCreation;
}

// This test is for coverage of factoryMethodDeactivate() for the use case that
// m_demEngineMgr_p->stopControl() returns DIA_FAILED
TEST_F( UTCorePluginDemBase, factoryMethodDeactivate_m_demEngineMgr_p_stopControl_returns_failed )
{
   // prepare
   m_mockCorePluginDemBase_sp->mock_setDemEngineManager( m_mockDemEngineManager_p );

   EXPECT_CALL( *m_mockDemEngineManager_p, stopControl() ).WillRepeatedly( Return( DIA_FAILED ) );

   // test
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_FAILED, m_mockCorePluginDemBase_sp->factoryMethodDeactivate( ctxtId ) );
}

} // namespace dem

} // namespace dia
