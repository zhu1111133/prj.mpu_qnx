/*!
 * \file
 *
 * \brief      Supplier Permission Check Validator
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

#include <dia_InterfaceManager.h>
#include "dia_ValidatorPermissionCheckSupplier.h"

namespace dia {

namespace engine {

//---------------------------------------------------------------------------------------------------------------------

ValidatorPermissionCheckSupplier::~ValidatorPermissionCheckSupplier()
{
   DIA_TR_SCOPE();
}

//---------------------------------------------------------------------------------------------------------------------

tDiaResult ValidatorPermissionCheckSupplier::validateMessage( MessageBuffer const& msg )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Validator \"%s\": validating diagnostic request", this->getName().c_str() );

   tDiaResult retCode { DIA_E_NOT_AVAILABLE };

   IPermissionCheckSupplier* pInterface = nullptr;

   if( ( DIA_SUCCESS == ukernel::queryInterface<IPermissionCheckSupplier>( &pInterface ) ) && ( nullptr != pInterface ) )
   {
      // Set the listener before posting msg for validation
      (void) ukernel::setInterfaceListener<IPermissionCheckSupplierListener>( this );

      retCode = pInterface->validatePermissionCheckSupplier( msg );
   }
   else
   {
      DIA_TR_ERR( "ValidatorPermissionCheckSupplier::validateMessage: queryInterface failed" );
   }

   if( DIA_SUCCESS == retCode )
   {
      // successfully forwarded the validation request and now waiting for the result
      retCode = DIA_E_RESPONSE_PENDING;
   }
   else
   {
      // some error occurred. no interface, not able to forward, ...
      DIA_TR_ERR( "ValidatorPermissionCheckSupplier: validation processing error (code = 0x%08x)", retCode );
      //! \todo: Validator story: dead code needs to be clarified in follow-up story
      //      sendValidationResult(retCode);
   }

   return retCode;
}

//---------------------------------------------------------------------------------------------------------------------

void ValidatorPermissionCheckSupplier::onPermissionCheckSupplierResult( tDiaResult const f_Response )
{
   DIA_TR_SCOPE();

   DIA_TR_MIN( "Response for Supplier Permission Check %u", f_Response );

   (void) ukernel::unsetInterfaceListener<IPermissionCheckSupplierListener>( this );

   sendValidationResult( f_Response );
}

//---------------------------------------------------------------------------------------------------------------------

void ValidatorPermissionCheckSupplier::onTimeout()
{
   DIA_TR_SCOPE();

   (void) ukernel::unsetInterfaceListener<IPermissionCheckSupplierListener>( this );

   IPermissionCheckSupplier* pInterface = nullptr;

   if( ( DIA_SUCCESS == ukernel::queryInterface<IPermissionCheckSupplier>( &pInterface ) ) && ( nullptr != pInterface ) )
   {
      DIA_TR_INF( "ValidatorPermissionCheckSupplier::onTimeout: process timeout" );
      (void) pInterface->onTimeout();
   }
   else
   {
      DIA_TR_ERR( "ValidatorPermissionCheckSupplier::onTimeout: queryInterface failed" );
   }
}

void ValidatorPermissionCheckSupplier::confirmPermissionCheck( uint8_t f_ConfResult, const std::shared_ptr<ukernel::Message>& f_message_sp )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "Send confirmation status to Supplier Check: %u", f_ConfResult );

   IPermissionCheckSupplier* pInterface = nullptr;

   if( ( DIA_SUCCESS == ukernel::queryInterface<IPermissionCheckSupplier>( &pInterface ) ) && ( nullptr != pInterface ) )
   {
      DIA_TR_INF( "Processing: queryInterface done." );
      (void) pInterface->confirmPermissionCheckSupplier( f_ConfResult, f_message_sp );
   }
}

void ValidatorPermissionCheckSupplier::sendValidationResult( tDiaResult f_Result )
{
   DIA_TR_SCOPE();

   if( m_OnValidationResultCallbackFunction )
   {
      if( Validator::m_diagRequest_p )
      {
         // register the confirmation callback
         Validator::m_diagRequest_p->attachConfirmationCallback(
            [this](uint8_t confResult, const std::shared_ptr<ukernel::Message>& f_message_sp)
               {
                  this->confirmPermissionCheck( confResult, f_message_sp );
               }
            );
      }
      else
      {
         DIA_TR_INF( "m_diagRequest_p is nullptr" );
      }
      m_OnValidationResultCallbackFunction( f_Result );
   }
   else
   {
      DIA_TR_INF( "m_OnValidationResultCallbackFunction is nullptr" );
   }
}

//---------------------------------------------------------------------------------------------------------------------

void ValidatorPermissionCheckSupplier::onCancel()
{
   DIA_TR_SCOPE();

   (void) ukernel::unsetInterfaceListener<IPermissionCheckSupplierListener>( this );

   IPermissionCheckSupplier* pInterface = nullptr;

   if( ( DIA_SUCCESS == ukernel::queryInterface<IPermissionCheckSupplier>( &pInterface ) ) && ( nullptr != pInterface ) )
   {
      DIA_TR_INF( "ValidatorPermissionCheckSupplier::onCancel: process cancel" );
      (void) pInterface->onCancel();
   }
   else
   {
      DIA_TR_ERR( "ValidatorPermissionCheckSupplier::onCancel: queryInterface failed" );
   }
}

} // namespace engine

} // namespace dia
