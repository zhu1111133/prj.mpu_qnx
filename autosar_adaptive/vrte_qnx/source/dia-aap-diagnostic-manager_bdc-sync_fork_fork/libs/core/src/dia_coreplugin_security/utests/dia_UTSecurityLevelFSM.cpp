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
#include <dia_trace.h>
#define protected   public
#include <dia_SecurityLevelFSM.h>
#undef protected

// 3rd library headers
#include "gtest/gtest.h"

// C++ standard library headers
#include <limits.h>


namespace dia {

namespace security {

constexpr int DIA_FSM_ACTION_UNLOCK                                      = 0x01;
constexpr int DIA_FSM_ACTION_LOCK                                        = 0x02;
constexpr int DIA_FSM_ACTION_COPY_KEY_CONTROL_FROM_NVM                   = 0x03;
constexpr int DIA_FSM_ACTION_SAVE_KEY_CONTROL_TO_NVM                     = 0x04;
constexpr int DIA_FSM_ACTION_SET_REMAINING_LOCK_TIME                     = 0x05;
constexpr int DIA_FSM_ACTION_SET_ERRCODE_REQUEST_SEQUENCE                = 0x06;
constexpr int DIA_FSM_ACTION_SET_ERRCODE_REQUIRED_TIME_DELAY_NOT_EXPIRED = 0x07;
constexpr int DIA_FSM_ACTION_SET_ERRCODE_INVALID_LEVEL                   = 0x08;
constexpr int DIA_FSM_ACTION_SET_ERRCODE_INVALID_KEY                     = 0x09;
constexpr int DIA_FSM_ACTION_CALC_SEED                                   = 0x0A;
constexpr int DIA_FSM_ACTION_SEND_SEED                                   = 0x0B;
constexpr int DIA_FSM_ACTION_SEND_EMPTY_SEED                             = 0x0C;
constexpr int DIA_FSM_ACTION_SEND_KEY_ACCEPTED                           = 0x0D;
constexpr int DIA_FSM_GUARD_IS_NUMOF_ATTEMPTS_EXCEEDED                   = 0x0E;
constexpr int DIA_FSM_ACTION_ACTIVATE                                    = 0x0F;
constexpr int DIA_FSM_ACTION_ACTIVATE_AT_STARTUP                         = 0x10;
constexpr int DIA_FSM_ACTION_DEACTIVATE                                  = 0x11;
constexpr int DIA_FSM_GUARD_IS_LOCK_TIMER_VALID                          = 0x12;
constexpr int DIA_FSM_GUARD_IS_LEVEL_INVALID                             = 0x13;
constexpr int DIA_FSM_GUARD_IS_KEY_INVALID                               = 0x14;
constexpr int DIA_FSM_ACTION_VALIDATE_KEY                                = 0x15;
constexpr int DIA_FSM_ACTION_SEND_KEY_NOT_ACCEPTED                       = 0x16;
constexpr int DIA_FSM_ACTION_EVALUATE_OPERATION_MODE                     = 0x17;
constexpr int DIA_FSM_ACTION_SIMULATE_CALC_SEED                          = 0x18;
constexpr int DIA_FSM_ACTION_SIMULATE_KEY_ACCEPTED                       = 0x19;
constexpr int DIA_FSM_ACTION_SIMULATE_SEED_RESPONSE                      = 0x1A;
constexpr int DIA_FSM_GUARD_IS_SIMULATION_ENABLED                        = 0x1B;
constexpr int DIA_FSM_GUARD_WAS_SEED_REQUESTED                           = 0x1C;
constexpr int DIA_FSM_ACTION_INITIALIZE_SEED_AND_KEY_POLICY              = 0x1D;
constexpr int DIA_FSM_ACTION_SEND_SEED_WHEN_ACTIVE                       = 0x1E;
constexpr int DIA_FSM_ACTION_START_KEY_TIMER                             = 0x1F;
constexpr int DIA_FSM_ACTION_STOP_KEY_TIMER                              = 0x20;
constexpr int DIA_FSM_GUARD_IS_SESSION_CONTROLLED                        = 0x21;
constexpr int DIA_FSM_GUARD_NEED_TO_RUN_SEED_KEY_POLICY                  = 0x22;
constexpr int DIA_FSM_ACTION_INITIALIZE_SECURITY_LEVEL                   = 0x23;
constexpr int DIA_FSM_ACTION_HANDLE_ACTIVATION                           = 0x24;
constexpr int DIA_FSM_ACTION_HANDLE_FAILED_ACTIVATION                    = 0x25;
constexpr int DIA_FSM_ACTION_SET_ERRCODE_NUMOF_ATTEMPTS_EXCEEDED         = 0x26;
constexpr int DIA_FSM_ACTION_INCREASE_ATTEMPT_COUNTER                    = 0x27;
constexpr int DIA_FSM_ACTION_RESET_ATTEMPT_COUNTER                       = 0x28;
constexpr int DIA_FSM_ACTION_CANCEL_CONFIRMED                            = 0x29;
constexpr int DIA_FSM_ACTION_CANCEL_PROCESSING                           = 0x2A;
constexpr int DIA_FSM_GUARD_IS_CANCELED                                  = 0x2B;
constexpr int DIA_FSM_GUARD_IS_REQUEST_INVALID                           = 0x2C;
constexpr int DIA_FSM_ACTION_INITIALIZE                                  = 0x2D;
constexpr int DIA_FSM_ACTION_SET_REMAINING_LOCK_TIME_ON_BOOT             = 0x2E;
constexpr int DIA_FSM_GUARD_IS_LOCK_ON_BOOT_TIMER_VALID                  = 0x2F;


class UTSecurityLevelFSM
   : public ::testing::Test,
     public dia_SecurityLevelFSM::FsmBehaviour
{
protected:
   void SetUp() override;
   void TearDown() override;

   // FSM actions
   virtual void vFsmInitialize( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_INITIALIZE" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_INITIALIZE;
   }

   virtual void vFsmInitializeSecurityLevel( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_INITIALIZE_SECURITY_LEVEL" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_INITIALIZE_SECURITY_LEVEL;
   }

   virtual void vFsmCopyKeyCtrlFromNvm( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_COPY_KEY_CONTROL_FROM_NVM" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_COPY_KEY_CONTROL_FROM_NVM;
   }

   virtual void vFsmEvaluateOperationMode( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_EVALUATE_OPERATION_MODE" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_EVALUATE_OPERATION_MODE;
   }

   virtual void vFsmSetRemainingLockTime( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_SET_REMAINING_LOCK_TIME" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SET_REMAINING_LOCK_TIME;
   }

   virtual void vFsmSetRemainingLockTimeOnBoot( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_SET_REMAINING_LOCK_TIME_ON_BOOT" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SET_REMAINING_LOCK_TIME_ON_BOOT;
   }

   virtual void vFsmSetErrCode_RequestSequence( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_SET_ERRCODE_REQUEST_SEQUENCE" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SET_ERRCODE_REQUEST_SEQUENCE;
   }

   virtual void vFsmSetErrCode_RequiredTimeDelayNotExpired( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_SET_ERRCODE_REQUIRED_TIME_DELAY_NOT_EXPIRED" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SET_ERRCODE_REQUIRED_TIME_DELAY_NOT_EXPIRED;
   }

   virtual void vFsmUnlock( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_UNLOCK" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_UNLOCK;
   }

   virtual void vFsmSaveKeyCtrlToNvm( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_SAVE_KEY_CONTROL_TO_NVM" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SAVE_KEY_CONTROL_TO_NVM;
   }

   virtual void vFsmLock( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_LOCK" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_LOCK;
   }

   virtual void vFsmCalculateSeed( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_CALC_SEED" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_CALC_SEED;
   }

   virtual void vFsmSendSeed( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_SEND_SEED" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_SEED;
   }

   virtual void vFsmSetErrCode_InvalidLevel( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_SET_ERRCODE_INVALID_LEVEL" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SET_ERRCODE_INVALID_LEVEL;
   }

   virtual void vFsmSetErrCode_NumOfAttemptsExceeded( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_SET_ERRCODE_NUMOF_ATTEMPTS_EXCEEDED" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SET_ERRCODE_NUMOF_ATTEMPTS_EXCEEDED;
   }

   virtual void vFsmSetErrCode_InvalidKey( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_SET_ERRCODE_INVALID_KEY" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SET_ERRCODE_INVALID_KEY;
   }

   virtual void vFsmSendKeyAccepted( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_SEND_KEY_ACCEPTED" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_KEY_ACCEPTED;
   }

   virtual void vFsmSendKeyNotAccepted( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_SEND_KEY_NOT_ACCEPTED" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_KEY_NOT_ACCEPTED;
   }

   virtual void vFsmSendEmptySeed( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_SEND_EMPTY_SEED" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_EMPTY_SEED;
   }

   virtual void vFsmActivate( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_ACTIVATE" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_ACTIVATE;
   }

   virtual void vFsmActivateAtStartup( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_ACTIVATE_AT_STARTUP" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_ACTIVATE_AT_STARTUP;
   }

   virtual void vFsmDeactivate( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_DEACTIVATE" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_DEACTIVATE;
   }

   virtual void vFsmValidateKey( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_VALIDATE_KEY" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_VALIDATE_KEY;
   }

   virtual void vFsmSimulateCalcSeed( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_SIMULATE_CALC_SEED" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SIMULATE_CALC_SEED;
   }

   virtual void vFsmSimulateKeyAccepted( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_SIMULATE_KEY_ACCEPTED" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SIMULATE_KEY_ACCEPTED;
   }

   virtual void vFsmSimulateSeedResponse( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_SIMULATE_SEED_RESPONSE" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SIMULATE_SEED_RESPONSE;
   }

   virtual void vFsmInitializeSeedAndKeyPolicy( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_INITIALIZE_SEED_AND_KEY_POLICY" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_INITIALIZE_SEED_AND_KEY_POLICY;
   }

   virtual void vFsmHandleActivation( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_HANDLE_ACTIVATION" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_ACTIVATION;
   }

   virtual void vFsmHandleFailedActivation( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_HANDLE_FAILED_ACTIVATION" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_HANDLE_FAILED_ACTIVATION;
   }

   virtual void vFsmSendSeedWhenActive( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_SEND_SEED_WHEN_ACTIVE" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_SEND_SEED_WHEN_ACTIVE;
   }

   virtual void vFsmStartKeyTimer( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_START_KEY_TIMER" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_START_KEY_TIMER;
   }

   virtual void vFsmStopKeyTimer( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_STOP_KEY_TIMER" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_STOP_KEY_TIMER;
   }

   virtual void vFsmIncreaseAttemptCounter( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_INCREASE_ATTEMPT_COUNTER" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_INCREASE_ATTEMPT_COUNTER;
   }

   virtual void vFsmResetAttemptCounter( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_RESET_ATTEMPT_COUNTER" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_RESET_ATTEMPT_COUNTER;
   }

   virtual void vFsmCancelConfirmed( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_CANCEL_CONFIRMED" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_CANCEL_CONFIRMED;
   }

   virtual void vFsmCancelProcessing( void* )
   {
      DIA_TR_INF( "DIA_FSM_ACTION_CANCEL_PROCESSING" );
      mCallbackSequence[mTop++] = DIA_FSM_ACTION_CANCEL_PROCESSING;
   }

   // FSM guards
   virtual bool isLockTimerValid( void* )
   {
      DIA_TR_INF( "DIA_FSM_GUARD_IS_LOCK_TIMER_VALID" );
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_LOCK_TIMER_VALID;

      return mIsLockTimerValid;
   }

   virtual bool isLockOnBootTimerValid( void* )
   {
      DIA_TR_INF( "DIA_FSM_GUARD_IS_LOCK_ON_BOOT_TIMER_VALID" );
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_LOCK_ON_BOOT_TIMER_VALID;

      return mIsLockOnBootTimerValid;
   }

   virtual bool isLevelInvalid( void* )
   {
      DIA_TR_INF( "DIA_FSM_GUARD_IS_LEVEL_INVALID" );
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_LEVEL_INVALID;

      return mIsLevelInvalid;
   }

   virtual bool isRequestInvalid( void* )
   {
      DIA_TR_INF( "DIA_FSM_GUARD_IS_REQUEST_INVALID" );
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_REQUEST_INVALID;

      return mIsRequestInvalid;
   }

   virtual bool isKeyInvalid( void* )
   {
      DIA_TR_INF( "DIA_FSM_GUARD_IS_KEY_INVALID" );
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_KEY_INVALID;

      return mIsKeyInvalid;
   }

   virtual bool isNumOfAttemptsReached( void* )
   {
      DIA_TR_INF( "DIA_FSM_GUARD_IS_NUMOF_ATTEMPTS_EXCEEDED" );
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_NUMOF_ATTEMPTS_EXCEEDED;

      return( 1U >= mRemainingAttempts );
   }

   virtual bool isSimulationEnabled( void* )
   {
      DIA_TR_INF( "DIA_FSM_GUARD_IS_SIMULATION_ENABLED" );
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_SIMULATION_ENABLED;

      return mIsSimulationEnabled;
   }

   virtual bool wasSeedRequested( void* )
   {
      DIA_TR_INF( "DIA_FSM_GUARD_WAS_SEED_REQUESTED" );
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_WAS_SEED_REQUESTED;

      return mWasSeedRequested;
   }

   virtual bool isSessionControlled( void* )
   {
      DIA_TR_INF( "DIA_FSM_GUARD_IS_SESSION_CONTROLLED" );
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_SESSION_CONTROLLED;

      return mIsSessionControlled;
   }

   virtual bool needToRunSeedKeyPolicy( void* )
   {
      DIA_TR_INF( "DIA_FSM_GUARD_NEED_TO_RUN_SEED_KEY_POLICY" );
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_NEED_TO_RUN_SEED_KEY_POLICY;

      return mNeedToRunSeedKeyPolicy;
   }

   virtual bool isCanceled( void* )
   {
      DIA_TR_INF( "DIA_FSM_GUARD_IS_CANCELED" );
      mCallbackSequence[mTop++] = DIA_FSM_GUARD_IS_CANCELED;

      return mIsCanceled;
   }

   void setState_Idle();
   void setState_SecLevelInitialize();
   void setState_SecLevelLocked();
   void setState_SecLevelNotActive();
   void setState_SecLevelKey();

// void setState_SecLevelActive ();
   void setState_SecurityAccessDisabled();
   void setState_SecLevelActiveNoRestriction();
   void setState_SecLevelActiveRestrictedToSession();
   void setState_GeneratingSeed();
   void setState_WaitingForKey();
   void setState_WaitingKeyViaSecLevelNotActive();
   void setState_WaitingKeyViaSecLevelActiveNoRestriction();
   void setState_WaitingKeyViaSecLevelActiveRestrictedToSession();
   void setState_EvaluatingKey();
   void setState_EvaluatingKeyViaSecLevelNotActive();
   void setState_EvaluatingKeyViaSecLevelActiveNoRestriction();
   void setState_EvaluatingKeyViaSecLevelActiveRestrictedToSession();

   void setCallback();

protected:
   dia_SecurityLevelFSM::Fsm* mpFSM { nullptr };

   bool mIsLockTimerValid;
   bool mIsLockOnBootTimerValid;
   bool mIsLevelInvalid;
   bool mIsRequestInvalid;
   bool mIsKeyInvalid;
   bool mIsSimulationEnabled;
   bool mWasSeedRequested;
   bool mIsSessionControlled;
   bool mNeedToRunSeedKeyPolicy;
   bool mIsCanceled;

   uint32_t mRemainingAttempts;

   int mTop;
   int mCallbackSequence[100];
};

// ------------------------------------------------------------------------------------------------

void UTSecurityLevelFSM::SetUp()
{
   // create the state machine object
   mTop                    = 0;
   mIsLockTimerValid       = false;
   mIsLockOnBootTimerValid = false;
   mIsLevelInvalid         = false;
   mIsRequestInvalid       = false;
   mIsKeyInvalid           = false;
   mIsSimulationEnabled    = false;
   mWasSeedRequested       = false;
   mIsSessionControlled    = false;
   mNeedToRunSeedKeyPolicy = false;
   mIsCanceled             = false;
   mRemainingAttempts      = 3U;

   dia_SecurityLevelFSM::Fsm::createFSM( &mpFSM, this );
}

void UTSecurityLevelFSM::setCallback()
{
   // install trace callbacks
   mpFSM->setOnProcessEventCallback(
      []( const std::string& f_evName, const std::string& f_stateName )
         {
            DIA_TR_LAMBDA_INF( "SecurityLevel-FSM process event \"%s\" in state \"%s\"", f_evName.c_str(), f_stateName.c_str() );
         }
      );
   mpFSM->setOnDeferEventCallback(
      []( const std::string& f_evName, const std::string& f_stateName )
         {
            DIA_TR_LAMBDA_INF( "SecurityLevel-FSM defer event \"%s\" in state \"%s\"", f_evName.c_str(), f_stateName.c_str() );
         }
      );
   mpFSM->setOnTriggerEventCallback(
      []( const std::string& f_evName, const std::string& f_stateName )
         {
            DIA_TR_LAMBDA_INF( "SecurityLevel-FSM trigger event \"%s\" in state \"%s\"", f_evName.c_str(), f_stateName.c_str() );
         }
      );
}

// ------------------------------------------------------------------------------------------------

void UTSecurityLevelFSM::TearDown()
{
   // create the state machine object
   delete mpFSM;
   mpFSM = nullptr;
}

// ------------------------------------------------------------------------------------------------

void UTSecurityLevelFSM::setState_Idle()
{
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mTop = 0;
}

// ------------------------------------------------------------------------------------------------

void UTSecurityLevelFSM::setState_SecLevelInitialize()
{
   setCallback();
   mIsSimulationEnabled = false;

   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOperationModeUpdate, 0 );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evReset, 0 );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
   mTop = 0;
}

