/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine_UT
 *
 * \copyright  (c) 2013-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_MOCK_CONVERSATION_H_INCLUDED
#define DIA_PLUGIN_ENGINE_MOCK_CONVERSATION_H_INCLUDED
// project headers
#include "gmock/gmock.h"  // Brings in Google Mock.

//! START make private code accessible
#define private     public
#define protected   public
#include <dia_Conversation.h>
#undef protected
#undef private
//! END make private code accessible

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace engine {

class MockConversation
   : public Conversation
{
public:
   //! class constructor
   MockConversation()
      : Conversation( "MockConversation" )
   {
   }

   //! class destructor
   ~MockConversation() override
   {
   }

   MOCK_METHOD1( postEvent, tDiaResult( std::shared_ptr<ukernel::Event>& ) );

   //! setter for TesterAddress
   void mock_setTesterAddress( uint16_t f_testerAddress )
   {
      m_testerAddress = f_testerAddress;
   }

   //! getter for TesterAddress
   uint16_t mock_getTesterAddress() const
   {
      return m_testerAddress;
   }

   //! setter for ActivityStatus
   void mock_setActivityStatus( bool f_value )
   {
      m_activityStatus = f_value;
   }

   //! setter for RequestStatus
   void mock_setRequestStatus( bool f_value )
   {
      m_requestStatus = f_value;
   }

   //! setter for TesterPriority
   void mock_setTesterPriority( uint8_t f_testerPriority )
   {
      m_testerPriority = f_testerPriority;
   }

   //! setter for SessionChangeIsActive
   void mock_setSessionChangeIsActive( bool f_value )
   {
      m_sessionChangeIsActive = f_value;
   }

   //! setter for SessionChangeIsActive
   void mock_setRequestedSession( uint8_t f_value )
   {
      m_requestedSession = f_value;
   }

   //! getter for ActiveServiceID
   uint8_t mock_getActiveServiceID()
   {
      return m_activeServiceId;
   }

   //! setter for MessageRx
   void mock_setMessageRx( std::shared_ptr<ukernel::Message> f_msg_sp )
   {
      m_messageRx_sp = f_msg_sp;
   }

   //! getter for MessageRx
   std::shared_ptr<ukernel::Message> mock_getMessageRx()
   {
      return m_messageRx_sp;
   }

   //! getter for IsProcessing
   bool mock_getIsProcessing()
   {
      return m_isProcessing;
   }

   //! getter for P2Counter
   uint16_t mock_getP2Counter()
   {
      return m_p2Counter;
   }

   //! reset m_isSetupDone
   void mock_resetIsSetupDone()
   {
      m_isSetupDone = false;
   }
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_MOCK_CONVERSATION_H_INCLUDED
