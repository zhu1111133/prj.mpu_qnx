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
#include "gmock/gmock.h"

#include <dia_core.h>
#define protected   public
#include <dia_SecurityLevel.h>
#undef protected
#include <dia_SecurityLevelConfiguration.h>
#include <dia_SecurityModule.h>
#include <dia_MockSecurityManager.h>

#include <dia_defsProps.h>

namespace dia {

namespace security {

constexpr uint8_t DIA_C_U8_SECLEV_UT_ACCESS_TYPE_GET_SEED = 0x61U;
constexpr uint8_t DIA_C_U8_SECLEV_UT_ACCESS_TYPE_GET_KEY  = 0x62U;

constexpr uint16_t DIA_C_U16_SECLEV_UT_SEED_SIZE = 0x72U;

constexpr uint32_t DIA_C_U32_SECLEV_UT_MAX_LOGIN_ATTEMPTS   = 2U;
constexpr uint32_t DIA_C_U32_SECLEV_UT_LOCKING_TIME_SECONDS = 10U;

class MyTestSecurityLevel
   : public SecurityLevel
{
public:
   //! class constructor
   MyTestSecurityLevel( const char* /*name*/, SecurityLevelConfiguration& config )
      : SecurityLevel( "DIA_SECURITY_LEVEL_UNIT_TEST", config /*,udsID*/ ),
        mIsPassedKeyValid( false ),
        mpSeedToBeUsedForGeneration( 0 ),
        mpKeyToBeUsedForValidation( 0 )
   {
   }

   //! class destructor
   virtual ~MyTestSecurityLevel()
   {
   }

   //! assign the test seed value to be return in seed generation
   void utAssignSeed( std::vector<uint8_t>* seedVec )
   {
      mpSeedToBeUsedForGeneration = seedVec;
   }

   //! assign the test seed value to be return in seed generation
   void utAssignKey( std::vector<uint8_t>* keyVec )
   {
      mpKeyToBeUsedForValidation = keyVec;
   }

   //! method used to retrieve the seed value
   tDiaResult getSeed( /*std::vector<uint8_t>& seedValue*/ ) override
   {
      //      seedValue.erase( seedValue.begin(), seedValue.end() );
      mErrorCode = DIA_E_NO_ERROR;

      if( mpFSM )
      {
         mpFSM->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 /*(tVoid*) &seedValue*/ );
      }

      return mErrorCode;
   }

   //! method used to deliver a key
   tDiaResult acceptKey( std::vector<uint8_t>& keyValue ) override
   {
      mErrorCode        = DIA_E_NO_ERROR;
      mIsPassedKeyValid = false;

      if( mpFSM )
      {
         mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyReceived, (void*) &keyValue );
      }

      return mErrorCode;
   }

   //! method used to cancelling the request
   void vOnCancel() override
   {
   }

   //! return the access types for this security level
   virtual tDiaResult getAccessTypes( std::vector<uint16_t>& accessTypes )
   {
      accessTypes.push_back( DIA_C_U8_SECLEV_UT_ACCESS_TYPE_GET_SEED );
      accessTypes.push_back( DIA_C_U8_SECLEV_UT_ACCESS_TYPE_GET_KEY );

      return DIA_SUCCESS;
   }

   void setErrorCode( tDiaResult const& f_ErrorCode )
   {
      mErrorCode = f_ErrorCode;
   }

   tDiaResult getErrorCode() const
   {
      return mErrorCode;
   }

   void vFsmCancelConfirmed( void* pArg ) override
   {
      SecurityLevel::vFsmCancelConfirmed( pArg );
   }

   void vFsmCancelProcessing( void* pArg ) override
   {
      SecurityLevel::vFsmCancelProcessing( pArg );
   }

   bool isCanceled( void* pArg ) override
   {
      return SecurityLevel::isCanceled( pArg );
   }

   void vFsmSetRemainingLockTime( void* pArg ) override
   {
      SecurityLevel::vFsmSetRemainingLockTime( pArg );
   }

   void vFsmHandleFailedActivation( void* pArg ) override
   {
      SecurityLevel::vFsmHandleFailedActivation( pArg );
   }

   void vFsmActivate( void* pArg ) override
   {
      SecurityLevel::vFsmActivate( pArg );
   }

   void vFsmDeactivate( void* pArg ) override
   {
      SecurityLevel::vFsmDeactivate( pArg );
   }

   void loadLockStatus( void ) override
   {
      SecurityLevel::loadLockStatus();
   }

