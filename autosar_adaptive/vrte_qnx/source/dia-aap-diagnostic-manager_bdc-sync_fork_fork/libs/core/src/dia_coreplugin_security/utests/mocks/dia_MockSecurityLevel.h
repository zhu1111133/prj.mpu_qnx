/*!
 * \file
 *
 * \brief      Mock for dia_SecurityLevel class
 *
 * \details    Mock for dia_SecurityLevel class
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_security_UT
 *
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef DIA_MOCKSECURITYLEVEL_H_
#define DIA_MOCKSECURITYLEVEL_H_

#include "gmock/gmock.h"  // Brings in Google Mock.
#include <dia_SecurityLevel.h>
#include <dia_SecurityModule.h>

namespace dia {

namespace security {

class MockSecurityLevel
   : public SecurityLevel
{
public:
   //MockSecurityLevel ( void ) {}
   MockSecurityLevel( const char* name, SecurityLevelConfiguration& config /*, uint16_t udsID*/ )
      : SecurityLevel( name, config /*,udsID*/ )
   {
   }

   virtual ~MockSecurityLevel()
   {
   }

   void mock_setSecurityLevelStatus( SecurityLevelStatus status )
   {
      mStatus = status;
   }

   MOCK_METHOD0( initialize, void() );
   MOCK_CONST_METHOD0( wasSeedAlreadyRequested, bool() );
   MOCK_METHOD0( getSeed, tDiaResult( /*std::vector<uint8_t>& seedValue*/ ) );
   MOCK_METHOD2( acceptKey, tDiaResult( std::vector<uint8_t>& keyValue, const std::shared_ptr<ukernel::Message>& f_message_sp ) );
   MOCK_METHOD1( addSecurityModule, tDiaResult( SecurityModule * pSecModule ) );
   MOCK_METHOD1( removeSecurityModule, tDiaResult( UID moduleID ) );
   MOCK_METHOD0( vOnSecurityTimerTick, bool() );
   MOCK_METHOD0( lock, tDiaResult() );
   MOCK_METHOD0( unlock, tDiaResult() );
   MOCK_CONST_METHOD0( getInvalidKeyCounter, uint32_t() );
   MOCK_CONST_METHOD0( getStatus, SecurityLevelStatus() );
   MOCK_METHOD0( loadConfiguration, tDiaResult() );
   MOCK_METHOD0( activate, tDiaResult() );
   MOCK_METHOD1( deactivate, tDiaResult( SecurityLockLevelID lockLevelID ) );
   MOCK_METHOD0( initializeSeed, void() );
   MOCK_METHOD0( vOnCancel, void() );

   MOCK_METHOD1( vFsmActivate, void ( void* pArg ) );
   MOCK_METHOD1( vFsmActivateAtStartup, void ( void* pArg ) );
   MOCK_METHOD1( vFsmCalculateSeed, void ( void* pArg ) );
   MOCK_METHOD1( vFsmCancelConfirmed, void ( void* pArg ) );
   MOCK_METHOD1( vFsmCancelProcessing, void ( void* pArg ) );
   MOCK_METHOD1( vFsmCopyKeyCtrlFromNvm, void ( void* pArg ) );
   MOCK_METHOD1( vFsmDeactivate, void ( void* pArg ) );
   MOCK_METHOD1( vFsmEvaluateOperationMode, void ( void* pArg ) );
   MOCK_METHOD1( vFsmIncreaseAttemptCounter, void (void* pArg) );
   MOCK_METHOD1( vFsmInitializeSecurityLevel, void (void* pArg) );
   MOCK_METHOD1( vFsmInitializeSeedAndKeyPolicy, void ( void* pArg ) );
   MOCK_METHOD1( vFsmResetAttemptCounter, void (void* pArg) );
   MOCK_METHOD1( vFsmLock, void (void* pArg) );
   MOCK_METHOD1( vFsmSaveKeyCtrlToNvm, void ( void* pArg ) );
   MOCK_METHOD1( vFsmSendKeyAccepted, void ( void* pArg ) );
   MOCK_METHOD1( vFsmSendKeyNotAccepted, void ( void* pArg ) );
   MOCK_METHOD1( vFsmSendSeed, void ( void* pArg ) );
   MOCK_METHOD1( vFsmSendSeedWhenActive, void ( void* pArg ) );
   MOCK_METHOD1( vFsmSetErrCode_InvalidKey, void ( void* pArg ) );
   MOCK_METHOD1( vFsmSetErrCode_InvalidLevel, void ( void* pArg ) );
   MOCK_METHOD1( vFsmSetErrCode_NumOfAttemptsExceeded, void ( void* pArg ) );
   MOCK_METHOD1( vFsmSetErrCode_RequestSequence, void ( void* pArg ) );
   MOCK_METHOD1( vFsmSetErrCode_RequiredTimeDelayNotExpired, void ( void* pArg ) );
   MOCK_METHOD1( vFsmSetRemainingLockTime, void ( void* pArg ) );
   MOCK_METHOD1( vFsmSimulateCalcSeed, void ( void* pArg ) );
   MOCK_METHOD1( vFsmSimulateKeyAccepted, void ( void* pArg ) );
   MOCK_METHOD1( vFsmSimulateSeedResponse, void ( void* pArg ) );
   MOCK_METHOD1( vFsmStartKeyTimer, void ( void* pArg ) );
   MOCK_METHOD1( vFsmStopKeyTimer, void ( void* pArg ) );
   MOCK_METHOD1( vFsmUnlock, void ( void* pArg ) );
   MOCK_METHOD1( vFsmValidateKey, void ( void* pArg ) );

   MOCK_METHOD1( isCanceled, bool ( void* pArg ) );
   MOCK_METHOD1( isKeyInvalid, bool ( void* pArg ) );
   MOCK_METHOD1( isNumOfAttemptsReached, bool (void* pArg) );
   MOCK_METHOD1( isLevelInvalid, bool ( void* pArg ) );
   MOCK_METHOD1( isRequestInvalid, bool ( void* pArg ) );
   MOCK_METHOD1( isLockRequired, bool ( void* pArg ) );
   MOCK_METHOD1( isSessionControlled, bool ( void* pArg ) );
   MOCK_METHOD1( isSimulationEnabled, bool ( void* pArg ) );
   MOCK_METHOD1( needToRunSeedKeyPolicy, bool ( void* pArg ) );
   MOCK_METHOD1( wasSeedRequested, bool ( void* pArg ) );

   MOCK_METHOD1( onSeedKeyPolicyStarted, void ( SecurityLevel const& f_level ) );
   MOCK_METHOD1( onSecurityLevelActivated, void ( SecurityLevel const& f_level ) );
};

} // namespace security

} // namespace dia
#endif /* DIA_MOCKSECURITYLEVEL_H_ */
