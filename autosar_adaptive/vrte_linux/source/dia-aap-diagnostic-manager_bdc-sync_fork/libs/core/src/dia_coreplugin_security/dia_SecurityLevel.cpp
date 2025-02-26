/*!
 * \file
 *
 * \brief      tbd
 *
 * \details    tbd
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security
 *
 * \copyright  (c) 2015 Robert Bosch GmbH. All rights reserved.
 *
 */
#include <dia_core.h>
#include <dia_SecurityLevel.h>
#include <dia_SecurityModule.h>
#include <dia_SecurityTimer.h>
#include <dia_SecurityManager.h>
#include <dia_PropertyManager.h>
#include <dia_HashCalculator.h>
#include <dia_RandomGenerator.h>
#include <dia_LockScope.h>
#include <string.h>

namespace dia {

namespace security {

constexpr uint16_t    DIA_C_U16_SECURITY_TIMER_TIMEOUT_INFINITE = 0xFFFFU;
constexpr const char* DIA_C_SECURITY_LEVEL_LOCK_NAME_EXTENSION  = "_LK";

SecurityLevel::SecurityLevel( const std::string& name, SecurityLevelConfiguration& config )
   : Manager<SecurityModule, UID>( name ),
     std::enable_shared_from_this<SecurityLevel>(),   
     SecurityTimerClient(),
     dia_SecurityLevelFSM::FsmBehaviour(),
     //dia::ObjectWithUID(name),
     mConfig{ config },
     mStatus{ SecurityLevelStatus::NOT_ACTIVE },
     mIsDisabled{ false },
     mWasSeedRequested{ false },
     mIsSeedValid{ false },
     mIsLevelUnderSessionControl{ true },
     mIsSimulationEnabled{ config.getSimulationMode() },
     mNeedToRunSeedKeyPolicy{ true },
     mLockState{ false },
     mIsPassedKeyValid{ false },
     mIsRequestInvalid{ false },
     mRemainingAttempts{ config.getMaxNumberOfLogins() },
     mRemainingLockTime{ config.getLoginLockTime() },
     mErrorCode{ DIA_E_NO_ERROR },
     mInvalidKeyCounter{ 0 },
     mpFSM{ nullptr },
     mSyncObj{ std::string( std::string( name ) + DIA_C_SECURITY_LEVEL_LOCK_NAME_EXTENSION ).c_str() }
{
   DIA_TR_INF( "mRemainingAttempts=%u", mRemainingAttempts );
}

//-----------------------------------------------------------------------------

SecurityLevel::~SecurityLevel()
{
//   _BP_TRY_BEGIN
//   {
   delete mpFSM;
   mpFSM = nullptr;
//   }
//   _BP_CATCH_ALL
//   {
//      DIA_TR_ERR("EXCEPTION CAUGHT: SecurityLevel::~SecurityLevel !!!");
//      DIA_ASSERT_ALWAYS();
//   }
//   _BP_CATCH_END
}

//-----------------------------------------------------------------------------

void SecurityLevel::initialize()
{
   DIA_TR_SCOPE();

   ukernel::LockScope mScopeLock( mSyncObj );

   if( mpFSM )
   {
      // we initialize the state machine exactly once after creation
      return;
   }

   // create the state machine object
   if( !( dia_SecurityLevelFSM::Fsm::createFSM( &mpFSM, this ) ) )
   {
      DIA_TR_WRN( "### STATE MACHINE INITIALIZATION FAILED ###" );

      return;
   }

   // install trace callbacks
   mpFSM->setOnProcessEventCallback(
      [](const std::string& evName, const std::string& stateName)
         {
            DIA_TR_LAMBDA_INF( "SecurityLevel-FSM process event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   mpFSM->setOnDeferEventCallback(
      [](const std::string& evName, const std::string& stateName)
         {
            DIA_TR_LAMBDA_INF( "SecurityLevel-FSM defer event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   mpFSM->setOnTriggerEventCallback(
      [](const std::string& evName, const std::string& stateName)
         {
            DIA_TR_LAMBDA_INF( "SecurityLevel-FSM trigger event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );

   mErrorCode = DIA_E_NO_ERROR;
}

//------------------------------------------------------------------------------

SecurityLevelStatus SecurityLevel::getStatus() const
{
   return mStatus;
}

//-----------------------------------------------------------------------------

tDiaResult SecurityLevel::acceptEvent( dia_SecurityLevelFSM::FsmEvent event, void* pArg, tDiaResult initialErrorCode )
{
   DIA_TR_SCOPE();

   ukernel::LockScope mScopeLock( mSyncObj );

   if( !mpFSM )
   {
      return DIA_E_FSM_NOT_AVAILABLE;
   }

   mErrorCode = initialErrorCode;

   DIA_TR_INF( "State (before): %s (%p), Event = %s   mErrorCode = 0x%08X", mpFSM->getStateName(), mpFSM, dia_SecurityLevelFSM::getEventName( event ), mErrorCode );
   mpFSM->acceptEvent( event, pArg );
   DIA_TR_INF( "State (after): %s   mErrorCode = 0x%08X", mpFSM->getStateName(), mErrorCode );

   return mErrorCode;
}

//-----------------------------------------------------------------------------

tDiaResult SecurityLevel::acceptEventWithoutErrorInitialization( dia_SecurityLevelFSM::FsmEvent event, void* pArg )
{
   DIA_TR_SCOPE();

   ukernel::LockScope mScopeLock( mSyncObj );

   if( !mpFSM )
   {
      return DIA_E_FSM_NOT_AVAILABLE;
   }

   DIA_TR_INF( "State (before): %s (%p), Event = %s", mpFSM->getStateName(), mpFSM, dia_SecurityLevelFSM::getEventName( event ) );
   mpFSM->acceptEvent( event, pArg );
   DIA_TR_INF( "State (after): %s", mpFSM->getStateName() );

   return mErrorCode;
}

//------------------------------------------------------------------------------

bool SecurityLevel::onSecurityTimerTick()
{
   DIA_TR_SCOPE();

   bool retCode = false;

   if( ( mRemainingLockTime > 0 ) && ( mRemainingLockTime != DIA_C_U16_SECURITY_TIMER_TIMEOUT_INFINITE ) )
   {
      mRemainingLockTime--;

      if( mRemainingLockTime == 0 )
      {
         // locking timer is expired
         (void) acceptEvent( dia_SecurityLevelFSM::evLockTimeExpired, 0 );
         retCode = true;
      }
   }

   return retCode;
}

//------------------------------------------------------------------------------

void SecurityLevel::onSessionChange( uint8_t /*newSession*/, uint8_t /*oldSession*/ )
{
   DIA_TR_SCOPE();
   (void) acceptEventWithoutErrorInitialization( dia_SecurityLevelFSM::evSessionChanged, 0 );
}

//------------------------------------------------------------------------------

void SecurityLevel::onValidatedRequestResult( const tDiaResult validatedRequestResult )
{
   DIA_TR_SCOPE();

   if( ( DIA_SUCCESS != validatedRequestResult ) && ( strcmp( "WaitingForKey", mpFSM->getStateName() ) == 0 ) )
   {
      mIsRequestInvalid = true;
      (void) acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 );
      getInstanceOfSecurityManager()->unsetInterfaceListener();
   }
}

//-----------------------------------------------------------------------------

tDiaResult SecurityLevel::loadConfiguration( uint32_t propID_InvalidKeyCounter, uint32_t propID_RemainingLockTime )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   if( props::getProperty( propID_InvalidKeyCounter, mInvalidKeyCounter ) != DIA_SUCCESS )
   {
      mInvalidKeyCounter = 0;
   }

   if( props::getProperty( propID_RemainingLockTime, mRemainingLockTime ) != DIA_SUCCESS )
   {
      mRemainingLockTime = 0;
   }

   mRemainingAttempts = ( mConfig.getMaxNumberOfLogins() > mInvalidKeyCounter ) ? ( mConfig.getMaxNumberOfLogins() - mInvalidKeyCounter ) : 0;

   DIA_TR_INF( "INVALID KEY COUNTER: %u", mInvalidKeyCounter );
   DIA_TR_INF( "REMAINING LOCK TIME: %u", mRemainingLockTime );
   DIA_TR_INF( "REMAINING ATTEMPTS : %u", mRemainingAttempts );

   return retCode;
}

tDiaResult SecurityLevel::denyKey( std::vector<uint8_t>& keyValue )
{
   DIA_TR_SCOPE();
   tDiaResult l_RetValue = acceptEvent( security::dia_SecurityLevelFSM::evKeyReceived, (void*) &keyValue );

   if( DIA_SUCCESS == l_RetValue )
   {
      l_RetValue = acceptEvent( security::dia_SecurityLevelFSM::evOnKeyValidationDone, 0 );
   }

   return l_RetValue;
}

//------------------------------------------------------------------------------

#if 0 //gib2hi
tDiaResult SecurityLevel::storeConfiguration( uint32_t propID_InvalidKeyCounter, uint32_t propID_RemainingLockTime )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_FAILED;

   if( dia_setProperty( propID_InvalidKeyCounter, mInvalidKeyCounter ) == DIA_SUCCESS )
   {
      if( dia_setProperty( propID_RemainingLockTime, mRemainingLockTime ) == DIA_SUCCESS )
      {
         retCode = DIA_SUCCESS;
      }
   }

   DIA_TR_INF( "INVALID KEY COUNTER: %u", mInvalidKeyCounter );
   DIA_TR_INF( "REMAINING LOCK TIME: %u", mRemainingLockTime );
   DIA_TR_INF( "REMAINING ATTEMPTS : %u", mRemainingAttempts );

   return retCode;
}
#else
tDiaResult SecurityLevel::storeConfiguration( uint32_t /*propID_InvalidKeyCounter*/, uint32_t /*propID_RemainingLockTime*/ )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "##### PERSISTENT STORING NOT YET IMPLEMENTED #####" );

   DIA_TR_INF( "INVALID KEY COUNTER: %u", mInvalidKeyCounter );
   DIA_TR_INF( "REMAINING LOCK TIME: %u", mRemainingLockTime );
   DIA_TR_INF( "REMAINING ATTEMPTS : %u", mRemainingAttempts );

   return DIA_SUCCESS;
}
#endif

//------------------------------------------------------------------------------

void SecurityLevel::vFsmIncreaseAttemptCounter( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   ++mInvalidKeyCounter;

   // Note that internally mRemainingAttempts is decreased because it is counted backwards.
   // However, from outside point of view the attempt counter is increased
   if( mRemainingAttempts > 0 )
   {
      --mRemainingAttempts;
   }
   else
   {
      DIA_TR_INF( "mRemainingAttempts cannot be decreased anymore since limit is reached" );
   }
}

//------------------------------------------------------------------------------

void SecurityLevel::vFsmInitialize( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   mIsRequestInvalid = false;
}

//------------------------------------------------------------------------------

void SecurityLevel::vFsmInitializeSecurityLevel( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   mIsDisabled = false;
   mStatus     = SecurityLevelStatus::NOT_ACTIVE;
}

//------------------------------------------------------------------------------

void SecurityLevel::vFsmResetAttemptCounter( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mInvalidKeyCounter = 0; //Reset the Invalid key counter

   // Note that internally we use the remaining attempts,
   // i.e. AttemptCounter == 0 means mRemainingAttempts == mConfig.getMaxNumberOfLogins()
   mRemainingAttempts = mConfig.getMaxNumberOfLogins();
}

//------------------------------------------------------------------------------

void SecurityLevel::vFsmSetRemainingLockTime( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   mRemainingLockTime = mConfig.getLoginLockTime();
   DIA_TR_INF( "Remaining Lock Time = %u", mRemainingLockTime );
}

//------------------------------------------------------------------------------

void SecurityLevel::vFsmSetErrCode_RequestSequence( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   mErrorCode = DIA_E_SEQUENCE_ERROR;
}

//------------------------------------------------------------------------------

void SecurityLevel::vFsmSetErrCode_RequiredTimeDelayNotExpired( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   mErrorCode = DIA_E_REQUIRED_TIME_DELAY_NOT_EXPIRED;
}

//------------------------------------------------------------------------------

void SecurityLevel::vFsmLock( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( mConfig.getLoginLockTime() )
   {
      SecurityTimer*                 pTimer = getInstanceOfSecurityTimer();
      std::shared_ptr<SecurityLevel> pLevel = getInstanceOfSecurityManager()->pGetLevel( getUID() );

      if( pTimer && ( pTimer->addTimerClient( pLevel ) == DIA_SUCCESS ) )
      {
         if( getInstanceOfSecurityTimer()->start() == DIA_SUCCESS )
         {
            DIA_TR_INF( "##### SECURITY ACCESS TEMPORARY LOCKED #####" );
            mLockState = true;
         }
      }

      if( !mLockState )
      {
         DIA_TR_INF( "##### FAILED TO LOCK SECURITY ACCESS !!! #####" );
      }
   }
}

//------------------------------------------------------------------------------

void SecurityLevel::vFsmUnlock( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   // reset the locking state
   mLockState = false;
}

//------------------------------------------------------------------------------

void SecurityLevel::vFsmSetErrCode_InvalidLevel( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   mErrorCode = DIA_E_SUBFUNCTION_NOT_SUPPORTED;
}

//------------------------------------------------------------------------------

void SecurityLevel::vFsmSetErrCode_NumOfAttemptsExceeded( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mErrorCode = DIA_E_EXCEED_NUMBER_OF_ATTEMPTS;
   DIA_TR_INF( "mErrorCode=0x%08x", mErrorCode );
}

//------------------------------------------------------------------------------

void SecurityLevel::vFsmSetErrCode_InvalidKey( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( mErrorCode == DIA_E_NO_ERROR )
   {
      DIA_TR_INF( "mErrorCode=DIA_E_NO_ERROR" );
      mErrorCode = DIA_E_INVALID_SECURITY_KEY;
   }
}

//------------------------------------------------------------------------------

void SecurityLevel::vFsmSendKeyAccepted( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   notifyKeyValidationResult( DIA_SUCCESS );
}

//------------------------------------------------------------------------------

void SecurityLevel::vFsmSendKeyNotAccepted( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   notifyKeyValidationResult( mErrorCode );
}

//------------------------------------------------------------------------------

bool SecurityLevel::isLockRequired( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   return( 1U >= mRemainingAttempts );
}

//------------------------------------------------------------------------------

bool SecurityLevel::isLevelInvalid( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   DIA_TR_WRN( "Should be implemented by the Application!" );

   return false;
}

//------------------------------------------------------------------------------

bool SecurityLevel::isRequestInvalid( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "mIsRequestInvalid=%d", mIsRequestInvalid );

   return mIsRequestInvalid;
}

//------------------------------------------------------------------------------

bool SecurityLevel::isKeyInvalid( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "mIsPassedKeyValid=%d", mIsPassedKeyValid );

   return !mIsPassedKeyValid;
}

//------------------------------------------------------------------------------

bool SecurityLevel::isNumOfAttemptsReached( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "isNumOfAttemptsReached => %d", ( 1U >= mRemainingAttempts ) );

