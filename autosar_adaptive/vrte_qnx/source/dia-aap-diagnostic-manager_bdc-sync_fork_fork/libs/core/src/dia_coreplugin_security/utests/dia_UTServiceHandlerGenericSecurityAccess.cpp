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
 * \copyright  (c) 2014-2021 Robert Bosch GmbH. All rights reserved.
 */
#include <generics/dia_UTSetupEngine.h>

#include "dia_ServiceHandlerGenericSecurityAccess.h"
#include "dia_MockSecurityManager.h"
#include "dia_MockSecurityLevel.h"
#include <dia_InterfaceManager.h>


namespace dia {

using namespace engine::defsUds;

namespace security {

class MyTestServiceHandlerGenericSecurityAccess
   : public ServiceHandlerGenericSecurityAccess
{
public:
   MyTestServiceHandlerGenericSecurityAccess()
      : ServiceHandlerGenericSecurityAccess()
   {
   }

   virtual ~MyTestServiceHandlerGenericSecurityAccess()
   {
   }

   tDiaResult utest_validateRequest( std::vector<uint8_t>& f_Data )
   {
      return ServiceHandlerGenericSecurityAccess::validateRequest( f_Data );
   }

   bool utest_isSeedRequest() const
   {
      return mIsSeedRequest;
   }

   void utest_setSeedRequest( bool seedRequest )
   {
      mIsSeedRequest = seedRequest;
   }

   void utest_reset()
   {
      ServiceHandlerGenericSecurityAccess::reset();
   }

   void utest_setWaitingForSeed( bool f_Mode )
   {
      mIsWaitingForSeed = f_Mode;
   }

   bool utest_isWaitingForSeed()
   {
      return mIsWaitingForSeed;
   }

   void utest_setWaitingForKeyValidation( bool f_Mode )
   {
      mIsWaitingForKeyValidation = f_Mode;
   }

   bool utest_isWaitingForKeyValidation()
   {
      return mIsWaitingForKeyValidation;
   }

   void utest_setWaitingForCancellation( bool f_Mode )
   {
      mIsWaitingForCancellation = f_Mode;
   }

   bool utest_isWaitingForCancellation()
   {
      return mIsWaitingForCancellation;
   }
};

// ----------------------------------------------------------------------------------------------------------------- //

class dia_UTServiceHandlerGenericSecurityAccess
   : public ::testing::Test,
     public engine::dia_UTSetupEngine
{
public:
   tDiaResult fakeSeed( std::vector<uint8_t>& seedVec )
   {
      seedVec.clear();
      seedVec.push_back( 0x01u );
      seedVec.push_back( 0x02u );
      seedVec.push_back( 0x03u );
      seedVec.push_back( 0x04u );
      seedVec.push_back( 0x05u );
      seedVec.push_back( 0x06u );
      seedVec.push_back( 0x07u );
      seedVec.push_back( 0x08u );

      return DIA_SUCCESS;
   }

   tDiaResult fakeAccessTypes( std::vector<uint16_t>& accessTypeVec )
   {
      accessTypeVec.clear();
      accessTypeVec.push_back( 0x0001u );

      return DIA_SUCCESS;
   }

protected:
   void SetUp() override;
   void TearDown() override;

   std::shared_ptr<security::MockSecurityLevel> makeSecurityLevel( const char* name, security::SecurityLevelConfiguration& config )
   {
      mSecLevel = std::make_shared<security::MockSecurityLevel>( name, config );

      return mSecLevel;
   }

protected:
   security::MockSecurityManager*                             mpMockSecurityManager { nullptr };
   std::shared_ptr<MyTestServiceHandlerGenericSecurityAccess> mpTestObj { nullptr };
   std::shared_ptr<security::MockSecurityLevel>               mSecLevel { nullptr };
};

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UTServiceHandlerGenericSecurityAccess::SetUp()
{
   setSecurityManagerFunctionPointers( security::UTgetInstanceOfSecurityManager, security::UTreleaseInstanceOfSecurityManager );
   security::MockSecurityManager::preventSingletonCreation = false;
   mpMockSecurityManager                                   = (security::MockSecurityManager*) security::getInstanceOfSecurityManager();
   ukernel::getInstanceOfInterfaceManager()->setInterface<security::ISecurityManager>( mpMockSecurityManager );
   mpTestObj = std::make_shared<MyTestServiceHandlerGenericSecurityAccess>();
   SetupEngine( mpTestObj );
   ASSERT_NE( nullptr, mpTestObj );
}

// ----------------------------------------------------------------------------------------------------------------- //

void dia_UTServiceHandlerGenericSecurityAccess::TearDown()
{
   mpTestObj.reset();
   mSecLevel.reset();

   security::releaseInstanceOfSecurityManager();
   ukernel::getInstanceOfInterfaceManager()->unsetInterface<security::ISecurityManager>( mpMockSecurityManager );

   TearDownEngine();
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, vProcessRequest_validationFailed_TooLong )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x61u, 0x01u, 0x02u } );

   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2 );
   levelConfig.setLoginLockTime( 10 );
   levelConfig.setAccessTypeSeed( 0x61 );

   makeSecurityLevel( "UT_TEST_SEC_LEVEL", levelConfig );

   EXPECT_CALL( *mpMockSecurityManager, pGetLevelUDS( An<uint8_t>() ) ).WillRepeatedly( Return( mSecLevel ) );

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( DIA_C_U8_UDS_SID_SECURITY_ACCESS, DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, vProcessRequest_NoPointerToSecurityManager )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 60u, 0x12u } ); // SecurityAccess sendKey with level=60 and key= 0x12

   // destroy singleton and prevent recreation
   ukernel::getInstanceOfInterfaceManager()->unsetInterface<security::ISecurityManager>( mpMockSecurityManager );
   security::releaseInstanceOfSecurityManager();
   security::MockSecurityManager::preventSingletonCreation = true;

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( DIA_C_U8_UDS_SID_SECURITY_ACCESS, DIA_E_U8_UDS_GENERAL_PROGRAMMING_FAILURE );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, vProcessRequest_NoSecurityLevel )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 60u, 0x12u } ); // SecurityAccess sendKey with level=60 and key= 0x12

   EXPECT_CALL( *mpMockSecurityManager, pGetLevelUDS( An<uint8_t>() ) ).WillRepeatedly( ReturnNull() );

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( DIA_C_U8_UDS_SID_SECURITY_ACCESS, DIA_E_U8_UDS_SUBFUNCTION_NOT_SUPPORTED );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, validateRequest_ok )
{
   std::vector<uint8_t> requestData;

   requestData.push_back( DIA_C_U8_UDS_SID_SECURITY_ACCESS ); // SID
   requestData.push_back( 0x61u );                            // request seed

   mpTestObj->utest_setSeedRequest( true );
   ASSERT_EQ( DIA_SUCCESS, mpTestObj->utest_validateRequest( requestData ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, validateRequest_ok_keyReceived )
{
   std::vector<uint8_t> requestData;

   requestData.push_back( DIA_C_U8_UDS_SID_SECURITY_ACCESS );
   requestData.push_back( 0x62u );
   requestData.push_back( 0x01u );
   requestData.push_back( 0x02u );
   requestData.push_back( 0x03u );
   requestData.push_back( 0x04u );

   mpTestObj->utest_setSeedRequest( false );
   ASSERT_EQ( DIA_SUCCESS, mpTestObj->utest_validateRequest( requestData ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, validateRequest_sendKey_KeyIsEmpty )
{
   std::vector<uint8_t> requestData;

   requestData.push_back( DIA_C_U8_UDS_SID_SECURITY_ACCESS );
   requestData.push_back( 0x02u );

   mpTestObj->utest_setSeedRequest( false );
   ASSERT_EQ( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT, mpTestObj->utest_validateRequest( requestData ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, vProcessRequest_SeedRequest_Ok )
{
   std::vector<tArgsType> vecArgs;
   std::vector<uint8_t>   seedValue;

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x61 } );

   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2 );
   levelConfig.setLoginLockTime( 10 );
   levelConfig.setAccessTypeSeed( 0x61 );

   makeSecurityLevel( "UT_TEST_SEC_LEVEL", levelConfig /*,0x61*/ );

   EXPECT_CALL( *mpMockSecurityManager, pGetLevelUDS( An<uint8_t>() ) ).WillRepeatedly( Return( mSecLevel ) );
   EXPECT_CALL( *mSecLevel.get(), initialize() ).Times( 1 );
   EXPECT_CALL( *mSecLevel.get(), getSeed() )
   .WillOnce( Return( DIA_SUCCESS ) );    // Invoke(this, &dia_UTServiceHandlerGenericSecurityAccess::fakeSeed));

   // getSeed willl return DIA_SUCCESS if the seed value was generated successfully (synchronously)
   mpTestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x61 } );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, vProcessRequest_SeedRequest_ResponsePending )
{
   std::vector<uint8_t> seedValue;

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x61 } );

   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2 );
   levelConfig.setLoginLockTime( 10 );
   levelConfig.setAccessTypeSeed( 0x61 );

   makeSecurityLevel( "UT_TEST_SEC_LEVEL", levelConfig /*,0x61*/ );

   EXPECT_CALL( *mpMockSecurityManager, pGetLevelUDS( An<uint8_t>() ) ).WillRepeatedly( Return( mSecLevel ) );
   EXPECT_CALL( *mSecLevel.get(), initialize() ).Times( 1 );
   EXPECT_CALL( *mSecLevel.get(), getSeed() )
   .WillOnce( Return( DIA_E_RESPONSE_PENDING ) );    // Invoke(this, &dia_UTServiceHandlerGenericSecurityAccess::fakeSeed));

   // getSeed willl return DIA_SUCCESS if the seed value was generated successfully (synchronously)
   mpTestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x61 } );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, vProcessRequest_SeedRequest_GetSeedFailed )
{
   std::vector<uint8_t> seedValue;

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x61 } );

   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2 );
   levelConfig.setLoginLockTime( 10 );
   levelConfig.setAccessTypeSeed( 0x61 );

   makeSecurityLevel( "UT_TEST_SEC_LEVEL", levelConfig /*,0x61*/ );

   EXPECT_CALL( *mpMockSecurityManager, pGetLevelUDS( An<uint8_t>() ) ).WillRepeatedly( Return( mSecLevel ) );
   EXPECT_CALL( *mSecLevel.get(), initialize() ).Times( 1 );
   EXPECT_CALL( *mSecLevel.get(), getSeed() )
   .WillOnce( Return( DIA_E_CONDITIONS_NOT_CORRECT ) );    // Invoke(this, &dia_UTServiceHandlerGenericSecurityAccess::fakeSeed));

   // getSeed willl return DIA_SUCCESS if the seed value was generated successfully (synchronously)
   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( DIA_C_U8_UDS_SID_SECURITY_ACCESS, DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, vProcessRequest_KeyRequest_Ok )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x62, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08 } );

   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2 );
   levelConfig.setLoginLockTime( 10 );
   levelConfig.setAccessTypeSeed( 0x61 );
   levelConfig.setKeySize( 8 );

   makeSecurityLevel( "UT_TEST_SEC_LEVEL", levelConfig /*,0x61*/ );

   EXPECT_CALL( *mpMockSecurityManager, pGetLevelUDS( An<uint8_t>() ) ).WillRepeatedly( Return( mSecLevel ) );
   EXPECT_CALL( *mSecLevel.get(), initialize() ).Times( 1 );
   // set Seed to already requested state as sequence check happens before the length check
   EXPECT_CALL( *mSecLevel.get(), wasSeedAlreadyRequested() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mSecLevel.get(), acceptKey( An<std::vector<uint8_t>&>(), An<const std::shared_ptr<ukernel::Message>&>() ) )
   .WillOnce( Return( DIA_SUCCESS ) );    // Invoke(this, &dia_UTServiceHandlerGenericSecurityAccess::fakeSeed));

   mpTestObj->vProcessRequest( mVecArgs );
   checkUdsResult( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x62, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08 } );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, vProcessRequest_KeyRequest_WrongKeySize )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x62, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08 } );

   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2 );
   levelConfig.setLoginLockTime( 10 );
   levelConfig.setAccessTypeSeed( 0x61 );
   levelConfig.setKeySize( 32 );

   makeSecurityLevel( "UT_TEST_SEC_LEVEL", levelConfig /*,0x61*/ );

   EXPECT_CALL( *mpMockSecurityManager, pGetLevelUDS( An<uint8_t>() ) ).WillRepeatedly( Return( mSecLevel ) );
   EXPECT_CALL( *mSecLevel.get(), initialize() ).Times( 1 );

   // set Seed to already requested state as sequence check happens before the length check
   EXPECT_CALL( *mSecLevel.get(), wasSeedAlreadyRequested() ).WillRepeatedly( Return( true ) );

   // getSeed willl return DIA_SUCCESS if the seed value was generated successfully (synchronously)
   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( DIA_C_U8_UDS_SID_SECURITY_ACCESS, DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, vProcessRequest_KeyRequest_ResponsePending )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x62, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08 } );

   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2 );
   levelConfig.setLoginLockTime( 10 );
   levelConfig.setAccessTypeSeed( 0x61 );
   levelConfig.setKeySize( 8 );

   makeSecurityLevel( "UT_TEST_SEC_LEVEL", levelConfig /*,0x61*/ );

   EXPECT_CALL( *mpMockSecurityManager, pGetLevelUDS( An<uint8_t>() ) ).WillRepeatedly( Return( mSecLevel ) );
   EXPECT_CALL( *mSecLevel.get(), initialize() ).Times( 1 );
   // set Seed to already requested state as sequence check happens before the length check
   EXPECT_CALL( *mSecLevel.get(), wasSeedAlreadyRequested() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mSecLevel.get(), acceptKey( An<std::vector<uint8_t>&>(), An<const std::shared_ptr<ukernel::Message>&>() ) )
   .WillOnce( Return( DIA_E_RESPONSE_PENDING ) );    // Invoke(this, &dia_UTServiceHandlerGenericSecurityAccess::fakeSeed));

   mpTestObj->vProcessRequest( mVecArgs );

   checkUdsResult( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x62, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08 } );
}

