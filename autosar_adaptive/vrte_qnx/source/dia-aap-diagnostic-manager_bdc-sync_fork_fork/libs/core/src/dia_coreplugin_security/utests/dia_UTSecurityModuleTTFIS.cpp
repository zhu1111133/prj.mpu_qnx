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

#if 0

#include <limits.h>
#include "gtest/gtest.h"

#include "dia_osal_mock.h"
#include "dia_MockConfigManager.h"
#include "dia_MockOSALDriverTrace.h"

#include "common/framework/application/dia_common.h"
#include "common/framework/security/dia_SecurityModuleTTFIS.cpp"

#define DIA_UID_SECURITY_LOCK_LEVEL_UNIT_TEST_UNKNOWN   ( (UID) 0xc9af74f6 )       // DIA_SECURITY_LOCK_LEVEL_UNIT_TEST_UNKNOWN

//-----------------------------------------------------------------------------

tDiaResult fakeReadPropertyInterfaceLockTrue( uint32_t propID, uint8_t& propValue )
{
   if( propID == DIA_PROP_SUPPLIER_CONFIG_INTERFACE_LOCK )
   {
      propValue = 0x01;

      return DIA_SUCCESS;
   }

   return DIA_FAILED;
}

//-----------------------------------------------------------------------------

tDiaResult fakeReadPropertyInterfaceLockFalse( uint32_t propID, uint8_t& propValue )
{
   if( propID == DIA_PROP_SUPPLIER_CONFIG_INTERFACE_LOCK )
   {
      propValue = 0x00;

      return DIA_SUCCESS;
   }

   return DIA_FAILED;
}

//-----------------------------------------------------------------------------

class dia_UTSecurityModuleTTFIS
   : public ::testing::Test
{
protected:
   void SetUp() override;
   void TearDown() override;

   void enableLockInterfaces( void );
   void disableLockInterfaces( void );

protected:
   dia_MockConfigManager* mpConfigManager;
};

//-----------------------------------------------------------------------------

void dia_UTSecurityModuleTTFIS::SetUp( void )
{
   mpConfigManager = (dia_MockConfigManager*) getInstanceOfConfigManager();
   EXPECT_NE( (dia_MockConfigManager*) 0, mpConfigManager );
}

//-----------------------------------------------------------------------------

void dia_UTSecurityModuleTTFIS::TearDown( void )
{
   releaseInstanceOfConfigManager();
}

//-----------------------------------------------------------------------------