   return( 1U >= mRemainingAttempts );
}

//------------------------------------------------------------------------------

void SecurityLevel::vFsmActivate( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mStatus = SecurityLevelStatus::ACTIVE;
   activate();
}

//------------------------------------------------------------------------------

void SecurityLevel::vFsmHandleActivation( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   (void) acceptEvent( dia_SecurityLevelFSM::evActivate, 0 );
}

//------------------------------------------------------------------------------

void SecurityLevel::vFsmHandleFailedActivation( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   DIA_TR_VRB( "before FailedActivation mErrorCode=0x%08X.", mErrorCode );
   (void) acceptEvent( dia_SecurityLevelFSM::evDeactivate, 0, mErrorCode );
   DIA_TR_VRB( "after FailedActivation mErrorCode=0x%08X.", mErrorCode );
}

//------------------------------------------------------------------------------

void SecurityLevel::vFsmActivateAtStartup( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mStatus = ( mIsDisabled ) ? SecurityLevelStatus::ACTIVE : SecurityLevelStatus::NOT_ACTIVE;
}

//------------------------------------------------------------------------------

void SecurityLevel::vFsmDeactivate( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mStatus           = SecurityLevelStatus::NOT_ACTIVE;
   mWasSeedRequested = false; // Deactivate moves back to lock state hence seed becomes inactive
   deactivate( DIA_UID_SECURITY_LOCK_LEVEL_LOCKED );
}

//-----------------------------------------------------------------------------

void SecurityLevel::initializeSeed()
{
   mSeed.erase( mSeed.begin(), mSeed.end() );
   mIsSeedValid = false;
}

//------------------------------------------------------------------------------

tDiaResult SecurityLevel::addSecurityModule( std::shared_ptr<SecurityModule> pSecModule )
{
   DIA_TR_SCOPE();

   return this->addPlugin( pSecModule );
}

//------------------------------------------------------------------------------

tDiaResult SecurityLevel::removeSecurityModule( UID moduleID )
{
   DIA_TR_SCOPE();

   return this->removePlugin( moduleID );
}

tDiaResult SecurityLevel::activate()
{
   DIA_TR_SCOPE();

   if( isEnabled() )
   {
      (void) unlock();
   }

   // inform the security manager that the security level was entered
   getInstanceOfSecurityManager()->onSecurityLevelUpdate( *this ); //setLevel(mUID);

   return DIA_SUCCESS;
}

//------------------------------------------------------------------------------

tDiaResult SecurityLevel::deactivate( SecurityLockLevelID lockLevelID )
{
   DIA_TR_SCOPE();

   if( isEnabled() && ( this->getStatus() == SecurityLevelStatus::ACTIVE ) )
   {
      for( auto mapEntry: mPluginRep )
      {
         if( mapEntry.second->lockAccess( lockLevelID ) != DIA_SUCCESS )
         {
            DIA_TR_INF( "#######################################################" );
            DIA_TR_INF( "#" );
            DIA_TR_INF( "# FAILED TO LOCK MODULE \"%s\"", mapEntry.second->getName().c_str() );
            DIA_TR_INF( "#" );
            DIA_TR_INF( "#######################################################" );
         }
      }
   }
   else
   {
      DIA_TR_INF( "NO OPERATION PERFORMED (LevelMode=\"%s\",LevelStatus=\"%s\")",
                  ( isEnabled() ? "ENABLED" : "DISABLED" ),
                  ( ( getStatus() == SecurityLevelStatus::ACTIVE ) ? "DIA_EN_SECURITY_LEVEL_STATUS_ACTIVE" : "DIA_EN_SECURITY_LEVEL_STATUS_INACTIVE" )
                  );
   }

   // inform the security manager that the security level was entered
   getInstanceOfSecurityManager()->onSecurityLevelUpdate( *this ); //setLevel(DIA_EN_SECURITY_LEVEL_NOT_ACTIVE);

   return DIA_SUCCESS;
}

//------------------------------------------------------------------------------

tDiaResult SecurityLevel::lock()
{
   DIA_TR_SCOPE();

   (void) saveLockStatus( this->getUID() );

   if( mStatus == SecurityLevelStatus::ACTIVE )
   {
      (void) acceptEventWithoutErrorInitialization( dia_SecurityLevelFSM::evSessionChanged, 0 );
   }

   for( auto repEntry: mPluginRep )
   {
      if( repEntry.second->lockAccess() != DIA_SUCCESS )
      {
         DIA_TR_INF( "#######################################################" );
         DIA_TR_INF( "#" );
         DIA_TR_INF( "# FAILED TO LOCK MODULE \"%s\"", repEntry.second->getName().c_str() );
         DIA_TR_INF( "#" );
         DIA_TR_INF( "#######################################################" );
      }
   }

   return DIA_SUCCESS;
}

//------------------------------------------------------------------------------

tDiaResult SecurityLevel::unlock()
{
   DIA_TR_SCOPE();

   (void) saveLockStatus( this->getUID() );

   for( auto repEntry: mPluginRep )
   {
      if( repEntry.second->unlockAccess() != DIA_SUCCESS )
      {
         DIA_TR_INF( "#######################################################" );
         DIA_TR_INF( "#" );
         DIA_TR_INF( "# FAILED TO UNLOCK MODULE \"%s\"", repEntry.second->getName().c_str() );
         DIA_TR_INF( "#" );
         DIA_TR_INF( "#######################################################" );
      }
   }

   return DIA_SUCCESS;
}

//------------------------------------------------------------------------------

void SecurityLevel::notifySeedResult( tDiaResult resultCode, const std::vector<uint8_t>& seedValue )
{
   DIA_TR_SCOPE();

   getInstanceOfSecurityManager()->onSeedResult( resultCode, seedValue, *this );

   if( DIA_SUCCESS == resultCode )
   {
      // the seed was successfully and correctly generated and is sent back to the requester
      mWasSeedRequested = true;
      getInstanceOfSecurityManager()->setInterfaceListener();
   }
   else
   {
      mWasSeedRequested = false;
   }
}

//-----------------------------------------------------------------------------

void SecurityLevel::notifyKeyValidationResult( tDiaResult resultCode )
{
   DIA_TR_SCOPE();
   getInstanceOfSecurityManager()->onKeyValidationResult( resultCode, *this );
}

//-----------------------------------------------------------------------------

void SecurityLevel::notifyCancellationConfirmed()
{
   DIA_TR_SCOPE();
   getInstanceOfSecurityManager()->onCancellationConfirmed( *this );
}

//-----------------------------------------------------------------------------

void SecurityLevel::vFsmSimulateCalcSeed( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   // initialize the seed attribute
   initializeSeed();

   // calculate seed
   for( uint16_t j = 0; j < mConfig.getSeedSize(); j++ )
   {
      mSeed.push_back( (uint8_t) ukernel::getInstanceOfRandomGenerator()->getRandomNumber() );
   }

   mIsSeedValid = true;
}

void SecurityLevel::vFsmSendSeedWhenActive( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   mSeed.clear();
   // fill seed with zero (ISO 14229-1 Table I.2, No. 7.2)
   mSeed.insert( mSeed.begin(), mConfig.getSeedSize(), 0 );
   notifySeedResult( DIA_SUCCESS, mSeed );
}

//-----------------------------------------------------------------------------

void SecurityLevel::vFsmCancelConfirmed( void* /*pArg*/ )
{
   DIA_TR_WRN( "!!!!! Default implementation of SecurityLevel::vFsmCancelConfirmed() called. Please Implement it !!!!!" );
}

//-----------------------------------------------------------------------------

void SecurityLevel::vFsmCancelProcessing( void* /*pArg*/ )
{
   DIA_TR_WRN( "!!!!! Default implementation of SecurityLevel::vFsmCancelProcessing() called. Please Implement it !!!!!" );
}

//-----------------------------------------------------------------------------

bool SecurityLevel::isCanceled( void* /*pArg*/ )
{
   DIA_TR_WRN( "!!!!! Default implementation of SecurityLevel::isCanceled() called. Please Implement it !!!!!" );

   return false;
}

//-----------------------------------------------------------------------------

void SecurityLevel::onSeedKeyPolicyStarted( SecurityLevel const& f_level )
{
   DIA_TR_SCOPE();

   if( &f_level != this )
   {
      (void) acceptEvent( dia_SecurityLevelFSM::evOtherSeedKeyPolicyStarted, nullptr, mErrorCode );
   }
}

//-----------------------------------------------------------------------------

void SecurityLevel::onSecurityLevelActivated( SecurityLevel const& f_level )
{
   DIA_TR_SCOPE();

   if( &f_level != this )
   {
      (void) acceptEvent( dia_SecurityLevelFSM::evOtherLevelActivated, nullptr, mErrorCode );
   }
}

//-----------------------------------------------------------------------------

void SecurityLevel::onKeyReceived( SecurityLevel const& f_level, std::vector<uint8_t>& /*f_keyValue*/ )
{
   DIA_TR_SCOPE();

   if( &f_level != this )
   {
      (void) acceptEvent( dia_SecurityLevelFSM::evOtherKeyReceived, nullptr, mErrorCode );
   }
}

} // namespace security

} // namespace dia
