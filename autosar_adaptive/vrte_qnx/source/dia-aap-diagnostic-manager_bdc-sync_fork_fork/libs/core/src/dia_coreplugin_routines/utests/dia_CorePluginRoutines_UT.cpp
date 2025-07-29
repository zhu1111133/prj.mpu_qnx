/*!
 * \file
 *
 * \brief        Unittests for dia_CorePluginRoutines
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <dia_CorePluginRoutines.h>
#include "dia_MockRoutineCtrlManager.h"

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers


using namespace ::testing;

namespace dia {

namespace routines {

class CorePluginRoutinesTest
   : public CorePluginRoutines
{
public:
   CorePluginRoutinesTest()
      : CorePluginRoutines( "dia_coreplugin_routines_UT" )
   {
   }

   virtual ~CorePluginRoutinesTest()
   {
   }

   tDiaResult factoryMethodInstall( UID f_ctxtId ) override
   {
      return CorePluginRoutines::factoryMethodInstall( f_ctxtId );
   }

   tDiaResult factoryMethodActivate( UID f_ctxtId ) override
   {
      return CorePluginRoutines::factoryMethodActivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeactivate( UID f_ctxtId ) override
   {
      return CorePluginRoutines::factoryMethodDeactivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override
   {
      return CorePluginRoutines::factoryMethodDeinstall( f_ctxtId );
   }
};


class UTCorePluginRoutines
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

protected:

   std::shared_ptr<CorePluginRoutinesTest> m_testObj_sp;
};

void UTCorePluginRoutines::SetUp( void )
{
   m_testObj_sp = std::make_shared<CorePluginRoutinesTest>();
   ASSERT_NE( nullptr, m_testObj_sp );
}

void UTCorePluginRoutines::TearDown( void )
{
}

//-----------------------------------------------------------------------------

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( UTCorePluginRoutines, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   MockRoutineCtrlManager::s_settings.storeAndSet( false );

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->shutdown() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->shutdown() );

   UID ctxtId { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->install() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodInstall( ctxtId ) );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deinstall() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeinstall( ctxtId ) );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodActivate( ctxtId ) );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deactivate() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeactivate( ctxtId ) );

   MockRoutineCtrlManager::s_settings.restore();
}

//-----------------------------------------------------------------------------

/// Description:
///    provoke that mpRoutineManager is nullptr when calling factoryMethodActivate
///
/// Expected result:
///    factoryMethodActivate returns DIA_E_INVALID_POINTER
TEST_F( UTCorePluginRoutines, factoryMethodActivate_RoutineManagerIsNullptr )
{
   MockRoutineCtrlManager::s_settings.storeAndSet( false );
   UID ctxtId { 0U };

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_sp->factoryMethodActivate( ctxtId ) );
   MockRoutineCtrlManager::s_settings.restore();
}

//-----------------------------------------------------------------------------

/// Description:
///    provoke that mpRoutineManager is nullptr when calling factoryMethodInstall
///
/// Expected result:
///    factoryMethodInstall returns DIA_FAILED
TEST_F( UTCorePluginRoutines, factoryMethodInstall_RoutineControlManagerDeliversNullptr )
{
   MockRoutineCtrlManager::s_settings.storeAndSet( true, true );

   UID ctxtId { 0U };

   ASSERT_EQ( DIA_FAILED, m_testObj_sp->factoryMethodInstall( ctxtId ) );

   MockRoutineCtrlManager::s_settings.restore();
}

} // namespace routines

} // namespace dia