void dia_UTSecurityModuleTTFIS::enableLockInterfaces( void )
{
   static const dia_PropertyInfo
      aUTPropData_InterfacesLocked[] =
   {
      //property key                         //prop type        //statMask            //size //prop. location
      { DIA_PROP_SUPPLIER_CONFIG_INTERFACE_LOCK, DIA_PROP_TYPE_U8, SM_NO_STATUS_MASK, 1, DIA_PROP_SRC_RAM, { 0x01, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }
   };

   tDiaResult retCode = mpConfigManager->loadProperties( aUTPropData_InterfacesLocked, static_cast<uint16_t>( sizeof( aUTPropData_InterfacesLocked ) / sizeof( dia_PropertyInfo ) ) );

   EXPECT_EQ( DIA_SUCCESS, retCode );
}

//-----------------------------------------------------------------------------

void dia_UTSecurityModuleTTFIS::disableLockInterfaces( void )
{
   const dia_PropertyInfo
      aUTPropData_InterfacesNotLocked[] =
   {
      //property key                         //prop type        //statMask            //size //prop. location
      { DIA_PROP_SUPPLIER_CONFIG_INTERFACE_LOCK, DIA_PROP_TYPE_U8, SM_NO_STATUS_MASK, 1, DIA_PROP_SRC_RAM, { 0x00, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 } }
   };

   tDiaResult retCode = mpConfigManager->loadProperties( aUTPropData_InterfacesNotLocked, static_cast<uint16_t>( sizeof( aUTPropData_InterfacesNotLocked ) / sizeof( dia_PropertyInfo ) ) );

   EXPECT_EQ( DIA_SUCCESS, retCode );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTSecurityModuleTTFIS, LockAccess_NoDriver )
{
   dia_SecurityModuleTTFIS secModule;

   ASSERT_EQ( DIA_E_DRIVER_NOT_AVAILABLE, secModule.lockAccess( DIA_UID_SECURITY_LOCK_LEVEL_LOCKED ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTSecurityModuleTTFIS, UnlockAccess_NoDriver )
{
   dia_SecurityModuleTTFIS secModule;

   ASSERT_EQ( DIA_E_DRIVER_NOT_AVAILABLE, secModule.unlockAccess() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTSecurityModuleTTFIS, SetTraceDriver_NullPointer )
{
   dia_SecurityModuleTTFIS secModule;

   ASSERT_EQ( DIA_FAILED, secModule.setTraceDriver( 0 ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTSecurityModuleTTFIS, SetTraceDriver_ValidDriver )
{
   dia_SecurityModuleTTFIS secModule;
   dia_MockOSALDriverTrace traceDriver;

   ASSERT_EQ( DIA_SUCCESS, secModule.setTraceDriver( &traceDriver ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTSecurityModuleTTFIS, lockAccess_LockInterfaces_false )
{
   disableLockInterfaces();

   dia_MockOSALDriverTrace traceDriver;
   dia_SecurityModuleTTFIS secModule( &traceDriver );

   EXPECT_CALL( *mpConfigManager, getProperty( DIA_PROP_SUPPLIER_CONFIG_INTERFACE_LOCK, An<uint8_t&>() ) ).WillOnce( Invoke( fakeReadPropertyInterfaceLockfalse ) );
   ASSERT_EQ( DIA_SUCCESS, secModule.lockAccess( DIA_UID_SECURITY_LOCK_LEVEL_LOCKED ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTSecurityModuleTTFIS, lockAccess_LockInterfaces_true_Ioctrl_Success )
{
   enableLockInterfaces();

   dia_MockOSALDriverTrace mockTraceDriver;
   dia_SecurityModuleTTFIS secModule( &mockTraceDriver );

   // assume trace driver will successfully lock the trace channel
   EXPECT_CALL( mockTraceDriver, ioctrl( DIA_C_S32_IOCTRL_TRACE_SET_LOCK_STATUS, true ) ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mpConfigManager, getProperty( DIA_PROP_SUPPLIER_CONFIG_INTERFACE_LOCK, An<uint8_t&>() ) ).WillOnce( Invoke( fakeReadPropertyInterfaceLocktrue ) );

   ASSERT_EQ( DIA_SUCCESS, secModule.lockAccess( DIA_UID_SECURITY_LOCK_LEVEL_LOCKED ) );
   ASSERT_TRUE( secModule.isAccessLocked() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTSecurityModuleTTFIS, lockAccess_LockInterfaces_true_Ioctrl_Fail )
{
   enableLockInterfaces();

   dia_MockOSALDriverTrace mockTraceDriver;
   dia_SecurityModuleTTFIS secModule( &mockTraceDriver );

   // assume trace driver will successfully lock the trace channel
   EXPECT_CALL( mockTraceDriver, ioctrl( DIA_C_S32_IOCTRL_TRACE_SET_LOCK_STATUS, true ) ).WillOnce( Return( DIA_FAILED ) );
   EXPECT_CALL( *mpConfigManager, getProperty( DIA_PROP_SUPPLIER_CONFIG_INTERFACE_LOCK, An<uint8_t&>() ) ).WillOnce( Invoke( fakeReadPropertyInterfaceLocktrue ) );
   EXPECT_EQ( DIA_FAILED, secModule.lockAccess( DIA_UID_SECURITY_LOCK_LEVEL_LOCKED ) );
   EXPECT_FALSE( secModule.isAccessLocked() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTSecurityModuleTTFIS, lockAccess_LockLevel_Disabled_LockInterfaces_true_Ioctrl_Success )
{
   enableLockInterfaces();

   dia_MockOSALDriverTrace mockTraceDriver;
   dia_SecurityModuleTTFIS secModule( &mockTraceDriver );

   // assume trace driver will successfully lock the trace channel
   EXPECT_CALL( mockTraceDriver, ioctrl( DIA_C_S32_IOCTRL_TRACE_SET_LOCK_STATUS, false ) ).WillOnce( Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_SUCCESS, secModule.lockAccess( DIA_UID_SECURITY_LOCK_LEVEL_DISABLED ) );
   ASSERT_FALSE( secModule.isAccessLocked() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTSecurityModuleTTFIS, lockAccess_LockLevel_Disabled_LockInterfaces_true_Ioctrl_Fail )
{
   enableLockInterfaces();

   dia_MockOSALDriverTrace mockTraceDriver;
   dia_SecurityModuleTTFIS secModule( &mockTraceDriver );

   // assume trace driver will successfully lock the trace channel
   EXPECT_CALL( mockTraceDriver, ioctrl( DIA_C_S32_IOCTRL_TRACE_SET_LOCK_STATUS, false ) ).WillOnce( Return( DIA_FAILED ) );
   ASSERT_EQ( DIA_FAILED, secModule.lockAccess( DIA_UID_SECURITY_LOCK_LEVEL_DISABLED ) );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTSecurityModuleTTFIS, unlockAccess_LockInterfaces_true_Ioctrl_Success )
{
   enableLockInterfaces();

   dia_MockOSALDriverTrace mockTraceDriver;
   dia_SecurityModuleTTFIS secModule( &mockTraceDriver );

   // assume trace driver will successfully lock the trace channel
   EXPECT_CALL( mockTraceDriver, ioctrl( DIA_C_S32_IOCTRL_TRACE_SET_LOCK_STATUS, false ) ).WillOnce( Return( DIA_SUCCESS ) );
   ASSERT_EQ( DIA_SUCCESS, secModule.unlockAccess() );
   ASSERT_FALSE( secModule.isAccessLocked() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTSecurityModuleTTFIS, unlockAccess_LockInterfaces_true_Ioctrl_Fail )
{
   enableLockInterfaces();

   dia_MockOSALDriverTrace mockTraceDriver;
   dia_SecurityModuleTTFIS secModule( &mockTraceDriver );

   // assume trace driver will successfully lock the trace channel
   EXPECT_CALL( mockTraceDriver, ioctrl( DIA_C_S32_IOCTRL_TRACE_SET_LOCK_STATUS, false ) ).WillOnce( Return( DIA_FAILED ) );
   ASSERT_EQ( DIA_FAILED, secModule.unlockAccess() );
}

//-----------------------------------------------------------------------------

TEST_F( dia_UTSecurityModuleTTFIS, lockAccess_UnknownLevel )
{
   enableLockInterfaces();

   dia_MockOSALDriverTrace mockTraceDriver;
   dia_SecurityModuleTTFIS secModule( &mockTraceDriver );

   ASSERT_EQ( DIA_FAILED, secModule.lockAccess( DIA_UID_SECURITY_LOCK_LEVEL_UNIT_TEST_UNKNOWN ) );
}

#endif
