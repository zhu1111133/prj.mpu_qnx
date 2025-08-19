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
#include "dia_defsUds.h"
#include <dia_Message.h>
#include <dia_EcuResetHandler.h>
#include <dia_PropertyManager.h>

namespace dia {

namespace engine {

using namespace defsUds;

// ----------------------------------------------------------------------------------------------------------------- //

EcuResetHandler::EcuResetHandler()
   : ukernel::MessageHandler()
{
   DIA_TR_SCOPE();
}

// ----------------------------------------------------------------------------------------------------------------- //

EcuResetHandler::EcuResetHandler( std::shared_ptr<MessageHandler> f_NextHandler )
   : MessageHandler( f_NextHandler )
{
   DIA_TR_SCOPE();
}

// ----------------------------------------------------------------------------------------------------------------- //

EcuResetHandler::~EcuResetHandler()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult EcuResetHandler::handleMessage( std::shared_ptr<ukernel::Message> f_msg_sp )
{
   DIA_TR_SCOPE();

   if( nullptr == f_msg_sp )
   {
      DIA_TR_INF( "invalid pointer!" );

      return DIA_E_INVALID_POINTER;
   }

   tDiaResult retCode { DIA_FAILED };

   if( ukernel::getHashCodeFromString( "UDS" ) == f_msg_sp->getProtocolUID() )
   {
      bool             bEcuResetIsActive { false };
      tDiaResult const propertyGet { dia::props::getProperty( dia::props::DIA_PROP_ECU_RESET_ACTIVE, bEcuResetIsActive ) };

      if( propertyGet != DIA_SUCCESS )
      {
         DIA_TR_ERR( "Failed to retrieve DIA_PROP_ECU_RESET_ACTIVE (errCode = 0x%08X).", propertyGet );
      }
      else
      {
         DIA_TR_INF( "bEcuResetIsActive = %u", bEcuResetIsActive );
      }

      if( bEcuResetIsActive )
      {
         //! skip all messages while EcuReset is active, store the current message for later usage
         // \todo: does this storage make sense? Because if several messages are received, only the last one is stored.
         if( nullptr == m_pBufferedMsg )
         {
            m_pBufferedMsg = f_msg_sp;
         }
         else
         {
            DIA_TR_ERR( "Only one buffered message possible." );
         }
         retCode = DIA_SUCCESS;
      }
      else
      {
         // reset buffered message (future extension: make usage of the stored message, i.e. in case of a previuous KeyOffOn-Reset)
         m_pBufferedMsg = nullptr;
      }
   }
   else
   {
      DIA_TR_INF( "invalid protocol detected (only UDS supported" );
   }

   if( DIA_SUCCESS == retCode )
   {
      // skip UDS message because EcuReset is active
      DIA_TR_INF( "skip received UDS message because of active EcuReset." );
   }
   else
   {
      retCode = MessageHandler::handleMessage( f_msg_sp );
   }

   return retCode;
}

} // namespace engine

} // namespace dia