   void vFsmCalculateSeed( void* pArg ) override
   {
      SecurityLevel::vFsmCalculateSeed( pArg );
   }

   void vFsmCopyKeyCtrlFromNvm( void* pArg ) override
   {
      SecurityLevel::vFsmCopyKeyCtrlFromNvm( pArg );
   }

   void vFsmInitializeSeedAndKeyPolicy( void* pArg ) override
   {
      SecurityLevel::vFsmInitializeSeedAndKeyPolicy( pArg );
   }

   void vFsmSaveKeyCtrlToNvm( void* pArg ) override
   {
      SecurityLevel::vFsmSaveKeyCtrlToNvm( pArg );
   }

   void vFsmSendSeed( void* pArg ) override
   {
      m_vFsmSendSeed_called++;
      SecurityLevel::vFsmSendSeed( pArg );
   }

   void vFsmSimulateKeyAccepted( void* pArg ) override
   {
      SecurityLevel::vFsmSimulateKeyAccepted( pArg );
   }

   void vFsmSimulateSeedResponse( void* pArg ) override
   {
      SecurityLevel::vFsmSimulateSeedResponse( pArg );
   }

   void vFsmStartKeyTimer( void* pArg ) override
   {
      SecurityLevel::vFsmStartKeyTimer( pArg );
   }

   void vFsmStopKeyTimer( void* pArg ) override
   {
      SecurityLevel::vFsmStopKeyTimer( pArg );
   }

   void vFsmValidateKey( void* pArg ) override
   {
      SecurityLevel::vFsmValidateKey( pArg );
   }

   void vFsmSendKeyAccepted( void* pArg ) override
   {
      ++m_vFsmSendKeyAccepted_called;
      SecurityLevel::vFsmSendKeyAccepted( pArg );
   }

   void vFsmSetErrCode_RequestSequence( void* pArg ) override
   {
      SecurityLevel::vFsmSetErrCode_RequestSequence( pArg );
   }

   void vFsmSetErrCode_RequiredTimeDelayNotExpired( void* pArg ) override
   {
      SecurityLevel::vFsmSetErrCode_RequiredTimeDelayNotExpired( pArg );
   }

   void vFsmSetErrCode_InvalidLevel( void* pArg ) override
   {
      SecurityLevel::vFsmSetErrCode_InvalidLevel( pArg );
   }

   void vFsmSetErrCode_InvalidKey( void* pArg ) override
   {
      SecurityLevel::vFsmSetErrCode_InvalidKey( pArg );
   }

   void vFsmSetErrCode_NumOfAttemptsExceeded( void* pArg ) override
   {
      SecurityLevel::vFsmSetErrCode_NumOfAttemptsExceeded( pArg );
   }

   void vFsmLock( void* pArg ) override
   {
      SecurityLevel::vFsmLock( pArg );
   }

   void vFsmUnlock( void* pArg ) override
   {
      SecurityLevel::vFsmUnlock( pArg );
   }

   void vFsmResetAttemptCounter( void* pArg ) override
   {
      SecurityLevel::vFsmResetAttemptCounter( pArg );
   }

   void vFsmInitialize( void* pArg ) override
   {
      SecurityLevel::vFsmInitialize( pArg );
   }

   void vFsmIncreaseAttemptCounter( void* pArg ) override
   {
      SecurityLevel::vFsmIncreaseAttemptCounter( pArg );
   }

   void vFsmSendKeyNotAccepted( void* pArg ) override
   {
      SecurityLevel::vFsmSendKeyNotAccepted( pArg );
   }

   void vFsmHandleActivation( void* pArg ) override
   {
      SecurityLevel::vFsmHandleActivation( pArg );
   }

   void vFsmSimulateCalcSeed( void* pArg ) override
   {
      SecurityLevel::vFsmSimulateCalcSeed( pArg );
   }

   void vFsmSendSeedWhenActive( void* pArg ) override
   {
      SecurityLevel::vFsmSendSeedWhenActive( pArg );
   }

   tDiaResult acceptEventWithoutErrorInitialization( dia_SecurityLevelFSM::FsmEvent event, void* pArg )
   {
      ++m_acceptEventWithoutErrorInitialization_called;

      return SecurityLevel::acceptEventWithoutErrorInitialization( event, pArg );
   }

   tDiaResult loadConfiguration( void ) override
   {
      return SecurityLevel::loadConfiguration();
   }

