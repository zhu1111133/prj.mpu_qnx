/*!
 * \file
 *
 * \brief      Contains the class declaration of dia::ConversationManager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_CONVERSATION_MANAGER_H_INCLUDED
#define DIA_PLUGIN_ENGINE_CONVERSATION_MANAGER_H_INCLUDED

// project headers
#include <dia_core.h>
#include <dia_ObjectWithUID.h>
#include <dia_ActiveObject.h>
#include <dia_Queue.h>
#include <dia_Event.h>
#include <dia_Message.h>
#include <udd_IDriver.h>
#include <dia_ITimerListener.h>
#include "dia_defsUds.h"
#include "dia_Conversation.h"
#include "dia_ConversationSessionListener.h"
#include "dia_ConversationManagerFSM.h"
#include "dia_ISessionListener.h"

// C++ standard library headers


namespace dia {

namespace engine {

//! Brief ConversationManager class
//!
//! Detailed Class for managing a diagnostic conversation
class ConversationManager
   : public ukernel::ObjectWithUID,
     public ukernel::ActiveObject,
     public ukernel::ITimerListener,
     public ISessionListener,
     public dia_ConversationManagerFSM::FsmBehaviour
{
public:
   //! \brief Constructor of ConversationManager
   //!
   //! \details Constructor of ConversationManager
   //!
   //! \param[in] f_diagSessionInstanceId - Instance id of DiagSession
   //! \param[in] f_name                  - Objects name
   ConversationManager( UID f_diagSessionInstanceId, std::string const& f_name );

   //! \brief Destructor of ConversationManager
   //!
   //! \details Destructor of ConversationManager
   ~ConversationManager() override;

   //! \brief set up ConversationManager
   //!
   //! \details set up ConversationManager
   //!
   //! \return Result of ConversationManager setting up
   //! \retval DIA_SUCCESS - Already set up or setup done successfully
   //! \retval DIA_FAILED  - queryInterface(), addListener(), Conversation::setup(), createFSM() and so on failed
   tDiaResult setup();

   //! \brief Tear down ConversationManager
   //!
   //! \details Tear down ConversationManager
   //!
   //! \return Result of ConversationManager destruction
   //! \retval DIA_SUCCESS - tearDown done successfully
   //! \retval DIA_FAILED  - queryInterface(), removeListener() failed
   tDiaResult tearDown();

   //! \brief Post diagnostic request start of reception
   //!
   //! \details Create event to handle Message and post that event
   //!
   //! \param[in] f_msg_sp - Pointer of Message (future extension)
   void postDiagnosticRequestStartOfReception( std::shared_ptr<ukernel::Message>& /*f_msg_sp*/ ) const;

   //! \brief Post diagnostic request
   //!
   //! \details Create event to handle Message and post that event
   //!
   //! \param[in] f_msg_sp - Pointer of Message
   void postDiagnosticRequest( std::shared_ptr<ukernel::Message> f_msg_sp );

   //! \brief Post deactivate conversation event
   //!
   //! \details Create evDeactivateConversation event and post that event
   void postDeactivateConversationEvent();

protected:
   //! \brief Handle diagnostic request
   //!
   //! \details Request handling
   //!    error-handling:
   //!    - m_pConversation is nullptr, exit with DIA_FAILED
   //!    - f_msg_sp is nullptr, exit with DIA_E_INVALID_POINTER
   //!
   //! \param[in] f_msg_sp - Pointer of Message
   //!
   //! \return Result of diagnostic request handling
   //! \retval DIA_SUCCESS           - handleDiagnosticRequest done successfully
   //! \retval DIA_FAILED            - m_pConversation is nullptr or handleTesterPresentMessage failed
   //! \retval DIA_E_INVALID_POINTER - f_msg_sp is nullptr
   tDiaResult handleDiagnosticRequest( std::shared_ptr<ukernel::Message> f_msg_sp );

   //! \brief Initialize the UDS engine
   //!
   //! \details Initialize the UDS engine
   void initializeEngineUds();

