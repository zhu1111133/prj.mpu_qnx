/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 */

#include <dia_core.h>
#include <dia_Message.h>
#include "dia_MessageBufferUDS.h"
#include "dia_EngineManager.h"
#include "dia_EngineServer.h"
#include "dia_EngineServerConfiguration.h"
#include "dia_NRCGenerator.h"
#include "dia_ServiceHandlerWrapper.h"
#include "dia_ServiceDispatcher.h"
#include "dia_SessionController.h"
#include <dia_InterfaceManager.h>
#include <dia_SecurityManager.h>
#include "dia_EngineUds.h"
#include <dia_Event.h>
#include <dia_ConfigurationManager.h>

#include <dia_ValidatorFactory.h>
#include "dia_ServiceAccessInfo.h"

#include <dia_EngineBodyUDS.h>
#include <dia_EngineFeatureToggle.h>

#include <dia_DummyValidatorAuthentication.h>

namespace dia {

namespace engine {

EngineBodyUDS* EngineBodyUDS::s_instance_p { nullptr };
EngineUds*     EngineBodyUDS::s_engineUds_p { nullptr };

//-----------------------------------------------------------------------------

/**
 * Returns the instance of the singleton EngineBodyUDS.
 * If the singleton is not already existing, it will be generated here.
 * Take care that the singleton is only complete initialized after setting
 * the Engine via call of setEngine(Engine* pEngine). Hence on startup of
 * DiagnosticManager you have to call once getInstance() and setEngine(...)
 * to have a full functional UDS Engine.
 */
EngineBodyUDS* EngineBodyUDS::getInstance()
{
   if( nullptr == s_instance_p )
   {
      DIA_TR_SCOPE();
      s_instance_p = new EngineBodyUDS;
   }

   return s_instance_p;
}

/**
 * Deletes the instance of the singleton EngineBodyUDS.
 */
void EngineBodyUDS::deleteInstance()
{
   if( nullptr != s_instance_p )
   {
      DIA_TR_SCOPE();
      s_engineUds_p = nullptr;
      delete s_instance_p;
      s_instance_p = nullptr;
   }
}

//-----------------------------------------------------------------------------

/**
 * private constructor, can only be used by the the singleton method getInstance()
 **/
EngineBodyUDS::EngineBodyUDS()
   : ukernel::Object(),
     ukernel::Listener(),
     EngineBody(),
     dia_EngineUdsFSM::FsmBehaviour()
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

/**
 * @brief Helper to get the EngineServer pointer.
 *
 * @return EngineServer*
 */
EngineServer* EngineBodyUDS::getEngineServer()
{
   if( ( nullptr != mpEngine ) && mpEngine->isServer() )
   {
      return static_cast<EngineServer*>( mpEngine );
   }

   return nullptr;
}

//-----------------------------------------------------------------------------

/**
 * @brief Helper to get the ServiceDispatcher pointer.
 *
 * @return ServiceDispatcher*
 */
ServiceDispatcher* EngineBodyUDS::getServiceDispatcher()
{
   auto engineServer_p { getEngineServer() };

   if( nullptr == engineServer_p )
   {
      DIA_TR_ERR( "engineServer_p is a nullptr" );

      return nullptr;
   }

   return engineServer_p->getDispatcher();
}

//-----------------------------------------------------------------------------

/**
 * @brief Helper to get the ServiceHandler pointer.
 *
 * @return ServiceHandler*
 */
ServiceHandler*  EngineBodyUDS::getServiceHandler()
{
   auto dispatcher_p { getServiceDispatcher() };

   if( nullptr == dispatcher_p )
   {
      DIA_TR_ERR( "dispatcher_p is a nullptr" );

      return nullptr;
   }

   return dispatcher_p->getServiceHandler();
}

//-----------------------------------------------------------------------------

/**
 * @brief Method for initialization of EngineBodyUDS
 *
 * - creates the session inctance#
 * - installs the trace callbacks
 * - initializes the validator repository
 * - sets the validator callback lambda function
 */
void EngineBodyUDS::vInit()
{
   DIA_TR_SCOPE();
   auto engineMgr_p = engine::getInstanceOfEngineManager();

   if( nullptr != engineMgr_p )
   {
      engineMgr_p->queryEngineUdsServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &s_engineUds_p );
   }
   else
   {
      DIA_TR_WRN( "engineMgr_p is nullptr." );
   }

   // create the state machine object
   if( !( dia_EngineUdsFSM::Fsm::createFSM( &m_fsm_p, this ) ) )
   {
      DIA_TR_WRN( "### STATE MACHINE INITIALIZATION FAILED ###" );

      return;
   }
   DIA_TR_INF( "### Initial State  : %s", m_fsm_p->getStateName() );

