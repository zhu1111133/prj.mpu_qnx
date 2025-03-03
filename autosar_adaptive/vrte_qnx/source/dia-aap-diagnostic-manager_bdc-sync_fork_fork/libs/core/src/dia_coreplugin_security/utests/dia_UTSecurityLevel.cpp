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
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>
#define protected   public
#include <dia_SecurityLevel.h>
#undef protected
#include <dia_utilities.h>
#include <dia_defsProps.h>
#include <dia_SecurityLevelConfiguration.h>
#include <dia_SecurityModule.h>

#include <dia_MockSecurityTimer.h>
#include <dia_MockSecurityManager.h>
#include <dia_MockPersistenceManager.h>
#include <dia_SecurityFeatureToggle.h>

// 3rd library headers
#include "gtest/gtest.h"
#include "gmock/gmock.h"

// C++ standard library headers
#include <limits.h>


using namespace ::testing;

namespace dia {

namespace security {

constexpr uint8_t  DIA_C_U8_SECLEV_UT_ACCESS_TYPE_GET_SEED { 0x61U };
constexpr uint8_t  DIA_C_U8_SECLEV_UT_ACCESS_TYPE_GET_KEY { 0x62U };
constexpr uint16_t DIA_C_U16_SECLEV_UT_SEED_SIZE { 0x72U };
constexpr uint32_t DIA_C_U32_SECLEV_UT_MAX_LOGIN_ATTEMPTS { 2U };
constexpr uint32_t DIA_C_U32_SECLEV_UT_LOCKING_TIME_SECONDS { 10U };
constexpr uint32_t DIA_C_U32_SECLEV_UT_LOCKING_TIME_ON_BOOT_SECONDS { 15U };

class MyTestSecurityLevel
   : public SecurityLevel
{
public:
   //! class constructor
   MyTestSecurityLevel( const char* /*f_name*/, SecurityLevelConfiguration& f_config )
      : SecurityLevel( "DIA_SECURITY_LEVEL_UNIT_TEST", f_config ),
        mIsPassedKeyValid( false ),
        mpSeedToBeUsedForGeneration( 0U ),
        mpKeyToBeUsedForValidation( 0U )
   {
   }

   //! class destructor
   virtual ~MyTestSecurityLevel()
   {
   }

   //! assign the test seed value to be return in seed generation
   void utAssignSeed( std::vector<uint8_t>* f_seedVec_p )
   {
      mpSeedToBeUsedForGeneration = f_seedVec_p;
   }

   //! assign the test seed value to be return in seed generation
   void utAssignKey( std::vector<uint8_t>* f_keyVec_p )
   {
      mpKeyToBeUsedForValidation = f_keyVec_p;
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
   tDiaResult acceptKey( std::vector<uint8_t>& f_keyValue, const std::shared_ptr<ukernel::Message>& f_message_sp = nullptr ) override
   {
      (void) f_message_sp;
      mErrorCode        = DIA_E_NO_ERROR;
      mIsPassedKeyValid = false;

      if( mpFSM )
      {
         mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyReceived, (void*) &f_keyValue );
      }

      return mErrorCode;
   }

   //! method used to cancelling the request
   void vOnCancel() override
   {
   }

   //! return the access types for this security level
   virtual tDiaResult getAccessTypes( std::vector<uint16_t>& f_accessTypes )
   {
      f_accessTypes.push_back( DIA_C_U8_SECLEV_UT_ACCESS_TYPE_GET_SEED );
      f_accessTypes.push_back( DIA_C_U8_SECLEV_UT_ACCESS_TYPE_GET_KEY );

      return DIA_SUCCESS;
   }

   void setErrorCode( tDiaResult const& f_errorCode )
   {
      mErrorCode = f_errorCode;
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

   void vFsmSetRemainingLockTimeOnBoot( void* pArg ) override
   {
      SecurityLevel::vFsmSetRemainingLockTimeOnBoot( pArg );
   }

   void vFsmHandleFailedActivation( void* pArg ) override
   {
      SecurityLevel::vFsmHandleFailedActivation( pArg );
   }

   void vFsmActivate( void* pArg ) override
   {
      SecurityLevel::vFsmActivate( pArg );
   }

   void vFsmActivateAtStartup( void* pArg ) override
   {
      SecurityLevel::vFsmActivateAtStartup( pArg );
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

   tDiaResult acceptEventWithoutErrorInitialization( dia_SecurityLevelFSM::FsmEvent f_event, void* f_arg_p )
   {
      ++m_acceptEventWithoutErrorInitialization_called;

      return SecurityLevel::acceptEventWithoutErrorInitialization( f_event, f_arg_p );
   }

   bool isSessionControlled( void* pArg ) override
   {
      return SecurityLevel::isSessionControlled( pArg );
   }

   bool isSimulationEnabled( void* pArg ) override
   {
      return SecurityLevel::isSimulationEnabled( pArg );
   }

   bool isLockTimerValid( void* pArg ) override
   {
      return SecurityLevel::isLockTimerValid( pArg );
   }

   bool isLockOnBootTimerValid( void* pArg ) override
   {
      return SecurityLevel::isLockOnBootTimerValid( pArg );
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

   void notifyCancellationConfirmed() const override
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

// ------------------------------------------------------------------------------------------------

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

      if( m_isLockingSuccess )
      {
         mIsAccessLocked = true;

         return DIA_SUCCESS;
      }

      mIsAccessLocked = false;

      return DIA_FAILED;
   }

   //! lock the security module
   tDiaResult unlockAccess() override
   {
      if( m_isLockingSuccess )
      {
         mIsAccessLocked = false;

         return DIA_SUCCESS;
      }

      mIsAccessLocked = true;

      return DIA_FAILED;
   }

public:
   bool m_isLockingSuccess { true };
};

// ------------------------------------------------------------------------------------------------

class UTSecurityLevel
   : public ::testing::Test
{
public:
   static std::shared_ptr<SecurityLevel> fake_pGetLevel( UID /*f_uid*/ )
   {
      SecurityLevelConfiguration* tmpTestObjConfig_p { new SecurityLevelConfiguration };

      tmpTestObjConfig_p->setMaxNumberOfLogins( DIA_C_U32_SECLEV_UT_MAX_LOGIN_ATTEMPTS );
      tmpTestObjConfig_p->setLoginLockTime( DIA_C_U32_SECLEV_UT_LOCKING_TIME_SECONDS );
      tmpTestObjConfig_p->setLoginLockTimeOnBoot( DIA_C_U32_SECLEV_UT_LOCKING_TIME_ON_BOOT_SECONDS );
      tmpTestObjConfig_p->setAccessTypeSeed( DIA_C_U8_SECLEV_UT_ACCESS_TYPE_GET_SEED );
      std::shared_ptr<SecurityLevel> l_retValue = std::make_shared<MyTestSecurityLevel>( "Dummy", *tmpTestObjConfig_p );

      return l_retValue;
   }

protected:
   void SetUp() override;
   void TearDown() override;

protected:
   SecurityLevelConfiguration* m_testObjConfig_p;
   // MyTestSecurityLevel*        m_testObj_sp;
   std::shared_ptr<MyTestSecurityLevel> m_testObj_sp;
};

// ------------------------------------------------------------------------------------------------

void UTSecurityLevel::SetUp()
{
   m_testObjConfig_p = new SecurityLevelConfiguration;
   m_testObjConfig_p->setMaxNumberOfLogins( DIA_C_U32_SECLEV_UT_MAX_LOGIN_ATTEMPTS );
   m_testObjConfig_p->setLoginLockTime( DIA_C_U32_SECLEV_UT_LOCKING_TIME_SECONDS );
   m_testObjConfig_p->setLoginLockTimeOnBoot( DIA_C_U32_SECLEV_UT_LOCKING_TIME_ON_BOOT_SECONDS );
   m_testObjConfig_p->setAccessTypeSeed( DIA_C_U8_SECLEV_UT_ACCESS_TYPE_GET_SEED );
   m_testObjConfig_p->setSeedSize( DIA_C_U16_SECLEV_UT_SEED_SIZE );
   // m_testObj_sp = new MyTestSecurityLevel( "DIA_SECURITY_LEVEL_UNIT_TEST", *m_testObjConfig_p /*,DIA_C_U8_SECLEV_UT_ACCESS_TYPE_GET_SEED*/ );
   m_testObj_sp = std::make_shared<MyTestSecurityLevel>( "DIA_SECURITY_LEVEL_UNIT_TEST", *m_testObjConfig_p );

   m_testObj_sp->setErrorCode( DIA_FAILED );
   m_testObj_sp->initialize();
   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->getErrorCode() );
}

// ------------------------------------------------------------------------------------------------

void UTSecurityLevel::TearDown()
{
   m_testObj_sp = nullptr;
   delete m_testObjConfig_p;
   m_testObjConfig_p = nullptr;
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_getStatus )
{
   EXPECT_EQ( SecurityLevelStatus::NOT_ACTIVE, m_testObj_sp->getStatus() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_denyKey )
{
   std::vector<uint8_t> keyValue { 0x01, 0x02, 0x03 };

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->denyKey( keyValue ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_addSecurityModule_removeSecurityModule )
{
   std::shared_ptr<TestSecurityModule> l_SecModule = std::make_shared<TestSecurityModule>();

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->addSecurityModule( l_SecModule ) );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->removeSecurityModule( l_SecModule->getUID() ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_onSecurityTimerTick )
{
   m_testObj_sp->vFsmSetRemainingLockTime( nullptr );

   for( uint32_t l_Tick { 0 }; l_Tick < 9; ++l_Tick )
   {
      EXPECT_FALSE( m_testObj_sp->onSecurityTimerTick() );
   }
   EXPECT_TRUE( m_testObj_sp->onSecurityTimerTick() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_onSecurityTimerTick_noRemainingLockTime )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   m_testObj_sp->mRemainingLockTime = 0U;

   EXPECT_FALSE( m_testObj_sp->onSecurityTimerTick() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_lock_unlock )
{
   std::shared_ptr<TestSecurityModule> l_SecModule = std::make_shared<TestSecurityModule>();

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->addSecurityModule( l_SecModule ) );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->lock() );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->unlock() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_getInvalidKeyCounter )
{
   EXPECT_EQ( 0U, m_testObj_sp->getInvalidKeyCounter() );
   m_testObj_sp->vFsmIncreaseAttemptCounter( nullptr );
   EXPECT_EQ( 1U, m_testObj_sp->getInvalidKeyCounter() );
   m_testObj_sp->vFsmIncreaseAttemptCounter( nullptr );
   EXPECT_EQ( 2U, m_testObj_sp->getInvalidKeyCounter() );
}

// ------------------------------------------------------------------------------------------------
TEST_F( UTSecurityLevel, IncreaseCoverageForVariousSetAndGetFunctions )
{
   m_testObjConfig_p->setAccessTypeKey( 1U );
   EXPECT_EQ( 1U, m_testObjConfig_p->getAccessTypeKey() );
   m_testObjConfig_p->setSecurityLevelBitmask( 1U );
   EXPECT_EQ( 1U, m_testObjConfig_p->getSecurityLevelBitmask() );
   m_testObjConfig_p->setSecurityLevelBitmaskSCC( 1U );
   EXPECT_EQ( 1U, m_testObjConfig_p->getSecurityLevelBitmaskSCC() );
   m_testObjConfig_p->setSimulationMode( true );
   EXPECT_EQ( 1U, m_testObjConfig_p->getSimulationMode() );
   EXPECT_EQ( false, m_testObj_sp->wasSeedAlreadyRequested() );
   EXPECT_EQ( 0U, m_testObj_sp->getSecurityLevelValue() );
   std::vector<uint16_t> vecArgs;

   EXPECT_EQ( DIA_SUCCESS, m_testObjConfig_p->getAccessTypes( vecArgs ) );
   m_testObjConfig_p->setAccessTypeSeed( 0U );
   m_testObjConfig_p->setAccessTypeKey( 1U );
   EXPECT_EQ( DIA_SUCCESS, m_testObjConfig_p->getAccessTypes( vecArgs ) );

   m_testObjConfig_p->setLoginLockTimeOnBoot( 1U );
   EXPECT_EQ( 1U, m_testObjConfig_p->getLoginLockTimeOnBoot() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_onSessionChange )
{
   m_testObj_sp->onSessionChange( 1U, 2U );
   EXPECT_EQ( 1U, m_testObj_sp->get_acceptEventWithoutErrorInitialization_called() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_onInvalidRequest )
{
   m_testObj_sp->onInvalidRequest();
   // cause issue in case we run ALL tests
   // m_testObj_sp->acceptEvent( dia_SecurityLevelFSM::evOperationModeUpdate, 0 );
   m_testObj_sp->acceptEvent( dia_SecurityLevelFSM::evReset, 0 );
   m_testObj_sp->acceptEvent( dia_SecurityLevelFSM::evCheckKeyCtrl, 0 );
   m_testObj_sp->acceptEvent( dia_SecurityLevelFSM::evLockTimeExpired, 0 );
   m_testObj_sp->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 );
   m_testObj_sp->acceptEvent( dia_SecurityLevelFSM::evOnSeedAvailable, 0 );
   m_testObj_sp->onInvalidRequest();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, save_load )
{
   uint32_t const initialCounterValue = 2U;

   // init mInvalidKeyCounter for the tested security instance
   m_testObj_sp->mInvalidKeyCounter = initialCounterValue;

   // serialize the false access counter and save it to db
   std::vector<uint8_t> db;

   m_testObj_sp->save( db );

   std::string dbString = ukernel::utils::bin2str( db, ' ', 100U );

   DIA_TR_INF( "%s", dbString.c_str() );

   // set a new value for mInvalidKeyCounter of the tested security instance
   m_testObj_sp->mInvalidKeyCounter = 0U;

   // deserialize the counter from db
   (void) m_testObj_sp->load( db, db.begin() );

   // deserialized value should match the serialized one
   EXPECT_EQ( initialCounterValue, m_testObj_sp->mInvalidKeyCounter );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_getConfiguration )
{
   const SecurityLevelConfiguration& l_Configuration = m_testObj_sp->getConfiguration();

   EXPECT_EQ( DIA_C_U32_SECLEV_UT_MAX_LOGIN_ATTEMPTS, l_Configuration.getMaxNumberOfLogins() );
   EXPECT_EQ( DIA_C_U32_SECLEV_UT_LOCKING_TIME_SECONDS, l_Configuration.getLoginLockTime() );
   EXPECT_EQ( DIA_C_U8_SECLEV_UT_ACCESS_TYPE_GET_SEED, l_Configuration.getAccessTypeSeed() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_isActive )
{
   MockSecurityManager* pSecurityManagerMock = (MockSecurityManager*) getInstanceOfSecurityManager();

   EXPECT_CALL( *pSecurityManagerMock, onSecurityLevelUpdate( testing::An<dia::security::SecurityLevel&>() ) ).Times( 2 );

   EXPECT_FALSE( m_testObj_sp->isActive() );

   m_testObj_sp->vFsmActivate( nullptr );
   EXPECT_TRUE( m_testObj_sp->isActive() );

   m_testObj_sp->vFsmDeactivate( nullptr );
   EXPECT_FALSE( m_testObj_sp->isActive() );

   releaseInstanceOfSecurityManager();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_loadLockStatus )
{
   // just call the method which does have no operation
   m_testObj_sp->loadLockStatus();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmCalculateSeed )
{
   // just call the method which does have no operation
   m_testObj_sp->vFsmCalculateSeed( nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmInitializeSeedAndKeyPolicy )
{
   // just call the method which does have no operation
   m_testObj_sp->vFsmInitializeSeedAndKeyPolicy( nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSaveKeyCtrlToNvm_nullPersistenceManager )
{
   if( FeatureToggle::FEATURE_SECURITY_STORE_FAILED_ATTEMPTS )
   {
      ASSERT_NE( nullptr, m_testObj_sp );

      bool const useMockSingleton_orig         = persistence::MockPersistenceManager::useMockSingleton;
      bool const preventSingletonCreation_orig = persistence::MockPersistenceManager::preventSingletonCreation;

      persistence::MockPersistenceManager::useMockSingleton         = true;
      persistence::MockPersistenceManager::preventSingletonCreation = true;

      ASSERT_EQ( nullptr, dia::persistence::getInstanceOfPersistenceManager() );

      // nothing can be checked here, method called to satisfy code coverage
      m_testObj_sp->vFsmSaveKeyCtrlToNvm( nullptr );

      persistence::MockPersistenceManager::useMockSingleton         = useMockSingleton_orig;
      persistence::MockPersistenceManager::preventSingletonCreation = preventSingletonCreation_orig;
   }
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSaveKeyCtrlToNvm_failed )
{
   if( FeatureToggle::FEATURE_SECURITY_STORE_FAILED_ATTEMPTS )
   {
      ASSERT_NE( nullptr, m_testObj_sp );

      bool const useMockSingleton_orig         = persistence::MockPersistenceManager::useMockSingleton;
      bool const preventSingletonCreation_orig = persistence::MockPersistenceManager::preventSingletonCreation;

      persistence::MockPersistenceManager::useMockSingleton         = true;
      persistence::MockPersistenceManager::preventSingletonCreation = false;

      dia::persistence::MockPersistenceManager* mockPersistenceManager_p { static_cast<dia::persistence::MockPersistenceManager*>( dia::persistence::getInstanceOfPersistenceManager() ) };

      ASSERT_NE( nullptr, mockPersistenceManager_p );

      EXPECT_CALL( *mockPersistenceManager_p, save( _, _, _ ) ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );

      m_testObj_sp->vFsmSaveKeyCtrlToNvm( nullptr );

      dia::persistence::releaseInstanceOfPersistenceManager();

      persistence::MockPersistenceManager::useMockSingleton         = useMockSingleton_orig;
      persistence::MockPersistenceManager::preventSingletonCreation = preventSingletonCreation_orig;
   }
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSaveKeyCtrlToNvm_success )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   if( FeatureToggle::FEATURE_SECURITY_STORE_FAILED_ATTEMPTS )
   {
      bool const useMockSingleton_orig         = persistence::MockPersistenceManager::useMockSingleton;
      bool const preventSingletonCreation_orig = persistence::MockPersistenceManager::preventSingletonCreation;

      persistence::MockPersistenceManager::useMockSingleton         = true;
      persistence::MockPersistenceManager::preventSingletonCreation = false;

      dia::persistence::MockPersistenceManager* mockPersistenceManager_p { static_cast<dia::persistence::MockPersistenceManager*>( dia::persistence::getInstanceOfPersistenceManager() ) };

      ASSERT_NE( nullptr, mockPersistenceManager_p );

      EXPECT_CALL( *mockPersistenceManager_p, save( _, _, _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

      m_testObj_sp->vFsmSaveKeyCtrlToNvm( nullptr );

      dia::persistence::releaseInstanceOfPersistenceManager();

      persistence::MockPersistenceManager::useMockSingleton         = useMockSingleton_orig;
      persistence::MockPersistenceManager::preventSingletonCreation = preventSingletonCreation_orig;
   }
   else
   {
      m_testObj_sp->vFsmSaveKeyCtrlToNvm( nullptr );
   }
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmCopyKeyCtrlFromNvm_nullPersistenceManager )
{
   if( FeatureToggle::FEATURE_SECURITY_STORE_FAILED_ATTEMPTS )
   {
      ASSERT_NE( nullptr, m_testObj_sp );

      bool const useMockSingleton_orig         = persistence::MockPersistenceManager::useMockSingleton;
      bool const preventSingletonCreation_orig = persistence::MockPersistenceManager::preventSingletonCreation;

      persistence::MockPersistenceManager::useMockSingleton         = true;
      persistence::MockPersistenceManager::preventSingletonCreation = true;

      ASSERT_EQ( nullptr, dia::persistence::getInstanceOfPersistenceManager() );

      // nothing can be checked here, method called to satisfy code coverage
      m_testObj_sp->vFsmCopyKeyCtrlFromNvm( nullptr );

      persistence::MockPersistenceManager::useMockSingleton         = useMockSingleton_orig;
      persistence::MockPersistenceManager::preventSingletonCreation = preventSingletonCreation_orig;
   }
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmCopyKeyCtrlFromNvm_fileDoesNotExist )
{
   if( FeatureToggle::FEATURE_SECURITY_STORE_FAILED_ATTEMPTS )
   {
      ASSERT_NE( nullptr, m_testObj_sp );

      bool const useMockSingleton_orig         = persistence::MockPersistenceManager::useMockSingleton;
      bool const preventSingletonCreation_orig = persistence::MockPersistenceManager::preventSingletonCreation;

      persistence::MockPersistenceManager::useMockSingleton         = true;
      persistence::MockPersistenceManager::preventSingletonCreation = false;

      dia::persistence::MockPersistenceManager* mockPersistenceManager_p { static_cast<dia::persistence::MockPersistenceManager*>( dia::persistence::getInstanceOfPersistenceManager() ) };

      ASSERT_NE( nullptr, mockPersistenceManager_p );

      EXPECT_CALL( *mockPersistenceManager_p, load( _, _ ) ).Times( 1U ).WillOnce( Return( DIA_E_FILE_DOES_NOT_EXIST ) );

      m_testObj_sp->vFsmCopyKeyCtrlFromNvm( nullptr );

      dia::persistence::releaseInstanceOfPersistenceManager();

      persistence::MockPersistenceManager::useMockSingleton         = useMockSingleton_orig;
      persistence::MockPersistenceManager::preventSingletonCreation = preventSingletonCreation_orig;
   }
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmCopyKeyCtrlFromNvm_failed )
{
   if( FeatureToggle::FEATURE_SECURITY_STORE_FAILED_ATTEMPTS )
   {
      ASSERT_NE( nullptr, m_testObj_sp );

      bool const useMockSingleton_orig         = persistence::MockPersistenceManager::useMockSingleton;
      bool const preventSingletonCreation_orig = persistence::MockPersistenceManager::preventSingletonCreation;

      persistence::MockPersistenceManager::useMockSingleton         = true;
      persistence::MockPersistenceManager::preventSingletonCreation = false;

      dia::persistence::MockPersistenceManager* mockPersistenceManager_p { static_cast<dia::persistence::MockPersistenceManager*>( dia::persistence::getInstanceOfPersistenceManager() ) };

      ASSERT_NE( nullptr, mockPersistenceManager_p );

      EXPECT_CALL( *mockPersistenceManager_p, load( _, _ ) ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );

      m_testObj_sp->vFsmCopyKeyCtrlFromNvm( nullptr );

      dia::persistence::releaseInstanceOfPersistenceManager();

      persistence::MockPersistenceManager::useMockSingleton         = useMockSingleton_orig;
      persistence::MockPersistenceManager::preventSingletonCreation = preventSingletonCreation_orig;
   }
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmCopyKeyCtrlFromNvm_success )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   if( FeatureToggle::FEATURE_SECURITY_STORE_FAILED_ATTEMPTS )
   {
      bool const useMockSingleton_orig         = persistence::MockPersistenceManager::useMockSingleton;
      bool const preventSingletonCreation_orig = persistence::MockPersistenceManager::preventSingletonCreation;

      persistence::MockPersistenceManager::useMockSingleton         = true;
      persistence::MockPersistenceManager::preventSingletonCreation = false;

      dia::persistence::MockPersistenceManager* mockPersistenceManager_p { static_cast<dia::persistence::MockPersistenceManager*>( dia::persistence::getInstanceOfPersistenceManager() ) };

      ASSERT_NE( nullptr, mockPersistenceManager_p );

      EXPECT_CALL( *mockPersistenceManager_p, load( _, _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

      m_testObj_sp->vFsmCopyKeyCtrlFromNvm( nullptr );

      EXPECT_EQ( m_testObj_sp->get_mRemainingAttempts(), ( m_testObj_sp->mConfig.getMaxNumberOfLogins() - m_testObj_sp->mInvalidKeyCounter ) );

      dia::persistence::releaseInstanceOfPersistenceManager();

      persistence::MockPersistenceManager::useMockSingleton         = useMockSingleton_orig;
      persistence::MockPersistenceManager::preventSingletonCreation = preventSingletonCreation_orig;
   }
   else
   {
      // just call the method which does have no operation
      m_testObj_sp->vFsmCopyKeyCtrlFromNvm( nullptr );
   }
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmActivateAtStartup )
{
   // security level disabled
   m_testObj_sp->set_mIsDisabled( true );

   // call tested method
   m_testObj_sp->vFsmActivateAtStartup( nullptr );

   EXPECT_EQ( SecurityLevelStatus::ACTIVE, m_testObj_sp->mStatus );

   // security level enabled
   m_testObj_sp->set_mIsDisabled( false );

   // call tested method
   m_testObj_sp->vFsmActivateAtStartup( nullptr );

   EXPECT_EQ( SecurityLevelStatus::NOT_ACTIVE, m_testObj_sp->mStatus );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSendSeed )
{
   m_testObj_sp->vFsmSendSeed( nullptr );
   EXPECT_TRUE( m_testObj_sp->get_WasSeedRequested() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSimulateKeyAccepted )
{
   m_testObj_sp->vFsmSimulateKeyAccepted( nullptr );
   EXPECT_EQ( 1U, m_testObj_sp->get_vFsmSendKeyAccepted_called() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSimulateSeedResponse )
{
   m_testObj_sp->vFsmSimulateSeedResponse( nullptr );
   EXPECT_EQ( 1U, m_testObj_sp->get_vFsmSendSeed_called() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmStartKeyTimer )
{
   // just call the method which does have no operation
   m_testObj_sp->vFsmStartKeyTimer( nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmStopKeyTimer )
{
   // just call the method which does have no operation
   m_testObj_sp->vFsmStopKeyTimer( nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmValidateKey )
{
   // just call the method which does have no operation
   m_testObj_sp->vFsmValidateKey( nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_isSessionControlled )
{
   m_testObj_sp->set_mIsLevelUnderSessionControl( true );
   EXPECT_EQ( true, m_testObj_sp->isSessionControlled( nullptr ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_isSimulationEnabled )
{
   m_testObj_sp->set_mIsDisabled( true );
   EXPECT_EQ( true, m_testObj_sp->isSimulationEnabled( nullptr ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_needToRunSeedKeyPolicy )
{
   m_testObj_sp->set_mNeedToRunSeedKeyPolicy( true );
   EXPECT_EQ( true, m_testObj_sp->needToRunSeedKeyPolicy( nullptr ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_wasSeedRequested )
{
   m_testObj_sp->set_mWasSeedRequested( true );
   EXPECT_EQ( true, m_testObj_sp->wasSeedRequested( nullptr ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSetErrCode_RequestSequence )
{
   m_testObj_sp->vFsmSetErrCode_RequestSequence( nullptr );
   EXPECT_EQ( DIA_E_SEQUENCE_ERROR, m_testObj_sp->getErrorCode() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSetErrCode_NumOfAttemptsExceeded )
{
   m_testObj_sp->vFsmSetErrCode_NumOfAttemptsExceeded( nullptr );
   EXPECT_EQ( DIA_E_EXCEED_NUMBER_OF_ATTEMPTS, m_testObj_sp->getErrorCode() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSetErrCode_RequiredTimeDelayNotExpired )
{
   m_testObj_sp->vFsmSetErrCode_RequiredTimeDelayNotExpired( nullptr );
   EXPECT_EQ( DIA_E_REQUIRED_TIME_DELAY_NOT_EXPIRED, m_testObj_sp->getErrorCode() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSetErrCode_InvalidLevel )
{
   m_testObj_sp->vFsmSetErrCode_InvalidLevel( nullptr );
   EXPECT_EQ( DIA_E_SUBFUNCTION_NOT_SUPPORTED, m_testObj_sp->getErrorCode() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSetErrCode_InvalidKey )
{
   m_testObj_sp->vFsmSetErrCode_InvalidKey( nullptr );
   EXPECT_EQ( DIA_E_INVALID_SECURITY_KEY, m_testObj_sp->getErrorCode() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmLock_noRemainingLockTime )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   EXPECT_FALSE( m_testObj_sp->get_mLockState() );

   m_testObj_sp->mRemainingLockTime = 0U;

   m_testObj_sp->vFsmLock( nullptr );

   EXPECT_FALSE( m_testObj_sp->get_mLockState() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmLock_nullTimer )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   bool const useTimerMockSingleton_orig         = MockSecurityTimer::useMockSingleton;
   bool const preventTimerSingletonCreation_orig = MockSecurityTimer::preventSingletonCreation;

   MockSecurityTimer::useMockSingleton         = true;
   MockSecurityTimer::preventSingletonCreation = true;

   ASSERT_EQ( nullptr, getInstanceOfSecurityTimer() );

   m_testObj_sp->vFsmLock( nullptr );

   EXPECT_FALSE( m_testObj_sp->get_mLockState() );

   releaseInstanceOfSecurityTimer();

   MockSecurityTimer::useMockSingleton         = useTimerMockSingleton_orig;
   MockSecurityTimer::preventSingletonCreation = preventTimerSingletonCreation_orig;
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmLock_startTimer_failed )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   bool const useTimerMockSingleton_orig         = MockSecurityTimer::useMockSingleton;
   bool const preventTimerSingletonCreation_orig = MockSecurityTimer::preventSingletonCreation;

   MockSecurityTimer::useMockSingleton         = true;
   MockSecurityTimer::preventSingletonCreation = false;

   MockSecurityTimer* mockSecurityTimer_p { static_cast<MockSecurityTimer*>( getInstanceOfSecurityTimer() ) };

   ASSERT_NE( nullptr, mockSecurityTimer_p );

   EXPECT_CALL( *mockSecurityTimer_p, addTimerClient( _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mockSecurityTimer_p, start() ).Times( 1U ).WillOnce( Return( DIA_FAILED ) );

   EXPECT_FALSE( m_testObj_sp->get_mLockState() );

   m_testObj_sp->vFsmLock( nullptr );

   EXPECT_FALSE( m_testObj_sp->get_mLockState() );

   releaseInstanceOfSecurityTimer();

   MockSecurityTimer::useMockSingleton         = useTimerMockSingleton_orig;
   MockSecurityTimer::preventSingletonCreation = preventTimerSingletonCreation_orig;
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmLock_startTimer_success )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   bool const useTimerMockSingleton_orig         = MockSecurityTimer::useMockSingleton;
   bool const preventTimerSingletonCreation_orig = MockSecurityTimer::preventSingletonCreation;

   MockSecurityTimer::useMockSingleton         = true;
   MockSecurityTimer::preventSingletonCreation = false;

   MockSecurityTimer* mockSecurityTimer_p { static_cast<MockSecurityTimer*>( getInstanceOfSecurityTimer() ) };

   ASSERT_NE( nullptr, mockSecurityTimer_p );

   EXPECT_CALL( *mockSecurityTimer_p, addTimerClient( _ ) ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );
   EXPECT_CALL( *mockSecurityTimer_p, start() ).Times( 1U ).WillOnce( Return( DIA_SUCCESS ) );

   EXPECT_FALSE( m_testObj_sp->get_mLockState() );

   m_testObj_sp->vFsmLock( nullptr );

   EXPECT_TRUE( m_testObj_sp->get_mLockState() );

   releaseInstanceOfSecurityTimer();

   MockSecurityTimer::useMockSingleton         = useTimerMockSingleton_orig;
   MockSecurityTimer::preventSingletonCreation = preventTimerSingletonCreation_orig;
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmUnlock )
{
   m_testObj_sp->vFsmUnlock( nullptr );
   EXPECT_FALSE( m_testObj_sp->get_mLockState() );
   EXPECT_EQ( DIA_C_U32_SECLEV_UT_MAX_LOGIN_ATTEMPTS, m_testObj_sp->get_mRemainingAttempts() );
   EXPECT_EQ( 0U, m_testObj_sp->get_mInvalidKeyCounter() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_isNumOfAttemptsReached )
{
   m_testObj_sp->set_mRemainingAttempts( 3U );
   EXPECT_FALSE( m_testObj_sp->isNumOfAttemptsReached( nullptr ) );
   m_testObj_sp->vFsmIncreaseAttemptCounter( nullptr );
   EXPECT_EQ( 2U, m_testObj_sp->get_mRemainingAttempts() );
   EXPECT_FALSE( m_testObj_sp->isNumOfAttemptsReached( nullptr ) );
   m_testObj_sp->vFsmIncreaseAttemptCounter( nullptr );
   EXPECT_EQ( 1U, m_testObj_sp->get_mRemainingAttempts() );
   EXPECT_TRUE( m_testObj_sp->isNumOfAttemptsReached( nullptr ) );
   m_testObj_sp->vFsmIncreaseAttemptCounter( nullptr );
   EXPECT_EQ( 0U, m_testObj_sp->get_mRemainingAttempts() );
   EXPECT_TRUE( m_testObj_sp->isNumOfAttemptsReached( nullptr ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmResetAttemptCounter )
{
   // reset from value which was higher
   m_testObj_sp->set_mRemainingAttempts( DIA_C_U32_SECLEV_UT_MAX_LOGIN_ATTEMPTS + 1 );
   EXPECT_EQ( DIA_C_U32_SECLEV_UT_MAX_LOGIN_ATTEMPTS + 1, m_testObj_sp->get_mRemainingAttempts() );
   m_testObj_sp->vFsmResetAttemptCounter( nullptr );
   EXPECT_EQ( DIA_C_U32_SECLEV_UT_MAX_LOGIN_ATTEMPTS, m_testObj_sp->get_mRemainingAttempts() );

   // reset from value which was smaller
   m_testObj_sp->set_mRemainingAttempts( 0U );
   EXPECT_EQ( 0U, m_testObj_sp->get_mRemainingAttempts() );
   m_testObj_sp->vFsmResetAttemptCounter( nullptr );
   EXPECT_EQ( DIA_C_U32_SECLEV_UT_MAX_LOGIN_ATTEMPTS, m_testObj_sp->get_mRemainingAttempts() );

   // double call does not matter
   m_testObj_sp->vFsmResetAttemptCounter( nullptr );
   EXPECT_EQ( DIA_C_U32_SECLEV_UT_MAX_LOGIN_ATTEMPTS, m_testObj_sp->get_mRemainingAttempts() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSendKeyNotAccepted )
{
   // Suboptimal: just calling the method for coverage
   // possible improvement: use a mock of ServiceHandlerGenericSecurityAccess and check if onKeyValidationResult will be called.
   m_testObj_sp->vFsmSendKeyNotAccepted( nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_isLevelInvalid )
{
   // call dummy implementation of base class (exists only for compatibility)
   EXPECT_FALSE( m_testObj_sp->isLevelInvalid( nullptr ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_isRequestInvalid )
{
   // call dummy implementation of base class (exists only for compatibility)
   EXPECT_FALSE( m_testObj_sp->isRequestInvalid( nullptr ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_isKeyInvalid )
{
   // call dummy implementation of base class (exists only for compatibility)
   EXPECT_TRUE( m_testObj_sp->isKeyInvalid( nullptr ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_isLockTimerValid_true )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   m_testObj_sp->mConfig.setLoginLockTime( 14U );

   EXPECT_TRUE( m_testObj_sp->isLockTimerValid( nullptr ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_isLockTimerValid_false )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   m_testObj_sp->mConfig.setLoginLockTime( 0U );

   EXPECT_FALSE( m_testObj_sp->isLockTimerValid( nullptr ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_isLockOnBootTimerValid_maxFailedAttempts_not_reached )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   m_testObj_sp->mConfig.setLoginLockTimeOnBoot( 0U );

   EXPECT_FALSE( m_testObj_sp->isLockOnBootTimerValid( nullptr ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_isLockOnBootTimerValid_maxFailedAttempts_reached )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   m_testObj_sp->set_mRemainingAttempts( 0U );
   m_testObj_sp->mConfig.setLoginLockTime( 10U );
   m_testObj_sp->mConfig.setLoginLockTimeOnBoot( 0U );

   if( FeatureToggle::FEATURE_SECURITY_STORE_FAILED_ATTEMPTS )
   {
      EXPECT_TRUE( m_testObj_sp->isLockOnBootTimerValid( nullptr ) );
   }
   else
   {
      EXPECT_FALSE( m_testObj_sp->isLockOnBootTimerValid( nullptr ) );
   }
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmHandleActivation )
{
   // just calling the method for coverage
   m_testObj_sp->vFsmHandleActivation( nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmHandleFailedActivation )
{
   // just calling the method for coverage
   m_testObj_sp->vFsmHandleFailedActivation( nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_notifySeedResult )
{
   tDiaResult                  l_ResultCode { DIA_SUCCESS };
   std::vector<uint8_t> const& l_SeedValue { 0x01U, 0x02U, 0x03U };

   m_testObj_sp->notifySeedResult( l_ResultCode, l_SeedValue );
   EXPECT_TRUE( m_testObj_sp->get_mWasSeedRequested() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_notifySeedResult_fail )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   tDiaResult                  l_ResultCode { DIA_FAILED };
   std::vector<uint8_t> const& l_SeedValue { 0x01U, 0x02U, 0x03U };

   m_testObj_sp->notifySeedResult( l_ResultCode, l_SeedValue );
   EXPECT_FALSE( m_testObj_sp->get_mWasSeedRequested() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_notifyCancellationConfirmed )
{
   // notifyCancellationConfirmed() calls the static function
   // ServiceHandlerGenericSecurityAccess::onCancellationConfirmed().
   // There is no expected value.
   m_testObj_sp->notifyCancellationConfirmed();
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSimulateCalcSeed )
{
   m_testObj_sp->vFsmSimulateCalcSeed( nullptr );
   EXPECT_TRUE( m_testObj_sp->get_mIsSeedValid() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSendSeedWhenActive )
{
   m_testObj_sp->vFsmSendSeedWhenActive( nullptr );

   std::vector<uint8_t> const& l_Seed = m_testObj_sp->get_mSeed();

   EXPECT_EQ( DIA_C_U16_SECLEV_UT_SEED_SIZE, l_Seed.size() );

   for( uint8_t elem: l_Seed )
   {
      EXPECT_EQ( 0U, elem );
   }
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmCancelConfirmed )
{
   // vFsmCancelConfirmed() just calls for outputs logging message.
   // There is no expected value.
   m_testObj_sp->vFsmCancelConfirmed( nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmCancelProcessing )
{
   // vFsmCancelProcessing() just calls for outputs logging message.
   // There is no expected value.
   m_testObj_sp->vFsmCancelProcessing( nullptr );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_isCanceled )
{
   // isCanceled() calls for outputs logging message and return always false.
   EXPECT_FALSE( m_testObj_sp->isCanceled( nullptr ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_initialize_stateManchine_alreadyInitialized )
{
   ASSERT_NE( nullptr, m_testObj_sp );
   ASSERT_NE( nullptr, m_testObj_sp->mpFSM );

   dia_SecurityLevelFSM::Fsm& tmpObj = *m_testObj_sp->mpFSM;

   // try to initialize again and verify that a new state machine is not created since we already have one
   m_testObj_sp->initialize();

   EXPECT_EQ( &tmpObj, m_testObj_sp->mpFSM );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_getStateName )
{
   ASSERT_NE( nullptr, m_testObj_sp );
   ASSERT_NE( nullptr, m_testObj_sp->mpFSM );

   EXPECT_STREQ( "Idle", m_testObj_sp->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_acceptEventWithoutErrorInitialization_nullFSM )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   m_testObj_sp->mpFSM = nullptr;

   EXPECT_EQ( DIA_E_FSM_NOT_AVAILABLE, m_testObj_sp->acceptEventWithoutErrorInitialization( dia_SecurityLevelFSM::evSessionChanged, nullptr ) );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: UTSecurityLevel::test_vFsmSetRemainingLockTimeOnBoot_maxFailedAttempts_notReached
///    :id: TS_UT_UTSecurityLevel_test_vFsmSetRemainingLockTimeOnBoot_maxFailedAttempts_notReached
///    :status: accepted
///    :tests: SWS_AUTOSAR_DIAGNOSTICS_EXT_00035, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that the security delay timer is initialized with securityDelayTimeOnBoot when the failed attempts counter did not reach the threshold.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call vFsmSetRemainingLockTimeOnBoot() when the failed attempts counter did not reach the threshold.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check for equality of security delay timer and securityDelayTimeOnBoot.
///
///    Test Steps
///    ----------
///
///    1. Set the remaining attempts counter to a value greater than zero.
///    2. Call vFsmSetRemainingLockTimeOnBoot() to initialize the security delay timer.
///    3. Verify that the security delay timer and securityDelayTimeOnBoot are equal.
///        **Expected Result:**
///        Equality check success.
///@endverbatim
TEST_F( UTSecurityLevel, test_vFsmSetRemainingLockTimeOnBoot_maxFailedAttempts_notReached )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   m_testObj_sp->vFsmSetRemainingLockTimeOnBoot( nullptr );

   EXPECT_EQ( m_testObj_sp->mRemainingLockTime, m_testObj_sp->mConfig.getLoginLockTimeOnBoot() );
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: UTSecurityLevel::test_vFsmSetRemainingLockTimeOnBoot_maxFailedAttempts_reached_securityDelayTime
///    :id: TS_UT_UTSecurityLevel_test_vFsmSetRemainingLockTimeOnBoot_maxFailedAttempts_reached_securityDelayTime
///    :status: accepted
///    :tests: SWS_DM_00479, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that the security delay timer is initialized with the maximum value of securityDelayTimeOnBoot / securityDelayTime
///    when the failed attempts counter reached the threshold.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call vFsmSetRemainingLockTimeOnBoot() to initialize the security delay timer when the failed attempts counter reached the threshold.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check for equality of security delay timer and securityDelayTime.
///
///    Test Steps
///    ----------
///
///    1. Set the remaining attempts counter to zero.
///    2. Set securityDelayTime to be greater than securityDelayTimeOnBoot.
///    3. Call vFsmSetRemainingLockTimeOnBoot() to initialize the security delay timer.
///    4. Verify that the security delay timer and securityDelayTime are equal.
///        **Expected Result:**
///        Equality check success.
///@endverbatim
TEST_F( UTSecurityLevel, test_vFsmSetRemainingLockTimeOnBoot_maxFailedAttempts_reached_securityDelayTime )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   uint16_t const loginLockTime { 20U };
   uint16_t const loginLockTimeOnBoot { 10U };

   m_testObj_sp->set_mRemainingAttempts( 0U );
   m_testObj_sp->mConfig.setLoginLockTime( loginLockTime );
   m_testObj_sp->mConfig.setLoginLockTimeOnBoot( loginLockTimeOnBoot );

   m_testObj_sp->vFsmSetRemainingLockTimeOnBoot( nullptr );

   if( FeatureToggle::FEATURE_SECURITY_STORE_FAILED_ATTEMPTS )
   {
      EXPECT_EQ( loginLockTime, m_testObj_sp->mRemainingLockTime );
   }
   else
   {
      EXPECT_EQ( loginLockTimeOnBoot, m_testObj_sp->mRemainingLockTime );
   }
}

///@verbatim embed:rst:leading-slashes
///.. test_spec:: UTSecurityLevel::test_vFsmSetRemainingLockTimeOnBoot_maxFailedAttempts_reached_securityDelayTimeOnBoot
///    :id: TS_UT_UTSecurityLevel_test_vFsmSetRemainingLockTimeOnBoot_maxFailedAttempts_reached_securityDelayTimeOnBoot
///    :status: accepted
///    :tests: SWS_DM_00479, [[tr_link_pubif_testspec()]]
///
///    Test Design
///    -----------
///
///    Goal
///    ~~~~
///
///    Test that the security delay timer is initialized with the maximum value of securityDelayTimeOnBoot / securityDelayTime
///    when the failed attempts counter reached the threshold.
///
///    Procedure
///    ~~~~~~~~~
///
///    Call vFsmSetRemainingLockTimeOnBoot() to initialize the security delay timer when the failed attempts counter reached the threshold.
///
///    Verification
///    ~~~~~~~~~~~~
///
///    Check for equality of security delay timer and securityDelayTimeOnBoot.
///
///    Test Steps
///    ----------
///
///    1. Set the remaining attempts counter to zero.
///    2. Set securityDelayTimeOnBoot to be greater than securityDelayTime.
///    3. Call vFsmSetRemainingLockTimeOnBoot() to initialize the security delay timer.
///    4. Verify that the security delay timer and securityDelayTimeOnBoot are equal.
///        **Expected Result:**
///        Equality check success.
///@endverbatim
TEST_F( UTSecurityLevel, test_vFsmSetRemainingLockTimeOnBoot_maxFailedAttempts_reached_securityDelayTimeOnBoot )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   uint16_t const loginLockTime { 10U };
   uint16_t const loginLockTimeOnBoot { 20U };

   m_testObj_sp->set_mRemainingAttempts( 0U );
   m_testObj_sp->mConfig.setLoginLockTime( loginLockTime );
   m_testObj_sp->mConfig.setLoginLockTimeOnBoot( loginLockTimeOnBoot );

   m_testObj_sp->vFsmSetRemainingLockTimeOnBoot( nullptr );

   EXPECT_EQ( loginLockTimeOnBoot, m_testObj_sp->mRemainingLockTime );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmIncreaseAttemptCounter_noRemainingAttempts )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   uint32_t const initialInvalidKeyCounter { 3U };
   uint32_t const initialRemainingAttempts { 0U };

   m_testObj_sp->mInvalidKeyCounter = initialInvalidKeyCounter;
   m_testObj_sp->mRemainingAttempts = initialRemainingAttempts;

   m_testObj_sp->vFsmIncreaseAttemptCounter( nullptr );

   // the number of false access counter should have been increased while the remaining attempts should still be zero
   EXPECT_EQ( initialInvalidKeyCounter + 1U, m_testObj_sp->mInvalidKeyCounter );
   EXPECT_EQ( initialRemainingAttempts, m_testObj_sp->mRemainingAttempts );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_vFsmSetErrCode_InvalidKey_satisfyCodeCoverage )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   m_testObj_sp->mErrorCode = DIA_E_SECURITY_ACCESS_DENIED;

   m_testObj_sp->vFsmSetErrCode_InvalidKey( nullptr );

   EXPECT_EQ( DIA_E_SECURITY_ACCESS_DENIED, m_testObj_sp->mErrorCode );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_activate_satisfyCodeCoverage )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   m_testObj_sp->mIsDisabled = true;

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->activate() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_deactivate_satisfyCodeCoverage )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   m_testObj_sp->mIsDisabled = false;
   m_testObj_sp->mStatus     = SecurityLevelStatus::ACTIVE;

   std::shared_ptr<TestSecurityModule> l_SecModule { std::make_shared<TestSecurityModule>() };

   // successfully locked security level
   l_SecModule->m_isLockingSuccess = true;

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->addSecurityModule( l_SecModule ) );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->deactivate( DIA_UID_SECURITY_LOCK_LEVEL_LOCKED ) );

   // failed to lock security level
   l_SecModule->m_isLockingSuccess = false;

   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->deactivate( DIA_UID_SECURITY_LOCK_LEVEL_LOCKED ) );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_lock_satisfyCodeCoverage )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   m_testObj_sp->mStatus = SecurityLevelStatus::ACTIVE;

   std::shared_ptr<TestSecurityModule> l_SecModule { std::make_shared<TestSecurityModule>() };

   l_SecModule->m_isLockingSuccess = false;

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->addSecurityModule( l_SecModule ) );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->lock() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_unlock_satisfyCodeCoverage )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   std::shared_ptr<TestSecurityModule> l_SecModule { std::make_shared<TestSecurityModule>() };

   l_SecModule->m_isLockingSuccess = false;

   ASSERT_EQ( DIA_SUCCESS, m_testObj_sp->addSecurityModule( l_SecModule ) );
   EXPECT_EQ( DIA_SUCCESS, m_testObj_sp->unlock() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_onSeedKeyPolicyStarted_satisfyCodeCoverage )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   // test with same object
   m_testObj_sp->onSeedKeyPolicyStarted( *m_testObj_sp );

   // test with different object
   SecurityLevelConfiguration config {};
   MyTestSecurityLevel        secLevel2 { "DIA_SECURITY_LEVEL_UNIT_TEST_2", config };

   m_testObj_sp->onSeedKeyPolicyStarted( secLevel2 );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_onSecurityLevelActivated_satisfyCodeCoverage )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   // test with same object
   m_testObj_sp->onSecurityLevelActivated( *m_testObj_sp );

   // test with different object
   SecurityLevelConfiguration config {};
   MyTestSecurityLevel        secLevel2 { "DIA_SECURITY_LEVEL_UNIT_TEST_2", config };

   m_testObj_sp->onSecurityLevelActivated( secLevel2 );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevel, test_SetAndResetMessage )
{
   ASSERT_NE( nullptr, m_testObj_sp );

   std::shared_ptr<ukernel::Message> message_sp { std::make_shared<ukernel::Message>() };

   ASSERT_NE( nullptr, message_sp );

   m_testObj_sp->setMessage( nullptr );
   EXPECT_EQ( nullptr, m_testObj_sp->getMessage() );
   m_testObj_sp->setMessage( message_sp );
   EXPECT_EQ( message_sp, m_testObj_sp->getMessage() );
}

} // namespace security

} // namespace dia