public:
   //! \brief Handle diagnostic response ack
   //!
   //! \details Response handling
   //!    m_IsSetDefaultSessionInternally is true, add session listener
   //!    m_IsSetDefaultSessionInternally is false, update session and post conversation update event
   //!    error-handling:
   //!    - m_pConversation is nullptr, exit with DIA_FAILED
   //!
   //! \param[in] f_msgAck_sp     - Pointer of Message (not used)
   //! \param[in] f_ack           - tDiaResult (not used)
   //! \param[in] f_testerAddress - Tester address (not used)
   //!
   //! \return Result of diagnostic response ack handling
   //! \retval DIA_SUCCESS - handleDiagnosticResponseACK done successfully
   //! \retval DIA_FAILED  - m_pConversation is nullptr
   tDiaResult handleDiagnosticResponseACK( const std::shared_ptr<ukernel::Message> f_msgAck_sp, tDiaResult f_ack, uint16_t f_testerAddress );

   //! \brief Handle CommChannel notification
   //!
   //! \details Notification handling
   //!    error-handling:
   //!    - m_pConversation is nullptr, exit with DIA_FAILED
   //!    - Do nothing if f_testerAddress and conversation's tester address are different
   //!
   //! \param[in] f_info          - eNotification
   //! \param[in] f_testerAddress - Tester address (not used)
   //! \param[in] f_msg_sp        - Pointer of Message
   //!
   //! \return Result of notify handling
   //! \retval DIA_SUCCESS           - handleCommChannelNotification done successfully
   //! \retval DIA_FAILED            - m_pConversation is nullptr
   //! \retval DIA_E_INVALID_POINTER - f_msg_sp is nullptr
   tDiaResult handleCommChannelNotification( udd::udd_IDriver::eNotification f_info, uint16_t f_testerAddress, std::shared_ptr<ukernel::Message> f_msg_sp );

   //! \brief Handle deactivate
   //!
   //! \details Deactivated handling with the Conversation
   //!    error-handling:
   //!    - m_pMsgWaitingForCancel is nullptr, do nothing
   //!
   //! \return Result of conversation de-activation
   //! \retval DIA_SUCCESS - Always return DIA_SUCCESS
   tDiaResult handleDeactivated();

   //! \brief Get response on second declined request
   //!
   //! \details Getter the variable m_IsResponseOnSecondDeclinedRequest
   //!
   //! \return Whether DiagnosticCommonProps.responseOnSecondDeclinedRequest are set or not
   //! \retval true  - Send response
   //! \retval false - Not send response
   bool getResponseOnSecondDeclinedRequest()
   {
      return m_IsResponseOnSecondDeclinedRequest;
   }

   //! \brief Get conversation
   //!
   //! \details Getter the variable m_pConversation
   //!
   //! \return Pointer of Conversation
   virtual std::shared_ptr<Conversation> getConversation() const
   {
      return m_pConversation;
   }

   //! \brief Get conversation session listener
   //!
   //! \details Getter the variable m_pConversationSessionListener
   //!
   //! \return Pointer of ConversationSessionListener
   virtual std::shared_ptr<ConversationSessionListener> getConversationSession() const
   {
      return m_pConversationSessionListener;
   }

protected:
   //! \brief Handle TesterPresent message
   //!
   //! \details Handle TesterPresent message
   //!    SID is 0x3E and subFunction is 0x80 and address is Functional, post dia_ConversationFSM::evReceivedTP event to handle TesterPresent message
   //!    error-handling:
   //!    - f_msg_sp is nullptr, exit with DIA_E_INVALID_POINTER
   //!    - getPropertyUInt64() failed, exit with DIA_FAILED
   //!
   //! \param[in] f_msg_sp - Pointer of Message
   //!
   //! \return Result of TesterPresent handling
   //! \retval DIA_SUCCESS           - TP message has processed
   //! \retval DIA_FAILED            - getPropertyUInt64 failed
   //! \retval DIA_E_NOT_AVAILABLE   - TP message has to be processed in Engine
   //! \retval DIA_E_INVALID_POINTER - f_msg_sp is nullptr
   tDiaResult handleTesterPresentMessage( std::shared_ptr<ukernel::Message> f_msg_sp );

