/*!
 * \file       dia_SecurityLevel.cpp
 *
 * \brief      Abstract base class for all kinds of security levels
 *
 * \details    This file contains the definition of the abstract dia_SecurityLevel
 *             base class. It provides basic services common for all types of security
 *             levels using a seed/key mechanism
 *
 * \component  dia_coreplugin_security
 *
 * \ingroup    dia_coreplugin_security
 *
 * \copyright  (c) 2014-2016 Robert Bosch GmbH
 *
 * The reproduction, distribution and utilization of this file as
 * well as the communication of its contents to others without express
 * authorization is prohibited. Offenders will be held liable for the
 * payment of damages. All rights reserved in the event of the grant
 * of a patent, utility model or design.
 */

#ifndef TESTS_VRTE_UT_INCLUDED_DIA_SECURITY_LEVEL__
#define TESTS_VRTE_UT_INCLUDED_DIA_SECURITY_LEVEL__

#include <dia_Lock.h>

#include <dia_Manager.h>
#include <dia_SecurityLevelConfiguration.h>

#include <dia_SecurityLevelFSM.h>

#include <dia_SecurityModule.h>

#include <dia_SecurityTimerClient.h>

#include <dia_core.h>

#include <dia_security.h>

#include <gmock/gmock.h>

#include <map>
#include <vector>

namespace dia {

namespace security {

class SecurityLevelMock
{
public:
   //! default class constructor without implementation to prevent usage
   SecurityLevelMock()
   {
   }

   //! class constructor
   virtual ~SecurityLevelMock()
   {
   }

   MOCK_METHOD2( notifySeedResult, void ( tDiaResult resultCode, const std::vector<uint8_t>& seedValue ) );

   MOCK_METHOD0( notifyCancellationConfirmed, void ( void ) );

   MOCK_METHOD0( initialize, void ( void ) );                                                                                /*implemented by this class*/
   MOCK_METHOD3( acceptEvent, tDiaResult( dia_SecurityLevelFSM::FsmEvent event, void* pArg, tDiaResult initialErrorCode ) ); /*implemented by this class*/
   MOCK_METHOD2( acceptEvent, tDiaResult( dia_SecurityLevelFSM::FsmEvent event, void* pArg ) );                              /*implemented by this class*/

   MOCK_METHOD0( initializeSeed, void ( void ) );                                                                            /*implemented by this class*/
   MOCK_METHOD0( loadLockStatus, void ( void ) );                                                                            /*implemented by this class*/
};

class SecurityLevel
   : public SecurityLevelMock,
     public std::enable_shared_from_this<SecurityLevel>
{
public:
   //! default class constructor without implementation to prevent usage
   SecurityLevel() = delete;

   //! class constructor
   SecurityLevel( const std::string& /*name*/, SecurityLevelConfiguration& /*config*/ /*, uint16_t udsID*/ )
   {
      mErrorCode = dia::DIA_SUCCESS;
      mpFSM      = nullptr;
   }

   //! class destructor
   virtual ~SecurityLevel()
   {
   }

   virtual dia::tDiaResult getSeed( void /*std::vector<uint8_t>& seedValue*/ ) = 0;
   virtual void vFsmCalculateSeed( void* /*pArg*/ )                            = 0;

   virtual void vFsmSendSeed( void* /*pArg*/ )
   {
   }

   virtual void vFsmEvaluateOperationMode( void* /*pArg*/ )
   {
   }

   virtual tDiaResult denyKey( std::vector<uint8_t>& /*keyValue*/ )
   {
      return dia::DIA_SUCCESS;
   }

   virtual tDiaResult acceptKey( std::vector<uint8_t>& /*keyValue*/ )
   {
      return dia::DIA_SUCCESS;
   }

   virtual void vOnCancel( void ) = 0;

   virtual void vFsmCancelConfirmed( void* /*pArg*/ )
   {
   }

   virtual void vFsmCancelProcessing( void* /*pArg*/ )
   {
   }

   virtual bool isCanceled( void* /*pArg*/ )
   {
      return false;
   }

   std::vector<uint8_t>       mSeed;
   bool                       mIsPassedKeyValid;
   tDiaResult                 mErrorCode;
   dia_SecurityLevelFSM::Fsm* mpFSM;
};

} // namespace security

} // namespace dia
#endif /* TESTS_VRTE_UT_INCLUDED_DIA_SECURITY_LEVEL__ */
