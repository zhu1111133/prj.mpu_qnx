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
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_PLUGIN_ENGINE_ENGINE_UDS_H_INCLUDED
#define DIA_PLUGIN_ENGINE_ENGINE_UDS_H_INCLUDED

// project headers
#include <dia_core.h>

#include "dia_ConversationManager.h"

#include <dia_ActiveObject.h>
#include <dia_Queue.h>
#include "dia_DiagSession.h"

#include <dia_Message.h>
#include <dia_MessageHandler.h>
#include <udd_IDriver.h>
#include <dia_EngineServer.h>
#include <dia_Event.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace engine {

constexpr uint32_t MAX_TIME_WAIT_DEFAULT = 600U; // [ms] timeout for validation Confirmation and WaitConfAndQuit state

class MessageBufferUDS;
class MessageBuffer;
class EngineBodyUDS;
class Engine;

class EngineUds
   : public EngineServer,
     public DiagSession,
     public ukernel::MessageHandler
{
   friend class DiagSessionBodyUds;
   friend class dia_Application;
public:
   //EngineUds( void );
   EngineUds( const char* f_Name, EngineServerConfiguration& f_Config );

   ~EngineUds() override;

   tDiaResult postEvent( ukernel::Event* f_pEvent ) override;

   // Prototype for the service handler
   virtual void vLookupSrvcHandler() const;

   // msg buffer accessors
   virtual MessageBufferUDS& oDiagMsgBuffer() const;

   const MessageBufferUDS* poUdsMsgBuffer() const;

   // null response (fabricates a confirmation without sending the response to the tester)
   static void vNullResponse( MessageBuffer const* const /*f_pMsgBuffer*/ );

   // callback function used by MessageBuffer object to send response
   static void onDiagnosisResponse( MessageBuffer const* const f_pMsgBuffer );

   void vEmit( ukernel::Event* pEvent ) const override;

   virtual std::shared_ptr<ConversationManager> getConversationManager() const
   {
      return m_conversationManager_sp;
   }

   virtual std::shared_ptr<Conversation> getConversation() const
   {
      if( nullptr != m_conversationManager_sp )
      {
         return m_conversationManager_sp->getConversation();
      }

      return nullptr;
   }

   virtual std::shared_ptr<ConversationSessionListener> getConversationSession() const
   {
      if( nullptr != m_conversationManager_sp )
      {
         return m_conversationManager_sp->getConversationSession();
      }

      return nullptr;
   }

   //! message handling with the communication channel
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   tDiaResult onDiagnosticRequest( std::shared_ptr<ukernel::Message> f_message_sp );

   //! message handling with the communication channel
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   tDiaResult onDiagnosticRequestStartOfReception( std::shared_ptr<ukernel::Message> f_message_sp ) const;

   //! message handling with the Conversation
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   tDiaResult startDiagnosticRequest( std::shared_ptr<ukernel::Message> f_message_sp );

   //! message handling with the communication channel
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   tDiaResult onDiagnosticResponseACK( std::shared_ptr<ukernel::Message> const f_messageAck_sp, tDiaResult f_ack, uint16_t f_testerAddress );

   //! message handling with the communication channel
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   tDiaResult onCommChannelNotification( udd::udd_IDriver::eNotification f_info, uint16_t f_testerAddress, std::shared_ptr<ukernel::Message> f_message_sp );

   //! message handling with the Conversation
   bool resetSessionToDefault();

   //! message handling with the Conversation
   tDiaResult cancelDiagnosticRequest();

   //! send internal response (for NRC response)
   // RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "false positive, analyzed with PWI #25949", false);
   void sendInternalResponse( std::shared_ptr<ukernel::Message> f_message_sp, std::shared_ptr<std::vector<uint8_t>> f_response_sp ); // const std::vector<uint8_t>& f_ResponseData );

   //! we need to inject the commchannel instance to be used from outside
   //!
   //! \param[in] f_pCommChannel -- new Communication Channel
   void setCommunicationChannel( udd::udd_IDriver* f_pCommChannel )
   {
      m_commChannel_p = f_pCommChannel;
   }

   // we need to inject the commchannel instance to be used from outside
   udd::udd_IDriver* getCommunicationChannel() const
   {
      return m_commChannel_p;
   }

   tDiaResult setEngine( Engine* pEngine );

   //! shutdown method for the application
   tDiaResult tearDown( void );

   //! Use configured value for ValidationAndConfirmation
   tDiaResult restartTimerValidationAndConfirmation()
   {
      DIA_TR_SCOPE();

      return restartTimer( m_maxTimeValidationAndConfirmation );
   }

   //! Use configured value for ConfAndQuit
   tDiaResult restartTimerWaitConfAndQuit()
   {
      DIA_TR_SCOPE();

      return restartTimer( m_maxTimeWaitConfAndQuit );
   }

protected:
   //! setup method for the application
   virtual tDiaResult setup( void ) override;

   bool setDefaultSession();

protected:

   //! pointer to the FSM object
   EngineBodyUDS* m_body_p { nullptr };

   std::shared_ptr<ConversationManager> m_conversationManager_sp { nullptr };

   static const std::string s_threadName;

   udd::udd_IDriver* m_commChannel_p { nullptr };

private:
   uint32_t m_maxTimeWaitConfAndQuit { MAX_TIME_WAIT_DEFAULT };
   uint32_t m_maxTimeValidationAndConfirmation { MAX_TIME_WAIT_DEFAULT };
};

typedef EngineUds*(* t_EngineUdsFP)();
typedef void (* t_voidFP)();
extern t_EngineUdsFP g_getInstanceOfEngineUdsFP;
extern t_voidFP      g_releaseInstanceOfEngineUdsFP;

void setEngineUdsFunctionPointers( t_EngineUdsFP getInstanceOfDiagSessionUds, t_voidFP releaseInstanceOfDiagSessionUds );

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_ENGINE_UDS_H_INCLUDED
