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
 * \copyright  (c) 2014-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */

// project headers
#include <dia_ServiceHandlerUDS.h>
#include <dia_InterfaceManager.h>
#include "dia_ServiceHandlerGenericControlFaultMemory.h"
#include <dia_EngineManager.h>
#include <dia_EngineServer.h>
#include <dia_PropertyManager.h>

namespace dia {

using namespace engine::defsUds;
namespace dem_srvhdl {

ServiceHandlerGenericControlFaultMemory::ServiceHandlerGenericControlFaultMemory( const char* f_name, uint8_t f_sid, uint8_t f_subFunc )
   : ukernel::Object(),
     ukernel::Listener(),
     ServiceHandlerUDSWithSPR( f_name, f_sid, uint8_t( f_subFunc ) ),
     dia::IDemListenerImpl(),
     ISessionListener(),
     m_sessionInfo_sp( std::make_shared<engine::SessionInfo>( f_sid ) )
{
   DIA_TR_SCOPE();
   (void) ukernel::setInterfaceListener<ISessionListener>( this );
}

// ----------------------------------------------------------------------------------------------------------------- //

ServiceHandlerGenericControlFaultMemory::~ServiceHandlerGenericControlFaultMemory()
{
   (void) ukernel::unsetInterfaceListener<ISessionListener>( this );
   (void) ukernel::unsetInterfaceListener<IDemListener>( this );
}

// ----------------------------------------------------------------------------------------------------------------- //

void ServiceHandlerGenericControlFaultMemory::vProcessRequest( const std::vector<tArgsType>& vecArgs )
{
   DIA_TR_SCOPE();

   bool                  errorDetected = true;
   uint8_t               controlType   = 0U;
   std::vector<uint32_t> vecOptionRecordsPreset {};
   std::vector<uint32_t> vecOptionRecords {};

   uint32_t dataLen = oDiagMsgBuffer().u32GetDataLength();
   uint8_t  subID   = oDiagMsgBuffer().u8GetData( DIA_C_U8_UDS_OFFSET_SUBFUNCTION, DIA_C_U8_UDS_SUBID_MASK ); // Mask out the 7Th bit position as this corresponds to SPR bit;

   uint32_t payLoadLen { dataLen - DATA_START };                                                              //To get the payload length the whole buffer length is reduced from the payload start

   for( uint32_t i = 0U; i < vecArgs.size(); i++ )
   {
      vecOptionRecordsPreset.push_back( int32_t( vecArgs[i] ) );
   }

   DIA_TR_INF( "Preset Option parameter Len: %d", vecOptionRecords.size() );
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
            vecOptionRecords.push_back( eachData );
         }

         if( vecOptionRecordsPreset.size() != 0U ) // check if the project defines a preset value
         {
            if( vecOptionRecordsPreset != vecOptionRecords )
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
         controlType     = DTC_CONTROL_ON;
         m_controlDtcVal = DTC_CONTROL_ON;
         break;
      }

      case DTC_CONTROL_OFF:
      {
         DIA_TR_INF( "=> DTC_CONTROL_OFF" );
         controlType     = DTC_CONTROL_OFF;
         m_controlDtcVal = DTC_CONTROL_OFF;
         break;
      }

      default:
      {
         // should never happen, define by dia_EngineConfig...
         DIA_TR_FAT( "=> UNKNOWN CONTROL id:%x", getDID() );
         vSendErrorCodeAsNRCViaUDSWorker( DIA_E_SUBFUNCTION_NOT_SUPPORTED ); //NRC 0x12 for unsupported Subfunction

         return;
      }
   } // switch (subID)

   IDem* pInterface = nullptr;

   if( ( DIA_SUCCESS == ukernel::queryInterface<IDem>( &pInterface, getInstanceId() ) ) && pInterface )
   {
      (void) ukernel::setInterfaceListener<IDemListener>( this );

      if( pInterface->postControlDtcSetting( controlType, vecOptionRecords ) == DIA_SUCCESS )
      {
         errorDetected = false;
      }
      else
      {
         DIA_TR_ERR( "postControlDtcSetting set via Interface failed!" );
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

void ServiceHandlerGenericControlFaultMemory::vOnSessionChanged( const uint8_t f_newSessionId, const uint8_t f_oldSessionId )
{
   DIA_TR_SCOPE();

   DIA_TR_INF( "SessionChange:  %u ==> %u", f_oldSessionId, f_newSessionId );

   if( !m_sessionInfo_sp )
   {
      DIA_TR_FAT( "m_sessionInfo_sp is nullptr" );

      return;
   }

   m_sessionInfo_sp->set( mpEngine, f_newSessionId, f_oldSessionId );
   m_sessionInfo_sp->trace();

   uint8_t controlType { 0U };

   if( m_sessionInfo_sp->getInfoValid() &&
       m_sessionInfo_sp->getSvcSupported() )
   {
      if( m_sessionInfo_sp->getCurSessionId() == getDefaultSessionId() )
      {
         // default session: activate
         // ControlDTCSetting has to be re-enabled again, when it was disabled in the previous session
         // If it was already enabled, it can stay enabled. So in any case, we have to enable it, if possible
         if( DTC_CONTROL_OFF == m_controlDtcVal )
         {
            controlType     = DTC_CONTROL_ON;
            m_controlDtcVal = DTC_CONTROL_ON;
         }
      }
      else
      {
         // ControlDTCSetting has to be re-enabled again, when it was disabled in the previous session
         //  and the new session does not support the service ControlDTCSetting
         // If DTCsetting is disabled and DM is transitioning into a non-default session,
         // which does not support the service ControlDTCSetting or security access permission is configured,
         // then DM shall enable the DTC setting again
         if( DTC_CONTROL_OFF == m_controlDtcVal &&
             ( !m_sessionInfo_sp->getSvcSupportedInCurSession() || m_sessionInfo_sp->getSecurityAccessConfigured() ) )
         {
            controlType     = DTC_CONTROL_ON;
            m_controlDtcVal = DTC_CONTROL_ON;
         }
      }

      if( DTC_CONTROL_ON == controlType )
      {
         // we only get here, if the value has been changed from default (0U) to DTC_CONTROL_ON (1)
         IDem* pInterface = nullptr;

         if( ( DIA_SUCCESS == ukernel::queryInterface<IDem>( &pInterface, getInstanceId() ) ) && pInterface )
         {
            if( pInterface->postControlDtcSetting( controlType, std::vector<uint32_t>() ) != DIA_SUCCESS )
            {
               DIA_TR_ERR( "postControlDtcSetting set via Interface failed!" );
            }
         }
      }
   }
}

} // namespace dem_srvhdl

} // namespace dia