   // install trace callbacks
   m_fsm_p->setOnProcessEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "UDS-FSM: process event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_fsm_p->setOnDeferEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "UDS-FSM: defer event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );
   m_fsm_p->setOnTriggerEventCallback(
      []( const std::string& evName, const std::string& stateName )
         {
            DIA_TR_LAMBDA_INF( "UDS-FSM: trigger event \"%s\" in state \"%s\"", evName.c_str(), stateName.c_str() );
         }
      );

   if( FEATURE_DUMMY_VALIDATOR_AUTHENTICATION )
   {
      // Generate a dummy validator authentication which always returns Success.
      // This piece of code must be removed when the real validator authentication will be implemented.
      m_dummyValidatorAuthentication = std::make_shared<IDummyValidatorAuthentication>();
      ukernel::setInterface<IValidatorAuthentication>( m_dummyValidatorAuthentication.get() );
   }

   loadValidatorRepository( FEATURE_SERVICE_IS_SUPPORTED_AUTHENTICATION );

   // set validator callback function used to deliver the validation results for asynchronous validators
   Validator::setValidationResultCallback(
      [this]( tDiaResult resultCode )
         {
            using namespace dia_EngineUdsFSM;

            m_validationResult = resultCode;

            if( DIA_SUCCESS == resultCode )
            {
               ++this->m_validationCounter;
               DIA_TR_LAMBDA_INF( "m_ValidationCounter: %u, m_ValidatorRep.size(): %u", this->m_validationCounter, this->m_validatorRep.size() );

               if( this->m_validationCounter == this->m_validatorRep.size() )
               {
                  this->setIsRequestValidationComplete( true );
               }
            }
            auto event = ( DIA_SUCCESS == resultCode ) ? FsmEvent::evValidationCheckOk : FsmEvent::evValidationCheckNok;
            DIA_TR_LAMBDA_INF( "UDS-FSM: process validation event \"%s\" in state \"%s\"", dia_EngineUdsFSM::getEventName( event ), this->m_fsm_p->getStateName() );
            this->vAcceptEvent( event );
         }
      );
}

//-----------------------------------------------------------------------------

/**
 * @brief Destroy the Engine Body UDS::EngineBodyUDS object
 */
EngineBodyUDS::~EngineBodyUDS()
{
   DIA_TR_SCOPE();

   delete m_fsm_p;
   m_fsm_p = nullptr;
}

//-----------------------------------------------------------------------------

/**
 * @brief Initialize the validator repository.
 *
 * The composite validators corresponds to the figures of ISO 14229-1:2020(E).
 */
void EngineBodyUDS::loadValidatorRepository( bool const f_serviceIsSupported_Authentication )
{
   DIA_TR_SCOPE();

   auto engineServer_p { getEngineServer() };

   if( nullptr == engineServer_p )
   {
      DIA_TR_FAT( "engineServer_p is nullptr" );

      return;
   }

   bool isPermissionCheckManufacturerOn { false };
   bool isPermissionCheckSupplierOn { false };

   //The ECUCFG config values loaded in ServerConfig is fetched here
   isPermissionCheckManufacturerOn = engineServer_p->getServerConfiguration().getManufacturerPermissionCheckValue();
   isPermissionCheckSupplierOn     = engineServer_p->getServerConfiguration().getSupplierPermissionCheckValue();
   DIA_TR_INF( " Updating Manufacturer :%u  and supplier: %u check values", isPermissionCheckManufacturerOn, isPermissionCheckSupplierOn );

   // figure 5 of ISO 14229-1:2020(E) - General Server Response
   // figure 5 consists by 2 different composite validators due to asynchronous handling of manufacturer and supplier validation
   auto validatorGeneralServerResponseBehaviour = ValidatorFactory::getCompositeValidatorGeneralServerResponseBehaviour_part1( isPermissionCheckManufacturerOn );

   if( validatorGeneralServerResponseBehaviour )
   {
      m_validatorRep.push_back( validatorGeneralServerResponseBehaviour );
   }
   auto validatorGeneralServerResponseBehaviourSubFunction = ValidatorFactory::getCompositeValidatorGeneralServerResponseBehaviour_part2( isPermissionCheckSupplierOn, f_serviceIsSupported_Authentication );

   if( validatorGeneralServerResponseBehaviourSubFunction )
   {
      m_validatorRep.push_back( validatorGeneralServerResponseBehaviourSubFunction );
   }

   // figure 6 of ISO 14229-1:2020(E) - General Server Response With Subfunction
   auto validatorGeneralServerResponseWithSubfunctionBehaviour = ValidatorFactory::getCompositeValidatorGeneralServerResponseWithSubfunctionBehaviour( isPermissionCheckManufacturerOn, isPermissionCheckSupplierOn, f_serviceIsSupported_Authentication );

   if( validatorGeneralServerResponseWithSubfunctionBehaviour )
   {
      m_validatorRep.push_back( validatorGeneralServerResponseWithSubfunctionBehaviour );
   }

   // figure 20 of ISO 14229-1:2020(E) - ReadDataByIdentifier
   auto validatorReadDataByIdentifier = ValidatorFactory::getCompositeValidatorReadDataByIdentifier( isPermissionCheckManufacturerOn, isPermissionCheckSupplierOn, f_serviceIsSupported_Authentication );

   if( validatorReadDataByIdentifier )
   {
      m_validatorRep.push_back( validatorReadDataByIdentifier );
   }

   // figure 26 of ISO 14229-1:2020(E) - WriteDataByIdentifier
   auto validatorWriteDataByIdentifier = ValidatorFactory::getCompositeValidatorWriteDataByIdentifier( isPermissionCheckManufacturerOn, isPermissionCheckSupplierOn, f_serviceIsSupported_Authentication );

   if( validatorWriteDataByIdentifier )
   {
      m_validatorRep.push_back( validatorWriteDataByIdentifier );
   }

   // figure 30 of ISO 14229-1:2020(E) - RoutineControl
   auto validatorRoutineControl = ValidatorFactory::getCompositeValidatorRoutineControl( isPermissionCheckManufacturerOn, isPermissionCheckSupplierOn, f_serviceIsSupported_Authentication );

   if( validatorRoutineControl )
   {
      m_validatorRep.push_back( validatorRoutineControl );
   }
   traceValidatorRepository();
}

