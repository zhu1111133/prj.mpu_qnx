/*!
 * \file
 *
 * \brief      Abstract base class for all kinds of security levels
 *
 * \details    This file contains the implementation of the dia_SecurityLevel
 *             base class. It provides basic services common for all types of security
 *             levels using a seed/key mechanism
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security
 *
 * \copyright  (c) 2015-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#include <cstring>

#include <dia_core.h>
#include <dia_SecurityLevel.h>
#include <dia_SecurityModule.h>
#include <dia_SecurityTimer.h>
#include <dia_SecurityManager.h>
#include <dia_HashCalculator.h>
#include <dia_RandomGenerator.h>
#include <dia_LockScope.h>
#include <dia_PersistenceManager.h>
#include <dia_SecurityFeatureToggle.h>

namespace dia {

namespace security {

constexpr uint16_t    DIA_C_U16_SECURITY_TIMER_TIMEOUT_INFINITE { 0xFFFFU };
constexpr const char* DIA_C_SECURITY_LEVEL_LOCK_NAME_EXTENSION { "_LK" };

SecurityLevel::SecurityLevel( const std::string& f_name, SecurityLevelConfiguration& f_config )
   : Manager<SecurityModule, UID>( f_name ),
     std::enable_shared_from_this<SecurityLevel>(),
     SecurityTimerClient(),
     dia_SecurityLevelFSM::FsmBehaviour(),
     persistence::IPersistentObject(),
     mConfig{ f_config },
     mStatus{ SecurityLevelStatus::NOT_ACTIVE },
     mIsDisabled{ false },
     mWasSeedRequested{ false },
     mIsSeedValid{ false },
     mIsLevelUnderSessionControl{ true },
     mIsSimulationEnabled{ f_config.getSimulationMode() },
     mNeedToRunSeedKeyPolicy{ true },
     mSeed{},
     mLockState{ false },
     mIsPassedKeyValid{ false },
     mIsRequestInvalid{ false },
     mRemainingAttempts{ f_config.getMaxNumberOfLogins() },
     mRemainingLockTime{ f_config.getLoginLockTimeOnBoot() },
     mErrorCode{ DIA_E_NO_ERROR },
     mInvalidKeyCounter{ 0U },
     mpFSM{ nullptr },
     mSyncObj{ std::string( std::string( f_name ) + DIA_C_SECURITY_LEVEL_LOCK_NAME_EXTENSION ).c_str() }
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
//      DIA_TR_ERR("EXCEPTION CAUGHT: SecurityLevel::~SecurityLevel !");
//      DIA_ASSERT_ALWAYS();
//   }
//   _BP_CATCH_END
}

//-----------------------------------------------------------------------------

void SecurityLevel::initialize()
{
   DIA_TR_SCOPE();

   ukernel::LockScope mScopeLock( mSyncObj );

   if( nullptr != mpFSM )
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
   // Defer is currently not used in the fsm, therefore this part can not be covered with a UT.
   // You could activate the code when defer would be used in the future.
   //mpFSM->setOnDeferEventCallback(
   //   [](const std::string& evName, const std::string& stateName)
   //      {
   //         DIA_TR_LAMBDA_INF( "SecurityLevel-FSM defer event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
   //      }
   //   );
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

tDiaResult SecurityLevel::acceptEvent( dia_SecurityLevelFSM::FsmEvent f_event, void* f_arg_p, tDiaResult f_initialErrorCode )
{
   DIA_TR_SCOPE();

   ukernel::LockScope mScopeLock( mSyncObj );

   if( nullptr == mpFSM )
   {
      return DIA_E_FSM_NOT_AVAILABLE;
   }

   mErrorCode = f_initialErrorCode;

   DIA_TR_INF( "State (before): %s (%p), Event = %s   mErrorCode = 0x%08X", mpFSM->getStateName(), mpFSM, dia_SecurityLevelFSM::getEventName( f_event ), mErrorCode );
   mpFSM->acceptEvent( f_event, f_arg_p );
   DIA_TR_INF( "State (after): %s   mErrorCode = 0x%08X", mpFSM->getStateName(), mErrorCode );

   return mErrorCode;
}

//-----------------------------------------------------------------------------

tDiaResult SecurityLevel::acceptEventWithoutErrorInitialization( dia_SecurityLevelFSM::FsmEvent f_event, void* f_arg_p )
{
   DIA_TR_SCOPE();

   ukernel::LockScope mScopeLock( mSyncObj );

   if( nullptr == mpFSM )
   {
      return DIA_E_FSM_NOT_AVAILABLE;
   }

   DIA_TR_INF( "State (before): %s (%p), Event = %s", mpFSM->getStateName(), mpFSM, dia_SecurityLevelFSM::getEventName( f_event ) );
   mpFSM->acceptEvent( f_event, f_arg_p );
   DIA_TR_INF( "State (after): %s", mpFSM->getStateName() );

   return mErrorCode;
}

//------------------------------------------------------------------------------

bool SecurityLevel::onSecurityTimerTick()
{
   DIA_TR_SCOPE();

   bool retCode { false };

   if( ( 0U < mRemainingLockTime ) && ( DIA_C_U16_SECURITY_TIMER_TIMEOUT_INFINITE != mRemainingLockTime ) )
   {
      --mRemainingLockTime;

      if( 0U == mRemainingLockTime )
      {
         // locking timer is expired
         (void) acceptEvent( dia_SecurityLevelFSM::evLockTimeExpired, nullptr );
         retCode = true;
      }
   }

   return retCode;
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::onSessionChange( uint8_t /*f_newSession*/, uint8_t /*f_oldSession*/ )
{
   DIA_TR_SCOPE();
   (void) acceptEventWithoutErrorInitialization( dia_SecurityLevelFSM::evSessionChanged, nullptr );
}

