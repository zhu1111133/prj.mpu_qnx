/*!
 * \file
 *
 * \brief      Interface for ECUReset used by Manager
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_ecureset
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// TTFis:\> DIA_REQ UDS 03 11 01/60/61
//
//   Request:     11 60
//   Pos. Res.:   51 60
//   Neg. Res.:   7F 11 22

#include "dia_ServiceHandlerGenericECUReset.h"

#include <dia_IEcuResetManager.h>
#include <dia_MessageBuffer.h>
#include <dia_defsUds.h>
#include <dia_LookupKey.h>
#include <dia_trace.h>
#include <dia_InterfaceManager.h>
#include <dia_MicroCore.h>
#include <dia_Factory.h>
#include <dia_PropertyManager.h>

namespace dia {

using namespace engine::defsUds;
namespace ecureset {

ServiceHandlerGenericECUReset* ServiceHandlerGenericECUReset::mpInstance = nullptr;

constexpr uint8_t TYPE_RESET_INDEX = 1U; // Subfunction position in the Message buffer
constexpr uint8_t DATA_LENGTH      = 2U;

// pir2hi: It is not optimal that the same define can be found in several modules. We should think about a common header file for these defines
constexpr uint16_t DIA_C_U16_SRVDISPATCHER_KEY_LENGTH_NOT_USED = 0xFFFFU;

ServiceHandlerGenericECUReset::ServiceHandlerGenericECUReset()
   : ukernel::Object(),
     ukernel::Listener(),
     engine::ServiceHandlerUDSWithSPR( "dia_ServiceHandlerGenericECUReset", DIA_C_U8_UDS_SID_ECU_RESET ),
     ecureset::IEcuResetListenerImpl()
{
   DIA_TR_SCOPE();
}

//------------------------------------------------------------------------------------------------------------------ //

ServiceHandlerGenericECUReset::~ServiceHandlerGenericECUReset()
{
   (void) ukernel::unsetInterfaceListener<ecureset::IEcuResetListener>( this );
}

//------------------------------------------------------------------------------------------------------------------ //

tDiaResult ServiceHandlerGenericECUReset::makeLookupKeys( std::vector<engine::LookupKey*>& f_Keys )
{
   DIA_TR_SCOPE();

   tDiaResult retValue = DIA_SUCCESS;

   if( mLookupKeys.empty() )
   {
      ecureset::IEcuResetManager* pInterface = nullptr;

      if( ( DIA_SUCCESS == ukernel::queryInterface<ecureset::IEcuResetManager>( &pInterface, getInstanceId() ) ) && pInterface )
      {
         // query for the given EcuResetStrategy
         std::shared_ptr<ecureset::EcuResetStrategy> pEcuResetStrategy = nullptr;

         auto ecuresetRep = pInterface->getEcuResetStrategies();

         DIA_TR_INF( "Size of ecureset rep: %d", ecuresetRep.size() );

         for( auto const& cIter : ecuresetRep )
         {
            if( nullptr != cIter.second )
            {
               ecureset::ResetType ecuResetType = cIter.second->getResetType();
               DIA_TR_INF( "ecuResetType: 0x%02x", ecuResetType );
               mLookupKeys.push_back( new engine::LookupKey( DIA_C_U8_UDS_SID_ECU_RESET, (ecureset::ResetType) ecuResetType, DIA_C_U16_SRVDISPATCHER_KEY_LENGTH_NOT_USED ) );
            }
         }
      }
      else
      {
         DIA_TR_ERR( "Processing: queryInterface failed" );
         retValue = DIA_FAILED;
      }
   }

   f_Keys = mLookupKeys;

   return retValue;
}

//------------------------------------------------------------------------------------------------------------------ //

void ServiceHandlerGenericECUReset::vProcessRequest( std::vector<tArgsType> const& /* f_VecArgs */ )
{
   DIA_TR_SCOPE();
   mpInstance = this;
   bool     errorDetected = true;
   uint32_t dataLen       = oDiagMsgBuffer().u32GetDataLength();
   uint8_t  subfunction   = oDiagMsgBuffer().u8GetData( TYPE_RESET_INDEX, DIA_C_U8_UDS_SUBID_MASK ); // mask out the SPR bit

   DIA_TR_INF( "Reset Type Subfunc ID: 0x%02x datalen %d ", subfunction, dataLen );

   // is not used ... needed?
   auto microCore_p { ukernel::getInstanceOfMicroCore() };

   if( nullptr != microCore_p )
   {
      if( ( DATA_LENGTH < dataLen ) || ( 0U == dataLen ) ) // Check length of message
      {
         DIA_TR_INF( "UDS message is of invalid length" );
         vSendErrorCodeAsNRC( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT ); // send NRC 0x13 for invalid request length

         return;
      }

      ecureset::IEcuResetManager* pInterface = nullptr;

      if( ( DIA_SUCCESS == ukernel::queryInterface<ecureset::IEcuResetManager>( &pInterface, getInstanceId() ) ) && pInterface )
      {
         (void) ukernel::setInterfaceListener<ecureset::IEcuResetListener>( this );

         DIA_TR_INF( "queryInterface" );

         // query for the given EcuResetStrategy
         std::shared_ptr<ecureset::EcuResetStrategy> ecuResetStrategy_sp { nullptr };

         if( ( DIA_SUCCESS == pInterface->queryEcuResetStrategyByResetType( subfunction, ecuResetStrategy_sp ) ) && ( nullptr != ecuResetStrategy_sp ) )
         {
            // Process EcuReset
            DIA_TR_INF( "Calling handleRequest()" );

            ecuResetStrategy_sp->setMessage( oDiagMsgBuffer().getMessage() );

            if( DIA_SUCCESS == ecuResetStrategy_sp->handleRequest() )
            {
               errorDetected = false;
            }
         }
         else
         {
            DIA_TR_ERR( "handleRequest for ecureset via Interface failed!" );
         }
      }
      else
      {
         DIA_TR_ERR( "IEcuResetManager - pInterface points to null" );
      }

      if( errorDetected )
      {
         vSendErrorCodeAsNRC( DIA_E_CONDITIONS_NOT_CORRECT );
      }
   }
   else
   {
      DIA_TR_ERR( "microCore_p points to null" );
   }
}