   tDiaResult loadConfiguration( uint32_t propID_InvalidKeyCounter, uint32_t propID_RemainingLockTime ) override
   {
      return SecurityLevel::loadConfiguration( propID_InvalidKeyCounter, propID_RemainingLockTime );
   }

   tDiaResult storeConfiguration( void ) override
   {
      return SecurityLevel::storeConfiguration();
   }

   tDiaResult storeConfiguration( uint32_t propID_InvalidKeyCounter, uint32_t propID_RemainingLockTime ) override
   {
      return SecurityLevel::storeConfiguration( propID_InvalidKeyCounter, propID_RemainingLockTime );
   }

   bool isSessionControlled( void* pArg ) override
   {
      return SecurityLevel::isSessionControlled( pArg );
   }

   bool isSimulationEnabled( void* pArg ) override
   {
      return SecurityLevel::isSimulationEnabled( pArg );
   }

   bool isLockRequired( void* pArg ) override
   {
      return SecurityLevel::isLockRequired( pArg );
   }

   bool isLevelInvalid( void* pArg ) override
   {
      return SecurityLevel::isLevelInvalid( pArg );
   }

   bool isRequestInvalid( void* pArg ) override
   {
      return SecurityLevel::isRequestInvalid( pArg );
   }

   bool isKeyInvalid( void* pArg ) override
   {
      return SecurityLevel::isKeyInvalid( pArg );
   }

   bool isNumOfAttemptsReached( void* pArg ) override
   {
      return SecurityLevel::isNumOfAttemptsReached( pArg );
   }

   bool needToRunSeedKeyPolicy( void* pArg ) override
   {
      return SecurityLevel::needToRunSeedKeyPolicy( pArg );
   }

   bool wasSeedRequested( void* pArg ) override
   {
      return SecurityLevel::wasSeedRequested( pArg );
   }

   void notifySeedResult( tDiaResult resultCode, const std::vector<uint8_t>& seedValue ) override
   {
      SecurityLevel::notifySeedResult( resultCode, seedValue );
   }

   void notifyCancellationConfirmed() override
   {
      SecurityLevel::notifyCancellationConfirmed();
   }

   void set_mIsLevelUnderSessionControl( bool const f_Value )
   {
      mIsLevelUnderSessionControl = f_Value;
   }

   void set_mIsDisabled( bool const f_Value )
   {
      mIsDisabled = f_Value;
   }

   void set_mNeedToRunSeedKeyPolicy( bool const f_Value )
   {
      mNeedToRunSeedKeyPolicy = f_Value;
   }

   void set_mWasSeedRequested( bool f_Value )
   {
      mWasSeedRequested = f_Value;
   }

   void set_mRemainingAttempts( uint32_t const f_Value )
   {
      mRemainingAttempts = f_Value;
   }

   uint32_t get_acceptEventWithoutErrorInitialization_called() const
   {
      return m_acceptEventWithoutErrorInitialization_called;
   }

   uint32_t get_vFsmSendKeyAccepted_called() const
   {
      return m_vFsmSendKeyAccepted_called;
   }

   uint32_t get_vFsmSendSeed_called() const
   {
      return m_vFsmSendSeed_called;
   }

   bool get_WasSeedRequested() const
   {
      return mWasSeedRequested;
   }

   bool get_mLockState() const
   {
      return mLockState;
   }

   uint32_t get_mRemainingAttempts() const
   {
      return mRemainingAttempts;
   }

   uint32_t get_mInvalidKeyCounter() const
   {
      return mInvalidKeyCounter;
   }

   bool get_mWasSeedRequested() const
   {
      return mWasSeedRequested;
   }

   bool get_mIsSeedValid() const
   {
      return mIsSeedValid;
   }

   std::vector<uint8_t> const& get_mSeed() const
   {
      return mSeed;
   }

protected:
   MyTestSecurityLevel();

   //! generate the seed
   virtual void generateSeed()
   {
      initializeSeed();

      if( mpSeedToBeUsedForGeneration )
      {
         std::vector<uint8_t>::iterator iter = mpSeedToBeUsedForGeneration->begin();

         for( ; iter != mpSeedToBeUsedForGeneration->end(); iter++ )
         {
            mSeed.push_back( *iter );
         }
      }
      mIsSeedValid = true;
   }