//------------------------------------------------------------------------------

void SecurityLevel::onInvalidRequest()
{
   DIA_TR_SCOPE();

   // DIA_TR_INF( "current State: %s", mpFSM->getStateName() );

   mIsRequestInvalid = true;
   (void) acceptEvent( dia_SecurityLevelFSM::evInvalidRequest, nullptr );
   getInstanceOfSecurityManager()->unsetInterfaceListener();
}

//------------------------------------------------------------------------------

std::vector<uint8_t>::iterator SecurityLevel::load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it )
{
   DIA_TR_SCOPE();

   // deserialize the number of false attempts
   f_it = persistence::IPersistentObject::deserialise( mInvalidKeyCounter, f_source, f_it );

   return f_it;
}

//------------------------------------------------------------------------------

void SecurityLevel::save( std::vector<uint8_t>& f_db )
{
   DIA_TR_SCOPE();

   // serialize the number of false attempts
   persistence::IPersistentObject::serialise( f_db, mInvalidKeyCounter );
}

tDiaResult SecurityLevel::denyKey( std::vector<uint8_t>& keyValue )
{
   DIA_TR_SCOPE();
   tDiaResult l_RetValue { acceptEvent( security::dia_SecurityLevelFSM::evKeyReceived, static_cast<void*>( &keyValue ) ) };

   if( DIA_SUCCESS == l_RetValue )
   {
      l_RetValue = acceptEvent( security::dia_SecurityLevelFSM::evOnKeyValidationDone, nullptr );
   }

   return l_RetValue;
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmIncreaseAttemptCounter( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   ++mInvalidKeyCounter;

   // Note that internally mRemainingAttempts is decreased because it is counted backwards.
   // However, from outside point of view the attempt counter is increased
   if( 0U < mRemainingAttempts )
   {
      --mRemainingAttempts;
   }
   else
   {
      DIA_TR_INF( "mRemainingAttempts cannot be decreased anymore since limit is reached" );
   }
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmInitialize( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   mIsRequestInvalid = false;
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmInitializeSecurityLevel( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   mIsDisabled = false;
   mStatus     = SecurityLevelStatus::NOT_ACTIVE;
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmResetAttemptCounter( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mInvalidKeyCounter = 0U; //Reset the Invalid key counter

   // Note that internally we use the remaining attempts,
   // i.e. AttemptCounter == 0 means mRemainingAttempts == mConfig.getMaxNumberOfLogins()
   mRemainingAttempts = mConfig.getMaxNumberOfLogins();
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmSaveKeyCtrlToNvm( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( FeatureToggle::FEATURE_SECURITY_STORE_FAILED_ATTEMPTS )
   {
      persistence::PersistenceManager* persistManager_p { persistence::getInstanceOfPersistenceManager() };

      if( nullptr == persistManager_p )
      {
         DIA_TR_ERR( "Failed to get the instance of PersistenceManager!" );

         return;
      }

      // RULECHECKER_comment(1, 1, check_underlying_cvalue_conversion, "not a cvalue expression, see PWI #43427", false);
      if( DIA_SUCCESS != persistManager_p->save( shared_from_this(), this->getName(), true ) )
      {
         DIA_TR_ERR( "Failed to persist the false access counter!" );
      }
   }
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmCopyKeyCtrlFromNvm( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( FeatureToggle::FEATURE_SECURITY_STORE_FAILED_ATTEMPTS )
   {
      persistence::PersistenceManager* persistManager_p { persistence::getInstanceOfPersistenceManager() };

      if( nullptr == persistManager_p )
      {
         DIA_TR_ERR( "Failed to get the instance of PersistenceManager!" );

         return;
      }

      tDiaResult result { persistManager_p->load( shared_from_this(), this->getName() ) };

      if( DIA_SUCCESS != result )
      {
         if( DIA_E_FILE_DOES_NOT_EXIST == result )
         {
            // nothing to do, first startup for this security level
            DIA_TR_INF( "Persistency file does not exist yet for: %s", this->getName() );

            return;
         }

         DIA_TR_ERR( "Failed to read the false access counter from persistency!" );

         return;
      }

      // compute the remaining attempts based on the invalidKeyCounter that was read from persistency
      mRemainingAttempts = mConfig.getMaxNumberOfLogins() - mInvalidKeyCounter;
   }
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmSetRemainingLockTime( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   mRemainingLockTime = mConfig.getLoginLockTime();
   DIA_TR_INF( "Remaining Lock Time = %u", mRemainingLockTime );
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmSetRemainingLockTimeOnBoot( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mRemainingLockTime = mConfig.getLoginLockTimeOnBoot();

   if( FeatureToggle::FEATURE_SECURITY_STORE_FAILED_ATTEMPTS )
   {
      if( isMaxFailedAttemptsReached() )
      {
         mRemainingLockTime = std::max( mConfig.getLoginLockTime(), mConfig.getLoginLockTimeOnBoot() );
      }
   }

   DIA_TR_INF( "Remaining Lock Time On Boot = %u (%p)", mRemainingLockTime, mpFSM );
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmSetErrCode_RequestSequence( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   mErrorCode = DIA_E_SEQUENCE_ERROR;
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmSetErrCode_RequiredTimeDelayNotExpired( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   mErrorCode = DIA_E_REQUIRED_TIME_DELAY_NOT_EXPIRED;
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmLock( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( mRemainingLockTime > 0U )
   {
      SecurityTimer* pTimer { getInstanceOfSecurityTimer() };

      if( ( nullptr != pTimer ) && ( pTimer->addTimerClient( shared_from_this() ) == DIA_SUCCESS ) )
      {
         if( getInstanceOfSecurityTimer()->start() == DIA_SUCCESS )
         {
            DIA_TR_INF( "SECURITY ACCESS TEMPORARY LOCKED" );
            mLockState = true;
         }
      }

      if( !mLockState )
      {
         DIA_TR_INF( "FAILED TO LOCK SECURITY ACCESS !" );
      }
   }
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmUnlock( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   // reset the locking state
   mLockState = false;
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmSetErrCode_InvalidLevel( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   mErrorCode = DIA_E_SUBFUNCTION_NOT_SUPPORTED;
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmSetErrCode_NumOfAttemptsExceeded( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mErrorCode = DIA_E_EXCEED_NUMBER_OF_ATTEMPTS;
   DIA_TR_INF( "mErrorCode=0x%08x", mErrorCode );
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmSetErrCode_InvalidKey( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( DIA_E_NO_ERROR == mErrorCode )
   {
      DIA_TR_INF( "mErrorCode=DIA_E_NO_ERROR" );
      mErrorCode = DIA_E_INVALID_SECURITY_KEY;
   }
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmSendKeyAccepted( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   notifyKeyValidationResult( DIA_SUCCESS );
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmSendKeyNotAccepted( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   notifyKeyValidationResult( mErrorCode );
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
bool SecurityLevel::isLevelInvalid( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   DIA_TR_WRN( "Should be implemented by the Application!" );

   return false;
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
bool SecurityLevel::isRequestInvalid( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "mIsRequestInvalid=%d", mIsRequestInvalid );

   return mIsRequestInvalid;
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
bool SecurityLevel::isKeyInvalid( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "mIsPassedKeyValid=%d", mIsPassedKeyValid );

   return !mIsPassedKeyValid;
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
bool SecurityLevel::isNumOfAttemptsReached( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "isNumOfAttemptsReached => %d", ( 1U >= mRemainingAttempts ) );

   return( 1U >= mRemainingAttempts );
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
bool SecurityLevel::isLockTimerValid( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   return( 0U < mConfig.getLoginLockTime() );
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
bool SecurityLevel::isLockOnBootTimerValid( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( FeatureToggle::FEATURE_SECURITY_STORE_FAILED_ATTEMPTS )
   {
      if( isMaxFailedAttemptsReached() )
      {
         return( 0U < std::max( mConfig.getLoginLockTime(), mConfig.getLoginLockTimeOnBoot() ) );
      }
   }

   return( 0U < mConfig.getLoginLockTimeOnBoot() );
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmActivate( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mStatus = SecurityLevelStatus::ACTIVE;
   (void) activate();
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmHandleActivation( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   (void) acceptEvent( dia_SecurityLevelFSM::evActivate, nullptr );
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmHandleFailedActivation( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   DIA_TR_VRB( "before FailedActivation mErrorCode=0x%08X.", mErrorCode );
   (void) acceptEvent( dia_SecurityLevelFSM::evDeactivate, nullptr, mErrorCode );
   DIA_TR_VRB( "after FailedActivation mErrorCode=0x%08X.", mErrorCode );
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmActivateAtStartup( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( mIsDisabled )
   {
      mStatus = SecurityLevelStatus::ACTIVE;
   }
   else
   {
      mStatus = SecurityLevelStatus::NOT_ACTIVE;
   }
}

//------------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmDeactivate( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mStatus           = SecurityLevelStatus::NOT_ACTIVE;
   mWasSeedRequested = false; // Deactivate moves back to lock state hence seed becomes inactive
   (void) deactivate( DIA_UID_SECURITY_LOCK_LEVEL_LOCKED );
}

//-----------------------------------------------------------------------------

void SecurityLevel::initializeSeed()
{
   (void) mSeed.erase( mSeed.begin(), mSeed.end() );
   mIsSeedValid = false;
}

//------------------------------------------------------------------------------

tDiaResult SecurityLevel::addSecurityModule( std::shared_ptr<SecurityModule> f_secModule_sp )
{
   DIA_TR_SCOPE();

   return this->addPlugin( f_secModule_sp );
}

//------------------------------------------------------------------------------

tDiaResult SecurityLevel::removeSecurityModule( UID f_moduleID )
{
   DIA_TR_SCOPE();

   return this->removePlugin( f_moduleID );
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

tDiaResult SecurityLevel::deactivate( SecurityLockLevelID f_lockLevelID )
{
   DIA_TR_SCOPE();

   if( isEnabled() && ( this->getStatus() == SecurityLevelStatus::ACTIVE ) )
   {
      for( auto mapEntry: m_pluginRep )
      {
         if( mapEntry.second->lockAccess( f_lockLevelID ) != DIA_SUCCESS )
         {
            DIA_TR_INF( "FAILED TO LOCK MODULE \"%s\"", mapEntry.second->getName().c_str() );
         }
      }
   }
   else
   {
      // RULECHECKER_comment(1, 1, check_conditional_as_sub_expression, "not a sub expression, see #34864", false)
      std::string const enabledStr { isEnabled() ? "ENABLED" : "DISABLED" };

      // RULECHECKER_comment(1, 1, check_conditional_as_sub_expression, "not a sub expression, see #34864", false) */
      std::string const statusStr { ( getStatus() == SecurityLevelStatus::ACTIVE ) ? "DIA_EN_SECURITY_LEVEL_STATUS_ACTIVE" : "DIA_EN_SECURITY_LEVEL_STATUS_INACTIVE" };

      DIA_TR_INF( "NO OPERATION PERFORMED (LevelMode=\"%s\",LevelStatus=\"%s\")", enabledStr, statusStr );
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

   if( SecurityLevelStatus::ACTIVE == mStatus )
   {
      (void) acceptEventWithoutErrorInitialization( dia_SecurityLevelFSM::evSessionChanged, nullptr );
   }

   for( auto repEntry: m_pluginRep )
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

   for( auto repEntry: m_pluginRep )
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

void SecurityLevel::notifySeedResult( tDiaResult f_resultCode, const std::vector<uint8_t>& f_seedValue )
{
   DIA_TR_SCOPE();

   getInstanceOfSecurityManager()->onSeedResult( f_resultCode, f_seedValue, *this );

   if( DIA_SUCCESS == f_resultCode )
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

void SecurityLevel::notifyKeyValidationResult( tDiaResult f_resultCode ) const
{
   DIA_TR_SCOPE();
   getInstanceOfSecurityManager()->onKeyValidationResult( f_resultCode, *this );
}

//-----------------------------------------------------------------------------

void SecurityLevel::notifyCancellationConfirmed() const
{
   DIA_TR_SCOPE();
   getInstanceOfSecurityManager()->onCancellationConfirmed( *this );
}

//-----------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmSimulateCalcSeed( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   // initialize the seed attribute
   initializeSeed();

   // calculate seed
   for( uint16_t j { 0U }; j < mConfig.getSeedSize(); ++j )
   {
      mSeed.push_back( static_cast<uint8_t>( ukernel::getInstanceOfRandomGenerator()->getRandomNumber() ) );
   }

   mIsSeedValid = true;
}

//-----------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmSendSeedWhenActive( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   mSeed.clear();

   // fill seed with zero (ISO 14229-1 Table I.2, No. 7.2)
   (void) mSeed.insert( mSeed.begin(), static_cast<size_t>( mConfig.getSeedSize() ), 0U );
   notifySeedResult( DIA_SUCCESS, mSeed );
}

//-----------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmCancelConfirmed( void* /*pArg*/ )
{
   DIA_TR_WRN( "Default implementation of SecurityLevel::vFsmCancelConfirmed() called. Please Implement it !" );
}

//-----------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
void SecurityLevel::vFsmCancelProcessing( void* /*pArg*/ )
{
   DIA_TR_WRN( "Default implementation of SecurityLevel::vFsmCancelProcessing() called. Please Implement it !" );
}

//-----------------------------------------------------------------------------

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
bool SecurityLevel::isCanceled( void* /*pArg*/ )
{
   DIA_TR_WRN( "Default implementation of SecurityLevel::isCanceled() called. Please Implement it !" );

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

// RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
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
