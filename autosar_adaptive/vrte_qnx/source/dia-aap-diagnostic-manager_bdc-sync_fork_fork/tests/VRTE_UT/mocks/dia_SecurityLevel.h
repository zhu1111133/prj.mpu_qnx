//! @copyright 2019-2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

#ifndef __INCLUDED_DIA_SECURITY_LEVEL__
#define __INCLUDED_DIA_SECURITY_LEVEL__

#include <dia_SecurityLevelConfiguration.h>
#include "dia_security.h"
#include "gmock/gmock.h"

namespace dia {

namespace security {

namespace dia_SecurityLevelFSM {

enum FsmEvent
{
   evUnknown = 0,
   evActivate,
   evActivationConfirmed,
   evActivationFailed,
   evCheckKeyCtrl,
   evDeactivate,
   evKeyReceived,
   evKeyTimeout,
   evLockTimeExpired,
   evNumOfAttemptsExceeded,
   evOnKeyValidationDone,
   evOnSeedAvailable,
   evOperationModeUpdate,
   evReset,
   evSeedRequested,
   evSessionChanged,
   evCount
};

class Fsm
{
public:
   void acceptEvent( FsmEvent, void* )
   {
   };
};

}

class SecurityLevel
{
public:
   //SecurityLevel ( void ) = delete;
   SecurityLevel( const std::string&, SecurityLevelConfiguration& config /*, uint16_t udsID*/ )
      : mNeedToRunSeedKeyPolicy{ false },
        mIsPassedKeyValid{ false },
        mRemainingAttempts{ 3 },
        mpFSM{ nullptr },
        mErrorCode{ DIA_FAILED },
        mConfig{ config }
   {
   };
   virtual ~SecurityLevel()
   {
   };

   MOCK_METHOD( std::shared_ptr<ukernel::Message>, getMessage, ( ), ( const ) );

   virtual tDiaResult getSeed( void /*std::vector<uint8_t>& seedValue*/ )                                              = 0;
   virtual tDiaResult acceptKey( std::vector<uint8_t>& keyValue, const std::shared_ptr<ukernel::Message>& f_message_sp = nullptr ) = 0;

   virtual tDiaResult denyKey( std::vector<uint8_t>& )
   {
      return DIA_SUCCESS;
   };
   virtual void onSeed( const std::vector<uint8_t>& seedData ) = 0;
   virtual void onKeyValidationResult( tDiaResult retCode )    = 0;

   virtual void initializeSeed( void )
   {
   };
   virtual void loadLockStatus( void )
   {
   };
   virtual void initialize( void )
   {
   };

   virtual void vFsmEvaluateOperationMode( void* /*pArg*/ ) = 0;
   virtual void vFsmSendSeed( void* pArg )                  = 0;

   virtual void vFsmCalculateSeed( void* /*pArg*/ )
   {
   };
   virtual tDiaResult acceptEvent( dia_SecurityLevelFSM::FsmEvent event, void* pArg )
   {
      return acceptEvent( event, pArg, DIA_FAILED );
   };
   MOCK_METHOD3( acceptEvent, tDiaResult( dia_SecurityLevelFSM::FsmEvent event, void* pArg, tDiaResult initialErrorCode ) );
   virtual void notifySeedResult( tDiaResult, const std::vector<uint8_t>& )
   {
   };

   virtual bool isKeyInvalid( void* /*pArg*/ )
   {
      return !mIsPassedKeyValid;
   };

//   //! currently activated security level
//   uint8_t  mActiveLevel;
//   //! key identifier
//   uint16_t mKeyID;
   bool     mNeedToRunSeedKeyPolicy;
   bool     mIsPassedKeyValid;
   uint32_t mRemainingAttempts;

   std::vector<uint8_t>       mSeed;
   dia_SecurityLevelFSM::Fsm* mpFSM;
   tDiaResult                 mErrorCode;

   SecurityLevelConfiguration& mConfig;
};

}

}
#endif /* TEST_VRTE_UT_MOCKS_DIA_SECURITYLEVEL_H_ */