// ----------------------------------------------------------------------------------------------------------------- //

// exit functions not called when leaving the locked state
//
// REQ: Deactivate all other security levels in a set of levels if one security level of that set is getting activated
//
// Security Timer support for more than one security levels
//

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, vProcessRequest_KeyRequest_AcceptKeyFailed )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x62, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08 } );

   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2 );
   levelConfig.setLoginLockTime( 10 );
   levelConfig.setAccessTypeSeed( 0x61 );
   levelConfig.setKeySize( 8 );

   makeSecurityLevel( "UT_TEST_SEC_LEVEL", levelConfig /*,0x61*/ );

   EXPECT_CALL( *mpMockSecurityManager, pGetLevelUDS( An<uint8_t>() ) ).WillRepeatedly( Return( mSecLevel ) );

   EXPECT_CALL( *mSecLevel.get(), initialize() ).Times( 1 );
   // set Seed to already requested state as sequence check happens before the length check
   EXPECT_CALL( *mSecLevel.get(), wasSeedAlreadyRequested() ).WillRepeatedly( Return( true ) );
   EXPECT_CALL( *mSecLevel.get(), acceptKey( An<std::vector<uint8_t>&>(), An<const std::shared_ptr<ukernel::Message>&>() ) )
   .WillOnce( Return( DIA_E_CONDITIONS_NOT_CORRECT ) );    // Invoke(this, &dia_UTServiceHandlerGenericSecurityAccess::fakeSeed));

   mpTestObj->vProcessRequest( mVecArgs );

   checkForNegativeResponse( DIA_C_U8_UDS_SID_SECURITY_ACCESS, DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, onSeedResult_ok )
{
   std::vector<uint8_t> seedVec;
   tDiaResult           resultCode { DIA_SUCCESS };

   seedVec.push_back( 0x01 );
   seedVec.push_back( 0x02 );
   seedVec.push_back( 0x03 );
   seedVec.push_back( 0x04 );

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x61 } );

   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2 );
   levelConfig.setLoginLockTime( 10 );
   levelConfig.setAccessTypeSeed( 0x61 );
   levelConfig.setSeedSize( 4 );

   makeSecurityLevel( "UT_TEST_SEC_LEVEL", levelConfig /*,0x61*/ );

   // getSeed willl return DIA_SUCCESS if the seed value was generated successfully (synchronously)
   mpTestObj->utest_reset();
   mpTestObj->utest_setWaitingForSeed( true );
   mpTestObj->onSeedResult( resultCode, seedVec, *mSecLevel );

   checkUdsResult( std::vector<uint8_t>{ 0x67, 0x61, 0x01, 0x02, 0x03, 0x04 } );
   ASSERT_FALSE( mpTestObj->utest_isWaitingForSeed() );
}

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, onSeedResult_not_ok )
{
   // generate seed with 4 bytes
   std::vector<uint8_t> seedVec;
   tDiaResult           resultCode { DIA_SUCCESS };

   seedVec.push_back( 0x01 );
   seedVec.push_back( 0x02 );
   seedVec.push_back( 0x03 );
   seedVec.push_back( 0x04 );

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x61 } );

   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2 );
   levelConfig.setLoginLockTime( 10 );
   levelConfig.setAccessTypeSeed( 0x61 );
   levelConfig.setSeedSize( 3 ); // set seed size to 3 bytes

   makeSecurityLevel( "UT_TEST_SEC_LEVEL", levelConfig /*,0x61*/ );

   // getSeed will return DIA_SUCCESS if the seed value was generated successfully (synchronously)
   mpTestObj->utest_reset();
   mpTestObj->utest_setWaitingForSeed( true );
   mpTestObj->onSeedResult( resultCode, seedVec, *mSecLevel );
   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x27U, 0x10U } );

   ASSERT_FALSE( mpTestObj->utest_isWaitingForSeed() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, onSeedResult_okButNotRequestedOrTooLate )
{
   std::vector<uint8_t> seedVec { 0x01, 0x02, 0x03, 0x04 };
   tDiaResult           resultCode { DIA_SUCCESS };

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x61 } );
   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2 );
   levelConfig.setLoginLockTime( 10 );
   levelConfig.setAccessTypeSeed( 0x61 );

   makeSecurityLevel( "UT_TEST_SEC_LEVEL", levelConfig /*,0x61*/ );

   // getSeed willl return DIA_SUCCESS if the seed value was generated successfully (synchronously)
   mpTestObj->utest_reset();
   mpTestObj->utest_setWaitingForSeed( false );
   mpTestObj->onSeedResult( resultCode, seedVec, *mSecLevel );

   // message buffer remains unchanged and no ResReadyAndQuit event signaled
   checkUdsResult( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x61 } );
   ASSERT_FALSE( mpTestObj->utest_isWaitingForSeed() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, onSeedResult_Failed )
{
   std::vector<uint8_t> seedVec;
   tDiaResult           resultCode { DIA_FAILED };

   seedVec.push_back( 0x01 );
   seedVec.push_back( 0x02 );
   seedVec.push_back( 0x03 );
   seedVec.push_back( 0x04 );

   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x61 } );

   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2 );
   levelConfig.setLoginLockTime( 10 );
   levelConfig.setAccessTypeSeed( 0x61 );

   makeSecurityLevel( "UT_TEST_SEC_LEVEL", levelConfig /*,0x61*/ );

   mpTestObj->utest_reset();
   mpTestObj->utest_setWaitingForSeed( true );
   mpTestObj->onSeedResult( resultCode, seedVec, *mSecLevel );