/**
 * @brief Dumps the content of the validator repository into the trace file.
 *
 * - uses level debug
 */
void EngineBodyUDS::traceValidatorRepository()
{
   if( !m_validatorRep.empty() )
   {
      DIA_TR_INF( "Validator Repository Loaded" );

      for( auto validatorRepIter = m_validatorRep.begin(); validatorRepIter != m_validatorRep.end(); ++validatorRepIter )
      {
         DIA_TR_INF( "Validator Repository : %p ", validatorRepIter );
      }
   }
   else
   {
      DIA_TR_ERR( "Validator Repository empty" );
   }
}

//-----------------------------------------------------------------------------

/**
 * @brief Deletes all events from member m_eventsToDelete.
 */
void EngineBodyUDS::deleteEvents()
{
   for( auto e : m_eventsToDelete )
   {
      delete e;
      e = nullptr;
   }
   m_eventsToDelete.clear();
}

//-----------------------------------------------------------------------------

bool EngineBodyUDS::bFsmIsCanceled( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "value = %d", m_isCanceled );

   return m_isCanceled;
}

//-----------------------------------------------------------------------------

bool EngineBodyUDS::bFsmIsServiceAccepted( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "value = %d", m_isRequestAccepted );

   return m_isRequestAccepted;
}

//-----------------------------------------------------------------------------

bool EngineBodyUDS::bFsmIsServiceInternal( void* /* pArg */ )
{
   if( nullptr == s_engineUds_p )
   {
      DIA_TR_ERR( "mpSession is nullptr" );

      return false;
   }
   bool const isRequestInternal { s_engineUds_p->oDiagMsgBuffer().isRequestInternal() };

   DIA_TR_INF( "value = %d", isRequestInternal );

   return isRequestInternal;
}

//-----------------------------------------------------------------------------

