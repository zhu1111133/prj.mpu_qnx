/*!
 * \file
 *
 * \brief     ServiceValidationManufacturer class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_vrteplugin_rbdiag_udsservices
 *
 * \copyright  (c) 2018-2021 Robert Bosch GmbH. All rights reserved.
 */
#include "ServiceValidationManufacturer.h"
#include <dia_InterfaceManager.h>
#include <dia_IPermissionCheckManufacturerListener.h>
#include <dia_DiagSession.h>
#include <dia_EngineUds.h>
#include <dia_EngineManager.h>

namespace dia {

namespace vrteplugin {

namespace rbdiag {

namespace udsservices {

ServiceValidationManufacturer::~ServiceValidationManufacturer()
{
}

dia::tDiaResult ServiceValidationManufacturer::activate()
{
   DIA_TR_SCOPE();
   auto pInterfaceManager = ukernel::getInstanceOfInterfaceManager();

   if( nullptr == pInterfaceManager )
   {
      DIA_TR_ERR( "pInterfaceManager is null." );

      return dia::DIA_FAILED;
   }

   pInterfaceManager->setInterface<engine::IPermissionCheckManufacturer>( this );

   return dia::DIA_SUCCESS;
}

dia::tDiaResult ServiceValidationManufacturer::deactivate()
{
   DIA_TR_SCOPE();
   auto pInterfaceManager = ukernel::getInstanceOfInterfaceManager();

   if( nullptr == pInterfaceManager )
   {
      DIA_TR_ERR( "pInterfaceManager is null." );

      return dia::DIA_FAILED;
   }

   pInterfaceManager->unsetInterface<engine::IPermissionCheckManufacturer>( this );

   return dia::DIA_SUCCESS;
}

tDiaResult ServiceValidationManufacturer::validatePermissionCheckManufacturer( engine::MessageBuffer const& f_MsgBuffer )
{
   return validatePermissionCheck( f_MsgBuffer );
}

tDiaResult ServiceValidationManufacturer::confirmPermissionCheckManufacturer( uint8_t const f_ConfirmationStatusType, const std::shared_ptr<ukernel::Message>& f_message_sp )
{
   return confirmPermissionCheck( f_ConfirmationStatusType, f_message_sp );
}

tDiaResult ServiceValidationManufacturer::onTimeout()
{
   return onTimeoutCommon();
}

tDiaResult ServiceValidationManufacturer::onCancel()
{
   return onCancelCommon();
}

void ServiceValidationManufacturer::callPermissionCheckListener( tDiaResult retCode )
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

   engine::IPermissionCheckManufacturerListener* pListener = nullptr;

   if( ( ukernel::queryListener<engine::IPermissionCheckManufacturerListener>( &pListener ) != DIA_SUCCESS ) || !pListener )
   {
      DIA_TR_ERR( "Failed: queryListener<engine::IPermissionCheckManufacturerListener>()" );

      return;
   }

   DIA_TR_INF( "Response to dia::engine" );
   auto listenerFunctor =
      std::make_shared<ukernel::FunctorOneArgNoReturnValue<engine::IPermissionCheckManufacturerListener, tDiaResult>>
         ( pListener, &engine::IPermissionCheckManufacturerListener::onPermissionCheckManufacturerResult, retCode );

   engineUds_p->vEmit( new ukernel::EventIntMsgRxGeneric( listenerFunctor ) );
}

} // namespace udsservices

} // namespace rbdiag

} // namespace vrteplugin

} // namespace dia