#if defined( DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT ) && ( 1 == DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT )
   uint8_t defaultNrc { DIA_E_U8_UDS_GENERAL_REJECT };
#else
   uint8_t defaultNrc { DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT };
#endif

   checkForNegativeResponse( DIA_C_U8_UDS_SID_SECURITY_ACCESS, defaultNrc );
   ASSERT_FALSE( mpTestObj->utest_isWaitingForSeed() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, onKeyValidationResult_ok )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x62, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08 } );

   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2 );
   levelConfig.setLoginLockTime( 10 );
   levelConfig.setAccessTypeSeed( 0x61 );

   makeSecurityLevel( "UT_TEST_SEC_LEVEL", levelConfig /*,0x61*/ );

   // getSeed willl return DIA_SUCCESS if the seed value was generated successfully (synchronously)
   mpTestObj->utest_reset();
   mpTestObj->utest_setWaitingForKeyValidation( true );
   mpTestObj->onKeyValidationResult( DIA_SUCCESS, *mSecLevel );

   checkUdsResult( std::vector<uint8_t>{ 0x67, 0x62 } );
   ASSERT_FALSE( mpTestObj->utest_isWaitingForKeyValidation() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, onKeyValidationResult_okButNotRequestedOrTooLate )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x62, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08 } );

   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2 );
   levelConfig.setLoginLockTime( 10 );
   levelConfig.setAccessTypeSeed( 0x61 );

   makeSecurityLevel( "UT_TEST_SEC_LEVEL", levelConfig /*,0x61*/ );

   // getSeed willl return DIA_SUCCESS if the seed value was generated successfully (synchronously)
   mpTestObj->utest_reset();
   mpTestObj->utest_setWaitingForKeyValidation( false );
   mpTestObj->onKeyValidationResult( DIA_SUCCESS, *mSecLevel );

   // message buffer remains unchanged and no ResReadyAndQuit event signaled
   checkUdsResult( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x62, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08 } );
   ASSERT_FALSE( mpTestObj->utest_isWaitingForKeyValidation() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, onKeyValidationResult_Failed )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x62, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08 } );

   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2 );
   levelConfig.setLoginLockTime( 10 );
   levelConfig.setAccessTypeSeed( 0x61 );

   makeSecurityLevel( "UT_TEST_SEC_LEVEL", levelConfig /*,0x61*/ );

   // getSeed willl return DIA_SUCCESS if the seed value was generated successfully (synchronously)
   mpTestObj->utest_reset();
   mpTestObj->utest_setWaitingForKeyValidation( true );
   mpTestObj->onKeyValidationResult( DIA_FAILED, *mSecLevel );