bool EngineBodyUDS::bFsmIsValidationComplete( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "value = %d", m_isRequestValidationComplete );

   return m_isRequestValidationComplete;
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmNopAction( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmPrepareProcessing( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( nullptr != s_engineUds_p )
   {
      s_engineUds_p->vLookupSrvcHandler();
   }
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmCleanupProcessing( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( nullptr == s_engineUds_p )
   {
      DIA_TR_ERR( "mpSession is a nullptr" );

      return;
   }

   auto dispatcher_p { getServiceDispatcher() };

   if( nullptr == dispatcher_p )
   {
      DIA_TR_ERR( "dispatcher_p is a nullptr" );

      return;
   }
   (void) dispatcher_p->resetServiceHandler();
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmStartProcessingTimer( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( nullptr == s_engineUds_p )
   {
      DIA_TR_ERR( "s_engineUds_p is a nullptr" );

      return;
   }

   auto serviceHandler_p { getServiceHandler() };

   if( nullptr == serviceHandler_p )
   {
      DIA_TR_ERR( "serviceHandler_p is a nullptr" );

      return;
   }

   // setup the timer object
   if( DIA_SUCCESS != s_engineUds_p->restartTimer( serviceHandler_p->getProcessingTimeoutValue() ) )
   {
      DIA_TR_ERR( "restart timer failed" );
   }
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmStopProcessingTimer( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( nullptr == s_engineUds_p )
   {
      DIA_TR_ERR( "s_engineUds_p is a nullptr" );

      return;
   }

   if( DIA_FAILED == s_engineUds_p->stopTimer() )
   {
      DIA_TR_ERR( "stop timer failed" );
   }
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmStartProcessing( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   // forward the diagnosis request to the handler
   DIA_TR_INF( "About to call service handler method --- vOnReqRx()" );

   if( nullptr == s_engineUds_p )
   {
      DIA_TR_ERR( "mpSession is a nullptr" );

      return;
   }

   auto dispatcher_p { getServiceDispatcher() };

   if( nullptr == dispatcher_p )
   {
      DIA_TR_ERR( "dispatcher_p is a nullptr" );

      return;
   }

   dispatcher_p->vProcessRequest( s_engineUds_p->getInstanceId() );
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmProcessingTimeout( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( nullptr == s_engineUds_p )
   {
      DIA_TR_ERR( "mpSession is a nullptr" );

      return;
   }

   auto serviceHandler_p { getServiceHandler() };

   if( nullptr == serviceHandler_p )
   {
      DIA_TR_ERR( "serviceHandler_p is a nullptr" );

      return;
   }

   serviceHandler_p->vOnCancel();
   serviceHandler_p->vOnTimeout();

   //In case of processing timer timeout, store the confirmation status
   s_engineUds_p->oDiagMsgBuffer().setConfirmationStatusType( MessageBufferUDS::enConfirmationStatusType::EN_RES_NO_PROCESSING );
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmCancelProcessing( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   m_isCanceled = true;

   if( nullptr == s_engineUds_p )
   {
      DIA_TR_ERR( "s_engineUds_p is a nullptr" );

      return;
   }

   auto serviceHandler_p { getServiceHandler() };

   if( nullptr == serviceHandler_p )
   {
      DIA_TR_ERR( "serviceHandler_p is a nullptr" );

      return;
   }

   serviceHandler_p->vOnCancel();

   //In case of cancellation of processing, store the confirmation status
   s_engineUds_p->oDiagMsgBuffer().setConfirmationStatusType( MessageBufferUDS::enConfirmationStatusType::EN_RES_NO_PROCESSING );
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmIgnoreRequest( void* pArg )
{
   DIA_TR_SCOPE();

   if( nullptr == pArg )
   {
      return;
   }

   ukernel::Event* poEvent = static_cast<ukernel::Event*>( pArg );

   // delete allocated memory for the ignored request
   if( poEvent->getEventID() == ukernel::event::enEvIdReqRx )
   {
      DIA_TR_INF( "--- Received a ReqRx/delete request" );

      EventReqRx* poEventReqRx = reinterpret_cast<EventReqRx*>( poEvent );
      delete poEventReqRx->poMsgBuffer();
      m_eventsToDelete.push_back( poEvent );
      poEventReqRx = nullptr;
      (void) poEventReqRx; // intentionally unused
   }
}

//-----------------------------------------------------------------------------

/*
 * \todo The part which determines pEngine is only necessary to avoid an
 *       ErrorTrace in queryEngineServer() while startup of the whole system
 *       when the engine is still not available. Without avoiding this error
 *       trace the IntegrationTests which scans for error traces while startup/shutdown
 *       phase would fail.
 *       Maybe we have to change the point of calling vFsmInitConversation or the
 *       ErrorTrace in the future.
 */
void EngineBodyUDS::vFsmInitConversation( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( nullptr == s_engineUds_p )
   {
      DIA_TR_ERR( "s_engineUds_p is a nullptr" );

      return;
   }

   auto engineServer_p { getEngineServer() };

   if( nullptr == engineServer_p )
   {
      DIA_TR_ERR( "engineServer_p is a nullptr" );

      return;
   }

   // switch Conversation to inactive but only if we are in default session

   auto activeSession_p { engineServer_p->getActiveSession() };

   if( nullptr == activeSession_p )
   {
      DIA_TR_ERR( "activeSession_p is a nullptr" );

      return;
   }

   if( defsUds::DIA_C_U8_UDS_SESSION_DEFAULT == activeSession_p->getID() )
   {
      std::shared_ptr<Conversation> conversation_sp { s_engineUds_p->getConversation() };

      if( ( nullptr != conversation_sp ) && ( true == conversation_sp->getActivityStatus() ) )
      {
         conversation_sp->setActivityStatus( false );
      }
   }
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmStartConversation( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( nullptr == s_engineUds_p )
   {
      DIA_TR_ERR( "mpSession is nullptr" );

      return;
   }

   // switch Conversation to 'Active' but only if not already in 'Active'
   std::shared_ptr<Conversation> pConversation = s_engineUds_p->getConversation();

   if( nullptr != pConversation )
   {
      if( false == pConversation->getActivityStatus() )
      {
         pConversation->setActivityStatus( true );
      }
   }
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmInitRx( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( nullptr != s_engineUds_p )
   {
      s_engineUds_p->deleteDiagnosisMessageBuffer();

      if( DIA_SUCCESS != s_engineUds_p->stopTimer() )
      {
         DIA_TR_ERR( "stop timer failed" );
      }
   }

   m_isCanceled = false;
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmResetRx( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmSetDiagActive( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmSetDiagInactive( void* /* pArg */ )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

//void EngineBodyUDS::vFsmReemitEvent ( void* pArg )
//{
//   DIA_TR_SCOPE();
//
//   if ( nullptr == pArg )
//   {
//       return;
//   }
//
//   ukernel::Event* poEvent = static_cast<ukernel::Event*>(pArg);
//
//   // delete allocated memory for the ignored request
//   if ( poEvent->getEventID() == DiagSession::enEvIdReqRx )
//   {
//       DIA_TR_INF( "--- Reemit ReqRx request");
//
//       EventReqRx* poEventReqRx = reinterpret_cast<EventReqRx*>(poEvent);
//       mpSession->vEmit(new EventReqRx(poEventReqRx->poMsgBuffer()));
//   }
//}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmStartTests( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

#if defined( VARIANT_S_FTR_ENABLE_FEAT_SET_DIAG_VAG ) || defined( VARIANT_S_FTR_ENABLE_TESTS_ON_DIAG_ACTIVITY )
   dia_TestController* pTestCtrl = getInstanceOfTestController();

   if( nullptr != pTestCtrl )
   {
      DIA_TR_INF( "--- runTests(DIA_EN_TESTCONDITION_DIAGNOSIS_ACTIVATED)" );
      (void) pTestCtrl->runTests( DIA_EN_TESTCONDITION_DIAGNOSIS_ACTIVATED );
   }
#endif
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmAdoptRequest( void* pArg )
{
   DIA_TR_SCOPE();

   if( nullptr == pArg )
   {
      DIA_TR_ERR( "pArg is nullptr" );

      return;
   }

   if( nullptr == s_engineUds_p )
   {
      DIA_TR_ERR( "mpSession is nullptr" );

      return;
   }

   ukernel::Event* poEvent = static_cast<ukernel::Event*>( pArg );

   // delete allocated memory for the ignored request
   if( poEvent->getEventID() == ukernel::event::enEvIdReqRx )
   {
      DIA_TR_INF( "--- Adopting ReqRx request" );

      EventReqRx* poEventReqRx = reinterpret_cast<EventReqRx*>( poEvent );
      tDiaResult  resultCode { s_engineUds_p->setDiagnosisMessageBuffer( *poEventReqRx ) };

      if( resultCode != DIA_SUCCESS )
      {
         DIA_TR_ERR( "##### FAILED TO ADOPT MESSAGE BUFFER OF RECEIVED DIAGNOSIS REQUEST (ERR=0x%08x) #####", resultCode );
      }
      m_eventsToDelete.push_back( poEvent );
      poEvent = nullptr;
      (void) poEvent; // intentionally unused
   }
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmInitValidation( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   //Init these values before stating the validation per request
   m_validatorRepCurrentIndex    = 0;        //VALIDATOR_REPOSITORY_EMPTY; // reset the index value
   m_validationResult            = DIA_SUCCESS;
   m_isRequestAccepted           = false;
   m_isRequestValidationComplete = false;
   m_validationCounter           = 0U;

   // reset all available validation info before validating the new request
   Validator::resetCollectedInformation();

   auto engineServer_p { getEngineServer() };

   if( nullptr == engineServer_p )
   {
      DIA_TR_ERR( "engineServer_p is a nullptr" );

      return;
   }

   Validator::setActiveSession( engineServer_p->getActiveSessionID() );
   Validator::setActiveSessionPtr( engineServer_p->getActiveSession() );

   // store information about the currently unlocked security levels
   std::list<std::shared_ptr<security::SecurityLevel>> activeSecurityLevels;
   security::ISecurityManager*                         pSecMgr { nullptr };

   if( ( DIA_SUCCESS == ukernel::queryInterface<security::ISecurityManager>( &pSecMgr ) ) && ( nullptr != pSecMgr ) )
   {
      DIA_TR_INF( "Processing: queryInterface done." );
      pSecMgr->getActiveLevels( activeSecurityLevels );
   }
   else
   {
      DIA_TR_WRN( "Processing: queryInterface failed." );
   }
   Validator::setActiveSecurityLevels( activeSecurityLevels );

   // store the message to be validated
   Validator::setDiagnosticRequest( s_engineUds_p->oDiagMsgBuffer() );
   tDiaResult errorCodeServiceLevel { DIA_FAILED };

   Validator::setAccessInformationServiceLevel( engineServer_p->getServerConfiguration().getServiceConfiguration( s_engineUds_p->oDiagMsgBuffer().getDataU8( 0 ), engineServer_p->getActiveSessionID(), errorCodeServiceLevel ) );
   Validator::setErrorCodeAccessInfoServiceLevel( errorCodeServiceLevel );
   tDiaResult errorCodeSubFunc { DIA_FAILED };

   Validator::setAccessInformationSubFuncLevel( engineServer_p->getServerConfiguration().getSubFunctionConfiguration( s_engineUds_p->oDiagMsgBuffer(), engineServer_p->getActiveSessionID(), errorCodeSubFunc ) );
   Validator::setErrorCodeAccessInfoSubFuncLevel( errorCodeSubFunc );
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmStartNextValidation( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "m_ValidatorRepCurrentIndex = %d", m_validatorRepCurrentIndex );
   auto index = m_validatorRepCurrentIndex;

   if( !m_validatorRep.empty() && ( m_validatorRepCurrentIndex < static_cast<int8_t>( m_validatorRep.size() ) ) )
   {
      if( nullptr != s_engineUds_p )
      {
         tDiaResult retCode { m_validatorRep[index]->validateMessage( s_engineUds_p->oDiagMsgBuffer() ) };
         ++m_validatorRepCurrentIndex;
         using namespace dia_EngineUdsFSM;

         if( DIA_E_VALIDATION_CAN_BE_STOPPED_AFTER_SUCCESS == retCode )
         {
            ++m_validationCounter;
            setIsRequestValidationComplete( true );
            // most of the validations are synchronous operations
            auto event = FsmEvent::evValidationCheckOk;
            DIA_TR_INF( "UDS-FSM: Validation result of validator \"%s\": DIA_E_VALIDATION_CAN_BE_STOPPED_AFTER_SUCCESS.", m_validatorRep[index]->getName().c_str() );
            vAcceptEvent( event );
         }
         else if( DIA_SUCCESS == retCode )
         {
            ++m_validationCounter;
            DIA_TR_INF( "m_ValidationCounter: %u, m_ValidatorRep.size(): %u", m_validationCounter, m_validatorRep.size() );

            if( m_validatorRep.size() == m_validationCounter )
            {
               setIsRequestValidationComplete( true );
            }
            // most of the validations are synchronous operations
            auto event = FsmEvent::evValidationCheckOk;
            DIA_TR_INF( "UDS-FSM: Validation result of validator \"%s\": OK.", m_validatorRep[index]->getName().c_str() );
            vAcceptEvent( event );
         }
         else if( DIA_E_RESPONSE_PENDING == retCode )
         {
            // some of the validations are asynchronous operations involving IPC and the validation response is not yet available
            DIA_TR_INF( "UDS-FSM: Validation result of validator \"%s\": Waiting for response.", m_validatorRep[index]->getName().c_str() );
         }
         else
         {
            // most of the validations are synchronous operations
            auto event = FsmEvent::evValidationCheckNok;
            m_validationResult = retCode;
            DIA_TR_ERR( "UDS-FSM: Validation result of validator \"%s\": NOK (ERR = 0x%08x).", m_validatorRep[index]->getName().c_str(), m_validationResult );
            vAcceptEvent( event );
         }
      }
   }
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmHandleValidationFailure( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmFinalizeValidation( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( nullptr == s_engineUds_p )
   {
      DIA_TR_ERR( "s_engineUds_p is nullptr" );

      return;
   }

   auto engineServer_p { getEngineServer() };

   if( nullptr == engineServer_p )
   {
      DIA_TR_ERR( "engineServer_p is a nullptr" );

      return;
   }

   auto dispatcher_p { engineServer_p->getDispatcher() };

   if( nullptr == dispatcher_p )
   {
      DIA_TR_ERR( "dispatcher_p is a nullptr" );

      return;
   }

   //! \todo: Validator story: is it correct to send an NRC even if an async validation is pending?
   if( ( !m_isRequestValidationComplete ) || ( m_isRequestValidationComplete && ( !m_isRequestAccepted ) ) )  // when request validation is unsuccessful, generate NRC
   {
      DIA_TR_INF( "Validation of Request unsuccessful" );
      dispatcher_p->setServiceHandler( new ServiceHandlerWrapper( getInstanceOfNRCGenerator( m_validationResult ) ) );
   }
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmValidationTimeout( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( m_validationCounter < static_cast<uint8_t>( m_validatorRep.size() ) )
   {
      //send the timeout info to the current validator object
      m_validatorRep[m_validationCounter]->onTimeout();
   }
   else
   {
      DIA_TR_ERR( "m_validationCounter is out of range." );
   }
   //Update the result of the validation to generate NRC

   m_validationResult = DIA_E_GENERAL_REJECT;

   if( nullptr != s_engineUds_p )
   {
      //when validation timeout set the confirmation status
      s_engineUds_p->oDiagMsgBuffer().setConfirmationStatusType( MessageBufferUDS::enConfirmationStatusType::EN_RES_NO_PROCESSING );
   }
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmCancelValidation( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   m_isCanceled = true;

   if( m_validationCounter < static_cast<uint8_t>( m_validatorRep.size() ) )
   {
      //send the cancel info to the current validator object
      m_validatorRep[m_validationCounter]->onCancel();
   }
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmStartValidationTimer( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( nullptr == s_engineUds_p )
   {
      DIA_TR_ERR( "mpSession is nullptr" );

      return;
   }

   if( DIA_SUCCESS != s_engineUds_p->restartTimerValidationAndConfirmation() )
   {
      DIA_TR_ERR( "restart validation timer failed" );
   }
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmStopValidationTimer( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( nullptr == s_engineUds_p )
   {
      DIA_TR_ERR( "mpSession is nullptr" );

      return;
   }

   if( DIA_SUCCESS != s_engineUds_p->stopTimer() )
   {
      DIA_TR_ERR( "StopValidationTime - setTime() failed" );
   }
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmValidationComplete( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Validation of Request successful" );
   m_isRequestAccepted = true;
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmStartConfirmationTimer( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( nullptr == s_engineUds_p )
   {
      DIA_TR_ERR( "mpSession is nullptr" );

      return;
   }

   if( DIA_SUCCESS != s_engineUds_p->restartTimerWaitConfAndQuit() )
   {
      DIA_TR_ERR( "restart confirmation timer failed" );
   }
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmStopConfirmationTimer( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( nullptr == s_engineUds_p )
   {
      DIA_TR_ERR( "mpSession is nullptr" );

      return;
   }

   // reset the timer object
   const tDiaResult result = s_engineUds_p->stopTimer();

   if( DIA_SUCCESS != result )
   {
      DIA_TR_ERR( "stop confirmation timer failed" );
   }
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmSendResponse( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( nullptr == s_engineUds_p )
   {
      DIA_TR_ERR( "mpSession is nullptr" );

      return;
   }

   // send the confirmation
   s_engineUds_p->oDiagMsgBuffer().vSendResponse();
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmConfirmationReceived( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( nullptr == s_engineUds_p )
   {
      DIA_TR_ERR( "mpSession is nullptr" );

      return;
   }

   // Confirmation of the sent response is obtained here
   MessageBufferUDS& msg = s_engineUds_p->oDiagMsgBuffer();

   msg.onConfirmation( static_cast<uint8_t>( msg.getConfirmationStatusType() ) );
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmConfirmationFailed( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
   DIA_TR_WRN( "No TxConfirmation received --- On EventConfTxNotOk" );
   // When confirmation of a response is not obtained, the postprocessing step is skipped
   // Error handling behavior after the TxConfirm Fail is not defined in the Specs
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmConfirmationTimeout( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   DIA_TR_WRN( "Received event enEvIdTimeout --- Missing EventConfTxOk" );

   if( nullptr == s_engineUds_p )
   {
      DIA_TR_ERR( "mpSession is nullptr" );

      return;
   }

   // Send an event to self so as to come back to ReadyForReqRx state.
   s_engineUds_p->vEmit( new ukernel::EventConfTxNotOk() );

   //when confirmation timer timeouts set the confirmation status
   if( s_engineUds_p->oDiagMsgBuffer().containsNRC() )
   {
      s_engineUds_p->oDiagMsgBuffer().setConfirmationStatusType( MessageBufferUDS::enConfirmationStatusType::EN_RES_NEG_NOK );
   }
   else
   {
      s_engineUds_p->oDiagMsgBuffer().setConfirmationStatusType( MessageBufferUDS::enConfirmationStatusType::EN_RES_POS_NOK );
   }
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vAcceptEvent( ukernel::Event& event )
{
   DIA_TR_SCOPE();
   dia_EngineUdsFSM::FsmEvent eventMap[ukernel::event::enNumberOfEvents] =
   {
      dia_EngineUdsFSM::evUnknown,
      dia_EngineUdsFSM::evTimeout,
      dia_EngineUdsFSM::evReqRx,
      dia_EngineUdsFSM::evResReady,
      dia_EngineUdsFSM::evResReadyAndQuit,
      dia_EngineUdsFSM::evConfTxOk,
      dia_EngineUdsFSM::evConfTxNotOk,
      dia_EngineUdsFSM::evIdle,
      dia_EngineUdsFSM::evIntMsgRx,
      dia_EngineUdsFSM::evCancel,
      dia_EngineUdsFSM::evCancellationConfirmed
   };

   auto const eventId = event.getEventID();

   DIA_TR_INF( "Accept Event Id=%d ('%s'), mapped to dia_EngineUdsFSM-Event %d, ('%s')", eventId, ukernel::event::getEventName( eventId ), eventMap[eventId], dia_EngineUdsFSM::getEventName( eventMap[eventId] ) );

   if( nullptr != m_fsm_p )
   {
      const char* pStateBefore = m_fsm_p->getStateName();

      if( event.getEventID() < ukernel::event::enNumberOfEvents )
      {
         m_fsm_p->acceptEvent( eventMap[eventId], (void*) ( &event ) );
      }
      deleteEvents();
      const char* pStateAfter = m_fsm_p->getStateName();

      if( ( nullptr != pStateBefore ) && ( nullptr != pStateAfter ) )
      {
         DIA_TR_INF( "### State (%s) => (%s)", pStateBefore, pStateAfter );
      }
   }
   else
   {
      DIA_TR_WRN( "### Event Not Accepted. No FSM !!!" );
   }
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vAcceptEvent( dia_EngineUdsFSM::FsmEvent const event )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Accept Event Id=%d ('%s')", event, dia_EngineUdsFSM::getEventName( event ) );

   if( nullptr != m_fsm_p )
   {
      const char* pStateBefore = m_fsm_p->getStateName();
      m_fsm_p->acceptEvent( event, nullptr );
      deleteEvents();
      const char* pStateAfter = m_fsm_p->getStateName();

      if( ( nullptr != pStateBefore ) && ( nullptr != pStateAfter ) )
      {
         DIA_TR_INF( "### State (%s) => (%s)", pStateBefore, pStateAfter );
      }
   }
   else
   {
      DIA_TR_WRN( "### Event Not Accepted. No FSM !!!" );
   }
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmDispatchInternalMsg( void* pArg )
{
   DIA_TR_SCOPE();

   if( nullptr == pArg )
   {
      return;
   }

   ukernel::Event* poEvent = static_cast<ukernel::Event*>( pArg );

   if( poEvent->getEventID() == ukernel::event::enEvIdIntMsgRx )
   {
      ukernel::EventIntMsgRxGeneric* poEventIntMsgRx = static_cast<ukernel::EventIntMsgRxGeneric*>( poEvent );
      (void) poEventIntMsgRx->execute();
      delete poEvent;
   }
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmPostProcessingTimeout( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   if( ( nullptr != s_engineUds_p ) && s_engineUds_p->isDiagMsgBufferValid() )
   {
      //In case of post processing timer timeout, store the confirmation status
      s_engineUds_p->oDiagMsgBuffer().setConfirmationStatusType( MessageBufferUDS::enConfirmationStatusType::EN_RES_NO_PROCESSING );
   }
   vAcceptEvent( dia_EngineUdsFSM::evResReadyAndQuit );
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmStartPostProcessing( void* /*pArg*/ )
{
   DIA_TR_SCOPE();

   // forward the postprocessing request to the handler
   DIA_TR_INF( "About to call service handler method ---ResReady" );

   if( nullptr == s_engineUds_p )
   {
      DIA_TR_ERR( "s_engineUds_p is nullptr" );

      return;
   }

   auto engineServer_p { getEngineServer() };

   if( nullptr == engineServer_p )
   {
      DIA_TR_ERR( "engineServer_p is a nullptr" );

      return;
   }

   auto dispatcher_p { engineServer_p->getDispatcher() };

   if( nullptr == dispatcher_p )
   {
      DIA_TR_ERR( "dispatcher_p is a nullptr" );

      return;
   }

   dispatcher_p->postProcessRequest();
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmStartPostProcessingTimer( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

void EngineBodyUDS::vFsmStopPostProcessingTimer( void* /*pArg*/ )
{
   DIA_TR_SCOPE();
}

//-----------------------------------------------------------------------------

//! set method for mIsRequestValidationComplete
void EngineBodyUDS::setIsRequestValidationComplete( bool const f_IsRequestValidationComplete )
{
   DIA_TR_SCOPE();
   DIA_TR_INF( "setIsRequestValidationComplete: counter: %u, complete: \"%s\"", this->m_validationCounter, f_IsRequestValidationComplete ? "true" : "false" );
   m_isRequestValidationComplete = f_IsRequestValidationComplete;
}

} // namespace engine

} // namespace dia
