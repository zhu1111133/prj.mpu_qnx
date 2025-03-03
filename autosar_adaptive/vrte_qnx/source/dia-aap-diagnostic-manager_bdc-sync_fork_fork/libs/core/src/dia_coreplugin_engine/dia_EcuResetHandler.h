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
 * \copyright  (c) 2021-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_ENGINE_DIA_ECU_RESET_HANDLER_H_INCLUDED
#define DIA_PLUGIN_ENGINE_DIA_ECU_RESET_HANDLER_H_INCLUDED

#include <dia_MessageHandler.h>

namespace dia {

namespace engine {

class MessageBuffer;

class EcuResetHandler
   : public ukernel::MessageHandler
{
   DECL_DEPRECATED_COPYCONSTRUCTOR_AND_ASSIGNMENTOPERATOR( EcuResetHandler );

public:
   //! class constructor
   EcuResetHandler();

   //! class constructor with next hanndler passed
   EcuResetHandler( std::shared_ptr<ukernel::MessageHandler> nextHandler );

   //! class destructor
   ~EcuResetHandler() override;

   //! method to be implemented by concrete handlers for processing incoming messages. Return value of DIA_SUCCESS indicates that the message was handled within the chain of handlers
   tDiaResult handleMessage( std::shared_ptr<ukernel::Message> f_msg_sp ) override;

protected:
   std::shared_ptr<ukernel::Message> m_pBufferedMsg;
};

} // namespace engine

} // namespace dia

#endif // DIA_PLUGIN_ENGINE_DIA_ECU_RESET_HANDLER_H_INCLUDED