// ------------------------------------------------------------------------------------------------

void UTSecurityLevelFSM::setState_SecLevelLocked()
{
   setCallback();
   setState_SecLevelInitialize();

   mIsLockOnBootTimerValid = true;

   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCheckKeyCtrl, 0 );
   EXPECT_STREQ( "SecLevelLocked", mpFSM->getStateName() );
   mTop = 0;
}

// ------------------------------------------------------------------------------------------------

void UTSecurityLevelFSM::setState_SecLevelNotActive()
{
   setState_SecLevelLocked();
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evLockTimeExpired, 0 );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
   mTop = 0;
}

// ------------------------------------------------------------------------------------------------

void UTSecurityLevelFSM::setState_SecLevelKey()
{
   setState_SecLevelNotActive();
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnSeedAvailable, 0 );
   EXPECT_STREQ( "SecLevelKey", mpFSM->getStateName() );
   mTop = 0;
}

// ------------------------------------------------------------------------------------------------

void UTSecurityLevelFSM::setState_SecurityAccessDisabled()
{
   setState_Idle();

   mIsSimulationEnabled = true;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOperationModeUpdate, 0 );
   EXPECT_STREQ( "SecurityAccessDisabled", mpFSM->getStateName() );
   mTop = 0;
}

// ------------------------------------------------------------------------------------------------

