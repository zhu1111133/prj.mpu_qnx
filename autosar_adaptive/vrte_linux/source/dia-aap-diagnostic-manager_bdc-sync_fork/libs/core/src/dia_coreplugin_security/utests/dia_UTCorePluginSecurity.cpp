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
#include <dia_core.h>
#include "gtest/gtest.h"

#include "dia_CorePluginSecurity.h"
#include "dia_MockSecurityManager.h"


namespace dia {

namespace security {

class CorePluginSecurityTest
   : public CorePluginSecurity
{
public:
   CorePluginSecurityTest()
   {
   }

   virtual ~CorePluginSecurityTest()
   {
   }

   tDiaResult factoryMethodInstall( UID f_uid ) override
   {
      return CorePluginSecurity::factoryMethodInstall( f_uid );
   }

   tDiaResult factoryMethodActivate( UID f_uid ) override
   {
      return CorePluginSecurity::factoryMethodActivate( f_uid );
   }

   tDiaResult factoryMethodDeactivate( UID f_uid ) override
   {
      return CorePluginSecurity::factoryMethodDeactivate( f_uid );
   }

   tDiaResult factoryMethodDeinstall( UID f_uid ) override
   {
      return CorePluginSecurity::factoryMethodDeinstall( f_uid );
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
   UID uid { 0U };

   EXPECT_EQ( DIA_SUCCESS, testObj.factoryMethodActivate( uid ) );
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
   UID uid { 0U };

   EXPECT_EQ( DIA_SUCCESS, testObj.factoryMethodDeactivate( uid ) );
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
   UID uid { 0U };

   EXPECT_EQ( DIA_SUCCESS, testObj.factoryMethodInstall( uid ) );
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
   UID uid { 0U };

   EXPECT_EQ( DIA_E_INVALID_POINTER, testObj.factoryMethodInstall( uid ) );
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
   UID uid { 0U };

   EXPECT_EQ( DIA_SUCCESS, testObj.factoryMethodDeinstall( uid ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace security

} // namespace dia