public:
   //! \brief Handle changing of session
   //!
   //! \details derived from ISessionListener will be called when session changes
   //!          post conversation update event
   //!
   //! \param[in] f_newSessionId  -- New sessionid
   //! \param[in] f_oldSessionId  -- Old sessionid (not used)
   void vOnSessionChanged( uint8_t const f_newSessionId, uint8_t const f_oldSessionId ) override;

protected:
   //! \brief Add session listener
   //!
   //! \details Add self to mListenerRep
   //!    error-handling:
   //!    - pEngineServer is nullptr, do nothing
   //!    - getSessionController is nullptr, do nothing
   void addSessionListener();

   //! \brief Remove SessionListener
   //!
   //! \details Remove self from mListenerRep
   //!    error-handling:
   //!    - pEngineServer is nullptr, do nothing
   //!    - getSessionController is nullptr, do nothing
   void removeSessionListener();

   //! \brief Set waiting for cancel
   //!
   //! \details Set f_msg_sp to m_pMsgWaitingForCancel
   //!
   //! \param[in] f_msg_sp - Pointer of Message
   void setWaitingForCancel( std::shared_ptr<ukernel::Message> f_msg_sp );

   //! \brief Send busy repeat with condition
   //!
   //! \details Send BusyRepeat when ResponseOnSecondDeclinedRequest is true
   //!    error-handling:
   //!    - f_msg_sp is nullptr, do nothing
   //!    - Instance of DiagSessionUds is nullptr, do nothing
   //!
   //! \param[in] f_msg_sp - Pointer of Message
   void sendBusyRepeatWithCondition( std::shared_ptr<ukernel::Message> f_msg_sp );

   //! \brief Set Config's value to m_IsResponseOnSecondDeclinedRequest
   //!
   //! \details Set Config's value to m_IsResponseOnSecondDeclinedRequest
   //!    error-handling:
   //!    - ConfigurationManager is nullptr, exit with DIA_FAILED
   //!    - diagCommonPropItems is nullptr, exit with DIA_FAILED
   //!    - extract the values from ConfigTree failed, exit with DIA_FAILED
   //!
   //! \return Result of DiagnosticCommonProps.responseOnSecondDeclinedRequest loading
   //! \retval DIA_SUCCESS - setResponseOnSecondDeclinedRequest done successfully
   //! \retval DIA_FAILED  - getAttributeByID() failed, ConfigurationManager, diagCommonPropItems is nullptr
   tDiaResult setResponseOnSecondDeclinedRequest();

   //! \brief Reset RequestStatus
   //!
   //! \details Reset Conversation::m_requestStatus
   void resetRequestStatus();

   //! \brief Set RequestStatus
   //!
   //! \details Update Conversation::m_requestStatus
   void setRequestStatus();

   //! \brief Post received request event
   //!
   //! \details Create evReceivedRequest event and post that event
   //!
   //! \param[in] f_msg_sp - Pointer of Message
   void postReceivedRequestEvent( std::shared_ptr<ukernel::Message> f_msg_sp );

   //! \brief Post Conversation update event
   //!
   //! \details Create evConversationUpdate event and post that event
   void postConversationUpdateEvent();

   //! \brief Post Conversation cancelled event
   //!
   //! \details Create evConversationCancelled event and post that event
   //!
   //! \param[in] f_msg_sp - Pointer of Message
   void postConversationCancelledEvent( std::shared_ptr<ukernel::Message> f_msg_sp );

public:
   //! \brief Post event
   //!
   //! \details Post event
   //!    error-handling:
   //!    - f_pEvent is nullptr, exit with DIA_FAILED
   //!
   //! \param[in] f_event_sp - Pointer of Event
   //!
   //! \return Result of posting event
   //! \retval DIA_SUCCESS - postEvent done successfully
   //! \retval DIA_FAILED  - f_pEvent is nullptr
   //! \retval Return value of m_pMsgQueue->addElement()
   virtual tDiaResult postEvent( std::shared_ptr<ukernel::Event>& f_event_sp );

