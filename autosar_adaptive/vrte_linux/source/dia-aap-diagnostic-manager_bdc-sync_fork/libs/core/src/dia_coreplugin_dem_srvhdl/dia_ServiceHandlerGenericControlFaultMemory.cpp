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
 * \copyright  (c) 2014 Robert Bosch GmbH. All rights reserved.
 */
//   TTFis: DIA_REQ UDS 04 19 02 09

#include <dia_defsUds.h>
#include <dia_ServiceHandlerUDS.h>
#include <dia_Factory.h>
#include <dia_InterfaceManager.h>
#include <dia_MicroCore.h>
#include "dia_ServiceHandlerGenericControlFaultMemory.h"
#include <dia_EngineManager.h>

namespace dia {

using namespace engine::defsUds;
namespace dem_srvhdl {

constexpr uint8_t DATA_START      = ( (uint8_t) ( DIA_C_U8_UDS_OFFSET_SUBFUNCTION + 1U ) ); //!< The index where data starts in the DiagMsgBufferUds
constexpr uint8_t DTC_CONTROL_ON  = 0x01U;                                                  //!< Set Control On
constexpr uint8_t DTC_CONTROL_OFF = 0x02U;                                                  //!< Set Control Off

ServiceHandlerGenericControlFaultMemory::ServiceHandlerGenericControlFaultMemory( const char* name, uint8_t sid, uint8_t subFunc )
//   : ServiceHandlerUDS("dia_ServiceHandlerGenericControlFaultMemory", (uint8_t) 0x85 /*DIA_C_U8_UDS_SID_CONTROL_DTC_SETTING*/,did)
   : ukernel::Object(),
     ukernel::Listener(),
     ServiceHandlerUDSWithSPR( name, sid, uint8_t( subFunc ) ),
     dia::IDemListenerImpl()
{
   DIA_TR_SCOPE();
}

// ----------------------------------------------------------------------------------------------------------------- //

ServiceHandlerGenericControlFaultMemory::~ServiceHandlerGenericControlFaultMemory()
{
//    _BP_TRY_BEGIN
//    {
   (void) ukernel::unsetInterfaceListener<IDemListener>( this );
//    }
//    _BP_CATCH_ALL
//    {
//        DIA_TR_ERR("EXCEPTION CAUGHT: ServiceHandlerGenericControlFaultMemory::~ServiceHandlerGenericControlFaultMemory !!!");
//        NORMAL_M_ASSERT_ALWAYS();
//    }
//    _BP_CATCH_END
}

// ----------------------------------------------------------------------------------------------------------------- //

void ServiceHandlerGenericControlFaultMemory::vProcessRequest( const std::vector<tArgsType>& vecArgs )
{
   DIA_TR_SCOPE();

   bool                  errorDetected = true;
   uint8_t               controlType   = 0U;
   std::vector<uint32_t> m_vecOptionRecordsPreset;
   std::vector<uint32_t> m_vecOptionRecords;

   uint32_t dataLen = oDiagMsgBuffer().u32GetDataLength();
   uint8_t  subID   = oDiagMsgBuffer().u8GetData( DIA_C_U8_UDS_OFFSET_SUBFUNCTION, DIA_C_U8_UDS_SUBID_MASK ); // Mask out the 7Th bit position as this corresponds to SPR bit;

   uint32_t payLoadLen { dataLen - DATA_START };                                                              //To get the payload length the whole buffer length is reduced from the payload start

   for( uint32_t i = 0U; i < vecArgs.size(); i++ )
   {
      m_vecOptionRecordsPreset.push_back( int32_t( vecArgs[i] ) );
   }

   DIA_TR_INF( "Preset Option parameter Len: %d", m_vecOptionRecords.size() );
   DIA_TR_INF( "MsgBuffer dataLen: %d, payload length: %d controltype: %d", dataLen, payLoadLen, subID );

   if( 0U != payLoadLen )         // Payload length check and handling
   {
      if( payLoadLen % 3U != 0U ) // The option record should be checked for 3 bytes for DTC info
      {
         DIA_TR_ERR( "OptionParameter is of invalid length" );
         vSendErrorCodeAsNRCViaUDSWorker( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT ); // send NRC 0x13 for invalid request length

         return;
      }
      else // payload length is in multiples of 3 bytes
      {
         for( uint32_t i = 0; i < payLoadLen; i += 3 ) // collect the DTC 3bytes into a vector
         {
            uint32_t eachData = oDiagMsgBuffer().u8GetData( DATA_START + i ) << 16U;
            eachData |= oDiagMsgBuffer().u8GetData( DATA_START + i + 1U ) << 8U;
            eachData |= oDiagMsgBuffer().u8GetData( DATA_START + i + 2U );
            DIA_TR_INF( "MsgBuffer eachData from payload: %d", eachData );
            m_vecOptionRecords.push_back( eachData );
         }

         if( m_vecOptionRecordsPreset.size() != 0U ) // check if the project defines a preset value
         {
            if( m_vecOptionRecordsPreset != m_vecOptionRecords )
            {
               DIA_TR_ERR( "OptionParameter Out of Range" );
               vSendErrorCodeAsNRCViaUDSWorker( DIA_E_OUT_OF_RANGE ); // send NRC 0x31 (RequestOutOfRange)when the OptionRecord parameter is not equal to 0xFFFFFF

               return;
            }
//            else // if the option record is as per the preset value
//            {
//                DIA_TR_INF("OptionParameter as per preset conditions");
//            }
         }
         else
         {
            DIA_TR_ERR( "No preset values " );
            vSendErrorCodeAsNRCViaUDSWorker( DIA_E_OUT_OF_RANGE ); // send NRC 0x31 when no option record parameter is predefined

            return;
         }
      }
   } // Payload length check and handling

   switch( subID )
   {
      case DTC_CONTROL_ON:
      {
         DIA_TR_INF( "=> DTC_CONTROL_ON" );
         controlType = DTC_CONTROL_ON;
         break;
      }

      case DTC_CONTROL_OFF:
      {
         DIA_TR_INF( "=> DTC_CONTROL_OFF" );
         controlType = DTC_CONTROL_OFF;
         break;
      }

      default:
      {
         // should never happen, define by dia_EngineConfig...
         DIA_TR_ERR( "=> UNKOWN CONTROL id:%x", getDID() );
         DIA_ASSERT_ALWAYS();
         vSendErrorCodeAsNRCViaUDSWorker( DIA_E_SUBFUNCTION_NOT_SUPPORTED ); //NRC 0x12 for unsupported Subfunction

         return;
      }
   } // switch (subID)

   IDem* pInterface = nullptr;

   if( ( DIA_SUCCESS == ukernel::queryInterface<IDem>( &pInterface, getInstanceId() ) ) && pInterface )
   {
      (void) ukernel::setInterfaceListener<IDemListener>( this );

      if( pInterface->controlDTCSetting( controlType, m_vecOptionRecords ) == DIA_SUCCESS )
      {
         errorDetected = false;
      }
      else
      {
         DIA_TR_ERR( "---  controlDTCSetting set via Interface failed!!!!" );
      }
   }

   if( errorDetected )
   {
      (void) ukernel::unsetInterfaceListener<IDemListener>( this );
      vSendErrorCodeAsNRCViaUDSWorker( DIA_E_ACCESS_SUBFUNC_NOT_SUPPORTED_BY_CALIBRATION );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //

void ServiceHandlerGenericControlFaultMemory::vOnControlDTCSettingResult( uint8_t DTCStettingType )
{
   DIA_TR_SCOPE();
   std::vector<uint8_t> result;

   result.push_back( DTCStettingType );

   (void) ukernel::unsetInterfaceListener<IDemListener>( this );

   DIA_TR_INF( "SUCCESSFUL" );
   vSendPositiveResponseViaUDSWorker( result );
}

// ----------------------------------------------------------------------------------------------------------------- //--

void ServiceHandlerGenericControlFaultMemory::vOnTimeout()
{
   DIA_TR_SCOPE();
   (void) ukernel::unsetInterfaceListener<IDemListener>( this );

   //Default handling with NRC
   ServiceHandlerUDS::vOnTimeout();
}

// ----------------------------------------------------------------------------------------------------------------- //--

void ServiceHandlerGenericControlFaultMemory::vSendErrorCodeAsNRCViaUDSWorker( uint32_t f_negativeResponseCode )
{
   auto event_sp = std::make_shared<ukernel::Event>(
      std::string( "EV_GENERIC_FAULT_FSM_EVENT" ),
      [this, f_negativeResponseCode]()
         {
            this->vSendErrorCodeAsNRC( f_negativeResponseCode );
         }
      );

   auto engineMgr_p { engine::getInstanceOfEngineManager() };

   if( nullptr != engineMgr_p )
   {
      engineMgr_p->postEvent( event_sp );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //--

void ServiceHandlerGenericControlFaultMemory::vSendPositiveResponseViaUDSWorker( std::vector<uint8_t> f_resultBuffer )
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

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace dem_srvhdl

} // namespace dia
