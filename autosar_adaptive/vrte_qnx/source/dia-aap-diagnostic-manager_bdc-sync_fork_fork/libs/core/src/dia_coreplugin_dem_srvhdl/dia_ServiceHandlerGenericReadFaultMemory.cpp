/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_dem_srvhdl
 *
 * \copyright  (c) 2012-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
//   TTFis: DIA_REQ UDS 04 19 02 09
// include own class
#include "dia_ServiceHandlerGenericReadFaultMemory.h"
#include <dia_defsUds.h>
#include <dia_ServiceHandlerUDS.h>
#include <dia_Factory.h>
#include <dia_InterfaceManager.h>
#include <dia_MicroCore.h>
#include <dia_EngineManager.h>


namespace dia {

using namespace engine::defsUds;
namespace dem_srvhdl {

constexpr uint8_t  REQ_DATA_LENGTH_BY_STATUS_MASK { 3U };                                   // Length for request based on Status Mask
constexpr uint8_t  REQ_DATA_LENGTH_REPORT_DTCSNAPSHOT_IDENTIFICATION { 2U };                // length for request sub func reportDTCSnapshotRecordIdentification - 0x03
constexpr uint8_t  REQ_DATA_LENGTH_REPORT_DTCSNAPSHOT_BY_DTC_NUMBER { 6U };                 // length for request sub func reportDTCSnapshotRecordByDTCNumber - 0x04
constexpr uint8_t  REQ_DATA_LENGTH_REPORT_EXTDATA_BY_DTC_NUMBER { 6U };                     // length for request sub func reportDTCExtDataRecordByDTCNumber - 0x06
constexpr uint8_t  REQ_DATA_LENGTH_REPORT_READ_SUPPORTED_DTCS { 2U };                       // length for request sub func reportSupportedDTC - 0x0A
constexpr uint8_t  REQ_DATA_LENGTH_USER_DEF_MEMORY_BY_STATUS_MASK { 4U };                   // Length for request sub func reportUserDefMemoryDTCByStatusMask - 0x17
constexpr uint8_t  REQ_DATA_LENGTH_REPORT_USER_DEF_MEMORY_DTCSNAPSHOT_BY_DTC_NUMBER { 7U }; // length for request sub func reportUserDefMemoryDTCSnapshotRecordByDTCNumber - 0x18
constexpr uint8_t  MEMORY_ID { 0x01U };                                                     // Memory ID
constexpr uint16_t MEMORY_KIND_MASK { 0xFF00U };                                            // Memory Kind Mask
constexpr uint16_t USER_DEFINED_MEMORY_ID { 0x0100U };                                      // UserDefined Memory ID

ServiceHandlerGenericReadFaultMemory::ServiceHandlerGenericReadFaultMemory( uint8_t did )
   : ukernel::Object(),
     ukernel::Listener(),
     ServiceHandlerUDSWithSPR( "dia_ServiceHandlerGenericReadFaultMemory", DIA_C_U8_UDS_SID_READ_DTC_INFO, did ),
     dia::IDemListenerImpl()
{
   DIA_TR_SCOPE();
}

// ----------------------------------------------------------------------------------------------------------------- //

ServiceHandlerGenericReadFaultMemory::~ServiceHandlerGenericReadFaultMemory()
{
//    _BP_TRY_BEGIN
//    {
   (void) ukernel::unsetInterfaceListener<IDemListener>( this );
//    }
//    _BP_CATCH_ALL
//    {
//        DIA_TR_ERR("EXCEPTION CAUGHT !");
//        NORMAL_M_ASSERT_ALWAYS();
//    }
//    _BP_CATCH_END
}

// ----------------------------------------------------------------------------------------------------------------- //

void ServiceHandlerGenericReadFaultMemory::vProcessRequest( const std::vector<tArgsType>& f_vecArgs )
{
   DIA_TR_SCOPE();

   IDem* interface_p { nullptr };

   if( ( DIA_SUCCESS == ukernel::queryInterface<IDem>( &interface_p, getInstanceId() ) ) && ( nullptr != interface_p ) )
   {
      (void) ukernel::setInterfaceListener<IDemListener>( this );

      uint8_t const  subID      = oDiagMsgBuffer().u8GetData( DIA_C_U8_UDS_OFFSET_SUBFUNCTION, DIA_C_U8_UDS_SUBID_MASK );
      uint32_t const dataLength = oDiagMsgBuffer().u32GetDataLength();

      switch( subID )
      {
         case UDS_REPORT_NUMBER_OF_DTC_BY_STATUS_MASK:
         {
            if( REQ_DATA_LENGTH_BY_STATUS_MASK != dataLength )
            {
               DIA_TR_INF( "UDS_REPORT_NUMBER_OF_DTC_BY_STATUS_MASK: Invalid Length %d<> exp:3", dataLength );
               (void) ukernel::unsetInterfaceListener<IDemListener>( this );
               vSendNegativeResponseViaUDSWorker( DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
            }
            else
            {
               mStatusMask = oDiagMsgBuffer().u8GetData( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 1U );
               uint16_t memID = MEMORY_ID;

               if( f_vecArgs.size() == 1U )
               {
                  memID = VoidCast<uint16_t>( f_vecArgs[0U] );
               }

               if( DIA_SUCCESS == interface_p->postReadNoOfDtcByStatusMask( memID, mStatusMask ) )
               {
                  DIA_TR_INF( "postReadNoOfDtcByStatusMask: SUCCESS" );
               }
               else
               {
                  DIA_TR_ERR( "postReadNoOfDtcByStatusMask failed" );
                  (void) ukernel::unsetInterfaceListener<IDemListener>( this );
                  vSendNegativeResponseViaUDSWorker( DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
               }
            }
            break;
         } // case UDS_REPORT_NUMBER_OF_DTC_BY_STATUS_MASK:

         case UDS_REPORT_DTC_BY_STATUS_MASK:
         {
            if( REQ_DATA_LENGTH_BY_STATUS_MASK != dataLength )
            {
               DIA_TR_ERR( "UDS_REPORT_DTC_BY_STATUS_MASK: Invalid Length %d exp:3", dataLength );
               (void) ukernel::unsetInterfaceListener<IDemListener>( this );
               vSendNegativeResponseViaUDSWorker( DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
            }
            else
            {
               mStatusMask = oDiagMsgBuffer().u8GetData( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 1U );
               uint16_t memID = MEMORY_ID; /*DIAGLOG_MEMORY_CUSTOMER*/

               if( f_vecArgs.size() == 1U )
               {
                  memID = VoidCast<uint16_t>( f_vecArgs[0U] );
               }

               if( DIA_SUCCESS == interface_p->postReadDtcByStatusMask( memID, mStatusMask ) )
               {
                  DIA_TR_INF( "postReadDtcByStatusMask: SUCCESS" );
               }
               else
               {
                  DIA_TR_ERR( "postReadDtcByStatusMask failed" );
                  (void) ukernel::unsetInterfaceListener<IDemListener>( this );
                  vSendNegativeResponseViaUDSWorker( DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
               }
            }
            break;
         } // case UDS_REPORT_DTC_BY_STATUS_MASK:

         case UDS_REPORT_DTC_SNAPSHOT_IDENTIFICATION:
         {
            if( REQ_DATA_LENGTH_REPORT_DTCSNAPSHOT_IDENTIFICATION != dataLength )
            {
               DIA_TR_INF( "UDS_REPORT_DTC_SNAPSHOT_IDENTIFICATION: Invalid Length %u<>%u", dataLength, REQ_DATA_LENGTH_REPORT_DTCSNAPSHOT_IDENTIFICATION );
               (void) ukernel::unsetInterfaceListener<IDemListener>( this );
               vSendNegativeResponseViaUDSWorker( DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
            }
            else
            {
               uint16_t memID { MEMORY_ID };

               if( f_vecArgs.size() == 1U )
               {
                  DIA_TR_INF( "Getting memory ID from message." );
                  memID = VoidCast<uint16_t>( f_vecArgs[0U] );
               }

               if( DIA_SUCCESS == interface_p->postGetSnapShotIdentification( memID ) )
               {
                  DIA_TR_INF( "postGetSnapShotIdentification: SUCCESS" );
               }
               else
               {
                  DIA_TR_INF( "postGetSnapShotIdentification failed" );
                  (void) ukernel::unsetInterfaceListener<IDemListener>( this );
                  vSendNegativeResponseViaUDSWorker( DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
               }
            }
            break;
         } // case UDS_REPORT_DTC_SNAPSHOT_IDENTIFICATION:

         case UDS_REPORT_DTC_SNAPSHOT_RECORD_BY_DTC_NUMBER:
         {
            if( REQ_DATA_LENGTH_REPORT_DTCSNAPSHOT_BY_DTC_NUMBER != dataLength )
            {
               DIA_TR_INF( "UDS_REPORT_DTC_SNAPSHOT_RECORD_BY_DTC_NUMBER: Invalid Length %d<>6", dataLength );
               (void) ukernel::unsetInterfaceListener<IDemListener>( this );
               vSendNegativeResponseViaUDSWorker( DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
            }
            else
            {
               uint32_t DTCMaskRecord   = ( static_cast<uint32_t>( oDiagMsgBuffer().u8GetData( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 1 ) << 16U ) ) + ( static_cast<uint32_t>( oDiagMsgBuffer().u8GetData( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 2U ) << 8U ) ) + ( oDiagMsgBuffer().u8GetData( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 3U ) );
               uint16_t memID           = MEMORY_ID;
               uint8_t  DTCrecordNumber = oDiagMsgBuffer().u8GetData( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 4U );

               if( f_vecArgs.size() == 1U )
               {
                  DIA_TR_INF( "Getting memory ID from message." );
                  memID = VoidCast<uint16_t>( f_vecArgs[0U] );
               }

               if( DIA_SUCCESS == interface_p->postGetSnapShotDataByDtcNumber( memID, DTCMaskRecord, DTCrecordNumber ) )
               {
                  DIA_TR_INF( "postGetSnapShotDataByDtcNumber: SUCCESS" );
               }
               else
               {
                  DIA_TR_INF( "postGetSnapShotDataByDtcNumber failed" );
                  (void) ukernel::unsetInterfaceListener<IDemListener>( this );
                  vSendNegativeResponseViaUDSWorker( DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
               }
            }
            break;
         } // case UDS_REPORT_DTC_SNAPSHOT_RECORD_BY_DTC_NUMBER:

         case UDS_REPORT_DTC_EXTENDED_DATARECORD_BY_DTC_NUMBER:
         {
            if( REQ_DATA_LENGTH_REPORT_EXTDATA_BY_DTC_NUMBER != dataLength )
            {
               DIA_TR_INF( "UDS_REPORT_DTC_EXTENDED_DATARECORD_BY_DTC_NUMBER: Invalid Length %u<>%u", dataLength, REQ_DATA_LENGTH_REPORT_EXTDATA_BY_DTC_NUMBER );
               (void) ukernel::unsetInterfaceListener<IDemListener>( this );
               vSendNegativeResponseViaUDSWorker( DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
            }
            else
            {
               uint32_t DTCMaskRecord { ( static_cast<uint32_t>( oDiagMsgBuffer().u8GetData( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 1U ) << 16U ) ) + ( static_cast<uint32_t>( oDiagMsgBuffer().u8GetData( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 2U ) << 8U ) ) + ( oDiagMsgBuffer().u8GetData( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 3U ) ) };
               uint8_t  memID { MEMORY_ID };
               uint8_t  extDataRecordNumber { oDiagMsgBuffer().u8GetData( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 4U ) };

               if( f_vecArgs.size() == 1U )
               {
                  DIA_TR_INF( "Getting memory ID from message." );
                  memID = VoidCast<uint8_t>( f_vecArgs[0U] );
               }

               if( DIA_SUCCESS == interface_p->postGetExtendedDataByDtcNumber( memID, DTCMaskRecord, extDataRecordNumber ) )
               {
                  DIA_TR_INF( "postGetExtendedDataByDtcNumber: SUCCESS" );
               }
               else
               {
                  DIA_TR_INF( "postGetExtendedDataByDtcNumber: FAILED" );
                  (void) ukernel::unsetInterfaceListener<IDemListener>( this );
                  vSendNegativeResponseViaUDSWorker( DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
               }
            }
            break;
         }// case UDS_REPORT_DTC_EXTENDED_DATARECORD_BY_DTC_NUMBER:

         case UDS_REPORT_USER_DEF_MEMORY_DTC_BY_STATUS_MASK:
         {
            if( REQ_DATA_LENGTH_USER_DEF_MEMORY_BY_STATUS_MASK != dataLength )
            {
               (void) ukernel::unsetInterfaceListener<IDemListener>( this );
               vSendNegativeResponseViaUDSWorker( DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
            }
            else
            {
               mStatusMask = oDiagMsgBuffer().u8GetData( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 1U );
               uint16_t memID = static_cast<uint16_t>( oDiagMsgBuffer().u8GetData( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 2U ) | USER_DEFINED_MEMORY_ID );

               if( DIA_SUCCESS == interface_p->postReadDtcByStatusMask( memID, mStatusMask ) )
               {
                  DIA_TR_INF( "postReadDtcByStatusMask: SUCCESS" );
               }
               else
               {
                  DIA_TR_ERR( "postReadDtcByStatusMask failed" );
                  (void) ukernel::unsetInterfaceListener<IDemListener>( this );
                  vSendNegativeResponseViaUDSWorker( DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
               }
            }
            break;
         } // case UDS_REPORT_USER_DEF_MEMORY_DTC_BY_STATUS_MASK:

         case UDS_REPORT_USER_DEF_MEMORY_DTC_SNAPSHOT_RECORD_BY_DTC_NUMBER:
         {
            if( REQ_DATA_LENGTH_REPORT_USER_DEF_MEMORY_DTCSNAPSHOT_BY_DTC_NUMBER != dataLength )
            {
               DIA_TR_INF( "UDS_REPORT_USER_DEF_MEMORY_DTC_SNAPSHOT_RECORD_BY_DTC_NUMBER: Invalid Length %d<>6", dataLength );
               (void) ukernel::unsetInterfaceListener<IDemListener>( this );
               vSendNegativeResponseViaUDSWorker( DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
            }
            else
            {
               uint32_t DTCMaskRecord   = ( static_cast<uint32_t>( oDiagMsgBuffer().u8GetData( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 1U ) << 16U ) ) + ( static_cast<uint32_t>( oDiagMsgBuffer().u8GetData( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 2U ) << 8U ) ) + ( oDiagMsgBuffer().u8GetData( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 3U ) );
               uint16_t memID           = static_cast<uint16_t>( oDiagMsgBuffer().u8GetData( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 5U ) | USER_DEFINED_MEMORY_ID );
               uint8_t  DTCrecordNumber = oDiagMsgBuffer().u8GetData( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 4U );

               if( DIA_SUCCESS == interface_p->postGetSnapShotDataByDtcNumber( memID, DTCMaskRecord, DTCrecordNumber ) )
               {
                  DIA_TR_INF( "postGetSnapShotDataByDtcNumber: SUCCESS" );
               }
               else
               {
                  DIA_TR_INF( "postGetSnapShotDataByDtcNumber failed" );
                  (void) ukernel::unsetInterfaceListener<IDemListener>( this );
                  vSendNegativeResponseViaUDSWorker( DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
               }
            }
            break;
         } // case UDS_REPORT_USER_DEF_MEMORY_DTC_SNAPSHOT_RECORD_BY_DTC_NUMBER:

         case UDS_REPORT_READ_SUPPORTED_DTCS:
         {
            if( REQ_DATA_LENGTH_REPORT_READ_SUPPORTED_DTCS != dataLength )
            {
               DIA_TR_ERR( "UDS_REPORT_READ_SUPPORTED_DTCS: Invalid Length %d exp:2", dataLength );
               (void) ukernel::unsetInterfaceListener<IDemListener>( this );
               vSendNegativeResponseViaUDSWorker( DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
            }
            else
            {
               uint16_t memID = MEMORY_ID;

               if( f_vecArgs.size() == 1U )
               {
                  DIA_TR_INF( "Getting Primary memory ID from message." );
                  memID = VoidCast<uint16_t>( f_vecArgs[0U] );
               }

               if( DIA_SUCCESS == interface_p->postReadSupportedDtc( memID ) )
               {
                  DIA_TR_INF( "postReadSupportedDtc: SUCCESS" );
               }
               else
               {
                  DIA_TR_ERR( "postReadSupportedDtc failed" );
                  (void) ukernel::unsetInterfaceListener<IDemListener>( this );
                  vSendNegativeResponseViaUDSWorker( DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
               }
            }
            break;
         } // case UDS_REPORT_READ_SUPPORTED_DTCS:

         case UDS_REPORT_DTC_FAULT_DETECTION_COUNTER:
         {
            // length for request subfunction reportDTCFaultDetectionCounter - 0x14
            constexpr uint8_t REQ_DATA_LENGTH_REPORT_DTC_FAULT_DETECTION_COUNTER { 2U };

            if( REQ_DATA_LENGTH_REPORT_DTC_FAULT_DETECTION_COUNTER != dataLength )
            {
               DIA_TR_ERR( "UDS_REPORT_DTC_FAULT_DETECTION_COUNTER: Invalid Length %u<>%u", dataLength, REQ_DATA_LENGTH_REPORT_DTC_FAULT_DETECTION_COUNTER );
               (void) ukernel::unsetInterfaceListener<IDemListener>( this );
               vSendNegativeResponseViaUDSWorker( DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
            }
            else
            {
               uint16_t memID { MEMORY_ID };

               if( 1U == f_vecArgs.size() )
               {
                  DIA_TR_INF( "Getting Primary memory ID from message." );
                  memID = VoidCast<uint16_t>( f_vecArgs[0U] );
               }

               if( DIA_SUCCESS == interface_p->postReadDTCFaultDetectionCounter( memID ) )
               {
                  DIA_TR_INF( "postReadDTCFaultDetectionCounter: SUCCESS" );
               }
               else
               {
                  DIA_TR_ERR( "postReadDTCFaultDetectionCounter: FAILED" );
                  (void) ukernel::unsetInterfaceListener<IDemListener>( this );
                  vSendNegativeResponseViaUDSWorker( DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
               }
            }
            break;
         } // case UDS_REPORT_DTC_FAULT_DETECTION_COUNTER:

//         case UDS_REPORT_READ_LAST_CONFIRMED_DTC:
//         {
//            if ( dataLength != 4 )
//            {
//               DIA_TR_INF("UDS_REPORT_READ_LAST_CONFIRMED_DTC: Invalid Length %d<>4",dataLength);
//               (void) ukernel::unsetInterfaceListener<IDemListener>(this);
//               vSendNegativeResponseViaUDSWorker(DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT);
//            }
//            else
//            {
//               m_u8StatusMask = 0;
//               uint8_t u8Group = DIAGLOG_MEMORY_CUSTOMER;
//               if (f_vecArgs.size() == 1)
//               {
//                  u8Group = VoidCast<uint8_t>(f_vecArgs[0]);
//               }
//
//               if(pErrorLog->getLastConfirmedDTC(u8Group) == DIA_SUCCESS)
//               {
//                  DIA_TR_INF("getLastConfirmedDTC: SUCCESS");
//               }
//               else
//               {
//                  DIA_TR_INF("pErrorLog->getLastConfirmedDTC failed");
//               (void) ukernel::unsetInterfaceListener<IDemListener>(this);
//                  vSendNegativeResponseViaUDSWorker(DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT);
//               }
//            }
//            break;
//         }// case UDS_REPORT_READ_LAST_CONFIRMED_DTC:

         default:
         {
            (void) ukernel::unsetInterfaceListener<IDemListener>( this );
            vSendNegativeResponseViaUDSWorker( DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
            break;
         }
      }
   }
   else
   {
      (void) ukernel::unsetInterfaceListener<IDemListener>( this );
      DIA_TR_WRN( "queryInterface || interface_p failed" );
      vSendNegativeResponseViaUDSWorker( DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT );
   }
}

void ServiceHandlerGenericReadFaultMemory::vOnTimeout()
{
   DIA_TR_SCOPE();
   (void) ukernel::unsetInterfaceListener<IDemListener>( this );

   //Default handling with NRC
   ServiceHandlerUDS::vOnTimeout();
}

void ServiceHandlerGenericReadFaultMemory::vOnReadDTCbyStatusMaskResult( uint16_t f_MemID, uint8_t f_DTCStatusAvailabilityMask, std::list<dem::ReadResult>& f_ResultList )
{
   DIA_TR_SCOPE();
   (void) ukernel::unsetInterfaceListener<IDemListener>( this );

   DIA_TR_INF( "SUCCESSFUL. Size f_ResultList = %u", f_ResultList.size() );

   std::vector<uint8_t> result;

   if( ( f_MemID & MEMORY_KIND_MASK ) != USER_DEFINED_MEMORY_ID )
   {
      result.push_back( UDS_REPORT_DTC_BY_STATUS_MASK );
   }
   else
   {
      result.push_back( UDS_REPORT_USER_DEF_MEMORY_DTC_BY_STATUS_MASK );
      result.push_back( static_cast<uint8_t>( f_MemID & 0xFFU ) );
   }
   result.push_back( f_DTCStatusAvailabilityMask );

   for( auto iter = f_ResultList.begin(); iter != f_ResultList.end(); ++iter )
   {
      result.push_back( ( iter->m_DTC >> 16U ) & 0xFFU );
      result.push_back( ( iter->m_DTC >> 8U ) & 0xFFU );
      result.push_back( ( iter->m_DTC >> 0U ) & 0xFFU );
      result.push_back( iter->m_status );
   }

   vSendPositiveResponseViaUDSWorker( result );
}

void ServiceHandlerGenericReadFaultMemory::vSendPositiveResponseViaUDSWorker( std::vector<uint8_t> f_resultBuffer )
{
   auto event_sp = std::make_shared<ukernel::Event>(
      std::string( "EV_GENERIC_FAULT_FSM_EVENT" ),
      [this, f_resultBuffer]()
         {
            this->vSendPositiveResponse( static_cast<uint32_t>( 1U + f_resultBuffer.size() ), &f_resultBuffer );
         }
      );

   auto engineMgr_p { engine::getInstanceOfEngineManager() };

   if( nullptr != engineMgr_p )
   {
      engineMgr_p->postEvent( event_sp );
   }
}

void ServiceHandlerGenericReadFaultMemory::vSendNegativeResponseViaUDSWorker( uint8_t f_negativeResponseCode )
{
   auto event_sp = std::make_shared<ukernel::Event>(
      std::string( "EV_GENERIC_FAULT_FSM_EVENT" ),
      [this, f_negativeResponseCode]()
         {
            this->vSendNegativeResponse( f_negativeResponseCode );
         }
      );

   auto engineMgr_p { engine::getInstanceOfEngineManager() };

   if( nullptr != engineMgr_p )
   {
      engineMgr_p->postEvent( event_sp );
   }
}

void ServiceHandlerGenericReadFaultMemory::vOnGetNumberOfDTCByStatusMaskResult( uint8_t const f_DTCStatusAvailabilityMask, uint32_t const f_NumberOfDTC )
{
   DIA_TR_SCOPE();
   (void) ukernel::unsetInterfaceListener<IDemListener>( this );

   DIA_TR_INF( "SUCCESSFUL. f_NumberOfDTC = %u, f_DTCStatusAvailabilityMask = 0x%02x", f_NumberOfDTC, f_DTCStatusAvailabilityMask );

   uint8_t DTCFormatIdentifier = 0x01U; //14229-1DTCF - Default

   std::vector<uint8_t> result;

   //TODO vi81hi:Should parse out the DTCFormatIdentifier value from ECUCFG for project specific value, DiagnosticCommonProps.typeOfDtcSupported
   result.push_back( UDS_REPORT_NUMBER_OF_DTC_BY_STATUS_MASK );
   result.push_back( f_DTCStatusAvailabilityMask );
   result.push_back( DTCFormatIdentifier );
   result.push_back( ( f_NumberOfDTC >> 8U ) & 0xFFU );
   result.push_back( ( f_NumberOfDTC >> 0U ) & 0xFFU );

   vSendPositiveResponseViaUDSWorker( result );
}

//void
//ServiceHandlerGenericReadFaultMemory::vOnReadNumberOfDTCByStatusMaskResult(const uint8_t u8DTCStatusAvailabilityMask, const uint32_t u32NumberOfDTC)
//{
//   DIA_TR_SCOPE();
//
//   (void) ukernel::unsetInterfaceListener<IDemListener>(this);
//
//   DIA_TR_INF("SUCCESSFUL");
//
//   uint8_t u8DTCFormatIdentifier = 0x00; //J2012-DADTCF00
//   if ( dia_getProperty(DIA_PROP_DTC_FORMAT_IDENTIFIER, u8DTCFormatIdentifier) != DIA_SUCCESS )
//   {
//      DIA_TR_ERR("!!! Unable to read ConfigManager property for DTCFormatIdentifier");
//   }
//
//   std::vector<uint8_t> result;
//
//   result.push_back(UDS_REPORT_NUMBER_OF_DTC_BY_STATUS_MASK);
//   result.push_back(u8DTCStatusAvailabilityMask);
//   result.push_back(u8DTCFormatIdentifier);
//   result.push_back((u32NumberOfDTC >> 8) & 0xFF);
//   result.push_back((u32NumberOfDTC >> 0) & 0xFF);
//
//   vSendPositiveResponseViaUDSWorker( result );
//}


//#define UDS_DATAID_RES_LENGTH    (2)/* +n variable */

//void ServiceHandlerGenericReadFaultMemory::vOnDiaglogGetExtendedDataByDTC(IErrorLogExtendedDataResult const& aExtendedData)
//{
//   DIA_TR_SCOPE();
//   (void) ukernel::unsetInterfaceListener<IDemListener>(this);
//   oDiagMsgBuffer().vSetPosResp();
//   if (getDID() == UDS_REPORT_DTC_EXTENDED_DATARECORD_BY_DTC_NUMBER)
//   {
//      oDiagMsgBuffer().vSetDataLength(static_cast<uint16_t>(UDS_DATAID_RES_LENGTH + (sizeof(uint8_t) * 3) + sizeof(uint8_t) + aExtendedData.data.size()));
//      oDiagMsgBuffer().vSetDataU8(UDS_DATAID_RES_LENGTH, static_cast<uint8_t>(aExtendedData.dtc >> 16));
//      oDiagMsgBuffer().vSetDataU8(static_cast<uint16_t>(UDS_DATAID_RES_LENGTH+1), static_cast<uint8_t>(aExtendedData.dtc >> 8));
//      oDiagMsgBuffer().vSetDataU8(static_cast<uint16_t>(UDS_DATAID_RES_LENGTH+2), static_cast<uint8_t>(aExtendedData.dtc));
//      oDiagMsgBuffer().vSetDataU8(static_cast<uint16_t>(UDS_DATAID_RES_LENGTH+3), aExtendedData.status);
//      for(size_t i = 0; i < aExtendedData.data.size(); ++i)
//      {
//         oDiagMsgBuffer().vSetDataU8(static_cast<uint16_t>(UDS_DATAID_RES_LENGTH + 4 + i), aExtendedData.data[i]);
//      }
//   }
//   vResReadyAndQuit();
//}


void ServiceHandlerGenericReadFaultMemory::vOnReadSupportedDTCResult( const uint8_t f_DTCStatusAvailabilityMask, std::list<dem::ReadResult>& f_ResultList )
{
   DIA_TR_SCOPE();
   (void) ukernel::unsetInterfaceListener<IDemListener>( this );

   DIA_TR_INF( "SUCCESSFUL. Size f_ResultList = %u", f_ResultList.size() );

   std::vector<uint8_t> result;

   result.push_back( UDS_REPORT_READ_SUPPORTED_DTCS );
   result.push_back( f_DTCStatusAvailabilityMask );

   for( auto iter = f_ResultList.begin(); iter != f_ResultList.end(); ++iter )
   {
      result.push_back( static_cast<uint8_t>( ( iter->m_DTC >> 16U ) & 0xFFU ) );
      result.push_back( static_cast<uint8_t>( ( iter->m_DTC >> 8U ) & 0xFFU ) );
      result.push_back( static_cast<uint8_t>( ( iter->m_DTC >> 0U ) & 0xFFU ) );
      result.push_back( iter->m_status );
   }

   vSendPositiveResponseViaUDSWorker( result );
}

void ServiceHandlerGenericReadFaultMemory::vOnReadDTCFaultDetectionCounterResult( std::list<dem::ReadResult>& f_resultList )
{
   DIA_TR_SCOPE();

   (void) ukernel::unsetInterfaceListener<IDemListener>( this );

   DIA_TR_INF( "ReadDTCFaultDetectionCounter was successful, size of resultList = %u", f_resultList.size() );

   std::vector<uint8_t> result {};

   result.push_back( UDS_REPORT_DTC_FAULT_DETECTION_COUNTER );

   for(auto const& iter : f_resultList)
   {
      result.push_back( static_cast<uint8_t>( ( iter.m_DTC >> 16U ) & 0xFFU ) );
      result.push_back( static_cast<uint8_t>( ( iter.m_DTC >> 8U ) & 0xFFU ) );
      result.push_back( static_cast<uint8_t>( ( iter.m_DTC >> 0U ) & 0xFFU ) );
      result.push_back( static_cast<uint8_t>( iter.m_FDC ) );
   }

   vSendPositiveResponseViaUDSWorker( result );
}

//void
//ServiceHandlerGenericReadFaultMemory::vOnReadLastConfirmedDTCResult (const uint8_t u8DTCStatusAvailabilityMask, std::list<DemResult>& ErrorLogList)
//{
//   DIA_TR_SCOPE();
//
//   (void) ukernel::unsetInterfaceListener<IDemListener>(this);
//
//   DIA_TR_INF("SUCCESSFUL");
//
//   std::vector<uint8_t> result;
//
//   result.push_back(UDS_REPORT_READ_LAST_CONFIRMED_DTC);
//   result.push_back(u8DTCStatusAvailabilityMask);
//
//   std::list<DemResult>::iterator iter = ErrorLogList.begin();
//   for ( ; iter != ErrorLogList.end(); iter++ )
//   {
//      result.push_back((iter->u32DTC >> 16) & 0xFF);
//      result.push_back((iter->u32DTC >> 8) & 0xFF);
//      result.push_back((iter->u32DTC >> 0) & 0xFF);
//      result.push_back(iter->u8Status);
//   }
//
//   vSendPositiveResponseViaUDSWorker( result );
//}

// ----------------------------------------------------------------------------------------------------------------- //

void ServiceHandlerGenericReadFaultMemory::vOnGetSnapShotDataByDTCNumberResult( uint16_t const f_MemID, uint32_t const f_DTC, uint8_t const f_Status, std::vector<std::shared_ptr<dem::SnapshotDataRecord>> const& f_SnapShotDataVector )
{
   DIA_TR_SCOPE();
   (void) ukernel::unsetInterfaceListener<IDemListener>( this );
   DIA_TR_VRB( "DTC = 0x%08x, Status = 0x%02x", f_DTC, f_Status );

   std::vector<uint8_t> result;

   // ISO 14229-1:2013
   if( ( f_MemID & MEMORY_KIND_MASK ) != USER_DEFINED_MEMORY_ID )
   {
      result.push_back( UDS_REPORT_DTC_SNAPSHOT_RECORD_BY_DTC_NUMBER ); // RDTCSSRBDN -- reportType
   }
   else
   {
      result.push_back( UDS_REPORT_USER_DEF_MEMORY_DTC_SNAPSHOT_RECORD_BY_DTC_NUMBER ); // RDTCUDMSSRBDN -- reportType
      result.push_back( static_cast<uint8_t>( f_MemID & 0xFFU ) );
   }
   result.push_back( ( f_DTC >> 16 ) & 0xFFU );                      // DTCHB      -- DTCHighByte
   result.push_back( ( f_DTC >> 8 ) & 0xFFU );                       // DTCMB      -- DTCMiddleByte
   result.push_back( ( f_DTC ) & 0xFFU );                            // DTCLB      -- DTCLowByte
   result.push_back( f_Status );                                     // SODTC      -- statusOfDTC

   for( auto iter = f_SnapShotDataVector.begin(); iter != f_SnapShotDataVector.end(); ++iter )
   {
      auto pSnapshotDataRecord = ( *iter );

      if( nullptr != pSnapshotDataRecord )
      {
         result.push_back( pSnapshotDataRecord->m_SnapshotRecordNumber ); // DTCEDRN -- DTCSnapshotRecordNumber
         // if the DTCSnapshotRecord contains more than 255 dataIdentifiers, DTCSSRNI byte shall be set to 0
         uint8_t const l_u8Size = ( 0xFFU >= pSnapshotDataRecord->m_SnapshotDataRepo.size() ) ? static_cast<uint8_t>( pSnapshotDataRecord->m_SnapshotDataRepo.size() ) : 0U;
         result.push_back( l_u8Size ); // DTCSSRNI -- DTCSnapshotRecordNumberOfIdentifiers

         for( auto iter2 = pSnapshotDataRecord->m_SnapshotDataRepo.begin(); iter2 != pSnapshotDataRecord->m_SnapshotDataRepo.end(); ++iter2 )
         {
            if( nullptr != *iter2 )
            {
               // \TODO: vi81hi- check these values
               result.push_back( static_cast<uint8_t>( ( ( *iter2 )->m_DID >> 8 ) & 0xFFU ) ); // DIDB1 -- dataIdentifier [ byte#1 ] (MSB)
               result.push_back( static_cast<uint8_t>( ( ( *iter2 )->m_DID >> 0 ) & 0xFFU ) ); // DIDB2 -- dataIdentifier [ byte#2 ] (LSB)

               for( auto iter3 = ( *iter2 )->m_Data.begin(); iter3 != ( *iter2 )->m_Data.end(); ++iter3 )
               {
                  result.push_back( *iter3 ); // ED_1 - ED_* -- DTCSnapshotRecord [ data#1 ] - DTCSnapshotRecord [ data#* ]
               }
            }
            else
            {
               DIA_TR_ERR( "SnapshotData is a nullptr" );
            }
         }
      }
   }
   vSendPositiveResponseViaUDSWorker( result );
}

// ----------------------------------------------------------------------------------------------------------------- //

void ServiceHandlerGenericReadFaultMemory::vOnGetExtDataByDTCNumberResult( uint32_t const f_DTC, uint8_t const f_Status, std::vector<std::shared_ptr<dem::ExtendedDataRecord>> const& f_ExtDataVector )
{
   DIA_TR_SCOPE();
   (void) ukernel::unsetInterfaceListener<IDemListener>( this );
   DIA_TR_VRB( "DTC = 0x%08x, Status = 0x%02x", f_DTC, f_Status );

   std::vector<uint8_t> result;

   // ISO 14229-1:2013
   result.push_back( UDS_REPORT_DTC_EXTENDED_DATARECORD_BY_DTC_NUMBER ); // RDTCSSRBDN -- reportType
   result.push_back( ( f_DTC >> 16 ) & 0xFFU );                          // DTCHB      -- DTCHighByte
   result.push_back( ( f_DTC >> 8 ) & 0xFFU );                           // DTCMB      -- DTCMiddleByte
   result.push_back( ( f_DTC ) & 0xFFU );                                // DTCLB      -- DTCLowByte
   result.push_back( f_Status );                                         // SODTC      -- statusOfDTC

   for( auto iter = f_ExtDataVector.begin(); iter != f_ExtDataVector.end(); ++iter )
   {
      auto pExtDataRecord = ( *iter );

      if( nullptr != pExtDataRecord )
      {
         result.push_back( pExtDataRecord->m_ExtendedRecordNumber ); // DTCEDRN -- DTCExtDataRecordNumber

         for( auto iter2 = pExtDataRecord->m_ExtendedDataRepo.begin(); iter2 != pExtDataRecord->m_ExtendedDataRepo.end(); ++iter2 )
         {
            if( nullptr != *iter2 )
            {
               for( auto iter3 = ( *iter2 )->m_Data.begin(); iter3 != ( *iter2 )->m_Data.end(); ++iter3 )
               {
                  result.push_back( *iter3 ); // ED_1 - ED_* -- DTCExtDataRecordNumber [ data#1 ] - DTCExtDataRecordNumber [ data#* ]
               }
            }
            else
            {
               DIA_TR_ERR( "ExtDataRecord is a nullptr" );
            }
         }
      }
   }
   vSendPositiveResponseViaUDSWorker( result );
}

// ----------------------------------------------------------------------------------------------------------------- //

void ServiceHandlerGenericReadFaultMemory::vOnGetSnapShotIdentificationResult( std::list<IErrorLogSnapshotIdResult> const& snapshotList )
{
   DIA_TR_SCOPE();
   (void) ukernel::unsetInterfaceListener<IDemListener>( this );

   if( getDID() == UDS_REPORT_DTC_SNAPSHOT_IDENTIFICATION )
   {
      std::vector<uint8_t> result;

      result.push_back( UDS_REPORT_DTC_SNAPSHOT_IDENTIFICATION );

      std::list<IErrorLogSnapshotIdResult>::const_iterator iter = snapshotList.begin();

      for( ; iter != snapshotList.end(); ++iter )
      {
         result.push_back( ( ( iter->dtc ) >> 16 ) & 0xFFU );
         result.push_back( ( ( iter->dtc ) >> 8 ) & 0xFFU );
         result.push_back( ( ( iter->dtc ) ) & 0xFFU );
         result.push_back( iter->recNo );
      }

      vSendPositiveResponseViaUDSWorker( result );
   }
   else
   {
      DIA_TR_INF( "We got DID == %u which is not handled by this ServiceHandler.", getDID() );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

void ServiceHandlerGenericReadFaultMemory::vOnError( tDiaResult const& /* f_Error */ )
{
   DIA_TR_SCOPE();
   //TODO: Check if other error codes have to be sent for different conditions- Refer ISO
   //DIA_TR_INF( "Error code = 0x%x", f_Error );
   (void) ukernel::unsetInterfaceListener<IDemListener>( this );
   vSendNegativeResponseViaUDSWorker( DIA_E_U8_UDS_OUT_OF_RANGE );
}

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace dem_srvhdl

} // namespace dia
