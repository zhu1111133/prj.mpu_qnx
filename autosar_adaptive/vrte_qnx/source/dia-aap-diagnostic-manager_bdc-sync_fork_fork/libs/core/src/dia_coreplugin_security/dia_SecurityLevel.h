/*!
 * \file
 *
 * \brief      Abstract base class for all kinds of security levels
 *
 * \details    This file contains the definition of the abstract dia_SecurityLevel
 *             base class. It provides basic services common for all types of security
 *             levels using a seed/key mechanism
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security
 *
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_SECURITY_LEVEL__
#define __INCLUDED_DIA_SECURITY_LEVEL__

#include <map>
#include <vector>

#include <dia_core.h>
#include <dia_Manager.h>
#include <dia_Lock.h>
#include <dia_security.h>
#include <dia_SecurityLevelConfiguration.h>
#include <dia_SecurityModule.h>
#include <dia_SecurityTimerClient.h>
#include <dia_SecurityLevelFSM.h>
#include <dia_IValidationResultListener.h>
#include <dia_IPersistentObject.h>

namespace dia {

namespace ukernel {

class Message;

} // namespace ukernel

namespace security {

// forward declarations
//class SecurityModule;

/**
 * \class   dia_SecurityLevel
 *
 * \brief   This class is responsible for controlling the number of engines existing
 *          in the diagnosis application
 *
 * \ingroup diaCoreSecurity
 */

