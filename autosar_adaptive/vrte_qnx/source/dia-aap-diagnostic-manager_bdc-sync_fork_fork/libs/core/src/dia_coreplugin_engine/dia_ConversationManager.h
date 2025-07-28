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
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_CONVERSATION_MANAGER_H_INCLUDED
#define DIA_PLUGIN_ENGINE_CONVERSATION_MANAGER_H_INCLUDED

// project headers
#include "dia_Conversation.h"
#include "dia_ConversationManagerFSM.h"
#include "dia_ConversationSessionListener.h"
#include "dia_ISessionListener.h"
#include <dia_ActiveObject.h>
#include <dia_core.h>
#include <dia_Event.h>
#include <dia_GetterDefaultSession.h>
#include <dia_ITimerListener.h>
#include <dia_Message.h>
#include <dia_ObjectWithUID.h>
#include <dia_Queue.h>
#include <udd_IDriver.h>

// 3rd library headers

// C++ standard library headers
#include <memory>
#include <string>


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
     public dia_ConversationManagerFSM::FsmBehaviour,
     public GetterDefaultSession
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

   //! \brief Notify vRTE Plugin on reception of TP
   //!
   //! \details Derived from dia::ITesterPresentListener will be called when TP is received.
   //!
   void vTesterPresentNotify();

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
   //!
   //! \retval DIA_SUCCESS - start performed successfully
   //! \retval DIA_E_RESPONSE_PENDING - start did not succeed
   //! \retval DIA_E_INVALID_POINTER - no conversation assigned to the given tester
   tDiaResult postDiagnosticRequestStartOfReception( std::shared_ptr<ukernel::Message> /*f_msg_sp*/ ) const;

   //! \brief Post diagnostic request
   //!
   //! \details Create event to handle Message and post that event
   //!
   //! \param[in] f_msg_sp - Pointer of Message
   void postDiagnosticRequest( std::shared_ptr<ukernel::Message> f_msg_sp );

   //! \brief Post deactivate conversation event
   //!
   //! \details Create evDeactivateConversation event with the given conversation and post that event
   //!
   //! \param[in] f_conv_p - Conversation to be deactivated
   void postDeactivateConversationEvent( Conversation* f_conv_p );

