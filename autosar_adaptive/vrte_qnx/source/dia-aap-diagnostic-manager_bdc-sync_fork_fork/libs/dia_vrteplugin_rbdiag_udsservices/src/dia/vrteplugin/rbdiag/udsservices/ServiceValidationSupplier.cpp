/*!
 * \file
 *
 * \brief      ServiceValidationSupplier class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_vrteplugin_rbdiag_udsservices
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#include "ServiceValidationSupplier.h"
#include <dia_InterfaceManager.h>
#include <dia_IPermissionCheckSupplierListener.h>
#include <dia_DiagSession.h>
#include <dia_EngineUds.h>
#include <dia_EngineManager.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

ServiceValidationSupplier::~ServiceValidationSupplier()
{
}

dia::tDiaResult ServiceValidationSupplier::activate()
{
   DIA_TR_SCOPE();
   auto pInterfaceManager = ukernel::getInstanceOfInterfaceManager();

   if( nullptr == pInterfaceManager )
   {
      DIA_TR_ERR( "pInterfaceManager is null." );

      return dia::DIA_FAILED;
   }

   pInterfaceManager->setInterface<engine::IPermissionCheckSupplier>( this );

   return dia::DIA_SUCCESS;
}

dia::tDiaResult ServiceValidationSupplier::deactivate()
{
   DIA_TR_SCOPE();
   auto pInterfaceManager = ukernel::getInstanceOfInterfaceManager();

   if( nullptr == pInterfaceManager )
   {
      DIA_TR_ERR( "pInterfaceManager is null." );

      return dia::DIA_FAILED;
   }

   pInterfaceManager->unsetInterface<engine::IPermissionCheckSupplier>( this );

   return dia::DIA_SUCCESS;
}

tDiaResult ServiceValidationSupplier::validatePermissionCheckSupplier( engine::MessageBuffer const& f_MsgBuffer )
{
   return validatePermissionCheck( f_MsgBuffer );
}

tDiaResult ServiceValidationSupplier::confirmPermissionCheckSupplier( uint8_t const f_ConfirmationStatusType, const std::shared_ptr<ukernel::Message>& f_message_sp )
{
   return confirmPermissionCheck( f_ConfirmationStatusType, f_message_sp );
}

tDiaResult ServiceValidationSupplier::onTimeout()
{
   return onTimeoutCommon();
}

tDiaResult ServiceValidationSupplier::onCancel()
{
   return onCancelCommon();
}

void ServiceValidationSupplier::callPermissionCheckListener( tDiaResult retCode )
{
   DIA_TR_SCOPE();
   auto               engineMgr_p = engine::getInstanceOfEngineManager();
   engine::EngineUds* engineUds_p { nullptr };

   if( nullptr != engineMgr_p )
   {
      engineMgr_p->queryEngineUdsServer( engine::DIA_UID_ENGINE_CUSTOMER_UDS, &engineUds_p );
   }
   else
   {
      DIA_TR_WRN( "engineMgr_p is nullptr." );
   }

   if( !engineUds_p )
   {
      DIA_TR_ERR( "Failed: queryEngineUdsServer()" );

      return;
   }

   engine::IPermissionCheckSupplierListener* pListener = nullptr;

   if( ( ukernel::queryListener<engine::IPermissionCheckSupplierListener>( &pListener ) != DIA_SUCCESS ) || !pListener )
   {
      DIA_TR_ERR( "Failed: queryListener<engine::IPermissionCheckSupplierListener>()" );

      return;
   }

   DIA_TR_INF( "Response to dia::engine" );

   auto listenerFunctor =
      std::make_shared<ukernel::FunctorOneArgNoReturnValue<engine::IPermissionCheckSupplierListener, tDiaResult>>
         ( pListener, &engine::IPermissionCheckSupplierListener::onPermissionCheckSupplierResult, retCode );

   engineUds_p->vEmit( new ukernel::EventIntMsgRxGeneric( listenerFunctor ) );
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