//------------------------------------------------------------------------------------------------------------------ //

void ServiceHandlerGenericECUReset::postProcessRequest()
{
   DIA_TR_SCOPE();

   uint8_t const               subfunction = oDiagMsgBuffer().u8GetData( TYPE_RESET_INDEX, DIA_C_U8_UDS_SUBID_MASK ); // mask out the SPR bit
   ecureset::IEcuResetManager* pInterface  = nullptr;

   if( ( DIA_SUCCESS == ukernel::queryInterface<ecureset::IEcuResetManager>( &pInterface, getInstanceId() ) ) && ( nullptr != pInterface ) )
   {
      (void) ukernel::setInterfaceListener<ecureset::IEcuResetListener>( this );
      DIA_TR_INF( "queryInterface" );
      // query for the given EcuResetStrategy
      std::shared_ptr<ecureset::EcuResetStrategy> pEcuResetStrategy = nullptr;

      if( ( DIA_SUCCESS == pInterface->queryEcuResetStrategyByResetType( subfunction, pEcuResetStrategy ) ) && ( nullptr != pEcuResetStrategy ) )
      {
         // Process EcuReset in the post processing phase
         DIA_TR_INF( "Calling onTxConfirmation( )" );
         pEcuResetStrategy->onTxConfirmation();
      }
      else
      {
         DIA_TR_ERR( "--- handleRequest for ecureset via Interface failed!!!!" );
      }
   }
   else
   {
      DIA_TR_ERR( "--- IEcuResetManager - pInterface points to null" );
   }
}

//------------------------------------------------------------------------------------------------------------------ //

void ServiceHandlerGenericECUReset::vOnEcuResetPositiveUpdate( uint8_t f_ResetType, uint8_t f_PowerDownTime )
{
   DIA_TR_SCOPE();
   std::vector<uint8_t> result;

   // Send the powerDownTime only if subfunction is 0x04
   if( DIA_C_U8_UDS_RESET_ENABLE_RAPID_SHUTDOWN == f_ResetType )
   {
      result.push_back( f_PowerDownTime );
   }

   (void) ukernel::unsetInterfaceListener<ecureset::IEcuResetListener>( this );
   uint32_t const length { 2U };

   vSendPositiveResponseBeforeProcessing( static_cast<uint32_t>( length + result.size() ), result );
}

