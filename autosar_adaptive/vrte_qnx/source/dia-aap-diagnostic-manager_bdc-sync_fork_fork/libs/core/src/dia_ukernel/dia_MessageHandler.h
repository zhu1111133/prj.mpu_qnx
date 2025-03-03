/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ukernel
 *
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_MESSAGE_HANDLER_H_INCLUDED
#define DIA_UCORE_MESSAGE_HANDLER_H_INCLUDED
// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

class Message;

class MessageHandler
{
public:
   //! class constructor
   MessageHandler()
   {
   }

   //! class constructor with next handler passed
   MessageHandler( std::shared_ptr<MessageHandler> pNextHandler )
      : m_spNextHandler{ pNextHandler }
   {
   }

   //! class destructor
   virtual ~MessageHandler()
   {
   }

   //! assign the next handler in the chain of responsibility
   void setNextHandler( const std::shared_ptr<MessageHandler> nextHandler )
   {
      m_spNextHandler = nextHandler;
   }

   //! Add next handler in the chain of responsibility at the end.
   //!
   //! \param[in] f_NextHandler -- next handler (added at the end)
   void addHandlerBack( std::shared_ptr<MessageHandler> f_NextHandler );

   //! return pointer to the next handler
   [[deprecated("Use >> const std::shared_ptr<MessageHandler> getNextHandler() const << instead.")]]
   const std::shared_ptr<MessageHandler> getHandler() const
   {
      return getNextHandler();
   }

   //! return pointer to the next handler
   const std::shared_ptr<MessageHandler> getNextHandler() const
   {
      return m_spNextHandler;
   }

   //! method to be implemented by concrete handlers for processing incoming messages. Return value of DIA_SUCCESS indicates that the message was handled within the chain of handlers
   virtual tDiaResult handleMessage( std::shared_ptr<Message> f_msg_sp );

   //! \brief Cancel processing message based on the received message identifier
   //!
   //! \details method to be implemented by concrete handler to cancel the message being processed. Return value of DIA_SUCCESS indicates that the cancellation was processed within the chain of handlers
   //!
   //! \return Result of processing cancel
   //! \retval DIA_SUCCESS indicates that the cancellation was processed within the chain of handlers
   //! \retval DIA_E_NOT_AVAILABLE indicates that the cancellation was not processed within the chain of handlers
   virtual tDiaResult cancelMessage( uint16_t const f_msgIdentifier );

   //! in case a concrete handle will not consume the received message it may forward it to the next handler within the chain
   tDiaResult iterateThroughHandlers( std::shared_ptr<Message> f_msg_sp );

protected:
   //! \brief Iterate handlers for cancellation
   //!
   //! \details in case a concrete handle will not consume the cancellation it may forward it to the next handler within the chain
   //!
   //! \return Result of forwarding cancel
   //! \retval DIA_SUCCESS indicates that the cancellation was processed within the chain of handlers
   //! \retval DIA_E_NOT_AVAILABLE indicates that the cancellation was not processed within the chain of handlers
   tDiaResult iterateHandlersForCancellation( uint16_t const f_msgIdentifier );

protected:
   //! pointer to the next handler within the chain of responsibility
   std::shared_ptr<MessageHandler> m_spNextHandler { nullptr };
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_MESSAGE_HANDLER_H_INCLUDED
