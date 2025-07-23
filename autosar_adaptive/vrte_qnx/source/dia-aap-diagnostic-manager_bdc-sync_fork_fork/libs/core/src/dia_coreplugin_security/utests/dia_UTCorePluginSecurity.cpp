/*!
 * \file
 *
 * \brief      Unittest for class CorePluginSecurity
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security_UT
 *
 * \copyright  (c) 2021 Robert Bosch GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>
#include "dia_CorePluginSecurity.h"
#include "dia_MockSecurityManager.h"

// 3rd library headers
#include "gtest/gtest.h"

// C++ standard library headers


namespace dia {

namespace security {

class CorePluginSecurityTest
   : public CorePluginSecurity
{
public:
   CorePluginSecurityTest()
      : CorePluginSecurity( "dia_coreplugin_security_UT" )
   {
   }

   virtual ~CorePluginSecurityTest()
   {
   }

   tDiaResult factoryMethodInstall( UID f_ctxtId ) override
   {
      return CorePluginSecurity::factoryMethodInstall( f_ctxtId );
   }

   tDiaResult factoryMethodActivate( UID f_ctxtId ) override
   {
      return CorePluginSecurity::factoryMethodActivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeactivate( UID f_ctxtId ) override
   {
      return CorePluginSecurity::factoryMethodDeactivate( f_ctxtId );
   }

   tDiaResult factoryMethodDeinstall( UID f_ctxtId ) override
   {
      return CorePluginSecurity::factoryMethodDeinstall( f_ctxtId );
   }
};


class UTCorePluginSecurity
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTCorePluginSecurity::SetUp()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTCorePluginSecurity::TearDown()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for method setup()
///
/// Expected result:
///    ReturnValue is DIA_SUCCESS
TEST_F( UTCorePluginSecurity, test_setup )
{
   CorePluginSecurityTest testObj;

   EXPECT_EQ( DIA_SUCCESS, testObj.setup() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for method shutdown()
///
/// Expected result:
///    ReturnValue is DIA_SUCCESS
TEST_F( UTCorePluginSecurity, test_shutdown )
{
   CorePluginSecurityTest testObj;

   EXPECT_EQ( DIA_SUCCESS, testObj.shutdown() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for method activate()
///
/// Expected result:
///    ReturnValue is DIA_SUCCESS
TEST_F( UTCorePluginSecurity, test_activate )
{
   CorePluginSecurityTest testObj;

   EXPECT_EQ( DIA_SUCCESS, testObj.activate() );
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, testObj.factoryMethodActivate( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for method deactivate()
///
/// Expected result:
///    ReturnValue is DIA_SUCCESS
TEST_F( UTCorePluginSecurity, test_deactivate )
{
   CorePluginSecurityTest testObj;

   EXPECT_EQ( DIA_SUCCESS, testObj.deactivate() );
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, testObj.factoryMethodDeactivate( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for method install()
///
/// Expected result:
///    ReturnValue is DIA_SUCCESS
TEST_F( UTCorePluginSecurity, test_install )
{
   CorePluginSecurityTest testObj;

   EXPECT_EQ( DIA_SUCCESS, testObj.install() );
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, testObj.factoryMethodInstall( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for method install()
///
/// Expected result:
///    ReturnValue is DIA_E_INVALID_POINTER
TEST_F( UTCorePluginSecurity, test_install_invalidSecurityManager )
{
   security::MockSecurityManager::preventSingletonCreation = true;
   setSecurityManagerFunctionPointers( security::UTgetInstanceOfSecurityManager, security::UTreleaseInstanceOfSecurityManager );

   CorePluginSecurityTest testObj;

   EXPECT_EQ( DIA_SUCCESS, testObj.install() );
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_E_INVALID_POINTER, testObj.factoryMethodInstall( ctxtId ) );
   security::MockSecurityManager::preventSingletonCreation = false;
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for method deinstall()
///
/// Expected result:
///    ReturnValue is DIA_SUCCESS
TEST_F( UTCorePluginSecurity, test_deinstall )
{
   CorePluginSecurityTest testObj;

   EXPECT_EQ( DIA_SUCCESS, testObj.deinstall() );
   UID ctxtId { 0U };

   EXPECT_EQ( DIA_SUCCESS, testObj.factoryMethodDeinstall( ctxtId ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace security

} // namespace dia