#if defined( DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT ) && ( 1 == DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT )
   uint8_t defaultNrc { DIA_E_U8_UDS_GENERAL_REJECT };
#else
   uint8_t defaultNrc { DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT };
#endif

   checkForNegativeResponse( DIA_C_U8_UDS_SID_SECURITY_ACCESS, defaultNrc );
   ASSERT_FALSE( mpTestObj->utest_isWaitingForKeyValidation() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, makeLookupKeys_NoPointerToSecurityManager )
{
   std::vector<engine::LookupKey*> keys;

   // destroy singleton and prevent recreation
   ukernel::getInstanceOfInterfaceManager()->unsetInterface<security::ISecurityManager>( mpMockSecurityManager );
   security::releaseInstanceOfSecurityManager();
   security::MockSecurityManager::preventSingletonCreation = true;

   ASSERT_EQ( DIA_E_INVALID_POINTER, mpTestObj->makeLookupKeys( keys ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, makeLookupKeys_NoSecurityLevelsAvailable )
{
   std::vector<engine::LookupKey*> keys;

   // we expect one call to getAccessTypes() method but we don't fill the vector passed along with the function call
   EXPECT_CALL( *mpMockSecurityManager, getAccessTypes( An<std::vector<uint16_t>&>() ) ).Times( 1 );

   ASSERT_EQ( DIA_FAILED, mpTestObj->makeLookupKeys( keys ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( dia_UTServiceHandlerGenericSecurityAccess, makeLookupKeys_ok )
{
   std::vector<engine::LookupKey*> keys;

   // we expect one call to getAccessTypes() method but we don't fill the vector passed along with the function call
   EXPECT_CALL( *mpMockSecurityManager, getAccessTypes( An<std::vector<uint16_t>&>() ) )
   .WillOnce( Invoke( this, &dia_UTServiceHandlerGenericSecurityAccess::fakeAccessTypes ) );

   ASSERT_EQ( DIA_SUCCESS, mpTestObj->makeLookupKeys( keys ) );
   ASSERT_EQ( 1, (int) keys.size() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    check the functionality of vOnTimeout
///
/// Expected result:
///
TEST_F( dia_UTServiceHandlerGenericSecurityAccess, vOnTimeout )
{
   setMsg( std::vector<uint8_t>{ DIA_C_U8_UDS_SID_SECURITY_ACCESS, 0x61 } );
   mpTestObj->vOnTimeout();

#if defined( DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT ) && ( 1 == DEFINE_DEFAULT_ERROR_CODE_NRC_GENERAL_REJECT )
   uint8_t defaultNrc { DIA_E_U8_UDS_GENERAL_REJECT };
#else
   uint8_t defaultNrc { DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT };
#endif

   checkUdsResult( std::vector<uint8_t>{ 0x7FU, 0x27U, defaultNrc } );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    check the functionality of vOnCancel when ISecurityManager pointer is null
///
/// Expected result:
///    check mIsWaitingForCancellation is false
TEST_F( dia_UTServiceHandlerGenericSecurityAccess, vOnCancel_NoPointerToSecurityManager )
{
   // destroy singleton and prevent recreation
   ukernel::getInstanceOfInterfaceManager()->unsetInterface<security::ISecurityManager>( mpMockSecurityManager );
   security::releaseInstanceOfSecurityManager();
   security::MockSecurityManager::preventSingletonCreation = true;

   mpTestObj->utest_reset();
   mpTestObj->utest_setWaitingForSeed( true );

   mpTestObj->vOnCancel();

   ASSERT_FALSE( mpTestObj->utest_isWaitingForSeed() );
   ASSERT_FALSE( mpTestObj->utest_isWaitingForCancellation() );
}

/// Description:
///    check the functionality of vOnCancel when SecurityLevel is null
///
/// Expected result:
///    check mIsWaitingForCancellation is false
TEST_F( dia_UTServiceHandlerGenericSecurityAccess, vOnCancel_NoSecurityLevel )
{
   mpTestObj->utest_reset();
   mpTestObj->utest_setWaitingForSeed( true );

   EXPECT_CALL( *mpMockSecurityManager, pGetLevelUDS( An<uint8_t>() ) ).WillRepeatedly( ReturnNull() );

   mpTestObj->vOnCancel();

   ASSERT_FALSE( mpTestObj->utest_isWaitingForSeed() );
   ASSERT_FALSE( mpTestObj->utest_isWaitingForCancellation() );
}

/// Description:
///    check the functionality of vOnCancel
///
/// Expected result:
///    check mIsWaitingForCancellation is true
TEST_F( dia_UTServiceHandlerGenericSecurityAccess, vOnCancel_ok )
{
   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2 );
   levelConfig.setLoginLockTime( 10 );
   levelConfig.setAccessTypeSeed( 0x61 );
   levelConfig.setKeySize( 8 );

   makeSecurityLevel( "UT_TEST_SEC_LEVEL", levelConfig /*,0x61*/ );

   EXPECT_CALL( *mpMockSecurityManager, pGetLevelUDS( An<uint8_t>() ) ).WillRepeatedly( Return( mSecLevel ) );
   EXPECT_CALL( *mSecLevel.get(), initialize() ).Times( 1 );
   EXPECT_CALL( *mSecLevel.get(), vOnCancel() ).Times( 1 );

   mpTestObj->utest_reset();
   mpTestObj->utest_setWaitingForSeed( true );

   mpTestObj->vOnCancel();

   ASSERT_FALSE( mpTestObj->utest_isWaitingForSeed() );
   ASSERT_TRUE( mpTestObj->utest_isWaitingForCancellation() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    check the functionality of onCancellationConfirmed when mIsWaitingForCancellation is true
///
/// Expected result:
///    check mIsWaitingForCancellation is false
TEST_F( dia_UTServiceHandlerGenericSecurityAccess, onCancellationConfirmed_mIsWaitingForCancellation_true )
{
   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2 );
   levelConfig.setLoginLockTime( 10 );
   levelConfig.setAccessTypeSeed( 0x61 );

   makeSecurityLevel( "UT_TEST_SEC_LEVEL", levelConfig /*,0x61*/ );

   mpTestObj->utest_reset();
   mpTestObj->utest_setWaitingForCancellation( true );

   mpTestObj->onCancellationConfirmed( *mSecLevel );

   ASSERT_FALSE( mpTestObj->utest_isWaitingForCancellation() );
}

// ----------------------------------------------------------------------------------------------------------------- //

/// Description:
///    check the functionality of onCancellationConfirmed when mIsWaitingForCancellation is false
///
/// Expected result:
///    check mIsWaitingForCancellation is false
TEST_F( dia_UTServiceHandlerGenericSecurityAccess, onCancellationConfirmed_mIsWaitingForCancellation_false )
{
   security::SecurityLevelConfiguration levelConfig;

   levelConfig.setMaxNumberOfLogins( 2 );
   levelConfig.setLoginLockTime( 10 );
   levelConfig.setAccessTypeSeed( 0x61 );

   makeSecurityLevel( "UT_TEST_SEC_LEVEL", levelConfig /*,0x61*/ );

   mpTestObj->utest_reset(); // for mIsWaitingForCancellation is false

   mpTestObj->onCancellationConfirmed( *mSecLevel );

   ASSERT_FALSE( mpTestObj->utest_isWaitingForCancellation() );
}

} // namespace security

} // namespace dia
