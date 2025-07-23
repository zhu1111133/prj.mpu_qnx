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
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */
// C++ standard library headers

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// project headers
#include <dia_MockDemEngine.h>
#include <dia_MockCorePluginDemBase.h>
#include <dia_CorePluginDemBase.h>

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
   ASSERT_EQ( DIA_SUCCESS, m_mockCorePluginDemBase_sp->CorePluginDemBase::install() );
   UID uid { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_mockCorePluginDemBase_sp->factoryMethodInstall( uid ) );
}

// ----------------------------------------------------------------------------------------------------------------- //
TEST_F( UTCorePluginDemBase, factoryMethodInstall_Failed )
{
   UID uid { 0U };

   ASSERT_EQ( DIA_E_MEMALLOC_FAILED, m_mockCorePluginDemBase_sp->factoryMethodInstall( uid ) );
}


// ----------------------------------------------------------------------------------------------------------------- //
TEST_F( UTCorePluginDemBase, demBaseInstall_Failed )
{
   m_mockCorePluginDemBase_sp->mock_setDemEngineManager( m_mockDemEngineManager_p );

   EXPECT_CALL( *m_mockDemEngineManager_p, addDemEngine( _, _ ) ).WillOnce( Return( DIA_FAILED ) );

   UID uid { 0U };

   ASSERT_EQ( DIA_FAILED, m_mockCorePluginDemBase_sp->factoryMethodInstall( uid ) );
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
   UID uid { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_mockCorePluginDemBase_sp->factoryMethodActivate( uid ) );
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
   UID uid { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_mockCorePluginDemBase_sp->factoryMethodDeactivate( uid ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call factoryMethodDeactive when m_pEngine is nullptr
///
/// Expected result:
///    Test functions return DIA_E_INVALID_POINTER.
TEST_F( UTCorePluginDemBase, demBase_factoryMethodDeactivate_withEngineBeingNullptr )
{
   UID uid { 0U };

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_mockCorePluginDemBase_sp->factoryMethodDeactivate( uid ) );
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
   UID uid { 0U };

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_mockCorePluginDemBase_sp->factoryMethodDeinstall( uid ) );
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
   UID uid { 0U };

   ASSERT_EQ( DIA_FAILED, m_mockCorePluginDemBase_sp->factoryMethodDeinstall( uid ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace dem

} // namespace dia