   virtual tDiaResult checkKey( std::vector<uint8_t>& keyValue )
   {
      tDiaResult retCode = DIA_FAILED;

      if( mIsSeedValid && mpKeyToBeUsedForValidation )
      {
         if( mpKeyToBeUsedForValidation->size() && keyValue.size() )
         {
            int count = 0;

            for( int i = 0; i < (int) ( mpKeyToBeUsedForValidation->size() ); i++ )
            {
               if( mpKeyToBeUsedForValidation->at( i ) == keyValue.at( i ) )
               {
                  count++;
               }
            }

            if( count == (int) ( mpKeyToBeUsedForValidation->size() ) )
            {
               retCode = DIA_SUCCESS;
            }
         }
      }

      return retCode;
   }

   virtual void vFsmSendEmptySeed( void* )
   {
      std::vector<uint8_t> seedValue;

      for( uint16_t i = 0U; i < mSeed.size(); i++ )
      {
         seedValue.push_back( 0x00U );
      }
   }

protected:
   //! flag used to indicate if the passed key matches or not
   bool mIsPassedKeyValid { false };
   //! dummy seed to be used for seed generation
   std::vector<uint8_t>* mpSeedToBeUsedForGeneration;
   //! dummy key to be used for key validation
   std::vector<uint8_t>* mpKeyToBeUsedForValidation;

   uint32_t m_acceptEventWithoutErrorInitialization_called { 0U };
   uint32_t m_vFsmSendKeyAccepted_called { 0U };
   uint32_t m_vFsmSendSeed_called { 0U };
};

//-----------------------------------------------------------------------------

class TestSecurityModule
   : public SecurityModule
{
public:
   TestSecurityModule()
      : SecurityModule( "TestSecurityModule" )
   {
   }

   //! lock the security module
   tDiaResult lockAccess( SecurityLockLevelID lockLevelID = DIA_UID_SECURITY_LOCK_LEVEL_LOCKED ) override
   {
      (void) lockLevelID;

      mIsAccessLocked = true;

      return DIA_SUCCESS;
   }

   //! lock the security module
   tDiaResult unlockAccess() override
   {
      mIsAccessLocked = false;

      return DIA_SUCCESS;
   }
};

//-----------------------------------------------------------------------------

class UTSecurityLevel
   : public ::testing::Test
{
public:
   static std::shared_ptr<SecurityLevel> fake_pGetLevel( UID /*f_uid*/ )
   {
      SecurityLevelConfiguration* l_TestObjConfig = new SecurityLevelConfiguration;

      l_TestObjConfig->setMaxNumberOfLogins( DIA_C_U32_SECLEV_UT_MAX_LOGIN_ATTEMPTS );
      l_TestObjConfig->setLoginLockTime( DIA_C_U32_SECLEV_UT_LOCKING_TIME_SECONDS );
      l_TestObjConfig->setAccessTypeSeed( DIA_C_U8_SECLEV_UT_ACCESS_TYPE_GET_SEED );
      std::shared_ptr<SecurityLevel> l_retValue = std::make_shared<MyTestSecurityLevel>( "Dummy", *l_TestObjConfig );

      return l_retValue;
   }

protected:
   void SetUp() override;
   void TearDown() override;

protected:
   SecurityLevelConfiguration* mTestObjConfig;
   // MyTestSecurityLevel*        mTestObj;
   std::shared_ptr<MyTestSecurityLevel> mTestObj;
};

//-----------------------------------------------------------------------------

void UTSecurityLevel::SetUp( void )
{
   mTestObjConfig = new SecurityLevelConfiguration;
   mTestObjConfig->setMaxNumberOfLogins( DIA_C_U32_SECLEV_UT_MAX_LOGIN_ATTEMPTS );
   mTestObjConfig->setLoginLockTime( DIA_C_U32_SECLEV_UT_LOCKING_TIME_SECONDS );
   mTestObjConfig->setAccessTypeSeed( DIA_C_U8_SECLEV_UT_ACCESS_TYPE_GET_SEED );
   mTestObjConfig->setSeedSize( DIA_C_U16_SECLEV_UT_SEED_SIZE );
   // mTestObj = new MyTestSecurityLevel( "DIA_SECURITY_LEVEL_UNIT_TEST", *mTestObjConfig /*,DIA_C_U8_SECLEV_UT_ACCESS_TYPE_GET_SEED*/ );
   mTestObj = std::make_shared<MyTestSecurityLevel>( "DIA_SECURITY_LEVEL_UNIT_TEST", *mTestObjConfig );

   mTestObj->setErrorCode( DIA_FAILED );
   mTestObj->initialize();
   ASSERT_EQ( DIA_SUCCESS, mTestObj->getErrorCode() );
}

