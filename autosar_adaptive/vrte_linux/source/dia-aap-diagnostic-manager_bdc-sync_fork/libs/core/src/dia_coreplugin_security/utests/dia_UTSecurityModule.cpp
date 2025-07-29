/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security_UT
 *
 * \copyright  (c) 2013-2021 Robert Bosch GmbH. All rights reserved.
 */
#include <limits.h>
#include "gtest/gtest.h"

#include <dia_core.h>
#include <dia_SecurityModule.h>
#include <dia_security.h>

// ----------------------------------------------------------------------------------------------------------------- //
namespace dia {

namespace security {

class UTSecurityModule
   : public ::testing::Test,
     public SecurityModule
{
public:
   UTSecurityModule()
      : SecurityModule( DIA_NAME_SECURITY_LEVEL_UNIT_TEST )
   {
   }

protected:
   void SetUp() override;
   void TearDown() override;

   //! lock the security module
   virtual tDiaResult lockAccess( SecurityLockLevelID lockLevelID );

   //! lock the security module
   virtual tDiaResult unlockAccess();
};

// ----------------------------------------------------------------------------------------------------------------- //

void UTSecurityModule::SetUp()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

void UTSecurityModule::TearDown()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult UTSecurityModule::lockAccess( SecurityLockLevelID lockLevelID )
{
   switch( lockLevelID )
   {
      case DIA_UID_SECURITY_LOCK_LEVEL_LOCKED:
      case DIA_UID_SECURITY_LOCK_LEVEL_CUSTOMER:
      case DIA_UID_SECURITY_LOCK_LEVEL_SUPPLIER_PRODUCTION:
      case DIA_UID_SECURITY_LOCK_LEVEL_SUPPLIER_DEVELOPMENT:
         mIsAccessLocked = true;
         break;

      default:
         break;
   }

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult UTSecurityModule::unlockAccess()
{
   mIsAccessLocked = false;

   return DIA_SUCCESS;
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSecurityModule, Constructor )
{
   ASSERT_EQ( DIA_UID_SECURITY_LEVEL_UNIT_TEST, getUID() );
   ASSERT_TRUE( std::string( DIA_NAME_SECURITY_LEVEL_UNIT_TEST ) == getName() );
   ASSERT_FALSE( mIsAccessLocked );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSecurityModule, LockAccess )
{
   ASSERT_EQ( DIA_SUCCESS, lockAccess( DIA_UID_SECURITY_LOCK_LEVEL_LOCKED ) );
   ASSERT_TRUE( isAccessLocked() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSecurityModule, UnlockAccess )
{
   ASSERT_EQ( DIA_SUCCESS, unlockAccess() );
   ASSERT_FALSE( isAccessLocked() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for setup
///
/// Expected result:
///    return DIA_SUCCESS
TEST_F( UTSecurityModule, setup )
{
   ASSERT_EQ( DIA_SUCCESS, setup() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    Test for shutdown
///
/// Expected result:
///    return DIA_SUCCESS
TEST_F( UTSecurityModule, shutdown )
{
   ASSERT_EQ( DIA_SUCCESS, shutdown() );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace security

} // namespace dia
