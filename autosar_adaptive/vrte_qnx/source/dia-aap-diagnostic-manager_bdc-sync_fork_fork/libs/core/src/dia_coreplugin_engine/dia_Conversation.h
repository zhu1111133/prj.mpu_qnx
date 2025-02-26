/*!
 * \file
 *
 * \brief      Contains the class declaration of dia::Conversation
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_CONVERSATION_H_INCLUDED
#define DIA_PLUGIN_ENGINE_CONVERSATION_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_ISecurityLevelListener.h>
#include <dia_SecurityLevel.h>
#include <dia_ObjectWithUID.h>
#include <dia_Event.h>
#include <dia_ITimerListener.h>
#include <dia_Message.h>
#include <udd_IDriver.h>
#include "dia_defsUds.h"
#include "dia_ConversationFSM.h"
#include <dia_GetterDefaultSession.h>
#include <src/dia_ITesterPresentListener.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace engine {

class EngineUds;

//! Brief Conversation class.
//!
//! Detailed Conversation will be handled via ConversationManager.
class Conversation
   : public ukernel::ObjectWithUID,
     public ukernel::ITimerListener,
     public dia_ConversationFSM::FsmBehaviour,
     public security::ISecurityLevelListener,
     public GetterDefaultSession
{
public:
   //! \brief Constructor of Conversation
   //!
   //! \details Constructor of Conversation
   //!
   //! \param[in] f_name - Objects name.
   Conversation( std::string const& f_name );

   //! \brief Destructor of Conversation
   //!
   //! \details Destructor of Conversation
   ~Conversation() override;

   //! \brief Handle changing of security level
   //!
   //! \details Derived from dia::ISecurityListener will be called when security level changes
   //!
   //! \param[in] f_secLevel  - Reference on SecurityLevel object which must be stored as std:shared_ptr. If it is not stored as shared pointer an exception will be thrown by call of shared_from_this().
   //! \param[in] f_newStatus - New security level status
   //! \param[in] f_oldStatus - Old security level status
   //!
   //! \todo decide if newStatus and oldStatus are needed because the status is content of secLevel
   void vOnSecurityLevelChange( security::SecurityLevel const& f_secLevel, security::SecurityLevelStatus f_newStatus, security::SecurityLevelStatus f_oldStatus ) override;

   //! \brief Set activity status
   //!
   //! \details Setter method for member \ref m_activityStatus informs listeners about the changed activity status
   //!
   //! \param[in] f_value - true:  Activated
   //!                      false: Deactivated
   void setActivityStatus( bool const f_value );

   //! \brief Get activity status
   //!
   //! \details Getter for activityStatus
   //!
   //! \return Activity status
   //! \retval true  - Activated
   //! \retval false - Deactivated
   bool getActivityStatus() const
   {
      return m_activityStatus;
   }

   //! \brief Set request status
   //!
   //! \details Setter for RequestStatus
   //!
   //! \param[in] f_requestStatus - true:  Tester has Conversation
   //!                              false: Tester has no Conversation
   void setRequestStatus( bool f_requestStatus )
   {
      m_requestStatus = f_requestStatus;
   }

   //! \brief Get request status
   //!
   //! \details Getter for RequestStatus
   //!
   //! \return Request status
   //! \retval true  - Tester has Conversation
   //! \retval false - Tester has no Conversation
   bool getRequestStatus() const
   {
      return m_requestStatus;
   }

   //! \brief Set tester address
   //!
   //! \details Setter for TesterAddress
   //!
   //! \param[in] f_testerAddress - Tester address
   void setTesterAddress( uint16_t f_testerAddress )
   {
      m_testerAddress = f_testerAddress;
   }

   //! \brief Get tester address
   //!
   //! \details Getter for TesterAddress
   //!
   //! \return Tester address of this Conversation
   uint16_t getTesterAddress() const
   {
      return m_testerAddress;
   }

   //! \brief Set tester priority
   //!
   //! \details Setter for TesterPriority
   //!
   //! \param[in] f_testerPriority - Tester priority
   void setTesterPriority( uint8_t f_testerPriority )
   {
      m_testerPriority = f_testerPriority;
   }

   //! \brief Get tester priority
   //!
   //! \details Getter for TesterPriority
   //!
   //! \return Tester priority of this Conversation
   uint8_t getTesterPriority() const
   {
      return m_testerPriority;
   }

   //! \brief Set diagnostic server address
   //!
   //! \details Setter for diagnosticServerAddress
   //!
   //! \param[in] f_diagnosticServerAddress - diagnostic server address
   void setDiagnosticServerAddress( uint16_t f_diagnosticServerAddress )
   {
      m_diagnosticServerAddress = f_diagnosticServerAddress;
   }

   //! \brief Get diagnostic server address
   //!
   //! \details Getter for diagnosticServerAddress
   //!
   //! \return Diagnostic server address
   uint16_t getDiagnosticServerAddress() const
   {
      return m_diagnosticServerAddress;
   }

   //! \brief Set up Conversation
   //!
   //! \details Set up Conversation
   //!
   //! \return Result of Conversation setting up
   //! \retval DIA_SUCCESS - Already set up or setup done successfully
   //! \retval DIA_FAILED  - CreateTimer() or createFSM() failed
   tDiaResult setup();

   //! \brief Tear down Conversation
   //!
   //! \details Tear down Conversation
   //!
   //! \return Result of Conversation destruction
   //! \retval DIA_SUCCESS - Always return DIA_SUCCESS
   tDiaResult tearDown();

   //! \brief Post received request event
   //!
   //! \details Create evReceivedRequest event and post that event
   //!
   //! \param[in] f_msg_sp - Pointer of Message
   void postReceivedRequestEvent( std::shared_ptr<ukernel::Message> f_msg_sp );

   //! \brief Post request processed event
   //!
   //! \details Create evRequestProcessed event and Post that event
   void postRequestProcessedEvent();

   //! \brief Post idle event
   //!
   //! \details Create evIdle event and post that event
   void postIdleEvent();

   //! \brief Post cancel event
   //!
   //! \details Create evCancelRequest event and post that event
   void postCancelEvent();

   //! \brief Post received TP event
   //!
   //! \details Create evReceivedTP event and post that event
   //!
   //! \param[in] f_msg_sp - Pointer of Message
   void postReceivedTPEvent( std::shared_ptr<ukernel::Message> f_msg_sp );

   //! \brief Post reception start event
   //!
   //! \details Create evReceptionStart event and post that event
   //! \retval DIA_SUCCESS - if FSM is not in state ResponsePending and reception can be started
   //! \retval Other - if FSM is in state ResponsePending which is not allowed to start reception
   tDiaResult postReceptionStartEvent();

   //! \brief Post reception canceled event
   //!
   //! \details Create evReceptionCanceled event and post that event
   void postReceptionCanceledEvent();

   // This function sets the m_isFunctionalTesterPresentMessageWithSuppressPosRespBit to the given value
   //! \param[in] f_value - value where m_isFunctionalTesterPresentMessageWithSuppressPosRespBit shall be set to
   void setIsFunctionalTesterPresentMessageWithSuppressPosRespBit( bool f_value );

protected:
   //! \brief Set counter max to m_p2CounterMax
   //!
   //! \details Set the variable m_p2CounterMax based on configuration or property
   //!
   //! \param[in] f_readFromConfig - true:  use config's value
   //!                               false: use property's value
   //!
   //! \return Result of DiagnosticCommonProps.maxNumberOfRequestCorrectlyReceivedResponsePending(P2CounterMax) loading
   //! \retval DIA_SUCCESS - setP2CounterMax done successfully
   //! \retval Other       - Return value of getProperty() or getAttributeByID()
   tDiaResult setP2CounterMax( bool const f_readFromConfig );

   //! \brief Handle timer timeout
   //!
   //! \details Create evTimeoutS3 or evTimeoutP2 event according to f_id, and post that event
   //!
   //! \param[in] f_id  - Timer id
   void vOnTimerElapsed( ukernel::TimerID f_id ) override;

   //! \brief Post event
   //!
   //! \details Post event
   //!
   //! \param[in] f_event_sp - Pointer of Event
   //!
   //! \return Result of posting event
   //! \retval DIA_SUCCESS - postEvent done successfully
   //! \retval DIA_FAILED  - DiagSessionUds's instance is nullptr
   //! \retval Return value of ConversationManager::postEvent()
   virtual tDiaResult postEvent( std::shared_ptr<ukernel::Event>& f_event_sp );

   //! \brief Accept event
   //!
   //! \details This method is used to stimulate the FSM with events
   //!
   //! \param[in] f_event - FsmEvent
   //! \param[in] f_arg_p  - void pointer of Message
   virtual void acceptEvent( dia_ConversationFSM::FsmEvent f_event, void* f_arg_p );

   // FSM actions
   //! \brief Activate
   //!
   //! \details do nothing
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmActivated( void* f_arg_p ) override;

   //! \brief Deactivate
   //!
   //! \details Create dia_ConversationManagerFSM::evDeactivateConversation event and post that event
   //!    error-handling:
   //!    - get instance of DiagSessionUds failed, no call getConversationManager()->postDeactivateConversationEvent()
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmDeactivated( void* f_arg_p ) override;

   //! \brief Increase P2 counter
   //!
   //! \details Increase P2 counter
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmIncrP2Counter( void* f_arg_p ) override;

   //! \brief Initialize FSM
   //!
   //! \details do nothing
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmInitialize( void* f_arg_p ) override;

   //! \brief Reset P2 counter
   //!
   //! \details Resetting property to avoid false triggering for next request
   //!    error-handling:
   //!    - m_messageRx_sp is nullptr, not reset P2 counter
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmResetP2Counter( void* f_arg_p ) override;

   //! \brief Request processed
   //!
   //! \details Reset m_activeServiceId, m_isProcessing, m_messageRx_sp
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmRequestProcessed( void* f_arg_p ) override;

   //! \brief Reset the conversation status
   //!
   //! \details Set the request status to false
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmResetConversationStatus( void* f_arg_p ) override;

   //! \brief Send busy repeat with condition
   //!
   //! \details Send BusyRepeat when ResponseOnSecondDeclinedRequest is true
   //!    error-handling:
   //!    - instance of DiagSessionUds is nullptr, set ResponseOnSecondDeclinedRequest true
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmSendBusyRepeatWithCondition( void* f_arg_p ) override;

   //! \brief Send general reject
   //!
   //! \details Send general reject response
   //!    error-handling:
   //!    - m_activeServiceId is false (No service information available), do nothing
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmSendGeneralReject( void* f_arg_p ) override;

   //! \brief Send response pending
   //!
   //! \details Send pending response, update the property of response_pending_sent
   //!          The property is updated only on the first pending response sent to tester
   //!    error-handling:
   //!    - m_activeServiceId is false (No service information available), do nothing
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmSendResponsePending( void* f_arg_p ) override;

   //! \brief Start processing
   //!
   //! \details Start processing
   //!    error-handling:
   //!    - Message is nullptr, do nothing
   //!    - Size of Message is 0, do nothing
   //!    - Instance of DiagSessionUds is nullptr, do nothing
   //!
   //! \param[in] f_arg_p - void pointer of Message
   void vFsmStartProcessing( void* f_arg_p ) override;

   //! \brief Start P2 timer
   //!
   //! \details Start P2 timer
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmStartTimerP2( void* f_arg_p ) override;

   //! \brief Start S3 timer
   //!
   //! \details Start S3 timer
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmStartTimerS3( void* f_arg_p ) override;

   //! \brief Stop processing
   //!
   //! \details Request cancellation to DiagSessionUds
   //!    error-handling:
   //!    - Instance of DiagSessionUds is nullptr, do nothing
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmStopProcessing( void* f_arg_p ) override;

   //! \brief Stop P2 timer
   //!
   //! \details Stop P2 timer
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmStopTimerP2( void* f_arg_p ) override;

   //! \brief Stop S3 timer
   //!
   //! \details Stop S3 timer
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmStopTimerS3( void* f_arg_p ) override;

   //! \brief Set suppress response
   //!
   //! \details Set suppress response to property
   //!    error-handling:
   //!    - Message is nullptr, do nothing
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmSetSuppressResponse( void* f_arg_p ) override;

   // FSM guards
   //! \brief Check P2 counter max exceeded
   //!
   //! \details When the counter value is 0XFF then the number of pending responses is infinite, so the maxExceeded is always set to false
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   //!
   //! \return Whether P2 counter max is exceeded or not
   //! \retval true  - Exceeded
   //! \retval false - Not exceeded
   bool bFsmIsP2CounterMaxExceeded( void* f_arg_p ) override;

   //! \brief Check S3 timer required
   //!
   //! \details Requested session is not default, set m_fsmIsS3TimerRequired true
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   //!
   //! \return Whether S3 timer required or not
   //! \retval true  - Required
   //! \retval false - Not required
   bool bFsmIsS3TimerRequired( void* f_arg_p ) override;

   //! \brief Check S3 timer is affected(start/stop) when proccessing the current request
   //!
   //! \details Messages can be marked as "not affecting the S3 timer", this method checks if the current message is marked as such
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   //!
   //! \return Whether S3 is affected or not
   //! \retval true  - S3 is affected
   //! \retval false - S3 is not affected
   bool bFsmIsS3TimerAffected( void* f_arg_p ) override;

   //! \brief Check if EcuReset is active
   //!
   //! \details The information if EcuReset is active is retrieved via dia::props::DIA_PROP_ECU_RESET_ACTIVE
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   //!
   //! \return Whether EcuReset is active or not
   //! \retval true  - EcuReset is active
   //! \retval false - EcuReset it not active
   bool bFsmIsEcuResetActive( void* f_arg_p ) override;

   //! \brief Check S3 timer is running
   //!
   //! \details Checks whether the S3 timer is running or not
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   //!
   //! \return Whether the S3 timer is running or not
   //! \retval true  - Running
   //! \retval false - Not running
   bool bFsmIsS3TimerStarted( void* f_arg_p ) override;

   //! \brief Check response pending NRC sent
   //!
   //! \details When NRC 0x78 is sent for pending response, then this counter holds the no of times it is sent
   //!
   //! \return Whether response pending NRC sent or not
   //! \retval true  - Already sent
   //! \retval false - Not yet sent
   bool isResponsePendingNRCSent() const;

   //! \brief Send internal response
   //!
   //! \details Send internal response
   //!    error-handling:
   //!    - f_msg_sp is nullptr, do nothing
   //!    - Instance of DiagSessionUds is nullptr, do nothing
   //!
   //! \param[in] f_msg_sp           - Pointer of Message
   //! \param[in] f_responseData - vector of uint8_t for responseData
   void sendInternalResponse( std::shared_ptr<ukernel::Message> f_msg_sp, std::shared_ptr<std::vector<uint8_t>> f_responseData_sp );

   //! \brief Initialize the UDS engine
   //!
   //! \details Initialize the UDS engine
   void initializeEngineUds();

public:
   //! \brief Reset session change is active
   //!
   //! \details Reset m_sessionChangeIsActive
   void resetSessionChangeIsActive();

   //! \brief Check update P2 timing
   //!
   //! \details Check if P2 Timing values need to be updated. Will update the member values for timing.
   void checkUpdateP2Timing();

   //! \brief Set session change is active
   //!
   //! \details Update m_sessionChangeIsActive
   //!
   //! \param[in] f_msgTx_sp - Pointer of Message
   void setSessionChangeIsActive( std::shared_ptr<ukernel::Message> f_msgTx_sp );

   //! \brief Update P2 timing
   //!
   //! \details Update m_p2ValueReducedByThresholdUpdate, m_p2ExtValueReducedByThresholdUpdate, m_needToUpdateP2Timing
   //!
   //! \param[in] f_p2ValueReducedByThreshold    - P2 value reduced by threshold
   //! \param[in] f_p2ExtValueReducedByThreshold - P2 ext value reduced by threshold
   void setUpdateP2Timing( uint16_t f_p2ValueReducedByThreshold, uint32_t f_p2ExtValueReducedByThreshold );

   //! \brief Get session change is active
   //!
   //! \details Get m_sessionChangeIsActive
   //!
   //! \return Whether the session change process is active or not
   //! \retval true  - Active
   //! \retval false - Deactive
   bool getSessionChangeIsActive() const
   {
      return m_sessionChangeIsActive;
   }

   //! \brief Get requested session type
   //!
   //! \details Get m_requestedSession
   //!
   //! \return value of session type
   uint8_t getRequestedSession() const
   {
      return m_requestedSession;
   }

   //! \brief Reset S3 timer required
   //!
   //! \details Reset m_fsmIsS3TimerRequired
   void resetS3TimerRequired()
   {
      m_fsmIsS3TimerRequired = false;
   }

   //! \brief Get S3 timer required
   //!
   //! \details Get bFsmIsS3TimerRequired
   //!
   //! \return Whether S3 timer required or not
   //! \retval true  - Required
   //! \retval false - Not required
   bool getS3TimerRequired()
   {
      return bFsmIsS3TimerRequired( nullptr );
   }

private:
   //! stores the status if the conversation is active or not
   bool m_activityStatus { false };

   //! stores the security level
   std::shared_ptr<const security::SecurityLevel> m_securityLevel_sp { nullptr };

   //! stores the request status
   bool m_requestStatus { false };

   //! stores the tester address
   uint16_t m_testerAddress { 0U };

   //! stores the tester priority
   uint8_t m_testerPriority { 0U };

   //! stores the server address
   uint16_t m_diagnosticServerAddress { 0U };

   bool                              m_isSetupDone { false };
   dia_ConversationFSM::Fsm*         m_fsm_p { nullptr };
   ukernel::Timer                    m_timerS3;
   ukernel::Timer                    m_timerP2;
   uint16_t                          m_p2Counter { 0U };
   uint16_t                          m_p2CounterMax;
   uint16_t                          m_p2ValueReducedByThreshold;
   uint32_t                          m_p2ExtValueReducedByThreshold;
   bool                              m_needToUpdateP2Timing { false };
   uint16_t                          m_p2ValueReducedByThresholdUpdate;
   uint32_t                          m_p2ExtValueReducedByThresholdUpdate;
   std::shared_ptr<ukernel::Message> m_messageRx_sp { nullptr };
   bool                              m_isProcessing { false };
   uint8_t                           m_activeServiceId { 0x00U };
   bool                              m_fsmIsS3TimerRequired { false };
   bool                              m_sessionChangeIsActive { false };
   uint8_t                           m_requestedSession { getDefaultSessionId() };
   uint32_t                          m_s3Timeout { 0U };
   EngineUds*                        m_engineUds_p { nullptr };
   bool                              m_isFunctionalTesterPresentMessageWithSuppressPosRespBit { false };
};

} // namespace engine

} // namespace dia
#endif // DIA_PLUGIN_ENGINE_CONVERSATION_H_INCLUDED