protected:
   //! \brief Thread entry object
   //!
   //! \details Thread entry method inherited from dia_ActiveObject
   //!          Loops while there is an event in m_pMsgQueue and processes the event
   void vThreadEntrypointObject() override;

   //! \brief Handle timer timeout
   //!
   //! \details do nothing
   //!
   //! \param[in] f_id - Timer id
   void vOnTimerElapsed( ukernel::TimerID f_id ) override;

   // FSM actions
   //! \brief Assign conversation
   //!
   //! \details do nothing
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmAssignConversation( void* f_arg_p ) override;

   //! \brief Check conversations
   //!
   //! \details do nothing
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmCheckConversations( void* f_arg_p ) override;

   //! \brief Establish conversation
   //!
   //! \details Establish conversation
   //!          Set TesterAddress and Priority to Conversation
   //!    error-handling:
   //!    - Message is nullptr, do nothing
   //!
   //! \param[in] f_arg_p - void pointer
   void vFsmEstablishConversation( void* f_arg_p ) override;

   //! \brief Prioritize conversation
   //!
   //! \details Prioritize conversation
   //!          Check Priority of Message and Conversation
   //!          Current message win, reject request message otherwise cancel current message
   //!    error-handling:
   //!    - f_arg_p is nullptr, do nothing
   //!    - Message is nullptr, do nothing
   //!
   //! \param[in] f_arg_p - void pointer of Message
   void vFsmPrioritizeConversation( void* f_arg_p ) override;

   //! \brief Process request
   //!
   //! \details Process request
   //!          Post received request event, and delete f_arg_p Message
   //!    error-handling:
   //!    - f_arg_p is nullptr, do nothing
   //!    - Message is nullptr, do nothing
   //!
   //! \param[in] f_arg_p - void pointer of Message
   void vFsmProcessRequest( void* f_arg_p ) override;

   //! \brief Reject request due to prioritization
   //!
   //! \details Reject request due to prioritization
   //!          Send BusyRepeat and delete f_arg_p Message
   //!    error-handling:
   //!    - f_arg_p is nullptr, do nothing
   //!    - Message is nullptr, do nothing
   //!
   //! \param[in] f_arg_p - void pointer of Message
   void vFsmRejectRequestDueToPrioritization( void* f_arg_p ) override;

   //! \brief Reject request silently
   //!
   //! \details Reject request silently
   //!          Delete delete f_arg_p Message
   //!    error-handling:
   //!    - f_arg_p is nullptr, do nothing
   //!
   //! \param[in] f_arg_p - void pointer of Message
   void vFsmRejectRequestSilently( void* f_arg_p ) override;

   //! \brief Request cancellation
   //!
   //! \details Request cancellation
   //!          Post cancel event
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmRequestCancellation( void* f_arg_p ) override;

   //! \brief Reset session to default
   //!
   //! \details Reset session to default
   //!          Update m_IsSetDefaultSessionInternally
   //!    error-handling:
   //!    - Instance of DiagSessionUds is nullptr, do nothing
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmResetSessionToDefault( void* f_arg_p ) override;

   //! \brief Cancel m_pMsgWaitingForCancel
   //!
   //! \details Cancel message of m_pMsgWaitingForCancel for next message
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmResetToNext( void* f_arg_p ) override;

   // FSM guards
   //! \brief Check for active conversations
   //!
   //! \details Check if there are no active conversations
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   //!
   //! \return Whether Active conversations exist or not
   //! \retval true  - There are no active conversations
   //! \retval false - There are active conversations
   bool areNoConversationsActive( void* f_arg_p ) override;

   //! \brief Check session is non default
   //!
   //! \details Check if session is non default
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   //!
   //! \return Whether Non default session's conversations are active or not
   //! \retval true  - Non default session's conversations are active
   //! \retval false - Non default session's conversations are not active
   bool areNonDefaultConversationsActive( void* f_arg_p ) override;

   // FSM guards
   //! \brief Check client already assigned
   //!
   //! \details Check if the client already assigned to conversation
   //!    error-handling:
   //!    - Message is nullptr, exit with false
   //!    - Can not get TesterAddress from Message, exit with false
   //!    - Message's TesterAddress and Conversation's TesterAddress are different, exit with false
   //!
   //! \param[in] f_arg_p - void pointer of Message
   //!
   //! \return Whether client already assigned or not
   //! \retval true  - Assigned
   //! \retval false - Not assigned
   bool isClientAlreadyAssigned( void* f_arg_p ) override;

   // FSM guards
   //! \brief Check conversation is busy
   //!
   //! \details Check if the conversation is busy
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   //!
   //! \return Whether conversation is busy or not
   //! \retval true  - Busy
   //! \retval false - Not busy
   bool isConversationBusy( void* f_arg_p ) override;

   // FSM guards
   //! \brief Check conversation replacement is required
   //!
   //! \details Check if the conversation's replace is required
   //!          m_pMsgWaitingForCancel is nullptr, exit with false otherwise exit with true
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   //!
   //! \return Whether conversation replacement is required or not
   //! \retval true  - Required
   //! \retval false - Not required
   bool isConversationReplacementRequired( void* f_arg_p ) override;

   // FSM guards
   //! \brief Check max number of conversation is reached
   //!
   //! \details Check if the max number of conversation is reached
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   //!
   //! \return Whether max number of conversation is reached or not
   //! \retval true  - Reached
   //! \retval false - Not reached
   bool isMaxNumberOfConversationsReached( void* f_arg_p ) override;

   // FSM guards
   //! \brief Check S3 timer is required
   //!
   //! \details Check if the S3 timer is required
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   //!
   //! \return Whether S3 timer is required or not
   //! \retval true  - Required
   //! \retval false - Not required
   bool isS3TimerRequired( void* f_arg_p ) override;

   //! \brief Set non default session
   //!
   //! \details Update m_isNonDefaultSession
   //!
   //! \param[in] f_active - true:  Active
   //!                       false: Deactive
   void setNonDefaultSession( bool f_active )
   {
      m_isNonDefaultSession = f_active;
   }

   //! \brief Get non default session
   //!
   //! \details Get m_isNonDefaultSession
   //!
   //! \return Whether Non default session's conversations are active or not
   //! \retval true  - Non default session is active
   //! \retval false - Non default session is deactive
   bool getNonDefaultSession() const
   {
      return m_isNonDefaultSession;
   }

   //! Getter for m_diagSessionInstanceId
   //!
   //! \return the session instance id
   UID getDiagSessionInstanceId() const
   {
      return m_diagSessionInstanceId;
   }

protected:
   // Note that when supporting multiple Conversations, make the following objects multiple.
   std::shared_ptr<Conversation>                m_pConversation { nullptr };
   std::shared_ptr<ConversationSessionListener> m_pConversationSessionListener { nullptr };
   dia_ConversationManagerFSM::Fsm*             m_pFSM { nullptr };

   // Note that since there is only one Conversation, there is only one message waiting for cancellation.
   // When supporting multiple Conversations, there will be multiple messages waiting for cancellation. (may be use queue)
   std::shared_ptr<ukernel::Message> m_pMsgWaitingForCancel { nullptr };

   bool m_IsResponseOnSecondDeclinedRequest { true };
   bool m_isSetupDone { false };
   bool m_IsSetDefaultSessionInternally { false };

private:
   UID                                              m_diagSessionInstanceId { 0U };
   bool                                             m_isNonDefaultSession { false };
   ukernel::Queue<std::shared_ptr<ukernel::Event>>* m_pMsgQueue { nullptr };
   EngineUds*                                       m_engineUds_p { nullptr };
};

} // namespace engine

} // namespace dia
#endif // DIA_PLUGIN_ENGINE_CONVERSATION_MANAGER_H_INCLUDED