void UTSecurityLevelFSM::setState_SecLevelActiveNoRestriction()
{
   setState_SecLevelNotActive();

   mIsSessionControlled = false;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivate, 0 );
   EXPECT_STREQ( "SecLevelActiveNoRestriction", mpFSM->getStateName() );
   mTop = 0;
}

// ------------------------------------------------------------------------------------------------

void UTSecurityLevelFSM::setState_SecLevelActiveRestrictedToSession()
{
   setState_SecLevelNotActive();

   mIsSessionControlled = true;
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivate, 0 );
   EXPECT_STREQ( "SecLevelActiveRestrictedToSession", mpFSM->getStateName() );
   mTop = 0;
}

// ------------------------------------------------------------------------------------------------

void UTSecurityLevelFSM::setState_GeneratingSeed()
{
   setState_SecLevelNotActive();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
   mTop = 0;
}

// ------------------------------------------------------------------------------------------------

void UTSecurityLevelFSM::setState_WaitingForKey()
{
   setState_GeneratingSeed();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnSeedAvailable, 0 );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
   mTop = 0;
}

// ------------------------------------------------------------------------------------------------

void UTSecurityLevelFSM::setState_WaitingKeyViaSecLevelNotActive()
{
   setState_SecLevelNotActive();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnSeedAvailable, 0 );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
   mTop = 0;
}

// ------------------------------------------------------------------------------------------------

void UTSecurityLevelFSM::setState_WaitingKeyViaSecLevelActiveNoRestriction()
{
   setState_SecLevelActiveNoRestriction();

   mNeedToRunSeedKeyPolicy = true;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnSeedAvailable, 0 );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
   mTop = 0;
}

// ------------------------------------------------------------------------------------------------

void UTSecurityLevelFSM::setState_WaitingKeyViaSecLevelActiveRestrictedToSession()
{
   setState_SecLevelActiveRestrictedToSession();

   mNeedToRunSeedKeyPolicy = true;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnSeedAvailable, 0 );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
   mTop = 0;
}

// ------------------------------------------------------------------------------------------------

void UTSecurityLevelFSM::setState_EvaluatingKey()
{
   setState_WaitingForKey();

   mIsLevelInvalid = false;
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyReceived, 0 );
   EXPECT_STREQ( "EvaluatingKey", mpFSM->getStateName() );
   mTop = 0;
}

// ------------------------------------------------------------------------------------------------

void UTSecurityLevelFSM::setState_EvaluatingKeyViaSecLevelNotActive()
{
   setState_SecLevelNotActive();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnSeedAvailable, 0 );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
   mIsLevelInvalid = false;
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyReceived, 0 );
   EXPECT_STREQ( "EvaluatingKey", mpFSM->getStateName() );
   mTop = 0;
}

// ------------------------------------------------------------------------------------------------

void UTSecurityLevelFSM::setState_EvaluatingKeyViaSecLevelActiveNoRestriction()
{
   setState_SecLevelActiveNoRestriction();

   mNeedToRunSeedKeyPolicy = true;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnSeedAvailable, 0 );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
   mIsLevelInvalid = false;
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyReceived, 0 );
   EXPECT_STREQ( "EvaluatingKey", mpFSM->getStateName() );
   mTop = 0;
}

// ------------------------------------------------------------------------------------------------

void UTSecurityLevelFSM::setState_EvaluatingKeyViaSecLevelActiveRestrictedToSession()
{
   setState_SecLevelActiveRestrictedToSession();

   mNeedToRunSeedKeyPolicy = true;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnSeedAvailable, 0 );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
   mIsLevelInvalid = false;
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyReceived, 0 );
   EXPECT_STREQ( "EvaluatingKey", mpFSM->getStateName() );
   mTop = 0;
}

// ------------------------------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( UTSecurityLevelFSM, InitialState )
{
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE_SECURITY_LEVEL, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_EVALUATE_OPERATION_MODE, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_ACTIVATE_AT_STARTUP, mCallbackSequence[2] );
   // call to  base class FsmState's empty functions
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherKeyReceived, 0 );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherLevelActivated, 0 );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherSeedKeyPolicyStarted, 0 );
   EXPECT_EQ( 3, mTop );
}

///////////////////////////////////////////////////////////////////////////////
//
// Tests in state "Idle"
//
////////////////////////////////////////////////////////////////////////////////

