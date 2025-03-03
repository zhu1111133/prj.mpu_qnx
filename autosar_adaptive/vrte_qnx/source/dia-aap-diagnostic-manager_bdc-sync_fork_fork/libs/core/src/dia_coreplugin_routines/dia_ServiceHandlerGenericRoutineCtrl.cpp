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
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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

constexpr uint16_t DIA_U16_ROUTINE_CTRL_DEFAULT_INDEX_START_DATA { 4U };    // index for payload start in the message
constexpr uint16_t DIA_U16_ROUTINE_CTRL_MIN_LENGTH { 4U };                  // sid + 2 byte did + ctrl byte
constexpr uint16_t DIA_U16_ROUTINE_CTRL_DEFAULT_TIMEOUT_VALUE { 10000U };
constexpr uint16_t DIA_C_U16_SRVDISPATCHER_KEY_LENGTH_NOT_USED { 0xFFFFU };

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

   DIA_TR_INF( "TIMEOUT VALUE: %d ms", maxTime );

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
               DIA_TR_ERR( "FAILED (START ROUTINE REQUEST) with error code: %u", retCode );
            }
         }
         break;

         case routines::RoutineOption::STOP:
         {
            retCode = stopRoutine( *pRoutine );

            if( retCode != DIA_SUCCESS )
            {
               DIA_TR_ERR( "FAILED (STOP ROUTINE REQUEST) with error code: %u", retCode );
            }
         }
         break;

         case routines::RoutineOption::RESULT_GET:
         {
            retCode = getRoutineResult( *pRoutine );

            if( retCode != DIA_SUCCESS )
            {
               DIA_TR_ERR( "FAILED (GET ROUTINE RESULT) with error code: %u", retCode );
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

tDiaResult ServiceHandlerGenericRoutineCtrl::startRoutine( routines::Routine& f_routine )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   // fill the parameter vector with data extracted from the UDS message
   std::vector<uint8_t> params {};

   mResults.clear();    // clear the result vector.
   engine::MessageBuffer& msgBuffer { oDiagMsgBuffer() };
   uint32_t               msgBufferLen { msgBuffer.u32GetDataLength() };
   uint32_t               payloadIndex { getPayloadIndex() };
   uint8_t const*         msgBufferData_p { msgBuffer.u8GetBuffer() };

   params.assign( msgBufferData_p + payloadIndex, msgBufferData_p + msgBufferLen );

   RoutineCtrlManager* routineCtrlManager_p { getInstanceOfRoutineControlManager() };
   bool                errorOccurred { false };

   if( nullptr != routineCtrlManager_p )
   {
      retCode = routineCtrlManager_p->startRoutine( f_routine.getUid(), params, DIA_C_U8_UDS_RTCTRL_TIMER_VALUE_INFINITE, msgBuffer.getMessage() );

      if( DIA_SUCCESS != retCode )
      {
         DIA_TR_ERR( "Failed to start the routine. retCode=0x%08X", retCode );
         errorOccurred = true;
      }
   }
   else
   {
      DIA_TR_ERR( "routineCtrlManager_p is nullptr" );
      errorOccurred = true;
      retCode       = DIA_E_INVALID_POINTER;
   }

   if( errorOccurred )
   {
      f_routine.setStartIsPending( false );
      // Failed to start the routine. Negative response has to be sent by caller (ServiceHandlerGenericRoutineCtrl::vProcessRequest())
      (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( this );
   }

   return retCode;
}

// ----------------------------------------------------------------------------------------------------------------- //

tDiaResult ServiceHandlerGenericRoutineCtrl::stopRoutine( routines::Routine& f_routine )
{
   DIA_TR_SCOPE();

   if( !f_routine.isSubfunctionStopSupported() )
   {
      DIA_TR_INF( "stop() is not supported by this routine" );

      return DIA_E_SUBFUNCTION_NOT_SUPPORTED;
   }

   if( ( false == f_routine.isActive() ) || f_routine.getStopIsPending() )
   {
      DIA_TR_WRN( "Stopping a non active routine or a routine which is already in stopping process is not allowed." );

      return DIA_E_SEQUENCE_ERROR;
   }

   tDiaResult retCode { DIA_SUCCESS };

   mResults.clear(); // clear the result vector

   // fill the parameter vector with data extracted from the UDS message
   std::vector<uint8_t> params {};

   for( uint32_t i = getPayloadIndex(); i < oDiagMsgBuffer().u32GetDataLength(); i++ )
   {
      params.push_back( oDiagMsgBuffer().u8GetData( i ) );
   }

   RoutineCtrlManager* routineCtrlManager_p { getInstanceOfRoutineControlManager() };
   bool                errorOccurred { false };

   if( nullptr != routineCtrlManager_p )
   {
      retCode = routineCtrlManager_p->stopRoutine( f_routine.getUid(), params );

      if( DIA_SUCCESS != retCode )
      {
         errorOccurred = true;
         DIA_TR_ERR( "Failed to stop the routine. retCode=0x%08X", retCode );
      }
   }
   else
   {
      errorOccurred = true;
      retCode       = DIA_E_INVALID_POINTER;
      DIA_TR_ERR( "routineCtrlManager_p is nullptr" );
   }

   if( errorOccurred )
   {
      f_routine.setStopIsPending( false );
      // Failed to stop the routine. Negative response has to be sent by caller (ServiceHandlerGenericRoutineCtrl::vProcessRequest())
      (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( this );
   }

   return retCode;
}

//------------------------------------------------------------------------------

tDiaResult ServiceHandlerGenericRoutineCtrl::getRoutineResult( routines::Routine& f_routine )
{
   DIA_TR_SCOPE();

   tDiaResult retCode { DIA_SUCCESS };

   // fill the parameter vector with data extracted from the UDS message
   std::vector<uint8_t> params {};

   mResults.clear(); //clear the result vector.
   engine::MessageBuffer& msgBuffer { oDiagMsgBuffer() };
   uint32_t               msgBufferLen { msgBuffer.u32GetDataLength() };
   uint32_t               payloadIndex { getPayloadIndex() };
   uint8_t const*         msgBufferData_p { msgBuffer.u8GetBuffer() };

   params.assign( msgBufferData_p + payloadIndex, msgBufferData_p + msgBufferLen );

   if( !f_routine.isSubfunctionRequestResultSupported() )
   {
      retCode = DIA_E_SUBFUNCTION_NOT_SUPPORTED;
      DIA_TR_INF( "requestResult() is not supported by this routine" );
   }
   else if( f_routine.isResultReady() &&
            ( f_routine.getStartIsPending() || ( RoutineStatus::IN_PROGRESS == f_routine.getStatus() ) ) ) // || ( RoutineStatus::COMPLETED_AND_OK == routine.getStatus() ) ) )
   {
      (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( this );

      retCode = f_routine.requestResult( mResults );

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

      retCode = f_routine.requestResultWithOptionRecord( params );

      if( retCode == DIA_SUCCESS )
      {
         if( f_routine.isResultReady() )
         {
            (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( this );
            retCode = f_routine.requestResult( mResults );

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

void ServiceHandlerGenericRoutineCtrl::vOnRoutineUpdate( routines::Routine& f_routine )
{
   DIA_TR_SCOPE();

   if( ( f_routine.getUID() == mUID ) && f_routine.isResultReady() )
   {
      (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( this );

      tDiaResult retCode { f_routine.requestResult( mResults ) };

      if( retCode == DIA_SUCCESS )
      {
         DIA_TR_INF( "Send positive Answer" );
         vSendRoutineCtrlPositiveResponse( mUID, mResults );
      }
      else
      {
         DIA_TR_INF( "Send negative Answer" );
         vSendErrorCodeAsNRC( retCode );
      }
   }
   else if( ( f_routine.getUID() == mUID ) && f_routine.getTimeOutOccurred() )
   {
      (void) ukernel::unsetInterfaceListener<IRoutineControlListener>( this );
      DIA_TR_INF( "Timeout occurred, send negative Answer (SeqErr)" );
      vSendErrorCodeAsNRC( DIA_E_SEQUENCE_ERROR );
   }
   else
   {
      DIA_TR_INF( "Routine update for another routine or not ready yet" );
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

   uint16_t subID { getRoutineUdsID( uID ) };

   DIA_TR_INF( "vSendRoutineCtrlPositiveResponse: id=0x%02x data.size=%d subID=0x%04x", uID, data.size(), subID );

   if( subID != 0xFFFFU )
   {
      // results for this request
      std::vector<uint8_t> results {};
      results.push_back( static_cast<uint8_t>( mRoutineOption ) );
      results.push_back( static_cast<uint8_t>( subID >> 8U ) );
      results.push_back( static_cast<uint8_t>( subID ) );

      DIA_TR_INF( "Added hex: %02x %02x %02x", mRoutineOption, ( subID >> 8U ), subID );

      for( auto iter { data.begin() }; iter != data.end(); ++iter )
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
   UID uid { 0U };

   if( nullptr != mpRtCtrlInterface )
   {
      std::shared_ptr<routines::Routine> routine_sp { nullptr };

      if( ( mpRtCtrlInterface->queryRoutineByUdsRoutineID( subID, routine_sp ) == DIA_SUCCESS ) && routine_sp )
      {
         uid = routine_sp->getUID();
         DIA_TR_INF( "getRoutineID: 0x%04x (1)", uid );
      }
   }

   DIA_TR_INF( "getRoutineID: 0x%04x (2)", uid );

   return uid;
}

//------------------------------------------------------------------------------

uint16_t ServiceHandlerGenericRoutineCtrl::getRoutineUdsID( UID uID ) const
{
   uint16_t udsID { 0xFFFFU };

   if( nullptr != mpRtCtrlInterface )
   {
      std::shared_ptr<routines::Routine> routine_sp { nullptr };

      if( ( mpRtCtrlInterface->queryRoutine( uID, routine_sp ) == DIA_SUCCESS ) && routine_sp )
      {
         udsID = routine_sp->getRoutineID();
      }
   }

   return udsID;
}

//------------------------------------------------------------------------------

routines::RoutineOption ServiceHandlerGenericRoutineCtrl::extractRoutineOption()
{
   DIA_TR_SCOPE();

   routines::RoutineOption routineOption { routines::RoutineOption::UNKNOWN };

   uint8_t const option { oDiagMsgBuffer().u8GetData( DIA_C_U8_UDS_OFFSET_SUBFUNCTION, DIA_C_U8_UDS_SUBID_MASK ) }; // mask out the SPR bit

   DIA_TR_INF( "ROUTINE ENTRY OPTION: 0x%02x", option );

   switch( option )
   {
      case 0x01U:
         routineOption = routines::RoutineOption::START;
         break;

      case 0x02U:
         routineOption = routines::RoutineOption::STOP;
         break;

      case 0x03U:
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
   constexpr uint16_t OFFSET_ID { (uint8_t) ( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 1U ) };
   const uint16_t     id { oDiagMsgBuffer().getDataU16BigEndian( OFFSET_ID ) };

   DIA_TR_INF( "ROUTINE-DID: 0x%04x", id );

   return id;
}

//------------------------------------------------------------------------------

tDiaResult ServiceHandlerGenericRoutineCtrl::makeLookupKeys( std::vector<engine::LookupKey*>& keys )
{
   DIA_TR_SCOPE();

   if( mLookupKeys.empty() )
   {
      auto routineRep { routines::getInstanceOfRoutineControlManager()->getRoutines() };

      for( auto cIter { routineRep.begin() }; cIter != routineRep.end(); ++cIter )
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
