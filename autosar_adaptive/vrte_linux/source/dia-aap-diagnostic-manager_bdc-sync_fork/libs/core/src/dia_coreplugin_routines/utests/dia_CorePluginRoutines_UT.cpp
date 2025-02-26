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

#include "gtest/gtest.h"
#include "gmock/gmock.h"
#include "dia_MockRoutineCtrlManager.h"

#include <dia_CorePluginRoutines.h>

using namespace ::testing;

namespace dia {

namespace routines {

class CorePluginRoutinesTest
   : public CorePluginRoutines
{
public:
   CorePluginRoutinesTest()
   {
   }

   virtual ~CorePluginRoutinesTest()
   {
   }

   tDiaResult factoryMethodInstall( UID f_uid ) override
   {
      return CorePluginRoutines::factoryMethodInstall( f_uid );
   }

   tDiaResult factoryMethodActivate( UID f_uid ) override
   {
      return CorePluginRoutines::factoryMethodActivate( f_uid );
   }

   tDiaResult factoryMethodDeactivate( UID f_uid ) override
   {
      return CorePluginRoutines::factoryMethodDeactivate( f_uid );
   }

   tDiaResult factoryMethodDeinstall( UID f_uid ) override
   {
      return CorePluginRoutines::factoryMethodDeinstall( f_uid );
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
   MockRoutineCtrlManager::preventSingletonCreation = false;
   MockRoutineCtrlManager::useMockSingleton         = true;
}

//-----------------------------------------------------------------------------

/// Description:
///    SatisfyCoverageForMethodsNotContributingAnyUnitTestValue
///
/// Expected result:
///    Should increase code coverage
TEST_F( UTCorePluginRoutines, SatisfyCoverageForMethodsNotContributingAnyUnitTestValue )
{
   MockRoutineCtrlManager::useMockSingleton = false;
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->setup() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->shutdown() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->shutdown() );

   UID uid { 0U };

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->install() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodInstall( uid ) );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deinstall() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeinstall( uid ) );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodActivate( uid ) );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->deactivate() );
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->factoryMethodDeactivate( uid ) );
}

//-----------------------------------------------------------------------------

/// Description:
///    provoke that mpRoutineManager is nullptr when calling factoryMethodActivate
///
/// Expected result:
///    factoryMethodActivate returns DIA_E_INVALID_POINTER
TEST_F( UTCorePluginRoutines, factoryMethodActivate_RoutineManagerIsNullptr )
{
   MockRoutineCtrlManager::useMockSingleton = false;
   UID uid { 0U };

   ASSERT_EQ( DIA_E_INVALID_POINTER, m_testObj_sp->factoryMethodActivate( uid ) );
}

//-----------------------------------------------------------------------------

/// Description:
///    provoke that mpRoutineManager is nullptr when calling factoryMethodInstall
///
/// Expected result:
///    factoryMethodInstall returns DIA_FAILED
TEST_F( UTCorePluginRoutines, factoryMethodInstall_RoutineControlManagerDeliversNullptr )
{
   MockRoutineCtrlManager::preventSingletonCreation = true;
   MockRoutineCtrlManager::useMockSingleton         = true;

   UID uid { 0U };

   ASSERT_EQ( DIA_FAILED, m_testObj_sp->factoryMethodInstall( uid ) );
}

} // namespace routines

} // namespace dia
