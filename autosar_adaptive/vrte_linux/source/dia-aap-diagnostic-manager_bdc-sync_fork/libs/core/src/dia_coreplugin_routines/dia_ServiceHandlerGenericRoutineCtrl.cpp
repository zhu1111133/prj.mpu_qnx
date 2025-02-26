/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_routines
 *
 * \copyright  (c) 2012-2021 Robert Bosch GmbH. All rights reserved.
 */
#include <dia_core.h>

#include <dia_RoutineCtrlManager.h>
#include <dia_Routine.h>
#include "dia_MessageBuffer.h"
#include <dia_InterfaceManager.h>
#include <dia_LookupKey.h>
#include <dia_defsUds.h>
#include <dia_Factory.h>
#include "dia_ServiceHandlerGenericRoutineCtrl.h"
#include <dia_MicroCore.h>

namespace dia {

using namespace engine::defsUds;
namespace routines {

constexpr uint16_t DIA_U16_ROUTINE_CTRL_DEFAULT_INDEX_START_DATA = 4U;    // index for payload start in the message
constexpr uint16_t DIA_U16_ROUTINE_CTRL_MIN_LENGTH               = 4U;    // sid + 2 byte did + ctrl byte
constexpr uint16_t DIA_U16_ROUTINE_CTRL_DEFAULT_TIMEOUT_VALUE    = 10000U;
constexpr uint16_t DIA_C_U16_SRVDISPATCHER_KEY_LENGTH_NOT_USED   = 0xFFFFU;

ServiceHandlerGenericRoutineCtrl::ServiceHandlerGenericRoutineCtrl( void )
   : ukernel::Object(),
     ukernel::Listener(),
     engine::ServiceHandlerUDSWithSPR( "dia_ServiceHandlerGenericRoutineCtrl", DIA_C_U8_UDS_SID_ROUTINE_CONTROL ),
     routines::IRoutineControlListener(),
     mpRtCtrlInterface( routines::getInstanceOfRoutineControlManager() ),
     mUID( 0 ),
     mRoutineOption( routines::RoutineOption::UNKNOWN ),
     mPayloadIndex( DIA_U16_ROUTINE_CTRL_DEFAULT_INDEX_START_DATA )
{
   DIA_TR_SCOPE();
}

//------------------------------------------------------------------------------

ServiceHandlerGenericRoutineCtrl::~ServiceHandlerGenericRoutineCtrl()
{
   mpRtCtrlInterface = nullptr;
}

//------------------------------------------------------------------------------

void ServiceHandlerGenericRoutineCtrl::vReset()
{
   mUID           = 0U; // hash code not calculated
   mRoutineOption = routines::RoutineOption::UNKNOWN;
   mResults.clear();
}

//------------------------------------------------------------------------------

uint32_t ServiceHandlerGenericRoutineCtrl::getProcessingTimeoutValue() const
{
   DIA_TR_SCOPE();

   uint32_t maxTime { DIA_U16_ROUTINE_CTRL_DEFAULT_TIMEOUT_VALUE };

   if( m_hasSpecificProcessingTimeoutValue )
   {
      maxTime = m_specificProcessingTimeoutValue;
      DIA_TR_INF( "Maximum Processing Time from config: %u", maxTime );
   }
   else
   {
      routines::IRoutineControl* pRCtrlMgr { nullptr };

      if( DIA_SUCCESS == ukernel::queryInterface<routines::IRoutineControl>( &pRCtrlMgr, getInstanceId() ) )
      {
         // extract the identifier from the message buffer and convert to the corresponding signal type
         //dia_eRoutineID id = eGetRoutineID(extractRoutineID());
         UID const uid { getRoutineID( extractRoutineID() ) };

         DIA_TR_INF( "Routine ID: %d", uid );

         if( uid != routines::DIA_EN_RTCTRL_ID_UNKNOWN )
         {
            std::shared_ptr<routines::Routine> pRoutine = nullptr;

            if( ( nullptr != mpRtCtrlInterface ) &&
                ( mpRtCtrlInterface->queryRoutine( uid, /*&*/ pRoutine ) == DIA_SUCCESS ) &&
                ( nullptr != pRoutine ) )
            {
               maxTime = pRoutine->getMaxProcessingTime();
               DIA_TR_INF( "Maximum Processing Time for Routine: %u", maxTime );
            }
         }
      }
   }

   DIA_TR_INF( "##### TIMEOUT VALUE: %d ms", maxTime );

   return maxTime;
}

//------------------------------------------------------------------------------

void ServiceHandlerGenericRoutineCtrl::vProcessRequest( const std::vector<tArgsType>& /*vecArgs*/ )
{
   DIA_TR_SCOPE();

   // data length contains at least sid, ctrl byte and DID --> 4 bytes minimum
   uint32_t const dataLength = oDiagMsgBuffer().u32GetDataLength();

   if( dataLength < DIA_U16_ROUTINE_CTRL_MIN_LENGTH )
   {
      DIA_TR_ERR( "dataLength is shorter than %d", DIA_U16_ROUTINE_CTRL_MIN_LENGTH );
      vSendErrorCodeAsNRC( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );

      return;
   }

   // check that we have access to the routine control manager
   if( DIA_SUCCESS != ukernel::queryInterface<routines::IRoutineControl>( &mpRtCtrlInterface, getInstanceId() ) )
   {
      DIA_TR_ERR( "querySysAdapterInterface failed" );
      vSendErrorCodeAsNRC( DIA_E_GENERAL_PROGRAMMING_FAILURE );

      return;
   }

   // initialize members
   vReset();
   std::shared_ptr<routines::Routine> pRoutine = nullptr;

   // query for the given routine control
   if( ( mpRtCtrlInterface->queryRoutineByUdsRoutineID( extractRoutineID(), /*&*/ pRoutine ) == DIA_SUCCESS ) && ( nullptr != pRoutine ) )
   {
      mUID = pRoutine->getUID();
      DIA_TR_INF( "mUID was set to %d", mUID );
   }

   if( 0U == mUID )
   {
      DIA_TR_ERR( "UNKNOWN ROUTINE ID !!" );
      vSendErrorCodeAsNRC( DIA_E_OUT_OF_RANGE );

      return;
   }
   DIA_TR_INF( "dia_ServiceHandlerGenericRoutineCtrl::vProcessRequest3()" );

   // extract control state 1
   mRoutineOption = extractRoutineOption();

   DIA_TR_INF( "RoutineControlEntryOption: 0x%02x", static_cast<uint32_t>( mRoutineOption ) );

   if( nullptr != pRoutine )
   {
      (void) ukernel::setInterfaceListener<IRoutineControlListener>( this );

      tDiaResult retCode { DIA_SUCCESS };

      switch( mRoutineOption )
      {
         case routines::RoutineOption::START:
         {
            retCode = startRoutine( *pRoutine );

            if( retCode != DIA_SUCCESS )
            {
               DIA_TR_ERR( "FAILED (START ROUTINE REQUEST) !!" );
            }
         }
         break;

         case routines::RoutineOption::STOP:
         {
            retCode = stopRoutine( *pRoutine );

            if( retCode != DIA_SUCCESS )
            {
               DIA_TR_ERR( "FAILED (STOP ROUTINE REQUEST) !!" );
            }
         }
         break;

         case routines::RoutineOption::RESULT_GET:
         {
            retCode = getRoutineResult( *pRoutine );

            if( retCode != DIA_SUCCESS )
            {
               DIA_TR_ERR( "FAILED (GET ROUTINE RESULT) !!" );
            }
         }
         break;

         default:
         {
            DIA_TR_ERR( "UNKNOWN ROUTINE CONTROL ENTRY OPTION !!" );
            (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( this );
            retCode = DIA_E_SUBFUNCTION_NOT_SUPPORTED;
         }
         break;
      }

      if( retCode != DIA_SUCCESS )
      {
         vSendErrorCodeAsNRC( retCode );
      }
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult ServiceHandlerGenericRoutineCtrl::startRoutine( routines::Routine& routine )
{
   DIA_TR_SCOPE();

   // fill the parameter vector with data extracted from the UDS message
   std::vector<uint8_t> params;

   mResults.clear();    // clear the result vector.
   engine::MessageBuffer& msgBuffer     = oDiagMsgBuffer();
   uint32_t               msgBufferLen  = msgBuffer.u32GetDataLength();
   uint32_t               payloadIndex  = getPayloadIndex();
   uint8_t const*         msgBufferData = msgBuffer.u8GetBuffer();

   params.assign( msgBufferData + payloadIndex, msgBufferData + msgBufferLen );

   // start routine and fill result vector if routine was completed
   tDiaResult retCode = routine.start( params, routines::DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE );

   if( retCode == DIA_SUCCESS )
   {
      if( routine.isResultReady() )
      {
         (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( this );

         DIA_TR_INF( "bIsResultReady returned true" );

         // routine was completed, so fill the result vector and return positive response if result vector was filled properly
         retCode = routine.requestResult( mResults );

         if( retCode == DIA_SUCCESS )
         {
            DIA_TR_INF( "vSendRoutineCtrlPositiveResponse(%d,mResults.size()=%d)", mUID, mResults.size() );
            vSendRoutineCtrlPositiveResponse( mUID, mResults );
         }
         else
         {
            DIA_TR_INF( "requestResult returned !=DIA_SUCCESS retCode=0x%08X", retCode );
         }
      }
      else
      {
         // routine was started successfully, but is not yet complete. We have to wait asynchronously.
         DIA_TR_INF( "Result is not yet ready." );
      }
   }
   else
   {
      // Failed to start the routine. Negative response will be sent
      (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( this );
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult ServiceHandlerGenericRoutineCtrl::stopRoutine( routines::Routine& routine )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_SUCCESS;

   mResults.clear(); // clear the result vector

   if( !routine.isSubfunctionStopSupported() )
   {
      retCode = DIA_E_SUBFUNCTION_NOT_SUPPORTED;
      DIA_TR_INF( "stop() is not supported by this routine" );
   }
   else
   {
      // fill the parameter vector with data extracted from the UDS message
      std::vector<uint8_t> params;

      for( uint32_t i = getPayloadIndex(); i < oDiagMsgBuffer().u32GetDataLength(); i++ )
      {
         params.push_back( oDiagMsgBuffer().u8GetData( i ) );
      }

      // stop routine and fill result vector if routine was completed
      retCode = routine.stop( params );

      if( retCode == DIA_SUCCESS )
      {
         if( routine.isResultReady() )
         {
            (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( this );

            DIA_TR_INF( "bIsResultReady returned true" );

            // routine was completed, so fill the result vector and return positive response if result vector was filled properly
            retCode = routine.requestResult( mResults );

            if( retCode == DIA_SUCCESS )
            {
               DIA_TR_INF( "vSendRoutineCtrlPositiveResponse(%d,mResults.size()=%d)", mUID, mResults.size() );
               vSendRoutineCtrlPositiveResponse( mUID, mResults );
            }
            else
            {
               DIA_TR_INF( "requestResult returned !=DIA_SUCCESS retCode=0x%08X", retCode );
            }
         }
         else
         {
            // routine was stopped successfully, but is not yet complete. We have to wait asynchronously.
            // Since the result is not yet available we should not send a positive feedback
            DIA_TR_INF( "Result is not yet ready." );
         }
      }
      else
      {
         // Failed to stop the routine. Negative response would be sent
         (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( this );
      }
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult ServiceHandlerGenericRoutineCtrl::getRoutineResult( routines::Routine& routine )
{
   DIA_TR_SCOPE();

   tDiaResult retCode = DIA_SUCCESS;

   // fill the parameter vector with data extracted from the UDS message
   std::vector<uint8_t> params;

   mResults.clear(); //clear the result vector.
   engine::MessageBuffer& msgBuffer     = oDiagMsgBuffer();
   uint32_t               msgBufferLen  = msgBuffer.u32GetDataLength();
   uint32_t               payloadIndex  = getPayloadIndex();
   uint8_t const*         msgBufferData = msgBuffer.u8GetBuffer();

   params.assign( msgBufferData + payloadIndex, msgBufferData + msgBufferLen );

   if( !routine.isSubfunctionRequestResultSupported() )
   {
      retCode = DIA_E_SUBFUNCTION_NOT_SUPPORTED;
      DIA_TR_INF( "requestResult() is not supported by this routine" );
   }
   else if( routine.isSubfunctionRequestResultSupported() && routine.isResultReady() )
   {
      (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( this );

      retCode = routine.requestResult( mResults );

      if( retCode == DIA_SUCCESS )
      {
         DIA_TR_INF( "vSendRoutineCtrlPositiveResponse(%d,mResults.size()=%d)", mUID, mResults.size() );
         vSendRoutineCtrlPositiveResponse( mUID, mResults );
      }
      else
      {
         DIA_TR_INF( "requestResult(results) returned != DIA_SUCCESS retCode=0x%08X", retCode );
      }
   }
   else
   {
      // routine was either not started at all or it was started successfully, but is not yet complete. We have to wait asynchronously.
      DIA_TR_INF( "bIsResultReady returned false (Routine not ready yet!!" );

      retCode = routine.requestResultWithOptionRecord( params );

      if( retCode == DIA_SUCCESS )
      {
         if( routine.isResultReady() )
         {
            (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( this );
            retCode = routine.requestResult( mResults );

            if( retCode == DIA_SUCCESS )
            {
               vSendRoutineCtrlPositiveResponse( mUID, mResults );
            }
            else
            {
               DIA_TR_INF( "requestResult(results) returned !=DIA_SUCCESS retCode=0x%08X", retCode );
            }
         }
      }
      else if( retCode == DIA_E_ROUTINE_RESULT_PENDING )
      {
         // result requested but not yet available. we have to wait, but that is ok
         DIA_TR_INF( "Waiting for requested result !!" );
         vSendRoutineCtrlPositiveResponse( mUID, mResults ); // send a positive response stating that the request result is under process
         retCode = DIA_SUCCESS;
      }
      else
      {
         DIA_TR_INF( "requestResult() failed. retCode=0x%08X", retCode );
      }
   }

   return retCode;
}

//------------------------------------------------------------------------------

void ServiceHandlerGenericRoutineCtrl::vOnRoutineUpdate( routines::Routine& routine )
{
   DIA_TR_SCOPE();

   if( ( routine.getUID() == mUID ) && routine.isResultReady() )
   {
      (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( this );

      tDiaResult retCode = routine.requestResult( mResults );

      if( retCode == DIA_SUCCESS )
      {
         vSendRoutineCtrlPositiveResponse( mUID, mResults );
      }
      else
      {
         vSendErrorCodeAsNRC( retCode );
      }
   }
}

//------------------------------------------------------------------------------

void ServiceHandlerGenericRoutineCtrl::vOnRoutineCanceled( routines::Routine& routine )
{
   DIA_TR_SCOPE();

   if( routine.getUID() == mUID )
   {
      (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( this );

      vCancellationConfirmed();
   }
}

//------------------------------------------------------------------------------

uint32_t ServiceHandlerGenericRoutineCtrl::getPayloadIndex()
{
   return mPayloadIndex;
}

//------------------------------------------------------------------------------

void ServiceHandlerGenericRoutineCtrl::vSendRoutineCtrlPositiveResponse( UID uID, std::vector<uint8_t>& data ) const
{
   DIA_TR_SCOPE();

   uint16_t subID = getRoutineUdsID( uID );

   DIA_TR_INF( "vSendRoutineCtrlPositiveResponse: id=0x%02x data.size=%d subID=0x%04x", uID, data.size(), subID );

   if( subID != 0xFFFF )
   {
      // results for this request
      std::vector<uint8_t> results;
      results.push_back( static_cast<uint8_t>( mRoutineOption ) );
      results.push_back( static_cast<uint8_t>( subID >> 8 ) );
      results.push_back( static_cast<uint8_t>( subID ) );

      DIA_TR_INF( "Added hex: %02x %02x %02x", mRoutineOption, ( subID >> 8 ), subID );

      for( auto /*std::vector<uint8_t>::iterator*/ iter = data.begin(); iter != data.end(); ++iter )
      {
         DIA_TR_INF( "Adding 0x%02x to the response !", ( *iter ) );
         results.push_back( *iter );
      }

      vSendPositiveResponse( static_cast<uint32_t>( results.size() + 1 ), &results );
   }
}

//------------------------------------------------------------------------------

void ServiceHandlerGenericRoutineCtrl::vOnTimeout()
{
   DIA_TR_SCOPE();

   (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( this );

   if( mpRtCtrlInterface && ( mUID != routines::DIA_EN_RTCTRL_ID_UNKNOWN ) )
   {
      DIA_TR_INF( "vOnTimeout: Forwarding Timeout... !!" );
      mpRtCtrlInterface->onRoutineTimeout( mUID );
   }

   //Default handling with NRC
   ServiceHandlerUDS::vOnTimeout();
}

//------------------------------------------------------------------------------

void ServiceHandlerGenericRoutineCtrl::vOnCancel()
{
   DIA_TR_SCOPE();

   if( mpRtCtrlInterface && ( mUID != routines::DIA_EN_RTCTRL_ID_UNKNOWN ) )
   {
      DIA_TR_INF( "vOnCancel: Forwarding Cancel... !!" );
      (void) mpRtCtrlInterface->onRoutineCancel( mUID );
   }
}

//------------------------------------------------------------------------------

UID ServiceHandlerGenericRoutineCtrl::getRoutineID( uint16_t subID ) const
{
   //dia_eRoutineID id = DIA_EN_RTCTRL_ID_UNKNOWN;
   UID uid = 0;

   if( mpRtCtrlInterface )
   {
      std::shared_ptr<routines::Routine> pRoutine = nullptr;

      if( ( mpRtCtrlInterface->queryRoutineByUdsRoutineID( subID, /*&*/ pRoutine ) == DIA_SUCCESS ) && pRoutine )
      {
         uid = pRoutine->getUID();
         DIA_TR_INF( "getRoutineID: 0x%04x (1)", uid );
      }
   }

   DIA_TR_INF( "getRoutineID: 0x%04x (2)", uid );

   return uid;
}

//------------------------------------------------------------------------------

uint16_t ServiceHandlerGenericRoutineCtrl::getRoutineUdsID( UID uID ) const
{
   uint16_t udsID = 0xFFFF;

   if( mpRtCtrlInterface )
   {
      std::shared_ptr<routines::Routine> pRoutine = nullptr;

      if( ( mpRtCtrlInterface->queryRoutine( uID, pRoutine ) == DIA_SUCCESS ) && pRoutine )
      {
         udsID = pRoutine->getRoutineID();
      }
   }

   return udsID;
}

//------------------------------------------------------------------------------

routines::RoutineOption ServiceHandlerGenericRoutineCtrl::extractRoutineOption()
{
   DIA_TR_SCOPE();

   routines::RoutineOption routineOption = routines::RoutineOption::UNKNOWN;

   const uint8_t option = oDiagMsgBuffer().u8GetData( DIA_C_U8_UDS_OFFSET_SUBFUNCTION, DIA_C_U8_UDS_SUBID_MASK ); // mask out the SPR bit

   DIA_TR_INF( "ROUTINE ENTRY OPTION: 0x%02x", option );

   switch( option )
   {
      case 0x01:
         routineOption = routines::RoutineOption::START;
         break;

      case 0x02:
         routineOption = routines::RoutineOption::STOP;
         break;

      case 0x03:
         routineOption = routines::RoutineOption::RESULT_GET;
         break;

      default:
         break;
   }

   return routineOption;
}

//------------------------------------------------------------------------------

uint16_t ServiceHandlerGenericRoutineCtrl::extractRoutineID() const
{
   constexpr uint16_t OFFSET_ID = (uint8_t) ( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 1 );
   const uint16_t     id        = oDiagMsgBuffer().getDataU16BigEndian( OFFSET_ID );

   DIA_TR_INF( "ROUTINE-DID: 0x%04x", id );

   return id;
}

//------------------------------------------------------------------------------

tDiaResult ServiceHandlerGenericRoutineCtrl::makeLookupKeys( std::vector<engine::LookupKey*>& keys )
{
   DIA_TR_SCOPE();

   if( mLookupKeys.empty() )
   {
      auto /*const std::map<UID,dia_Routine*>&*/ routineRep = routines::getInstanceOfRoutineControlManager()->getRoutines();

      //std::map<UID,dia_Routine*>::const_iterator cIter = routineRep.begin();
      for( auto cIter = routineRep.begin(); cIter != routineRep.end(); ++cIter )
      {
         uint16_t routineID = cIter->second->getRoutineID();
         mLookupKeys.push_back( new engine::LookupKey( DIA_C_U8_UDS_SID_ROUTINE_CONTROL, (uint16_t) routineID, DIA_C_U16_SRVDISPATCHER_KEY_LENGTH_NOT_USED ) );
      }
   }

   keys = mLookupKeys;

   return DIA_SUCCESS;
}

} // namespace routines

} // namespace dia
