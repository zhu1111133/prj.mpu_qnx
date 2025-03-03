/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include "dia_CorePluginEcuReset.h"
#include "dia_MockEcuResetManager.h"

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers


using namespace ::testing;

namespace dia {

namespace ecureset {

class CorePluginEcuResetTest
   : public CorePluginEcuReset
{
public:
   CorePluginEcuResetTest()
      : CorePluginEcuReset( "dia_coreplugin_ecureset_UT" )
   {
   }

   ~CorePluginEcuResetTest() override
   {
   }

   tDiaResult factoryMethodInstall( UID f_ctxtId ) override
   {
      return CorePluginEcuReset::factoryMethodInstall( f_ctxtId );
   }

   tDiaResult factoryMethodActivate( UID f_ctxtId ) override
   {
      return CorePluginEcuReset::factoryMethodActivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeactivate( UID f_ctxtId ) override
   {
      return CorePluginEcuReset::factoryMethodDeactivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override
   {
      return CorePluginEcuReset::factoryMethodDeinstall( f_ctxtId );
   }
};


class UTCorePluginEcuReset
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:

   std::shared_ptr<CorePluginEcuResetTest> m_testObj_sp;
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTCorePluginEcuReset::SetUp()
{
   m_testObj_sp = std::make_shared<CorePluginEcuResetTest>();
   ASSERT_NE( nullptr, m_testObj_sp );
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTCorePluginEcuReset::TearDown()
{
   m_testObj_sp = nullptr;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEcuReset, setup )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEcuReset, shutdown )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->shutdown() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEcuReset, install )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->install() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodInstall( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Call install on this Plugin and it fails.
///
/// Expected result:
///    Test functions return DIA_E_INVALID_POINTER.
TEST_F( UTCorePluginEcuReset, install_Fail )
{
   MockEcuResetManager::useMockSingleton         = true;
   MockEcuResetManager::preventSingletonCreation = true;

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->install() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_sp->factoryMethodInstall( ctxtId ) );
   MockEcuResetManager::preventSingletonCreation = false;
   MockEcuResetManager::useMockSingleton         = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEcuReset, deinstall )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deinstall() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeinstall( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEcuReset, deactivate )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deactivate() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeactivate( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTCorePluginEcuReset, activate_withoutAndWithInstall )
{
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_sp->factoryMethodActivate( ctxtId ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->install() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodInstall( ctxtId ) );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodActivate( ctxtId ) );
}

} // namespace ecureset

} // namespace dia
