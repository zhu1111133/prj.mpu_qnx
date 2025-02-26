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
// TTFis:\> DIA_REQ UDS 05 14 FF FF FF

#include <dia_defsUds.h>
#include <dia_Factory.h>
#include <dia_InterfaceManager.h>
#include <dia_MicroCore.h>
#include <dia_DemEventMemoryManager.h>
#include <dia_ServiceHandlerGenericClearDiagnosticInformation.h>
#include <dia_EngineManager.h>

namespace dia {

using namespace engine::defsUds;
namespace dem_srvhdl {

// ----------------------------------------------------------------------------------------------------------------- //

ServiceHandlerGenericClearDiagnosticInformation::ServiceHandlerGenericClearDiagnosticInformation()
   : ukernel::Object(),
     ukernel::Listener(),
     ServiceHandlerUDS( "dia_ServiceHandlerGenericClearDiagnosticInformation", DIA_C_U8_UDS_SID_CLEAR_DIAG_INFO ),
     dia::IDemListenerImpl()
{
   DIA_TR_SCOPE();
}

// ----------------------------------------------------------------------------------------------------------------- //

ServiceHandlerGenericClearDiagnosticInformation::~ServiceHandlerGenericClearDiagnosticInformation()
{
   (void) ukernel::unsetInterfaceListener<IDemListener>( this );
}

// ----------------------------------------------------------------------------------------------------------------- //--

void ServiceHandlerGenericClearDiagnosticInformation::vProcessRequest( std::vector<tArgsType> const& vecArgs )
{
   DIA_TR_SCOPE();

   constexpr uint32_t l_minimalMsgLen { 4U }; //<! i.E. 14 FF FF FF
   constexpr uint32_t l_maximalMsgLen { 5U }; //<! i.E. 14 FF FF FF XX (XX = Memory Selection)

   bool    errorDetected = true;
   uint8_t retErrorCode  = DIA_E_U8_UDS_CONDITIONS_NOT_CORRECT;

   std::vector<uint16_t> vecMemIds;

   if( vecArgs.empty() )
   {
      if( oDiagMsgBuffer().u32GetDataLength() == l_minimalMsgLen )
      {
         //Default group is "1"
         vecMemIds.push_back( 1U );
      }
      else if( oDiagMsgBuffer().u32GetDataLength() > l_minimalMsgLen )
      {
         uint16_t const l_MemorySelection = static_cast<uint16_t>( oDiagMsgBuffer().u8GetData( 4U ) );
         vecMemIds.push_back( static_cast<uint16_t>( l_MemorySelection | dia::dem::DEM_USER_DEFINED_MEMORY_ID ) );
      }
   }
   else
   {
      for( uint32_t indexOfCurrentVectorElement { 0U }; indexOfCurrentVectorElement < vecArgs.size(); ++indexOfCurrentVectorElement )
      {
         uint8_t u8MemGroup = VoidCast<uint8_t>( vecArgs[indexOfCurrentVectorElement] );
         vecMemIds.push_back( u8MemGroup );
      }
   }

   if( ( oDiagMsgBuffer().u32GetDataLength() >= l_minimalMsgLen ) &&
       ( oDiagMsgBuffer().u32GetDataLength() <= l_maximalMsgLen ) )
   {
      m_u32GroupOfDtc  = oDiagMsgBuffer().u8GetData( 1U ) << 16;
      m_u32GroupOfDtc |= oDiagMsgBuffer().u8GetData( 2U ) << 8;
      m_u32GroupOfDtc |= oDiagMsgBuffer().u8GetData( 3U );

      IDem* pInterface = nullptr;

      if( ( DIA_SUCCESS == ukernel::queryInterface<IDem>( &pInterface, getInstanceId() ) ) && ( nullptr != pInterface ) )
      {
         (void) ukernel::setInterfaceListener<IDemListener>( this );

         if( pInterface->clearDTC( vecMemIds, m_u32GroupOfDtc ) == DIA_SUCCESS )
         {
            errorDetected = false;
         }
         else
         {
            DIA_TR_ERR( "SEND TO DIAGLOG FAILED!" );
         }
      }
      else
      {
         DIA_TR_WRN( "Query Interface IDem failed." );
      }
   }
   else
   {
      DIA_TR_INF( "too few or too many arguments" );
      retErrorCode = DIA_E_U8_UDS_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT;
   }

   if( errorDetected )
   {
      (void) ukernel::unsetInterfaceListener<IDemListener>( this );
      vSendNegativeResponseViaUDSWorker( retErrorCode );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //--

void ServiceHandlerGenericClearDiagnosticInformation::vOnClearResult()
{
   DIA_TR_SCOPE();

   (void) ukernel::unsetInterfaceListener<IDemListener>( this );

   DIA_TR_INF( "SUCCESSFUL" );
   std::vector<uint8_t> resultVec {};

   vSendPositiveResponseViaUDSWorker( resultVec );

//kaa1hi: 2016-01-05 To be clarified why it was commented out on 2015-01-08 by Lars Plischke
//#if 0 // done by diaglog callback (MIDW_DIAGLOGFI_C_U16_SENDNEXTTESTRESULT)
//      // Run the startup tests.
//      dia_TestController* pTestCtrl = getInstanceOfTestController();
//      if (pTestCtrl)
//      {
//         (void) pTestCtrl->runTests(DIA_EN_TESTCONDITION_ERROR_MEMORY_RESET);
//      }
//#endif
}

// ----------------------------------------------------------------------------------------------------------------- //--

void ServiceHandlerGenericClearDiagnosticInformation::vOnClearError( tDiaResult u32Error )
{
   DIA_TR_SCOPE();

   (void) ukernel::unsetInterfaceListener<IDemListener>( this );
   DIA_TR_INF( "ERROR: %x", u32Error );

   if( DIA_E_INCOMPATIBLE_SIGNATURE == u32Error )
   {
      vSendErrorCodeAsNRC( DIA_E_OUT_OF_RANGE );
   }
   else
   {
      vSendErrorCodeAsNRC( u32Error );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //--

void ServiceHandlerGenericClearDiagnosticInformation::vOnTimeout()
{
   DIA_TR_SCOPE();
   (void) ukernel::unsetInterfaceListener<IDemListener>( this );

   //Default handling with NRC
   ServiceHandlerUDS::vOnTimeout();
}

// ----------------------------------------------------------------------------------------------------------------- //--

void ServiceHandlerGenericClearDiagnosticInformation::vSendErrorCodeAsNRCViaUDSWorker( uint32_t f_negativeResponseCode )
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

void ServiceHandlerGenericClearDiagnosticInformation::vSendPositiveResponseViaUDSWorker( std::vector<uint8_t> f_resultBuffer )
{
   auto event_sp = std::make_shared<ukernel::Event>(
      std::string( "EV_GENERIC_FAULT_FSM_EVENT" ),
      [this, f_resultBuffer]()
         {
            if( f_resultBuffer.empty() )
            {
               this->vSendPositiveResponse( 1U );
            }
            else
            {
               this->vSendPositiveResponse( static_cast<uint32_t>( 1U + f_resultBuffer.size() ), &f_resultBuffer );
            }
         }
      );

   auto engineMgr_p { engine::getInstanceOfEngineManager() };

   if( nullptr != engineMgr_p )
   {
      engineMgr_p->postEvent( event_sp );
   }
}

// ----------------------------------------------------------------------------------------------------------------- //--

void ServiceHandlerGenericClearDiagnosticInformation::vSendNegativeResponseViaUDSWorker( uint8_t f_negativeResponseCode )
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

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace dem_srvhdl

} // namespace dia