TEST_F( UTSecurityLevelFSM, evOperationModeUpdateInState_Idle_SimulationDisabled )
{
   setState_Idle();

   mIsSimulationEnabled = false;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOperationModeUpdate, 0 );
   EXPECT_EQ( 5, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SIMULATION_ENABLED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_COPY_KEY_CONTROL_FROM_NVM, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_LOCK_ON_BOOT_TIMER_VALID, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[4] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
   // call to  base class FsmState's empty functions
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherKeyReceived, 0 );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherLevelActivated, 0 );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherSeedKeyPolicyStarted, 0 );
   EXPECT_EQ( 5, mTop );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOperationModeUpdateInState_Idle_Disabled )
{
   setState_Idle();

   mIsSimulationEnabled = true;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOperationModeUpdate, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SIMULATION_ENABLED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_ACTIVATE, mCallbackSequence[1] );
   EXPECT_STREQ( "SecurityAccessDisabled", mpFSM->getStateName() );
   // call to  base class FsmState's empty functions
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherKeyReceived, 0 );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherLevelActivated, 0 );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherSeedKeyPolicyStarted, 0 );
   EXPECT_EQ( 2, mTop );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evKeyReceived_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventSeedRequestedInState_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventLockTimeExpiredInState_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evLockTimeExpired, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventNumOfAttemptsExceededInState_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evNumOfAttemptsExceeded, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivationConfirmedInState_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivationConfirmed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventSessionChangedInState_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSessionChanged, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnSeedAvailableInState_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnSeedAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnKeyValidationDoneInState_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnKeyValidationDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventCheckKeyCtrlInState_Idle )
{
   setState_Idle();

   mIsLockOnBootTimerValid = true;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCheckKeyCtrl, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evReset_inState_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evReset, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivate_inState_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evDeactivate_inState_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evDeactivate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evKeyTimeout_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSessionChanged_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSessionChanged, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivationFailed_Idle )
{
   setState_Idle();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivationFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evUnknownInState_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evUnknown, nullptr );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCancel_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCancel, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCancellationConfirmed_Idle )
{
   mTop = 0;
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCancellationConfirmed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "Idle", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// Tests in state "SecurityAccessDisabled"
//
////////////////////////////////////////////////////////////////////////////////

TEST_F( UTSecurityLevelFSM, evOperationModeUpdateInState_SecurityAccessDisabled )
{
   setState_SecurityAccessDisabled();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOperationModeUpdate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecurityAccessDisabled", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evKeyReceived_SecurityAccessDisabled_SeedAlreadyRequested )
{
   setState_SecurityAccessDisabled();

   mWasSeedRequested = true;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyReceived, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_SEED_REQUESTED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SIMULATE_KEY_ACCEPTED, mCallbackSequence[1] );
   EXPECT_STREQ( "SecurityAccessDisabled", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evKeyReceived_SecurityAccessDisabled_SeedNotYetRequested )
{
   setState_SecurityAccessDisabled();

   mWasSeedRequested = false;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyReceived, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_WAS_SEED_REQUESTED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_ERRCODE_REQUEST_SEQUENCE, mCallbackSequence[1] );
   EXPECT_STREQ( "SecurityAccessDisabled", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventSeedRequestedInState_SecurityAccessDisabled )
{
   setState_SecurityAccessDisabled();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SIMULATE_CALC_SEED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SIMULATE_SEED_RESPONSE, mCallbackSequence[1] );
   EXPECT_STREQ( "SecurityAccessDisabled", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( UTSecurityLevelFSM, EventLockTimeExpiredInState_SecurityAccessDisabled )
{
   setState_SecurityAccessDisabled();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evLockTimeExpired, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecurityAccessDisabled", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventNumOfAttemptsExceededInState_SecurityAccessDisabled )
{
   setState_SecurityAccessDisabled();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evNumOfAttemptsExceeded, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecurityAccessDisabled", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventSessionChangedInState_SecurityAccessDisabled )
{
   setState_SecurityAccessDisabled();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSessionChanged, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecurityAccessDisabled", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnSeedAvailableInState_SecurityAccessDisabled )
{
   setState_SecurityAccessDisabled();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnSeedAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecurityAccessDisabled", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnKeyValidationDoneInState_SecurityAccessDisabled )
{
   setState_SecurityAccessDisabled();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnKeyValidationDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecurityAccessDisabled", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventCheckKeyCtrlInState_SecurityAccessDisabled )
{
   setState_SecurityAccessDisabled();

   mIsLockOnBootTimerValid = true;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCheckKeyCtrl, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecurityAccessDisabled", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evReset_inState_SecurityAccessDisabled )
{
   setState_SecurityAccessDisabled();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evReset, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecurityAccessDisabled", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivate_inState_SecurityAccessDisabled )
{
   setState_SecurityAccessDisabled();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecurityAccessDisabled", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evDeactivate_inState_SecurityAccessDisabled )
{
   setState_SecurityAccessDisabled();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evDeactivate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecurityAccessDisabled", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivationConfirmedInState_SecurityAccessDisabled )
{
   setState_SecurityAccessDisabled();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivationConfirmed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecurityAccessDisabled", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evKeyTimeout_SecurityAccessDisabled )
{
   setState_SecurityAccessDisabled();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecurityAccessDisabled", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSessionChanged_SecurityAccessDisabled )
{
   setState_SecurityAccessDisabled();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSessionChanged, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecurityAccessDisabled", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivationFailed_SecurityAccessDisabled )
{
   setState_SecurityAccessDisabled();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivationFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecurityAccessDisabled", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCancel_SecurityAccessDisabled )
{
   setState_SecurityAccessDisabled();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCancel, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecurityAccessDisabled", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCancellationConfirmed_SecurityAccessDisabled )
{
   setState_SecurityAccessDisabled();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCancellationConfirmed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecurityAccessDisabled", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// Tests in state "SecLevelInitialize"
//
////////////////////////////////////////////////////////////////////////////////

TEST_F( UTSecurityLevelFSM, evOperationModeUpdateInState_SecLevelInitialize )
{
   setState_SecLevelInitialize();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOperationModeUpdate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
   // call to  base class FsmState's empty functions
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherKeyReceived, 0 );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherLevelActivated, 0 );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherSeedKeyPolicyStarted, 0 );
   EXPECT_EQ( 0, mTop );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventKeyReceivedInState_SecLevelInitialize )
{
   setState_SecLevelInitialize();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventSeedRequestedInState_SecLevelInitialize )
{
   setState_SecLevelInitialize();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventLockTimeExpiredInState_SecLevelInitialize )
{
   setState_SecLevelInitialize();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evLockTimeExpired, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventNumOfAttemptsExceededInState_SecLevelInitialize )
{
   setState_SecLevelInitialize();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evNumOfAttemptsExceeded, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventSessionChangedInState_SecLevelInitialize )
{
   setState_SecLevelInitialize();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSessionChanged, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnSeedAvailableInState_SecLevelInitialize )
{
   setState_SecLevelInitialize();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnSeedAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnKeyValidationDoneInState_SecLevelInitialize )
{
   setState_SecLevelInitialize();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnKeyValidationDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( UTSecurityLevelFSM, EventCheckKeyCtrlInState_SecLevelInitialize_NoLockRequired )
{
   setState_SecLevelInitialize();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCheckKeyCtrl, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_LOCK_ON_BOOT_TIMER_VALID, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[1] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
   // call to  base class FsmState's empty functions
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherKeyReceived, 0 );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherLevelActivated, 0 );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherSeedKeyPolicyStarted, 0 );
   EXPECT_EQ( 2, mTop );
}

// ------------------------------------------------------------------------------------------------

// tests that the initial state is entered properly
TEST_F( UTSecurityLevelFSM, EventCheckKeyCtrlInState_SecLevelInitialize_LockRequired )
{
   setState_SecLevelInitialize();

   mIsLockOnBootTimerValid = true;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCheckKeyCtrl, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_LOCK_ON_BOOT_TIMER_VALID, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_REMAINING_LOCK_TIME_ON_BOOT, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_LOCK, mCallbackSequence[2] );
   EXPECT_STREQ( "SecLevelLocked", mpFSM->getStateName() );
   // call to  base class FsmState's empty functions
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherKeyReceived, 0 );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherLevelActivated, 0 );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherSeedKeyPolicyStarted, 0 );
   EXPECT_EQ( 3, mTop );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evReset_inState_SecLevelInitialize )
{
   setState_SecLevelInitialize();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evReset, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivate_inState_SecLevelInitialize )
{
   setState_SecLevelInitialize();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evDeactivate_inState_SecLevelInitialize )
{
   setState_SecLevelInitialize();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evDeactivate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivationConfirmedInState_SecLevelInitialize )
{
   setState_SecLevelInitialize();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivationConfirmed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evKeyTimeout_SecLevelInitialize )
{
   setState_SecLevelInitialize();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSessionChanged_SecLevelInitialize )
{
   setState_SecLevelInitialize();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSessionChanged, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivationFailed_SecLevelInitialize )
{
   setState_SecLevelInitialize();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivationFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCancel_SecLevelInitialize )
{
   setState_SecLevelInitialize();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCancel, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCancellationConfirmed_SecLevelInitialize )
{
   setState_SecLevelInitialize();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCancellationConfirmed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// Tests in state "SecLevelLocked"
//
////////////////////////////////////////////////////////////////////////////////

TEST_F( UTSecurityLevelFSM, evOperationModeUpdateInState_SecLevelLocked )
{
   setState_SecLevelLocked();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOperationModeUpdate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelLocked", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventCheckKeyCtrlInState_SecLevelLocked )
{
   setState_SecLevelLocked();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCheckKeyCtrl, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelLocked", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventNumOfAttemptsExceededInState_SecLevelLocked )
{
   setState_SecLevelLocked();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evNumOfAttemptsExceeded, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelLocked", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventSessionChangedInState_SecLevelLocked )
{
   setState_SecLevelLocked();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSessionChanged, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelLocked", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnSeedAvailableInState_SecLevelLocked )
{
   setState_SecLevelLocked();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnSeedAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelLocked", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnKeyValidationDoneInState_SecLevelLocked )
{
   setState_SecLevelLocked();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnKeyValidationDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelLocked", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventKeyReceivedInState_SecLevelLocked )
{
   setState_SecLevelLocked();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyReceived, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SET_ERRCODE_REQUEST_SEQUENCE, mCallbackSequence[0] );
   EXPECT_STREQ( "SecLevelLocked", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventSeedRequestedInState_SecLevelLocked )
{
   setState_SecLevelLocked();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SET_ERRCODE_REQUIRED_TIME_DELAY_NOT_EXPIRED, mCallbackSequence[0] );
   EXPECT_STREQ( "SecLevelLocked", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventLockTimeExpiredInState_SecLevelLocked )
{
   setState_SecLevelLocked();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evLockTimeExpired, 0 );
   EXPECT_EQ( 4, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_ATTEMPT_COUNTER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SAVE_KEY_CONTROL_TO_NVM, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_UNLOCK, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[3] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evReset_inState_SecLevelLocked )
{
   setState_SecLevelLocked();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evReset, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_ATTEMPT_COUNTER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SAVE_KEY_CONTROL_TO_NVM, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_UNLOCK, mCallbackSequence[2] );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivate_inState_SecLevelLocked )
{
   setState_SecLevelLocked();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelLocked", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evDeactivate_inState_SecLevelLocked )
{
   setState_SecLevelLocked();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evDeactivate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelLocked", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivationConfirmedInState_SecLevelLocked )
{
   setState_SecLevelLocked();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivationConfirmed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelLocked", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evKeyTimeout_SecLevelLocked )
{
   setState_SecLevelLocked();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelLocked", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSessionChanged_SecLevelLocked )
{
   setState_SecLevelLocked();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSessionChanged, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelLocked", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivationFailed_SecLevelLocked )
{
   setState_SecLevelLocked();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivationFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelLocked", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCancel_SecLevelLocked )
{
   setState_SecLevelLocked();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCancel, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelLocked", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCancellationConfirmed_SecLevelLocked )
{
   setState_SecLevelLocked();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCancellationConfirmed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelLocked", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// Tests in state "SecLevelNotActive"
//
////////////////////////////////////////////////////////////////////////////////

TEST_F( UTSecurityLevelFSM, evOperationModeUpdateInState_SecLevelNotActive )
{
   setState_SecLevelNotActive();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOperationModeUpdate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventCheckKeyCtrlInState_SecLevelNotActive )
{
   setState_SecLevelNotActive();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCheckKeyCtrl, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventLockTimeExpiredInState_SecLevelNotActive )
{
   setState_SecLevelNotActive();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evLockTimeExpired, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventSessionChangedInState_SecLevelNotActive )
{
   setState_SecLevelNotActive();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSessionChanged, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnSeedAvailableInState_SecLevelNotActive )
{
   setState_SecLevelNotActive();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnSeedAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnKeyValidationDoneInState_SecLevelNotActive )
{
   setState_SecLevelNotActive();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnKeyValidationDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventNumOfAttemptsExceededInState_SecLevelNotActive )
{
   setState_SecLevelNotActive();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evNumOfAttemptsExceeded, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SET_REMAINING_LOCK_TIME, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_LOCK, mCallbackSequence[1] );
   EXPECT_STREQ( "SecLevelLocked", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventKeyReceivedInState_SecLevelNotActive )
{
   setState_SecLevelNotActive();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyReceived, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SET_ERRCODE_REQUEST_SEQUENCE, mCallbackSequence[0] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, EventSeedRequestedInState_SecLevelNotActive )
{
   setState_SecLevelNotActive();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE_SEED_AND_KEY_POLICY, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_CALC_SEED, mCallbackSequence[1] );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
   // call to  base class FsmState's empty functions
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherKeyReceived, 0 );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherLevelActivated, 0 );
   EXPECT_EQ( 2, mTop );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evReset_inState_SecLevelNotActive )
{
   setState_SecLevelNotActive();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evReset, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivate_inState_SecLevelNotActive_ActiveStateRestrictedToActiveSession )
{
   setState_SecLevelNotActive();

   mIsSessionControlled = true;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivate, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SESSION_CONTROLLED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_ACTIVATE, mCallbackSequence[1] );
   EXPECT_STREQ( "SecLevelActiveRestrictedToSession", mpFSM->getStateName() );
   // call to  base class FsmState's empty functions
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherKeyReceived, 0 );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherSeedKeyPolicyStarted, 0 );
   EXPECT_EQ( 2, mTop );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivate_inState_SecLevelNotActive_ActiveStateNotRestrictedToActiveSession )
{
   setState_SecLevelNotActive();

   mIsSessionControlled = false;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivate, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_SESSION_CONTROLLED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_ACTIVATE, mCallbackSequence[1] );
   EXPECT_STREQ( "SecLevelActiveNoRestriction", mpFSM->getStateName() );
   // call to  base class FsmState's empty functions
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherKeyReceived, 0 );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherSeedKeyPolicyStarted, 0 );
   EXPECT_EQ( 2, mTop );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evDeactivate_inState_SecLevelNotActive )
{
   setState_SecLevelNotActive();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evDeactivate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivationConfirmedInState_SecLevelNotActive )
{
   setState_SecLevelNotActive();

   mIsSessionControlled = false;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivationConfirmed, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ACTIVATION, mCallbackSequence[0] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evKeyTimeout_SecLevelNotActive )
{
   setState_SecLevelNotActive();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSessionChanged_SecLevelNotActive )
{
   setState_SecLevelNotActive();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSessionChanged, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivationFailed_SecLevelNotActive )
{
   setState_SecLevelNotActive();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivationFailed, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_FAILED_ACTIVATION, mCallbackSequence[0] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCancel_SecLevelNotActive )
{
   setState_SecLevelNotActive();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCancel, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCancellationConfirmed_SecLevelNotActive )
{
   setState_SecLevelNotActive();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCancellationConfirmed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// Tests in state "SecLevelActiveNoRestriction"
//
////////////////////////////////////////////////////////////////////////////////

TEST_F( UTSecurityLevelFSM, evOperationModeUpdateInState_SecLevelActiveNoRestriction )
{
   setState_SecLevelActiveNoRestriction();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOperationModeUpdate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelActiveNoRestriction", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCheckKeyCtrlInState_SecLevelActiveNoRestriction )
{
   setState_SecLevelActiveNoRestriction();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCheckKeyCtrl, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelActiveNoRestriction", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evLockTimeExpiredInState_SecLevelActiveNoRestriction )
{
   setState_SecLevelActiveNoRestriction();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evLockTimeExpired, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelActiveNoRestriction", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evNumOfAttemptsExceededInState_SecLevelActiveNoRestriction )
{
   setState_SecLevelActiveNoRestriction();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evNumOfAttemptsExceeded, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SET_REMAINING_LOCK_TIME, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_LOCK, mCallbackSequence[1] );
   EXPECT_STREQ( "SecLevelLocked", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSeedRequestedInState_SecLevelActiveNoRestriction_NeedToRerunPolicy )
{
   setState_SecLevelActiveNoRestriction();

   mNeedToRunSeedKeyPolicy = true;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_NEED_TO_RUN_SEED_KEY_POLICY, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE_SEED_AND_KEY_POLICY, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_CALC_SEED, mCallbackSequence[2] );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSeedRequestedInState_SecLevelActiveNoRestriction_NoNeedToRerunPolicy )
{
   setState_SecLevelActiveNoRestriction();

   mNeedToRunSeedKeyPolicy = false;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_NEED_TO_RUN_SEED_KEY_POLICY, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_SEED_WHEN_ACTIVE, mCallbackSequence[1] );
   EXPECT_STREQ( "SecLevelActiveNoRestriction", mpFSM->getStateName() );
}


// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evKeyReceivedInState_SecLevelActiveNoRestriction )
{
   setState_SecLevelActiveNoRestriction();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyReceived, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SET_ERRCODE_REQUEST_SEQUENCE, mCallbackSequence[0] );
   EXPECT_STREQ( "SecLevelActiveNoRestriction", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSessionChangedInState_SecLevelActiveNoRestriction )
{
   setState_SecLevelActiveNoRestriction();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSessionChanged, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelActiveNoRestriction", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnSeedAvailableInState_SecLevelActiveNoRestriction )
{
   setState_SecLevelActiveNoRestriction();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnSeedAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelActiveNoRestriction", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnKeyValidationDoneInState_SecLevelActiveNoRestriction )
{
   setState_SecLevelActiveNoRestriction();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnKeyValidationDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelActiveNoRestriction", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evReset_inState_SecLevelActiveNoRestriction )
{
   setState_SecLevelActiveNoRestriction();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evReset, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE, mCallbackSequence[0] );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivate_InState_SecLevelActiveNoRestriction )
{
   setState_SecLevelActiveNoRestriction();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelActiveNoRestriction", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evDeactivate_InState_SecLevelActiveNoRestriction )
{
   setState_SecLevelActiveNoRestriction();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evDeactivate, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE, mCallbackSequence[0] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivationConfirmedInState_SecLevelActiveNoRestriction )
{
   setState_SecLevelActiveNoRestriction();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivationConfirmed, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ACTIVATION, mCallbackSequence[0] );
   EXPECT_STREQ( "SecLevelActiveNoRestriction", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evKeyTimeout_SecLevelActiveNoRestriction )
{
   setState_SecLevelActiveNoRestriction();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelActiveNoRestriction", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSessionChanged_SecLevelActiveNoRestriction )
{
   setState_SecLevelActiveNoRestriction();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSessionChanged, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelActiveNoRestriction", mpFSM->getStateName() );
}


// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivationFailed_SecLevelActiveNoRestriction )
{
   setState_SecLevelActiveNoRestriction();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivationFailed, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_FAILED_ACTIVATION, mCallbackSequence[0] );
   EXPECT_STREQ( "SecLevelActiveNoRestriction", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCancel_SecLevelActiveNoRestriction )
{
   setState_SecLevelActiveNoRestriction();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCancel, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelActiveNoRestriction", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCancellationConfirmed_SecLevelActiveNoRestriction )
{
   setState_SecLevelActiveNoRestriction();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCancellationConfirmed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelActiveNoRestriction", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOtherLevelActivated_SecLevelActiveNoRestriction )
{
   setState_SecLevelActiveNoRestriction();

   EXPECT_STREQ( "SecLevelActiveNoRestriction", mpFSM->getStateName() );

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherLevelActivated, 0 );
   EXPECT_EQ( 1, mTop );

   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOtherLevelActivated_SecLevelActiveRestrictedToSession )
{
   setState_SecLevelActiveRestrictedToSession();

   EXPECT_STREQ( "SecLevelActiveRestrictedToSession", mpFSM->getStateName() );

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherLevelActivated, 0 );
   EXPECT_EQ( 1, mTop );

   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOtherSeedKeyPolicyStarted_GeneratingSeed )
{
   setState_GeneratingSeed();

   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherSeedKeyPolicyStarted, 0 );

   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[0] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}


///////////////////////////////////////////////////////////////////////////////
//
// Tests in state "SecLevelActiveRestrictedToSession"
//
////////////////////////////////////////////////////////////////////////////////

TEST_F( UTSecurityLevelFSM, evOperationModeUpdateInState_SecLevelActiveRestrictedToSession )
{
   setState_SecLevelActiveRestrictedToSession();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOperationModeUpdate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelActiveRestrictedToSession", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCheckKeyCtrlInState_SecLevelActiveRestrictedToSession )
{
   setState_SecLevelActiveRestrictedToSession();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCheckKeyCtrl, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelActiveRestrictedToSession", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evLockTimeExpiredInState_SecLevelActiveRestrictedToSession )
{
   setState_SecLevelActiveRestrictedToSession();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evLockTimeExpired, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelActiveRestrictedToSession", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evNumOfAttemptsExceededInState_SecLevelActiveRestrictedToSession )
{
   setState_SecLevelActiveRestrictedToSession();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evNumOfAttemptsExceeded, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SET_REMAINING_LOCK_TIME, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_LOCK, mCallbackSequence[1] );
   EXPECT_STREQ( "SecLevelLocked", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSeedRequestedInState_SecLevelActiveRestrictedToSession_NeedToRerunPolicy )
{
   setState_SecLevelActiveRestrictedToSession();

   mNeedToRunSeedKeyPolicy = true;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_NEED_TO_RUN_SEED_KEY_POLICY, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE_SEED_AND_KEY_POLICY, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_CALC_SEED, mCallbackSequence[2] );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSeedRequestedInState_SecLevelActiveRestrictedToSession_NoNeedToRerunPolicy )
{
   setState_SecLevelActiveRestrictedToSession();

   mNeedToRunSeedKeyPolicy = false;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_NEED_TO_RUN_SEED_KEY_POLICY, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_SEED_WHEN_ACTIVE, mCallbackSequence[1] );
   EXPECT_STREQ( "SecLevelActiveRestrictedToSession", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evKeyReceivedInState_SecLevelActiveRestrictedToSession )
{
   setState_SecLevelActiveRestrictedToSession();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyReceived, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SET_ERRCODE_REQUEST_SEQUENCE, mCallbackSequence[0] );
   EXPECT_STREQ( "SecLevelActiveRestrictedToSession", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSessionChangedInState_SecLevelActiveRestrictedToSession )
{
   setState_SecLevelActiveRestrictedToSession();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSessionChanged, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE, mCallbackSequence[0] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnSeedAvailableInState_SecLevelActiveRestrictedToSession )
{
   setState_SecLevelActiveRestrictedToSession();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnSeedAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelActiveRestrictedToSession", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnKeyValidationDoneInState_SecLevelActiveRestrictedToSession )
{
   setState_SecLevelActiveRestrictedToSession();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnKeyValidationDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelActiveRestrictedToSession", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evReset_inState_SecLevelActiveRestrictedToSession )
{
   setState_SecLevelActiveRestrictedToSession();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evReset, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE, mCallbackSequence[0] );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivate_InState_SecLevelActiveRestrictedToSession )
{
   setState_SecLevelActiveRestrictedToSession();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelActiveRestrictedToSession", mpFSM->getStateName() );
}


// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evDeactivate_InState_SecLevelActiveRestrictedToSession )
{
   setState_SecLevelActiveRestrictedToSession();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evDeactivate, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE, mCallbackSequence[0] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivationConfirmedInState_SecLevelActiveRestrictedToSession )
{
   setState_SecLevelActiveRestrictedToSession();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivationConfirmed, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ACTIVATION, mCallbackSequence[0] );
   EXPECT_STREQ( "SecLevelActiveRestrictedToSession", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evKeyTimeout_SecLevelActiveRestrictedToSession )
{
   setState_SecLevelActiveRestrictedToSession();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelActiveRestrictedToSession", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSessionChanged_SecLevelActiveRestrictedToSession )
{
   setState_SecLevelActiveRestrictedToSession();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSessionChanged, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_DEACTIVATE, mCallbackSequence[0] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivationFailed_SecLevelActiveRestrictedToSession )
{
   setState_SecLevelActiveRestrictedToSession();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivationFailed, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_FAILED_ACTIVATION, mCallbackSequence[0] );
   EXPECT_STREQ( "SecLevelActiveRestrictedToSession", mpFSM->getStateName() );
}

TEST_F( UTSecurityLevelFSM, evCancel_SecLevelActiveRestrictedToSession )
{
   setState_SecLevelActiveRestrictedToSession();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCancel, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelActiveRestrictedToSession", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCancellationConfirmed_SecLevelActiveRestrictedToSession )
{
   setState_SecLevelActiveRestrictedToSession();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCancellationConfirmed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelActiveRestrictedToSession", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// Tests in state "GeneratingSeed"
//
////////////////////////////////////////////////////////////////////////////////

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOperationModeUpdateInState_GeneratingSeed )
{
   setState_GeneratingSeed();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOperationModeUpdate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCheckKeyCtrlInState_GeneratingSeed )
{
   setState_GeneratingSeed();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCheckKeyCtrl, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evLockTimeExpiredInState_GeneratingSeed )
{
   setState_GeneratingSeed();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evLockTimeExpired, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evNumOfAttemptsExceededInState_GeneratingSeed )
{
   setState_GeneratingSeed();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evNumOfAttemptsExceeded, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSessionChangedInState_GeneratingSeed )
{
   setState_GeneratingSeed();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSessionChanged, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnSeedAvailableInState_GeneratingSeed )
{
   setState_GeneratingSeed();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnSeedAvailable, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_SEED, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_START_KEY_TIMER, mCallbackSequence[2] );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnSeedAvailableInState_GeneratingSeed_Canceled )
{
   setState_GeneratingSeed();

   mIsCanceled = true;
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnSeedAvailable, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_CONFIRMED, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[2] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSeedRequestedInState_GeneratingSeed )
{
   setState_GeneratingSeed();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evKeyReceivedInState_GeneratingSeed )
{
   setState_GeneratingSeed();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyReceived, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_SET_ERRCODE_REQUEST_SEQUENCE, mCallbackSequence[0] );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnKeyValidationDoneInState_GeneratingSeed )
{
   setState_GeneratingSeed();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnKeyValidationDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evReset_inState_GeneratingSeed )
{
   setState_GeneratingSeed();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evReset, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivate_InState_GeneratingSeed )
{
   setState_GeneratingSeed();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
}


// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evDeactivate_InState_GeneratingSeed )
{
   setState_GeneratingSeed();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evDeactivate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivationConfirmedInState_GeneratingSeed )
{
   setState_GeneratingSeed();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivationConfirmed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evKeyTimeout_GeneratingSeed )
{
   setState_GeneratingSeed();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSessionChanged_GeneratingSeed )
{
   setState_GeneratingSeed();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSessionChanged, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivationFailed_GeneratingSeed )
{
   setState_GeneratingSeed();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivationFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCancel_GeneratingSeed )
{
   setState_GeneratingSeed();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCancel, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_PROCESSING, mCallbackSequence[0] );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCancellationConfirmed_GeneratingSeed )
{
   setState_GeneratingSeed();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCancellationConfirmed, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_CONFIRMED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[1] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// Tests in state "WaitingForKey"
//
////////////////////////////////////////////////////////////////////////////////

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOperationModeUpdateInState_WaitingForKey )
{
   setState_WaitingForKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOperationModeUpdate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evInvalidRequestInState_WaitingForKey )
{
   setState_WaitingForKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evInvalidRequest, nullptr );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_KEY_TIMER, mCallbackSequence[0U] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[1U] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCheckKeyCtrlInState_WaitingForKey )
{
   setState_WaitingForKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCheckKeyCtrl, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evLockTimeExpiredInState_WaitingForKey )
{
   setState_WaitingForKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evLockTimeExpired, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evNumOfAttemptsExceededInState_WaitingForKey )
{
   setState_WaitingForKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evNumOfAttemptsExceeded, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSessionChangedInState_WaitingForKey )
{
   setState_WaitingForKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSessionChanged, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_KEY_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[1] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnSeedAvailableInState_WaitingForKey )
{
   setState_WaitingForKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnSeedAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSeedRequestedInState_WaitingForKey )
{
   setState_WaitingForKey();
   mIsRequestInvalid = false;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_REQUEST_INVALID, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_KEY_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_CALC_SEED, mCallbackSequence[2] );
   EXPECT_STREQ( "GeneratingSeed", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSeedRequestedInState_WaitingForKey_RequestInvalid )
{
   setState_WaitingForKey();
   mIsRequestInvalid = true;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, nullptr );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_REQUEST_INVALID, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_KEY_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[2] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evKeyReceivedInState_WaitingForKey_LevelValid )
{
   setState_WaitingForKey();

   mIsLevelInvalid = false;
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyReceived, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_LEVEL_INVALID, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_KEY_TIMER, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_VALIDATE_KEY, mCallbackSequence[2] );
   EXPECT_STREQ( "EvaluatingKey", mpFSM->getStateName() );
   // call to  base class FsmState's empty functions
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherKeyReceived, 0 );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherLevelActivated, 0 );
   EXPECT_EQ( 3, mTop );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evKeyReceivedInState_WaitingForKey_LevelNotValid )
{
   setState_WaitingForKey();

   mIsLevelInvalid = true;
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyReceived, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_LEVEL_INVALID, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_ERRCODE_INVALID_LEVEL, mCallbackSequence[1] );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherLevelActivated, 0 );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnKeyValidationDoneInState_WaitingForKey )
{
   setState_WaitingForKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnKeyValidationDone, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evReset_inState_WaitingForKey )
{
   setState_WaitingForKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evReset, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_KEY_TIMER, mCallbackSequence[0] );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivate_InState_WaitingForKey )
{
   setState_WaitingForKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
}


// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evDeactivate_InState_WaitingForKey )
{
   setState_WaitingForKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evDeactivate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivationConfirmedInState_WaitingForKey )
{
   setState_WaitingForKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivationConfirmed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOtherKeyReceived_WaitingForKey )
{
   setState_WaitingForKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherKeyReceived, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_KEY_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[1] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOtherSeedKeyPolicyStarted_WaitingForKey )
{
   setState_WaitingForKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherSeedKeyPolicyStarted, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_KEY_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[1] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evKeyTimeout_WaitingKeyViaSecLevelNotActive )
{
   setState_WaitingKeyViaSecLevelNotActive();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyTimeout, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_KEY_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[1] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSessionChanged_WaitingKeyViaSecLevelNotActive )
{
   setState_WaitingKeyViaSecLevelNotActive();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSessionChanged, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_KEY_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[1] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evKeyTimeout_WaitingKeyViaSecLevelActiveNoRestriction )
{
   setState_WaitingKeyViaSecLevelActiveNoRestriction();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyTimeout, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_KEY_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[1] );
   EXPECT_STREQ( "SecLevelActiveNoRestriction", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSessionChanged_WaitingKeyViaSecLevelActiveNoRestriction )
{
   setState_WaitingKeyViaSecLevelActiveNoRestriction();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSessionChanged, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_KEY_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[1] );
   EXPECT_STREQ( "SecLevelActiveNoRestriction", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evKeyTimeout_WaitingKeyViaSecLevelActiveRestrictedToSession )
{
   setState_WaitingKeyViaSecLevelActiveRestrictedToSession();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyTimeout, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_KEY_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[1] );
   EXPECT_STREQ( "SecLevelActiveRestrictedToSession", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSessionChanged_WaitingKeyViaSecLevelActiveRestrictedToSession )
{
   setState_WaitingKeyViaSecLevelActiveRestrictedToSession();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSessionChanged, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_STOP_KEY_TIMER, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[1] );
   EXPECT_STREQ( "SecLevelActiveRestrictedToSession", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivationFailed_WaitingForKey )
{
   setState_WaitingForKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivationFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
}

TEST_F( UTSecurityLevelFSM, evCancel_WaitingForKey )
{
   setState_WaitingForKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCancel, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCancellationConfirmed_WaitingForKey )
{
   setState_WaitingForKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCancellationConfirmed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
}

///////////////////////////////////////////////////////////////////////////////
//
// Tests in state "EvaluatingKey"
//
////////////////////////////////////////////////////////////////////////////////

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOperationModeUpdateInState_EvaluatingKey )
{
   setState_EvaluatingKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOperationModeUpdate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EvaluatingKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCheckKeyCtrlInState_EvaluatingKey )
{
   setState_EvaluatingKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCheckKeyCtrl, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EvaluatingKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evLockTimeExpiredInState_EvaluatingKey )
{
   setState_EvaluatingKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evLockTimeExpired, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EvaluatingKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evNumOfAttemptsExceededInState_EvaluatingKey )
{
   setState_EvaluatingKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evNumOfAttemptsExceeded, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EvaluatingKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSessionChangedInState_EvaluatingKey )
{
   setState_EvaluatingKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSessionChanged, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EvaluatingKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnSeedAvailableInState_EvaluatingKey )
{
   setState_EvaluatingKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnSeedAvailable, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EvaluatingKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSeedRequestedInState_EvaluatingKey )
{
   setState_EvaluatingKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSeedRequested, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EvaluatingKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evKeyReceivedInState_EvaluatingKey )
{
   setState_EvaluatingKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyReceived, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EvaluatingKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOtherSeedKeyPolicyStarted_EvaluatingKey )
{
   setState_EvaluatingKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOtherSeedKeyPolicyStarted, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[0] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnKeyValidationDone_InState_EvaluatingKey_via_SecLevelNotActive_KeyInvalid )
{
   setState_EvaluatingKeyViaSecLevelNotActive();

   mIsKeyInvalid = true;
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnKeyValidationDone, 0 );
   EXPECT_EQ( 10, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_KEY_INVALID, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_NUMOF_ATTEMPTS_EXCEEDED, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_KEY_INVALID, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_INCREASE_ATTEMPT_COUNTER, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_SAVE_KEY_CONTROL_TO_NVM, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_ERRCODE_INVALID_KEY, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_KEY_NOT_ACCEPTED, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[8] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_FAILED_ACTIVATION, mCallbackSequence[9] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnKeyValidationDone_InState_EvaluatingKey_KeyValid )
{
   setState_EvaluatingKeyViaSecLevelNotActive();

   mIsKeyInvalid        = false;
   mIsSessionControlled = false;
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnKeyValidationDone, 0 );
   EXPECT_EQ( 8, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_KEY_INVALID, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_KEY_INVALID, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_ATTEMPT_COUNTER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_SAVE_KEY_CONTROL_TO_NVM, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_KEY_ACCEPTED, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ACTIVATION, mCallbackSequence[7] );
   EXPECT_STREQ( "SecLevelNotActive", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnKeyValidationDone_InState_EvaluatingKey_KeyValidAndCanceled )
{
   setState_EvaluatingKeyViaSecLevelNotActive();

   mIsKeyInvalid        = false;
   mIsSessionControlled = false;
   mIsCanceled          = true;
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnKeyValidationDone, 0 );
   EXPECT_EQ( 3, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_CONFIRMED, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_ACTION_START_KEY_TIMER, mCallbackSequence[2] );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnKeyValidationDone_InState_EvaluatingKey_via_SecLevelActiveNoRestriction_KeyInvalid )
{
   setState_EvaluatingKeyViaSecLevelActiveNoRestriction();

   mIsKeyInvalid = true;
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnKeyValidationDone, 0 );
   EXPECT_EQ( 10, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_KEY_INVALID, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_NUMOF_ATTEMPTS_EXCEEDED, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_KEY_INVALID, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_INCREASE_ATTEMPT_COUNTER, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_SAVE_KEY_CONTROL_TO_NVM, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_ERRCODE_INVALID_KEY, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_KEY_NOT_ACCEPTED, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[8] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_FAILED_ACTIVATION, mCallbackSequence[9] );
   EXPECT_STREQ( "SecLevelActiveNoRestriction", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnKeyValidationDone_InState_EvaluatingKey_via_SecLevelActiveNoRestriction_KeyInvalidAndNoRemainingAttempts )
{
   setState_EvaluatingKeyViaSecLevelActiveNoRestriction();

   mIsKeyInvalid      = true;
   mIsLockTimerValid  = true;
   mRemainingAttempts = 0U;

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnKeyValidationDone, 0 );
   EXPECT_EQ( 11, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_KEY_INVALID, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_NUMOF_ATTEMPTS_EXCEEDED, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_LOCK_TIMER_VALID, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_INCREASE_ATTEMPT_COUNTER, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_SAVE_KEY_CONTROL_TO_NVM, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_ERRCODE_NUMOF_ATTEMPTS_EXCEEDED, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_KEY_NOT_ACCEPTED, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[8] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_REMAINING_LOCK_TIME, mCallbackSequence[9] );
   EXPECT_EQ( DIA_FSM_ACTION_LOCK, mCallbackSequence[10] );
   EXPECT_STREQ( "SecLevelLocked", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnKeyValidationDone_InState_EvaluatingKey_via_SecLevelActiveNoRestriction_KeyValid )
{
   setState_EvaluatingKeyViaSecLevelActiveNoRestriction();

   mIsKeyInvalid        = false;
   mIsSessionControlled = false;
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnKeyValidationDone, 0 );
   EXPECT_EQ( 8, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_KEY_INVALID, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_KEY_INVALID, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_ATTEMPT_COUNTER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_SAVE_KEY_CONTROL_TO_NVM, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_KEY_ACCEPTED, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ACTIVATION, mCallbackSequence[7] );
   EXPECT_STREQ( "SecLevelActiveNoRestriction", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnKeyValidationDone_InState_EvaluatingKey_via_SecLevelActiveRestrictedToSession_KeyInvalid )
{
   setState_EvaluatingKeyViaSecLevelActiveRestrictedToSession();

   mIsKeyInvalid = true;
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnKeyValidationDone, 0 );
   EXPECT_EQ( 10, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_KEY_INVALID, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_NUMOF_ATTEMPTS_EXCEEDED, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_KEY_INVALID, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_INCREASE_ATTEMPT_COUNTER, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_SAVE_KEY_CONTROL_TO_NVM, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_SET_ERRCODE_INVALID_KEY, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_KEY_NOT_ACCEPTED, mCallbackSequence[7] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[8] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_FAILED_ACTIVATION, mCallbackSequence[9] );
   EXPECT_STREQ( "SecLevelActiveRestrictedToSession", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evOnKeyValidationDone_InState_EvaluatingKey_via_SecLevelActiveRestrictedToSession_KeyValid )
{
   setState_EvaluatingKeyViaSecLevelActiveRestrictedToSession();

   mIsKeyInvalid        = false;
   mIsSessionControlled = false;
   mpFSM->acceptEvent( dia_SecurityLevelFSM::evOnKeyValidationDone, 0 );
   EXPECT_EQ( 8, mTop );
   EXPECT_EQ( DIA_FSM_GUARD_IS_CANCELED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_KEY_INVALID, mCallbackSequence[1] );
   EXPECT_EQ( DIA_FSM_GUARD_IS_KEY_INVALID, mCallbackSequence[2] );
   EXPECT_EQ( DIA_FSM_ACTION_RESET_ATTEMPT_COUNTER, mCallbackSequence[3] );
   EXPECT_EQ( DIA_FSM_ACTION_SAVE_KEY_CONTROL_TO_NVM, mCallbackSequence[4] );
   EXPECT_EQ( DIA_FSM_ACTION_SEND_KEY_ACCEPTED, mCallbackSequence[5] );
   EXPECT_EQ( DIA_FSM_ACTION_INITIALIZE, mCallbackSequence[6] );
   EXPECT_EQ( DIA_FSM_ACTION_HANDLE_ACTIVATION, mCallbackSequence[7] );
   EXPECT_STREQ( "SecLevelActiveRestrictedToSession", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evReset_inState_EvaluatingKey )
{
   setState_EvaluatingKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evReset, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "SecLevelInitialize", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivate_InState_EvaluatingKey )
{
   setState_EvaluatingKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EvaluatingKey", mpFSM->getStateName() );
}


// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evDeactivate_InState_EvaluatingKey )
{
   setState_EvaluatingKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evDeactivate, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EvaluatingKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivationConfirmedInState_EvaluatingKey )
{
   setState_EvaluatingKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivationConfirmed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EvaluatingKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evKeyTimeout_EvaluatingKey )
{
   setState_EvaluatingKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evKeyTimeout, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EvaluatingKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evSessionChanged_EvaluatingKey )
{
   setState_EvaluatingKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evSessionChanged, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EvaluatingKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evActivationFailed_EvaluatingKey )
{
   setState_EvaluatingKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evActivationFailed, 0 );
   EXPECT_EQ( 0, mTop );
   EXPECT_STREQ( "EvaluatingKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCancel_EvaluatingKey )
{
   setState_EvaluatingKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCancel, 0 );
   EXPECT_EQ( 1, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_PROCESSING, mCallbackSequence[0] );
   EXPECT_STREQ( "EvaluatingKey", mpFSM->getStateName() );
}

// ------------------------------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, evCancellationConfirmed_EvaluatingKey )
{
   setState_EvaluatingKey();

   mpFSM->acceptEvent( dia_SecurityLevelFSM::evCancellationConfirmed, 0 );
   EXPECT_EQ( 2, mTop );
   EXPECT_EQ( DIA_FSM_ACTION_CANCEL_CONFIRMED, mCallbackSequence[0] );
   EXPECT_EQ( DIA_FSM_ACTION_START_KEY_TIMER, mCallbackSequence[1] );
   EXPECT_STREQ( "WaitingForKey", mpFSM->getStateName() );
}

// ----------------------------------------------------------------------------------------------------------------- //

TEST_F( UTSecurityLevelFSM, createFsmWithNullptrBehaviour )
{
   dia_SecurityLevelFSM::Fsm* fsm_p { nullptr };

   EXPECT_FALSE( dia_SecurityLevelFSM::Fsm::createFSM( &fsm_p, nullptr ) );
   EXPECT_EQ( nullptr, fsm_p );
}

//-----------------------------------------------------------------------------

TEST_F( UTSecurityLevelFSM, resetFsm )
{
   mpFSM->reset();
}

// ------------------------------------------------------------------------------------------------

} // namespace security

} // namespace dia
