/**
 * \file
 *
 * \brief      Listener interface for class dia::Conversation
 *
 * \details    usage of this Interface:
 *             - Make a derived class from dia::IConversationListenerImpl.
 *             - Overwrite the methods which are from interest for your application.
 *             - Set up a listener object as instance of your derived class.
 *             - At any point in your code you have to assign your listener object as a notifier of Conversation.
 *               From this moment on your overwritten methods of your listener class will be called if
 *               a change of the 'Conversion' occurs.
 *             - Before you destroy the instance of your listener object you have to unassign it. Otherwise
 *               a call of a dangling pointer will occur when 'Conversion' changes afterwards.
 *             - See also unit tests in dia_UTConversation and dia_UTSessionBodyUDS.cpp as examples.
 *
 * Example code snippet:
 * <pre>{@code
 * #include "dia_Conversation.h"
 * #include "dia_IConversationListener.h"
 * #include "dia_InterfaceManager.h"
 *
 * class MyListener : public IConversationListenerImpl
 * {
 * public:
 *    // In this example only the ActivityStatus of Conversation is from interest.
 *    // Hence only vOnConversationStatusUpdate(...) will be implemented.
 *    virtual void vOnConversationStatusUpdate(const Conversation&, bool newStatus, bool oldStatus )
 *    {
 *       // Implement your code here.
 *       // Example Code:
 *       if(true == newStatus)
 *       {
 *          if(false == oldStatus)
 *          {
 *             // Conversation activity status has changed from false to true.
 *          }
 *       } else
 *       {
 *          // ...
 *       }
 *    }
 * };
 *
 * void main()
 * {
 *    MyListener myListenerObject;
 *    ukernel::setInterfaceListener<IConversationListener>(&myListenerObject);
 *
 *    // ...
 *    // at any point when the Conversation activity status changes, the method  vOnConversationStatusUpdate() of
 *    // myListenerObject will be called.
 *    // ...
 *
 *    ukernel::unsetInterfaceListener<IConversationListener>(&myListenerObject);
 *
 *    // after unset the interface listener you can safely destroy myListenerObject
 * }
 *
 * }</pre>
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_engine
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

#ifndef __INCLUDED_DIA_INTERFACE_CONVERSATION_LISTENER__
#define __INCLUDED_DIA_INTERFACE_CONVERSATION_LISTENER__

#include <dia_core.h>

namespace dia {

namespace security {

class SecurityLevel;
enum class SecurityLevelStatus;

}

namespace engine {

// GUID generated with https://www.guidgenerator.com/
// CRC32 Hash calculated with https://www.fileformat.info/tool/hash.htm
constexpr IID IID_CONVERSATION          = 0xb84eee40U; // CRC32 of {FF8AC830-1430-4838-BC1B-3A34A4185EDA}
constexpr IID IID_CONVERSATION_LISTENER = 0x5433b1f3U; // CRC32 of {2BE9A79D-7CDA-49CE-81DB-40F154781EB1}

class Session;
class Conversation;
class ConversationSessionListener;

/// @brief IConversationListener class
/// @version IConversationListener_MAJOR_1
/// @version IConversationListener_MINOR_0
class IConversationListener
   : public virtual ukernel::Listener
{
   DIA_DECL_INTERFACE_IID( IID_CONVERSATION_LISTENER )

public:
   virtual void vOnConversationStatusUpdate( const Conversation& f_conversation, bool f_newStatus, bool f_oldStatus )                                                                                 = 0;
   virtual void vOnConversationSessionUpdate( const Conversation& f_conversation, const Session* f_newSession_p, const Session* f_oldSession_p )                                                            = 0;
   virtual void vOnConversationSecurityLevelUpdate( const Conversation& f_conversation, std::shared_ptr<const security::SecurityLevel> f_securityLevel_p, security::SecurityLevelStatus f_oldStatus ) = 0;
   virtual void vOnConversationS3TimerElapsed( const Conversation& f_conversation )                                                                                                                   = 0;

protected:
   //! virtual base class destructor
   ~IConversationListener() override
   {
   }
};

/**
 *
 *  \class IConversationListenerImpl
 *
 */

class IConversationListenerImpl
   : public IConversationListener
{
public:
   void vOnConversationStatusUpdate( const Conversation& f_conversation, bool f_newStatus, bool f_oldStatus ) override
   {
      (void) f_conversation;
      (void) f_newStatus;
      (void) f_oldStatus;
   }

   void vOnConversationSecurityLevelUpdate( const Conversation& f_conversation, std::shared_ptr<const security::SecurityLevel> f_securityLevel_p, security::SecurityLevelStatus f_oldStatus ) override
   {
      (void) f_conversation;
      (void) f_securityLevel_p;
      (void) f_oldStatus;
   }

   void vOnConversationSessionUpdate( const Conversation& f_conversation, const Session* f_newSession_p, const Session* f_oldSession_p ) override
   {
      (void) f_conversation;
      (void) f_newSession_p;
      (void) f_oldSession_p;
   }

   void vOnConversationS3TimerElapsed( const Conversation& f_conversation ) override
   {
      (void) f_conversation;
   }

protected:
   //! virtual base class destructor
   ~IConversationListenerImpl() override
   {
   }
};

/**
 *
 *  \class IConversationNotifier
 *
 */
class IConversationNotifier
   : public IConversationListener,
     public ukernel::Notifier<IConversationListener>
{
public:
   DIA_M_ADD_NOTIFIER_THREE_ARG( vOnConversationStatusUpdate, const Conversation&, bool, bool );
   DIA_M_ADD_NOTIFIER_THREE_ARG( vOnConversationSecurityLevelUpdate, const Conversation&, std::shared_ptr<const security::SecurityLevel>, security::SecurityLevelStatus );
   DIA_M_ADD_NOTIFIER_THREE_ARG( vOnConversationSessionUpdate, const Conversation&, const Session*, const Session* );
   DIA_M_ADD_NOTIFIER_ONE_ARG( vOnConversationS3TimerElapsed, const Conversation& );
};

} // namespace engine

} // namespace dia
#endif /* __INCLUDED_DIA_INTERFACE_CONVERSATION_LISTENER__ */