protected:
   //! \brief Create all conversations
   //!
   //! \details Create all possible conversations according to ConversationConfiguration.maxConversations
   //!
   //! \retval void
   void createAllConversations();

   //! \brief Find Conversation by tester address
   //!
   //! \details Search for a conversation with specified tester address
   //!
   //! \param[in] f_testerAddress - Tester address
   //!
   //! \return Result of searching in m_conversationsRepo
   //! \retval Pointer of Conversation
   std::shared_ptr<Conversation> findConversationByTesterAddress( uint64_t f_testerAddress ) const;

   //! \brief Get tester address property from message
   //!
   //! \param[in] f_msg_p - Pointer of Message
   //!
   //! \return tester address
   uint64_t getTesterAddressFromMessage( ukernel::Message* f_msg_p ) const;

   //! \brief Handle diagnostic request
   //!
   //! \details Request handling
   //!    error-handling:
   //!    - f_msg_sp is nullptr, exit with DIA_E_INVALID_POINTER
   //!
   //! \param[in] f_msg_sp - Pointer of Message
   //!
   //! \return Result of diagnostic request handling
   //! \retval DIA_SUCCESS           - handleDiagnosticRequest done successfully
   //! \retval DIA_FAILED            - handleTesterPresentMessage failed
   //! \retval DIA_E_INVALID_POINTER - f_msg_sp is nullptr
   tDiaResult handleDiagnosticRequest( std::shared_ptr<ukernel::Message> f_msg_sp );

   //! \brief Handle Prioritization
   //!
   //! \details Prioritize conversation
   //!          Check Priority of Message and Conversation
   //!          If current message wins, reject request message. Otherwise cancel current message.
   //!
   //! \param[in] f_conversation_sp - shared pointer of Conversation
   //! \param[in] f_arg_p - pointer of Message
   void handlePrioritizeConversation( std::shared_ptr<Conversation>& f_conversation_sp, void* f_arg_p );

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
   //!    - m_conversationsRepo contains nullptr, exit with DIA_FAILED
   //!    - m_conversationsRepo doesn't contain a conversation with the specified testerAddress, exit with DIA_FAILED
   //!
   //! \param[in] f_msgAck_sp     - Pointer of Message (not used)
   //! \param[in] f_ack           - tDiaResult (not used)
   //! \param[in] f_testerAddress - Tester address (not used)
   //!
   //! \return Result of diagnostic response ack handling
   //! \retval DIA_SUCCESS - handleDiagnosticResponseACK done successfully
   //! \retval DIA_FAILED  - m_conversationsRepo contains nullptr, m_conversationsRepo doesn't contain a conversation with the specified testerAddress
   tDiaResult handleDiagnosticResponseACK( const std::shared_ptr<ukernel::Message> f_msgAck_sp, tDiaResult f_ack, uint16_t f_testerAddress );

   //! \brief Handle CommChannel notification
   //!
   //! \details Notification handling
   //!    error-handling:
   //!    - m_conversationsRepo contains nullptr, exit with DIA_FAILED
   //!    - Do nothing if f_testerAddress and conversation's tester address are different
   //!
   //! \param[in] f_info          - eNotification
   //! \param[in] f_testerAddress - Tester address (not used)
   //! \param[in] f_msg_sp        - Pointer of Message
   //!
   //! \return Result of notify handling
   //! \retval DIA_SUCCESS           - handleCommChannelNotification done successfully
   //! \retval DIA_FAILED            - m_conversationsRepo contains nullptr
   //! \retval DIA_E_INVALID_POINTER - f_msg_sp is nullptr
   tDiaResult handleCommChannelNotification( udd::udd_IDriver::eNotification f_info, uint16_t f_testerAddress, std::shared_ptr<ukernel::Message> f_msg_sp );

   //! \brief Handle deactivate
   //!
   //! \details Deactivated handling with the Conversation
   //!    error-handling:
   //!    - m_msgWaitingForCancel_sp is nullptr, do nothing
   //!
   //! \return Result of conversation de-activation
   //! \retval DIA_SUCCESS - Always return DIA_SUCCESS
   tDiaResult handleDeactivated();

   //! \brief Get response on second declined request
   //!
   //! \details Getter the variable m_isResponseOnSecondDeclinedRequest
   //!
   //! \return Whether DiagnosticCommonProps.responseOnSecondDeclinedRequest are set or not
   //! \retval true  - Send response
   //! \retval false - Not send response
   bool getResponseOnSecondDeclinedRequest()
   {
      return m_isResponseOnSecondDeclinedRequest;
   }

   //! \brief Get conversation
   //!
   //! \details Returns the conversation with the specified tester address
   //!
   //! \param[in] f_testerAddress - tester address
   //!
   //! \return Pointer of Conversation
   virtual std::shared_ptr<Conversation> getConversation( uint64_t f_testerAddress ) const;

   //! \brief Get conversation session listener
   //!
   //! \details Getter the variable m_conversationSessionListener_sp
   //!
   //! \return Pointer of ConversationSessionListener
   virtual std::shared_ptr<ConversationSessionListener> getConversationSession() const
   {
      return m_conversationSessionListener_sp;
   }

   //! \brief Check if a conversation is still valid (i.e. active)
   //!
   //! \param[in] f_testerAddress - the tester address associated with the conversation
   //!
   //! \return true if the conversation is valid, false otherwise
   bool isConversationValid( uint16_t const f_testerAddress ) const;

protected:
   //! \brief Handle TesterPresent message
   //!
   //! \details Handle TesterPresent message
   //!    SID is 0x3E and subFunction is 0x80 and address is Functional, post dia_ConversationFSM::evReceivedTP event to handle TesterPresent message
   //!    error-handling:
   //!    - f_msg_sp is nullptr, exit with DIA_E_INVALID_POINTER
   //!    - getPropertyUInt64() failed, exit with DIA_FAILED
   //!    - m_conversationsRepo contains nullptr, exit with DIA_FAILED
   //! \param[in] f_msg_sp - Pointer of Message
   //!
   //! \return Result of TesterPresent handling
   //! \retval DIA_SUCCESS           - TP message has processed
   //! \retval DIA_FAILED            - getPropertyUInt64 failed, m_conversationsRepo contains nullptr
   //! \retval DIA_E_NOT_AVAILABLE   - TP message has to be processed in Engine
   //! \retval DIA_E_INVALID_POINTER - f_msg_sp is nullptr
   tDiaResult handleTesterPresentMessage( std::shared_ptr<ukernel::Message> f_msg_sp );

