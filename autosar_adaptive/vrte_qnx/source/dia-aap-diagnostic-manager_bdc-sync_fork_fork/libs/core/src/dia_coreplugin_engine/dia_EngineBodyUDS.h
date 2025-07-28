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
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_ENGINE_BODY_UDS_H_INCLUDED
#define DIA_PLUGIN_ENGINE_ENGINE_BODY_UDS_H_INCLUDED

// project headers
#include <dia_core.h>
#include <dia_EngineBody.h>
#include <dia_EngineUdsFSM.h>
#include <dia_Event.h>
#include <dia_Validator.h>
#include <dia_Message.h>
#include <dia_EngineUds.h>

// 3rd library headers

// C++ standard library headers
#include <memory>
#include <vector>


namespace dia {

namespace engine {

class Engine;
class EngineServer;
class ServiceDispatcher;
class ServiceHandler;
class IDummyValidatorAuthentication;

class EngineBodyUDS
   : public EngineBody,
     protected dia_EngineUdsFSM::FsmBehaviour
{
public:
   //! singleton constructor
   static EngineBodyUDS* getInstance();

   //! singleton destructor
   static void deleteInstance();

   void setEngine( Engine* pEngine ) override
   {
      EngineBody::setEngine( pEngine );
   }

private:
   EngineBodyUDS();

   //! destructor
   ~EngineBodyUDS() override;

protected:

   // FSM actions
   void vFsmAdoptRequest( void* pArg ) override;
   void vFsmCancelProcessing( void* pArg ) override;
   void vFsmCancelValidation( void* pArg ) override;
   void vFsmCleanupProcessing( void* pArg ) override;
   void vFsmConfirmationFailed( void* pArg ) override;
   void vFsmConfirmationReceived( void* pArg ) override;
   void vFsmConfirmationTimeout( void* pArg ) override;
   void vFsmDispatchInternalMsg( void* pArg ) override;
   void vFsmFinalizeValidation( void* pArg ) override;
   void vFsmHandleValidationFailure( void* pArg ) override;
   void vFsmIgnoreRequest( void* pArg ) override;
   void vFsmInitRx( void* pArg ) override;
   void vFsmInitValidation( void* pArg ) override;
   void vFsmNopAction( void* pArg ) override;
   void vFsmPostProcessingTimeout( void* pArg ) override;
   void vFsmPrepareProcessing( void* pArg ) override;
   void vFsmProcessingTimeout( void* pArg ) override;
   void vFsmResetRx( void* pArg ) override;
   void vFsmSendResponse( void* pArg ) override;
   void vFsmSetDiagActive( void* pArg ) override;
   void vFsmSetDiagInactive( void* pArg ) override;
   void vFsmStartConfirmationTimer( void* pArg ) override;
   void vFsmStartNextValidation( void* pArg ) override;
   void vFsmStartPostProcessing( void* pArg ) override;
   void vFsmStartPostProcessingTimer( void* pArg ) override;
   void vFsmStartProcessing( void* pArg ) override;
   void vFsmStartProcessingTimer( void* pArg ) override;
   void vFsmStartTests( void* pArg ) override;
   void vFsmStartValidationTimer( void* pArg ) override;
   void vFsmStopConfirmationTimer( void* pArg ) override;
   void vFsmStopPostProcessingTimer( void* pArg ) override;
   void vFsmStopProcessingTimer( void* pArg ) override;
   void vFsmStopValidationTimer( void* pArg ) override;
   void vFsmValidationComplete( void* pArg ) override;
   void vFsmValidationTimeout( void* pArg ) override;

   // FSM guards
   bool bFsmIsCanceled( void* pArg ) override;
   bool bFsmIsServiceAccepted( void* pArg ) override;
   bool bFsmIsServiceInternal( void* pArg ) override;
   bool bFsmIsValidationComplete( void* pArg ) override;
   bool bFsmIsConversationValid( void* pArg ) override;

   // helper
   EngineServer* getEngineServer();
   ServiceDispatcher* getServiceDispatcher();
   ServiceHandler* getServiceHandler();

public:
   //! accept DiagSession events and map them to FSM events
   void vAcceptEvent( ukernel::Event& oEvent );

   //! accept direct event without mapping
   void vAcceptEvent( dia_EngineUdsFSM::FsmEvent const event );

   //!
   //! @brief Method for initialization of EngineBodyUDS
   //!
   //! - creates the session instance
   //! - installs the trace callbacks
   //! - initializes the validator repository
   //! - sets the validator callback lambda function
   //!
   void vInit();

   //! set method for mIsRequestValidationComplete
   void setIsRequestValidationComplete( bool const f_IsRequestValidationComplete );

   //! get method for mIsRequestValidationComplete
   bool getIsRequestValidationComplete() const
   {
      return m_isRequestValidationComplete;
   }

   //! @brief Dumps the content of the validator repository into the trace log.
   //!
   //! - uses level info
   //!
   void traceValidatorRepository();

protected:
   //! method to load the list of validators, order of validation should be observed
   virtual void loadValidatorRepository( bool const f_serviceIsSupported_Authentication );

   //! delete disposable events
   virtual void deleteEvents();

   //! method to get tester address property from message
   uint16_t getTesterAddressFromMessage( ukernel::Message* f_msg_p ) const;

private:

   //! pointer to the singleton instance
   static EngineBodyUDS* s_instance_p;

   //! pointer to the FSM object
   dia_EngineUdsFSM::Fsm* m_fsm_p { nullptr };

   //! this flag indicated if the currently processed request is accepted
   bool m_isRequestAccepted { false };

   bool       m_isRequestValidationComplete { false }; //!< Will be true if *ALL* validators have been executed successfully.
   int8_t     m_validatorRepCurrentIndex { 0 };        //!< index of the currently processed validator (will be increased after call of validate)
   uint8_t    m_validationCounter { 0U };              //!< number of successfully executed validators
   tDiaResult m_validationResult { DIA_FAILED };
   bool       m_isCanceled { false };

protected:
   //! pointer to the corresponding session object (is a singleton as well)
   static EngineUds* s_engineUds_p;


   //! Repository of validators
   std::vector<std::shared_ptr<Validator>> m_validatorRep;

   //! Events to be deleted
   std::vector<ukernel::Event*> m_eventsToDelete;

   std::shared_ptr<IDummyValidatorAuthentication> m_dummyValidatorAuthentication { nullptr };
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_ENGINE_BODY_UDS_H_INCLUDED