class SecurityLevel
   : public ukernel::Manager<SecurityModule, UID>,
     public std::enable_shared_from_this<SecurityLevel>,
     public SecurityTimerClient,
     protected dia_SecurityLevelFSM::FsmBehaviour,
     public persistence::IPersistentObject
{
   friend class SecurityManager;

   DECL_DELETED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( SecurityLevel );

public:
   //! default class constructor without implementation to prevent usage
   SecurityLevel( void ) = delete;

   //! class constructor
   SecurityLevel( const std::string& f_name, SecurityLevelConfiguration& f_config /*, uint16_t f_udsID*/ );

   //! class destructor
   ~SecurityLevel() override;

   //! initialize the seed
   virtual void initialize( void );

   //! Used externally eg :in service handler to check if seed was already requested
   virtual bool wasSeedAlreadyRequested() const
   {
      return mWasSeedRequested;
   }

   //! returns the calculated "logical" security level from the getSeed / sendKey subfunction id
   virtual uint8_t getSecurityLevelValue() const
   {
      return static_cast<uint8_t>( mConfig.getAccessTypeKey() / 2U );
   }

   //! return status of the given security level
   virtual SecurityLevelStatus getStatus( void ) const;

   //! method used to retrieve the seed value
   virtual tDiaResult getSeed( void /*std::vector<uint8_t>& seedValue*/ ) = 0;

   //! method used to deliver a key
   virtual tDiaResult acceptKey( std::vector<uint8_t>& keyValue, const std::shared_ptr<ukernel::Message>& f_message_sp = nullptr ) = 0;

   //! method used if a key was denied in an early stage (e.G. key size does not fit)
   virtual tDiaResult denyKey( std::vector<uint8_t>& keyValue );

   //! \brief method used to cancelling the request
   //!
   //! \details called when cancelling the request
   virtual void vOnCancel( void ) = 0;

   //! install a signal handler
   virtual tDiaResult addSecurityModule( std::shared_ptr<SecurityModule> f_secModule_sp );

   //! install a signal handler
   virtual tDiaResult removeSecurityModule( UID f_moduleID );

   //! method called by the timer after a timer tick (resolution 1s)
   bool onSecurityTimerTick( void ) override;

   virtual tDiaResult lock( void );
   virtual tDiaResult unlock( void );

   //! return the number of invalid keys received by this security level
   virtual uint32_t getInvalidKeyCounter( void ) const
   {
      return mInvalidKeyCounter;
   }

   //! called by the session control object to notify about a session change
   virtual void onSessionChange( uint8_t f_newSession, uint8_t f_oldSession );

   void onInvalidRequest();

   //! get configuration of security level
   const SecurityLevelConfiguration& getConfiguration( void ) const
   {
      return mConfig;
   }

   bool isActive( void ) const
   {
      return( SecurityLevelStatus::ACTIVE == mStatus );
   }

   //! called by SecurityManager to notify that a seed key policy was started
   virtual void onSeedKeyPolicyStarted( SecurityLevel const& f_level );

   //! called by SecurityManager to notify that a security level was unlocked
   virtual void onSecurityLevelActivated( SecurityLevel const& f_level );

   //! called by SecurityManager to notify that a key was received
   virtual void onKeyReceived( SecurityLevel const& f_level, std::vector<uint8_t>& f_keyValue );

   //! deserialize the persistent data (i.e. mInvalidKeyCounter)
   std::vector<uint8_t>::iterator load( std::vector<uint8_t>& f_source, std::vector<uint8_t>::iterator f_it ) override;

   //! serialize the persistent data (i.e. mInvalidKeyCounter)
   void save( std::vector<uint8_t>& f_db ) override;

   //! returns the current state name
   virtual const char* getStateName() const
   {
      if( nullptr != mpFSM )
      {
         return mpFSM->getStateName();
      }

      return "N/A";
   }

   //! dump content into trace
   void dump() const
   {
      DIA_TR_VRB( "Dump of SecurityLevel '%s'", getName().c_str() );
      DIA_TR_VRB( "Current state = '%s'", getStateName() );
      DIA_TR_VRB( "mIsRequestInvalid = %d", mIsRequestInvalid );
   }

   //! set message (needed e.g. for MetaData access)
   void setMessage( const std::shared_ptr<ukernel::Message>& f_message_sp )
   {
      DIA_TR_SCOPE();
      m_message_sp = f_message_sp;
   }

   //! get message
   std::shared_ptr<ukernel::Message> getMessage() const
   {
      return m_message_sp;
   }

protected:
   virtual tDiaResult activate( void );
   virtual tDiaResult deactivate( SecurityLockLevelID f_lockLevelID );

   // initialize the seed
   virtual void initializeSeed( void );

   virtual void notifySeedResult( tDiaResult f_resultCode, const std::vector<uint8_t>& f_seedValue );
   virtual void notifyKeyValidationResult( tDiaResult f_resultCode ) const;

   //! \brief method used to notify the cancellation confirmation
   //!
   //! \details called when notify the cancellation confirmation
   virtual void notifyCancellationConfirmed( void ) const;

   virtual tDiaResult acceptEvent( dia_SecurityLevelFSM::FsmEvent f_event, void* f_arg_p, tDiaResult f_initialErrorCode = DIA_E_NO_ERROR );   //lint !e1735: checked that default param is equal to sub class default param
   virtual tDiaResult acceptEventWithoutErrorInitialization( dia_SecurityLevelFSM::FsmEvent f_event, void* f_arg_p );

   //! load the lock status of the security level
   virtual void loadLockStatus( void )
   {
   }

   virtual tDiaResult saveLockStatus( UID /*f_uid*/ ) const
   {
      return DIA_SUCCESS;
   }

   virtual bool isEnabled( void ) const
   {
      return( !mIsDisabled );
   }

   bool isMaxFailedAttemptsReached() const
   {
      return( 0U >= mRemainingAttempts );
   }

   //
   // FSM methods
   //
   void vFsmActivate( void* pArg ) override;
   void vFsmActivateAtStartup( void* pArg ) override;

   // RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
   void vFsmCalculateSeed( void* /*pArg*/ ) override
   {
   }

   void vFsmCancelConfirmed( void* pArg ) override;
   void vFsmCancelProcessing( void* pArg ) override;

   void vFsmDeactivate( void* pArg ) override;

   // RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
   void vFsmEvaluateOperationMode( void* /*pArg*/ ) override
   {
   }

   void vFsmHandleActivation( void* pArg ) override;
   void vFsmHandleFailedActivation( void* pArg ) override;
   void vFsmInitialize( void* pArg ) override;
   void vFsmIncreaseAttemptCounter( void* pArg ) override;
   void vFsmInitializeSecurityLevel( void* pArg ) override;

   // RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
   void vFsmInitializeSeedAndKeyPolicy( void* /*pArg*/ ) override
   {
      mWasSeedRequested = false;
   }

   void vFsmLock( void* pArg ) override;
   void vFsmResetAttemptCounter( void* pArg ) override;

   void vFsmSaveKeyCtrlToNvm( void* pArg ) override;

   void vFsmCopyKeyCtrlFromNvm( void* pArg ) override;

   void vFsmSendKeyAccepted( void* pArg ) override;
   void vFsmSendKeyNotAccepted( void* pArg ) override;

   // RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
   void vFsmSendSeed( void* /*pArg*/ ) override
   {
      mWasSeedRequested = true;
   }

   void vFsmSendSeedWhenActive( void* pArg ) override;
   void vFsmSetErrCode_InvalidKey( void* pArg ) override;
   void vFsmSetErrCode_InvalidLevel( void* pArg ) override;
   void vFsmSetErrCode_NumOfAttemptsExceeded( void* pArg ) override;
   void vFsmSetErrCode_RequestSequence( void* pArg ) override;
   void vFsmSetErrCode_RequiredTimeDelayNotExpired( void* pArg ) override;
   void vFsmSetRemainingLockTime( void* pArg ) override;
   void vFsmSetRemainingLockTimeOnBoot( void* pArg ) override;
   void vFsmSimulateCalcSeed( void* pArg ) override;

   void vFsmSimulateKeyAccepted( void* pArg ) override
   {
      vFsmSendKeyAccepted( pArg );
   }

   void vFsmSimulateSeedResponse( void* pArg ) override
   {
      vFsmSendSeed( pArg );
   }

   // RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
   void vFsmStartKeyTimer( void* /*pArg*/ ) override
   {
   }

   // RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
   void vFsmStopKeyTimer( void* /*pArg*/ ) override
   {
   }

   void vFsmUnlock( void* pArg ) override;

   // RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
   void vFsmValidateKey( void* /*pArg*/ ) override
   {
   }

   // FSM guards
   bool isCanceled( void* pArg ) override;
   bool isKeyInvalid( void* pArg ) override;
   bool isNumOfAttemptsReached( void* pArg ) override;
   bool isLevelInvalid( void* pArg ) override;
   bool isRequestInvalid( void* pArg ) override;
   bool isLockTimerValid( void* pArg ) override;
   bool isLockOnBootTimerValid( void* pArg ) override;

   // RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
   bool isSessionControlled( void* /*pArg*/ ) override
   {
      return mIsLevelUnderSessionControl;
   }

   // RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
   bool isSimulationEnabled( void* /*pArg*/ ) override
   {
      return mIsDisabled;
   }

   // RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
   bool needToRunSeedKeyPolicy( void* /*pArg*/ ) override
   {
      return( ( SecurityLevelStatus::ACTIVE != mStatus ) && mNeedToRunSeedKeyPolicy );
   }

   // RULECHECKER_comment(1, 1, check_parameter_name_match, "pArg is not used here, see PWI #27098", false);
   bool wasSeedRequested( void* /*pArg*/ ) override
   {
      return mWasSeedRequested;
   }

protected:
   //! security level configuration
   SecurityLevelConfiguration& mConfig; //lint !e1725: a reference is intended here. potential problem is resolved by blocking copy construction and assignment for this class
   //! security status of this level
   SecurityLevelStatus mStatus;
   //! this flag indicates whether the level is disabled by configuration
   bool mIsDisabled;
   //! this flag indicates whether the seed was already requested by the client
   bool mWasSeedRequested;
   //! this flag indicates if the data of mSeed is valid
   bool mIsSeedValid;
   //! this flag indicates whether the security level works in simulation or not
   bool mIsLevelUnderSessionControl;
   //! this flag indicates whether the security level works in simulation or not
   bool mIsSimulationEnabled;
   //! this flag indicates that the seed and key based mechanism shall be started when a seed request is received
   bool mNeedToRunSeedKeyPolicy;
   //! vector to store the generated seed
   std::vector<uint8_t> mSeed;

   //! the lock state indicates if the security level is locked or not
   bool mLockState;

   //! flag used to indicate if the passed key matches or not
   bool mIsPassedKeyValid;
   //! flag used to indicate the validation result
   bool mIsRequestInvalid;

   //! remaining attempts to access the security level
   uint32_t mRemainingAttempts;
   //! remaining locking time in seconds if the security level is locked
   uint32_t mRemainingLockTime;
   //! error information for an action is reported in the following variable
   tDiaResult mErrorCode;
   //! number of invalid keys received by this security level
   uint32_t mInvalidKeyCounter;

   //! pointer to the FSM object
   dia_SecurityLevelFSM::Fsm* mpFSM;

   // synchronization lock object.
   ukernel::Lock mSyncObj;

   std::shared_ptr<ukernel::Message> m_message_sp { nullptr };
};

} // namespace security

} // namespace dia
#endif