//------------------------------------------------------------------------------------------------------------------ //

void ServiceHandlerGenericECUReset::vOnEcuResetNegativeUpdate( tDiaResult f_nrc )
{
   DIA_TR_SCOPE();
   (void) ukernel::unsetInterfaceListener<ecureset::IEcuResetListener>( this );

   auto microCore_p = ukernel::getInstanceOfMicroCore();

   if( nullptr != microCore_p )
   {
      auto const pFactory = getFactory();

      if( nullptr != pFactory )
      {
         vSendErrorCodeAsNRC( f_nrc );
      }
      else
      {
         DIA_TR_ERR( "pFactory points to null" );
      }
   }
   else
   {
      DIA_TR_ERR( "microCore_p points to null" );
   }
}

//------------------------------------------------------------------------------------------------------------------ //

void ServiceHandlerGenericECUReset::onSendResponse( tDiaResult f_resultCode, std::shared_ptr<ecureset::EcuResetStrategy> /*f_Strategy*/ )
{
   DIA_TR_SCOPE();

   if( nullptr != mpInstance )
   {
      if( DIA_SUCCESS == f_resultCode )
      {
         DIA_TR_INF( "Send positive response" );
         uint32_t const       length { 2U };
         std::vector<uint8_t> dataToAppend;
         bool                 activeEcuResetVal { true };
         tDiaResult           resultPropSet { props::setProperty( props::DIA_PROP_ECU_RESET_ACTIVE, activeEcuResetVal ) };

         if( DIA_SUCCESS != resultPropSet )
         {
            DIA_TR_ERR( "Set property DIA_PROP_ECU_RESET_ACTIVE failed" );
         }

         mpInstance->vSendPositiveResponseBeforeProcessing( static_cast<uint32_t>( length + dataToAppend.size() ), dataToAppend ); // for a uniform representation we add the size even if it is zero here
      }
      else
      {
         auto microCore_p { ukernel::getInstanceOfMicroCore() };

         if( nullptr != microCore_p )
         {
            DIA_TR_INF( "Send negative response. NRC = %d", f_resultCode );
            mpInstance->vSendErrorCodeAsNRC( f_resultCode );
         }
         else
         {
            DIA_TR_ERR( "microCore_p points to null" );
         }
      }
   }
}

//------------------------------------------------------------------------------------------------------------------ //

void ServiceHandlerGenericECUReset::vOnCancel()
{
   DIA_TR_SCOPE();

   uint8_t const subfunction { oDiagMsgBuffer().u8GetData( TYPE_RESET_INDEX, DIA_C_U8_UDS_SUBID_MASK ) };               // mask out the SPR bit

   ecureset::IEcuResetManager* pInterface = nullptr;

   if( nullptr != mpInstance )
   {
      if( ( DIA_SUCCESS == ukernel::queryInterface<ecureset::IEcuResetManager>( &pInterface, getInstanceId() ) ) && pInterface )
      {
         std::shared_ptr<ecureset::EcuResetStrategy> pEcuResetStrategy = nullptr;

         if( ( DIA_SUCCESS == pInterface->queryEcuResetStrategyByResetType( subfunction, pEcuResetStrategy ) ) && ( nullptr != pEcuResetStrategy ) )
         {
            // Cancel EcuReset
            DIA_TR_INF( "Calling vOnEcuResetCancel()" );
            pEcuResetStrategy->vOnEcuResetCancel();
         }
         else
         {
            DIA_TR_ERR( "calling vOnEcuResetCancel failed!" );
         }
      }
      else
      {
         DIA_TR_ERR( "IEcuResetManager - pInterface points to null" );
      }
   }
}

//------------------------------------------------------------------------------------------------------------------ //

void ServiceHandlerGenericECUReset::onSendCancellationConfirmed( std::shared_ptr<ecureset::EcuResetStrategy> /*f_Strategy*/ )
{
   DIA_TR_SCOPE();

   if( nullptr != mpInstance )
   {
      DIA_TR_INF( "Send cancellation confirmed response" );
      mpInstance->vCancellationConfirmed();
   }
}

} // namespace ecureset

} // namespace dia