public:
   //! \brief Check if provided message is TesterPresent message
   //!
   //! \details Checks if message is a TesterPresent message
   //!    SID is 0x3E and subFunction is 0x80 and address is Functional
   //! \param[in] f_msg_sp - Pointer of Message
   //!
   //! \retval true   - message is TP message
   //! \retval false  - message is no TP message, i.e. another message or f_msg_sp is nullptr
   bool isFunctionalTesterPresentMessageWithSuppressPosRespBit( std::shared_ptr<ukernel::Message> f_msg_sp ) const;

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
   //! \details Set f_msg_sp to m_msgWaitingForCancel_sp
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

   //! \brief Set Config's value to m_isResponseOnSecondDeclinedRequest
   //!
   //! \details Set Config's value to m_isResponseOnSecondDeclinedRequest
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
   //!
   //! \param[in] f_conversation - Conversation
   void resetRequestStatus( Conversation& f_conversation );

   //! \brief Set RequestStatus
   //!
   //! \details Update Conversation::m_requestStatus
   //!
   //! \param[in] f_conversation - Conversation
   void setRequestStatus( Conversation& f_conversation );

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
   //! \param[in] f_testerAddress - TesterAddress of the Event
   //! \param[in] f_event_sp - Pointer of Event
   //!
   //! \return Result of posting event
   //! \retval DIA_SUCCESS - postEvent done successfully
   //! \retval DIA_FAILED  - f_pEvent is nullptr
   //! \retval Return value of m_msgQueue.addElement()
   virtual tDiaResult postEvent( uint16_t f_testerAddress, std::shared_ptr<ukernel::Event>& f_event_sp );

   //! Remove all elements from queue identified by tester address.
   //!
   //! \param[in] f_testerAddress -- Identifier (Tester address) of elements which shall be removed from queue.
   //!
   //! \return Status code if an element could be removed or not.
   //! \retval DIA_E_NOT_FOUND -- no element was removed
   //! \retval DIA_SUCCESS     -- at least one element was removed
   tDiaResult removeAllEventsFromQueue( uint16_t const f_testerAddress );

   //! \brief Check for available conversations
   //!
   //! \details Check if there are available conversations
   //!
   //! \return Whether available conversations exist or not
   //! \retval true  - There are available conversations
   //! \retval false - There are no available conversations
   bool areConversationsAvailable()
   {
      return !isMaxNumberOfConversationsReached( nullptr );
   }

protected:
   //! \brief Thread entry object
   //!
   //! \details Thread entry method inherited from dia_ActiveObject
   //!          Loops while there is an event in m_msgQueue and processes the event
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

   //! \brief Cancel m_msgWaitingForCancel_sp
   //!
   //! \details Cancel message of m_msgWaitingForCancel_sp for next message
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmResetToNext( void* f_arg_p ) override;

   //! \brief Cancel all default conversations when a non-default one gets the priority
   //!
   //! \details Iterate over all conversations and cancel the active ones which are in Default session
   //!
   //! \param[in] f_arg_p - void pointer (not used)
   void vFsmCancelDefaultConversations( void* f_arg_p ) override;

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
   //!    - Message's TesterAddress and every Conversation's TesterAddress are different, exit with false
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
   //!          m_msgWaitingForCancel_sp is nullptr, exit with false otherwise exit with true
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

   //! \brief Set the conversation to be replaced
   //!
   //! \details Update m_conversationToBeReplaced_sp
   //!
   //! \param[in] f_conversation_sp - shared pointer of Conversation
   void setConversationToBeReplaced( std::shared_ptr<Conversation> f_conversation_sp )
   {
      m_conversationToBeReplaced_sp = f_conversation_sp;
   }

protected:
   std::vector<std::shared_ptr<Conversation>>   m_conversationsRepo {};
   std::shared_ptr<Conversation>                m_conversationToBeReplaced_sp { nullptr };
   std::shared_ptr<ConversationSessionListener> m_conversationSessionListener_sp { nullptr };
   dia_ConversationManagerFSM::Fsm*             m_fsm_p { nullptr };
   std::shared_ptr<ukernel::Message>            m_msgWaitingForCancel_sp { nullptr };
   bool                                         m_isResponseOnSecondDeclinedRequest { true };
   bool                                         m_isSetupDone { false };
   bool                                         m_IsSetDefaultSessionInternally { false };

private:
   UID                                                                  m_diagSessionInstanceId { 0U };
   bool                                                                 m_isNonDefaultSession { false };
   ukernel::Queue<std::pair<uint16_t, std::shared_ptr<ukernel::Event>>> m_msgQueue;
   EngineUds*                                                           m_engineUds_p { nullptr };
};

} // namespace engine

} // namespace dia
#endif // DIA_PLUGIN_ENGINE_CONVERSATION_MANAGER_H_INCLUDED