//-----------------------------------------------------------------------------

void UTSecurityLevel::TearDown( void )
{
   // delete mTestObj;
   delete mTestObjConfig;
   mTestObjConfig = nullptr;
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_getStatus )
{
   EXPECT_EQ( SecurityLevelStatus::NOT_ACTIVE, mTestObj->getStatus() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_denyKey )
{
   std::vector<uint8_t> keyValue { 0x01, 0x02, 0x03 };

   EXPECT_EQ( DIA_SUCCESS, mTestObj->denyKey( keyValue ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_addSecurityModule_removeSecurityModule )
{
   std::shared_ptr<TestSecurityModule> l_SecModule = std::make_shared<TestSecurityModule>();

   ASSERT_EQ( DIA_SUCCESS, mTestObj->addSecurityModule( l_SecModule ) );
   EXPECT_EQ( DIA_SUCCESS, mTestObj->removeSecurityModule( l_SecModule->getUID() ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_onSecurityTimerTick )
{
   mTestObj->vFsmSetRemainingLockTime( nullptr );

   for( uint32_t l_Tick { 0 }; l_Tick < 9; ++l_Tick )
   {
      EXPECT_FALSE( mTestObj->onSecurityTimerTick() );
   }
   EXPECT_TRUE( mTestObj->onSecurityTimerTick() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_lock_unlock )
{
   std::shared_ptr<TestSecurityModule> l_SecModule = std::make_shared<TestSecurityModule>();

   ASSERT_EQ( DIA_SUCCESS, mTestObj->addSecurityModule( l_SecModule ) );
   EXPECT_EQ( DIA_SUCCESS, mTestObj->lock() );
   EXPECT_EQ( DIA_SUCCESS, mTestObj->unlock() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_getInvalidKeyCounter )
{
   EXPECT_EQ( 0U, mTestObj->getInvalidKeyCounter() );
   mTestObj->vFsmIncreaseAttemptCounter( nullptr );
   EXPECT_EQ( 1U, mTestObj->getInvalidKeyCounter() );
   mTestObj->vFsmIncreaseAttemptCounter( nullptr );
   EXPECT_EQ( 2U, mTestObj->getInvalidKeyCounter() );
}

//-----------------------------------------------------------------------------
TEST_F( UTSecurityLevel, IncreaseCoverageForVariousSetAndGetFunctions )
{
   mTestObjConfig->setAccessTypeKey( 1U );
   EXPECT_EQ( 1U, mTestObjConfig->getAccessTypeKey() );
   mTestObjConfig->setSecurityLevelBitmask( 1U );
   EXPECT_EQ( 1U, mTestObjConfig->getSecurityLevelBitmask() );
   mTestObjConfig->setSecurityLevelBitmaskSCC( 1U );
   EXPECT_EQ( 1U, mTestObjConfig->getSecurityLevelBitmaskSCC() );
   mTestObjConfig->setSimulationMode( true );
   EXPECT_EQ( 1U, mTestObjConfig->getSimulationMode() );
   EXPECT_EQ( false, mTestObj->wasSeedAlreadyRequested() );
   EXPECT_EQ( 0U, mTestObj->getSecurityLevelValue() );
   std::vector<uint16_t> vecArgs;

   EXPECT_EQ( DIA_SUCCESS, mTestObjConfig->getAccessTypes( vecArgs ) );
   mTestObjConfig->setAccessTypeSeed( 0U );
   mTestObjConfig->setAccessTypeKey( 1U );
   EXPECT_EQ( DIA_SUCCESS, mTestObjConfig->getAccessTypes( vecArgs ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_onSessionChange )
{
   mTestObj->onSessionChange( 1U, 2U );
   EXPECT_EQ( 1U, mTestObj->get_acceptEventWithoutErrorInitialization_called() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_onValidatedRequestResult )
{
   tDiaResult validatedRequestResult { DIA_SUCCESS };

   mTestObj->onValidatedRequestResult( validatedRequestResult );
   validatedRequestResult = DIA_FAILED;
   mTestObj->acceptEvent( dia_SecurityLevelFSM::evOperationModeUpdate, 0 );
   mTestObj->acceptEvent( dia_SecurityLevelFSM::evReset, 0 );
   mTestObj->acceptEvent( dia_SecurityLevelFSM::evCheckKeyCtrl, 0 );
   mTestObj->acceptEvent( dia_SecurityLevelFSM::evLockTimeExpired, 0 );
   mTestObj->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 );
   mTestObj->acceptEvent( dia_SecurityLevelFSM::evOnSeedAvailable, 0 );
   mTestObj->onValidatedRequestResult( validatedRequestResult );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_getConfiguration )
{
   const SecurityLevelConfiguration& l_Configuration = mTestObj->getConfiguration();

   EXPECT_EQ( DIA_C_U32_SECLEV_UT_MAX_LOGIN_ATTEMPTS, l_Configuration.getMaxNumberOfLogins() );
   EXPECT_EQ( DIA_C_U32_SECLEV_UT_LOCKING_TIME_SECONDS, l_Configuration.getLoginLockTime() );
   EXPECT_EQ( DIA_C_U8_SECLEV_UT_ACCESS_TYPE_GET_SEED, l_Configuration.getAccessTypeSeed() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_isActive )
{
   MockSecurityManager* pSecurityManagerMock = (MockSecurityManager*) getInstanceOfSecurityManager();

   EXPECT_CALL( *pSecurityManagerMock, onSecurityLevelUpdate( testing::An<dia::security::SecurityLevel&>() ) ).Times( 2 );

   EXPECT_FALSE( mTestObj->isActive() );

   mTestObj->vFsmActivate( nullptr );
   EXPECT_TRUE( mTestObj->isActive() );

   mTestObj->vFsmDeactivate( nullptr );
   EXPECT_FALSE( mTestObj->isActive() );

   releaseInstanceOfSecurityManager();
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_loadConfiguration_1 )
{
   EXPECT_EQ( DIA_SUCCESS, mTestObj->loadConfiguration() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_loadConfiguration_2 )
{
   // \todo Clarify: why does loadConfiguration always return DIA_FAILED ?
   EXPECT_EQ( DIA_FAILED, mTestObj->loadConfiguration( props::DIA_PROP_SUPPLIER_SECLEV_BOSCH_INVALID_KEY_COUNTER,
                                                       props::DIA_PROP_SUPPLIER_SECLEV_BOSCH_REMAINING_LOCK_TIME ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_storeConfiguration_1 )
{
   EXPECT_EQ( DIA_SUCCESS, mTestObj->storeConfiguration() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_storeConfiguration_2 )
{
   // \todo Clarify: #### PERSISTENT STORING NOT YET IMPLEMENTED #####
   EXPECT_EQ( DIA_SUCCESS, mTestObj->storeConfiguration( props::DIA_PROP_SUPPLIER_SECLEV_BOSCH_INVALID_KEY_COUNTER,
                                                         props::DIA_PROP_SUPPLIER_SECLEV_BOSCH_REMAINING_LOCK_TIME ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_loadLockStatus )
{
   // just call the method which does have no operation
   mTestObj->loadLockStatus();
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmCalculateSeed )
{
   // just call the method which does have no operation
   mTestObj->vFsmCalculateSeed( nullptr );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmCopyKeyCtrlFromNvm )
{
   // just call the method which does have no operation
   mTestObj->vFsmCopyKeyCtrlFromNvm( nullptr );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmInitializeSeedAndKeyPolicy )
{
   // just call the method which does have no operation
   mTestObj->vFsmInitializeSeedAndKeyPolicy( nullptr );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSaveKeyCtrlToNvm )
{
   // just call the method which does have no operation
   mTestObj->vFsmSaveKeyCtrlToNvm( nullptr );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSendSeed )
{
   mTestObj->vFsmSendSeed( nullptr );
   EXPECT_TRUE( mTestObj->get_WasSeedRequested() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSimulateKeyAccepted )
{
   mTestObj->vFsmSimulateKeyAccepted( nullptr );
   EXPECT_EQ( 1U, mTestObj->get_vFsmSendKeyAccepted_called() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSimulateSeedResponse )
{
   mTestObj->vFsmSimulateSeedResponse( nullptr );
   EXPECT_EQ( 1U, mTestObj->get_vFsmSendSeed_called() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmStartKeyTimer )
{
   // just call the method which does have no operation
   mTestObj->vFsmStartKeyTimer( nullptr );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmStopKeyTimer )
{
   // just call the method which does have no operation
   mTestObj->vFsmStopKeyTimer( nullptr );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmValidateKey )
{
   // just call the method which does have no operation
   mTestObj->vFsmValidateKey( nullptr );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_isSessionControlled )
{
   mTestObj->set_mIsLevelUnderSessionControl( true );
   EXPECT_EQ( true, mTestObj->isSessionControlled( nullptr ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_isSimulationEnabled )
{
   mTestObj->set_mIsDisabled( true );
   EXPECT_EQ( true, mTestObj->isSimulationEnabled( nullptr ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_needToRunSeedKeyPolicy )
{
   mTestObj->set_mNeedToRunSeedKeyPolicy( true );
   EXPECT_EQ( true, mTestObj->needToRunSeedKeyPolicy( nullptr ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_wasSeedRequested )
{
   mTestObj->set_mWasSeedRequested( true );
   EXPECT_EQ( true, mTestObj->wasSeedRequested( nullptr ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSetErrCode_RequestSequence )
{
   mTestObj->vFsmSetErrCode_RequestSequence( nullptr );
   EXPECT_EQ( DIA_E_SEQUENCE_ERROR, mTestObj->getErrorCode() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSetErrCode_NumOfAttemptsExceeded )
{
   mTestObj->vFsmSetErrCode_NumOfAttemptsExceeded( nullptr );
   EXPECT_EQ( DIA_E_EXCEED_NUMBER_OF_ATTEMPTS, mTestObj->getErrorCode() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSetErrCode_RequiredTimeDelayNotExpired )
{
   mTestObj->vFsmSetErrCode_RequiredTimeDelayNotExpired( nullptr );
   EXPECT_EQ( DIA_E_REQUIRED_TIME_DELAY_NOT_EXPIRED, mTestObj->getErrorCode() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSetErrCode_InvalidLevel )
{
   mTestObj->vFsmSetErrCode_InvalidLevel( nullptr );
   EXPECT_EQ( DIA_E_SUBFUNCTION_NOT_SUPPORTED, mTestObj->getErrorCode() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSetErrCode_InvalidKey )
{
   mTestObj->vFsmSetErrCode_InvalidKey( nullptr );
   EXPECT_EQ( DIA_E_INVALID_SECURITY_KEY, mTestObj->getErrorCode() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmLock )
{
   MockSecurityManager* pSecurityManagerMock = (MockSecurityManager*) getInstanceOfSecurityManager();

   // The follwing code does not compile with incomprehensible error messages by GOOGLE TEST...
   // EXPECT_CALL( *pSecurityManagerMock, pGetLevel( testing::An<UID>())).WillOnce(Invoke(this,&UTSecurityLevel::fake_pGetLevel));
   EXPECT_CALL( *pSecurityManagerMock, pGetLevel( testing::An<UID>() ) ).Times( 1 );
   mTestObj->vFsmLock( nullptr );
   EXPECT_FALSE( mTestObj->get_mLockState() );
   releaseInstanceOfSecurityManager();
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmUnlock )
{
   mTestObj->vFsmUnlock( nullptr );
   EXPECT_FALSE( mTestObj->get_mLockState() );
   EXPECT_EQ( DIA_C_U32_SECLEV_UT_MAX_LOGIN_ATTEMPTS, mTestObj->get_mRemainingAttempts() );
   EXPECT_EQ( 0U, mTestObj->get_mInvalidKeyCounter() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_isNumOfAttemptsReached )
{
   mTestObj->set_mRemainingAttempts( 3U );
   EXPECT_FALSE( mTestObj->isNumOfAttemptsReached( nullptr ) );
   mTestObj->vFsmIncreaseAttemptCounter( nullptr );
   EXPECT_EQ( 2U, mTestObj->get_mRemainingAttempts() );
   EXPECT_FALSE( mTestObj->isNumOfAttemptsReached( nullptr ) );
   mTestObj->vFsmIncreaseAttemptCounter( nullptr );
   EXPECT_EQ( 1U, mTestObj->get_mRemainingAttempts() );
   EXPECT_TRUE( mTestObj->isNumOfAttemptsReached( nullptr ) );
   mTestObj->vFsmIncreaseAttemptCounter( nullptr );
   EXPECT_EQ( 0U, mTestObj->get_mRemainingAttempts() );
   EXPECT_TRUE( mTestObj->isNumOfAttemptsReached( nullptr ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmResetAttemptCounter )
{
   // reset from value which was higher
   mTestObj->set_mRemainingAttempts( DIA_C_U32_SECLEV_UT_MAX_LOGIN_ATTEMPTS + 1 );
   EXPECT_EQ( DIA_C_U32_SECLEV_UT_MAX_LOGIN_ATTEMPTS + 1, mTestObj->get_mRemainingAttempts() );
   mTestObj->vFsmResetAttemptCounter( nullptr );
   EXPECT_EQ( DIA_C_U32_SECLEV_UT_MAX_LOGIN_ATTEMPTS, mTestObj->get_mRemainingAttempts() );

   // reset from value which was smaller
   mTestObj->set_mRemainingAttempts( 0U );
   EXPECT_EQ( 0U, mTestObj->get_mRemainingAttempts() );
   mTestObj->vFsmResetAttemptCounter( nullptr );
   EXPECT_EQ( DIA_C_U32_SECLEV_UT_MAX_LOGIN_ATTEMPTS, mTestObj->get_mRemainingAttempts() );

   // double call does not matter
   mTestObj->vFsmResetAttemptCounter( nullptr );
   EXPECT_EQ( DIA_C_U32_SECLEV_UT_MAX_LOGIN_ATTEMPTS, mTestObj->get_mRemainingAttempts() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSendKeyNotAccepted )
{
   // Suboptimal: just calling the method for coverage
   // possible improvement: use a mock of ServiceHandlerGenericSecurityAccess and check if onKeyValidationResult will be called.
   mTestObj->vFsmSendKeyNotAccepted( nullptr );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_isLockRequired )
{
   EXPECT_FALSE( mTestObj->isLockRequired( nullptr ) );
   mTestObj->set_mRemainingAttempts( 2U );
   EXPECT_FALSE( mTestObj->isNumOfAttemptsReached( nullptr ) );
   EXPECT_FALSE( mTestObj->isLockRequired( nullptr ) );
   mTestObj->vFsmIncreaseAttemptCounter( nullptr );
   EXPECT_EQ( 1U, mTestObj->get_mRemainingAttempts() );
   EXPECT_TRUE( mTestObj->isNumOfAttemptsReached( nullptr ) );
   EXPECT_TRUE( mTestObj->isLockRequired( nullptr ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_isLevelInvalid )
{
   // call dummy implementation of base class (exists only for compatibility)
   EXPECT_FALSE( mTestObj->isLevelInvalid( nullptr ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_isRequestInvalid )
{
   // call dummy implementation of base class (exists only for compatibility)
   EXPECT_FALSE( mTestObj->isRequestInvalid( nullptr ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_isKeyInvalid )
{
   // call dummy implementation of base class (exists only for compatibility)
   EXPECT_TRUE( mTestObj->isKeyInvalid( nullptr ) );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmHandleActivation )
{
   // just calling the method for coverage
   mTestObj->vFsmHandleActivation( nullptr );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmHandleFailedActivation )
{
   // just calling the method for coverage
   mTestObj->vFsmHandleFailedActivation( nullptr );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_notifySeedResult )
{
   tDiaResult                  l_ResultCode { DIA_SUCCESS };
   std::vector<uint8_t> const& l_SeedValue { 0x01U, 0x02U, 0x03U };

   mTestObj->notifySeedResult( l_ResultCode, l_SeedValue );
   EXPECT_TRUE( mTestObj->get_mWasSeedRequested() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_notifyCancellationConfirmed )
{
   // notifyCancellationConfirmed() calls the static function
   // ServiceHandlerGenericSecurityAccess::onCancellationConfirmed().
   // There is no expected value.
   mTestObj->notifyCancellationConfirmed();
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSimulateCalcSeed )
{
   mTestObj->vFsmSimulateCalcSeed( nullptr );
   EXPECT_TRUE( mTestObj->get_mIsSeedValid() );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSendSeedWhenActive )
{
   mTestObj->vFsmSendSeedWhenActive( nullptr );

   std::vector<uint8_t> const& l_Seed = mTestObj->get_mSeed();

   EXPECT_EQ( DIA_C_U16_SECLEV_UT_SEED_SIZE, l_Seed.size() );

   for( uint8_t elem: l_Seed )
   {
      EXPECT_EQ( 0U, elem );
   }
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmCancelConfirmed )
{
   // vFsmCancelConfirmed() just calls DIA_TR_MIN() for outputs logging message.
   // There is no expected value.
   mTestObj->vFsmCancelConfirmed( nullptr );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmCancelProcessing )
{
   // vFsmCancelProcessing() just calls DIA_TR_MIN() for outputs logging message.
   // There is no expected value.
   mTestObj->vFsmCancelProcessing( nullptr );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_isCanceled )
{
   // isCanceled() calls DIA_TR_MIN() for outputs logging message and return always false.
   EXPECT_FALSE( mTestObj->isCanceled( nullptr ) );
}

} // namespace security

} // namespace dia
