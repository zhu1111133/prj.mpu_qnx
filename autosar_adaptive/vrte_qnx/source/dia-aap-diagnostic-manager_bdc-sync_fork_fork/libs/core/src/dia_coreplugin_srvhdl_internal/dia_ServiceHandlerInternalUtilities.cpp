/*!
 * \file
 *
 * \brief      ServiceHandler for Internal Diagnostic Service Request utilities
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_srvhdl_internal
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#include <dia_ServiceHandlerInternalUtilities.h>
#include <dia_defsUds.h>
#include <dia_Factory.h>
#include <dia_InterfaceManager.h>
#include <dia_MicroCore.h>
#include <dia_utilities.h>
#include <dia_Logger.h>
#include <dia_ThreadMonitor.h>
#include <dia_DemEventMemoryManager.h>
#include <dia_Profiler.h>

namespace dia {

namespace srvhdl_internal {

constexpr uint8_t SUB_FUNC_GET_P2_PEAK_VALUE { 0x05U };                     //!< SubfunctionID for get the P2 timing peak measurement value
constexpr uint8_t SUB_FUNC_WAIT_X_MS { 0x06U };                             //!< SubfunctionID for waiting x MilliSeconds
constexpr uint8_t SUB_FUNC_STOP_TRACELOGGER { 0x07U };                      //!< SubfunctionID for waiting stopping the tracelogger

constexpr uint8_t SUB_FUNC_GENERATE_FAKE_TESTREPORT_ENTRY_FAILED { 0x08U }; //!< SubfunctionID for generating a fake entry in error memory with status FAILED
constexpr uint8_t SUB_FUNC_GENERATE_FAKE_TESTREPORT_ENTRY_PASSED { 0x09U }; //!< SubfunctionID for generating a fake entry in error memory with status PASSED
constexpr uint8_t SUB_FUNC_GENERATE_TRACE { 0x0AU };                        //!< SubfunctionID for generating a trace line
constexpr uint8_t SUB_FUNC_PERSIST_ERROR_MEMORY { 0x0BU };                  //!< SubfunctionID for persisting error memory in force mode
constexpr uint8_t SUB_FUNC_GENERATE_PROFILER_TRACE { 0x0CU };               //!< SubfunctionID for generating a trace of the collected metering information of Profiler
constexpr uint8_t SUB_FUNC_TRACE_FITNESS_REPORT { 0x0DU };                  //!< SubfunctionID for generating a trace of the fitness report of Profiler
constexpr uint8_t SUB_FUNC_GENERATE_FITNESS_REPORT_ON_SHUTDOWN { 0x0EU };   //!< SubfunctionID for generating a fitness report file on shutdown
constexpr uint8_t SUB_FUNC_GENERATE_FITNESS_REPORT_FILE { 0x0FU };          //!< SubfunctionID for generating a fitness report file immediately


constexpr uint8_t TRACEREQ_BYTEPOS_SUB_FUNC_ID { 1U };                      //!< Subfunction position in the Message buffer
#ifdef DIA_DBG_ENABLE_P2_PEAK_MEASUREMENT
constexpr uint8_t TRACEREQ_BYTEPOS_PEAK_FUNCTION { 2U };                    //!< This byte can hold a function of GetPeakLevel: 0xFF: ResetPeakLevel
#endif
constexpr uint8_t TRACEREQ_BYTEPOS_WAIT_TIME_HB { 2U };                     //!< This byte can hold a wait time for an artificial delay of the request xx .. HighByte
constexpr uint8_t TRACEREQ_BYTEPOS_WAIT_TIME_LB { 3U };                     //!< This byte can hold a wait time for an artificial delay of the request .. xx LowByte
constexpr uint8_t MAX_PARAMS_WAIT_TIME { 4U };                              //!< Max no of parameters for wait time
constexpr uint8_t TRACEREQ_BYTEPOS_ITC_START { 2U };                        //!< From this byte position onwards (max. 4 bytes long) the ITC can be found which shall be used to store the error

constexpr uint8_t TRACEREQ_BYTEPOS_TRACE_ID { 2U };                         //!< This byte can hold an identifer for SUB_FUNC_GENERATE_TRACE

using namespace engine::defsUds;

// ----------------------------------------------------------------------------------------------------------------- //

ServiceHandlerInternalUtilities::ServiceHandlerInternalUtilities()
   : ukernel::Object(),
     ServiceHandlerUDSWithSPR( "ServiceHandlerInternalUtilities", DIA_C_U8_UDS_SID_DIAG_COMMAND_UTILITIES )
{
   DIA_TR_SCOPE();
}

// ----------------------------------------------------------------------------------------------------------------- //

ServiceHandlerInternalUtilities::~ServiceHandlerInternalUtilities()
{
}

// ----------------------------------------------------------------------------------------------------------------- //

void ServiceHandlerInternalUtilities::vProcessRequest( const std::vector<tArgsType>& /*vecArgs*/ )
{
   DIA_TR_SCOPE_MIN();

   const uint32_t dataLength { oDiagMsgBuffer().u32GetDataLength() };
   const uint8_t  traceSubFunc { oDiagMsgBuffer().u8GetData( TRACEREQ_BYTEPOS_SUB_FUNC_ID, DIA_C_U8_UDS_SUBID_MASK ) }; // mask out the SPR bit

   DIA_TR_INF( "dataLength: %u SubFunc:%u", dataLength, traceSubFunc );
   switch( traceSubFunc )
   {
      case SUB_FUNC_GET_P2_PEAK_VALUE:
      {
         DIA_TR_INF( "GET_P2_PEAK_VALUE " );
#ifdef DIA_DBG_ENABLE_P2_PEAK_MEASUREMENT
         uint8_t peakValueFunction { 0U };

         if( TRACEREQ_BYTEPOS_PEAK_FUNCTION < dataLength )
         {
            peakValueFunction = oDiagMsgBuffer().u8GetData( TRACEREQ_BYTEPOS_PEAK_FUNCTION );
         }

         if( 0xFF == peakValueFunction )
         {
            // Reset PeakLevel
            DIA_P2PeakMeasurement.reset();
            uint32_t const l_Length { 2U };
            vSendPositiveResponse( l_Length );
         }
         else
         {
            uint8_t  l_Service { 0U };
            uint32_t l_PeakValue { 0U };
            DIA_P2PeakMeasurement.getValues( l_Service, l_PeakValue );
            DIA_TR_INF( "Service=%02x / Peak=%ums", l_Service, l_PeakValue );
            std::vector<uint8_t> dataToAppend;
            dataToAppend.resize( 5 );
            dataToAppend[0] = l_Service;
            dataToAppend[1] = static_cast<uint8_t>( ( l_PeakValue & 0xFF000000U ) >> 24U ); // xx .. .. ..
            dataToAppend[2] = static_cast<uint8_t>( ( l_PeakValue & 0x00FF0000U ) >> 16U ); // .. xx .. ..
            dataToAppend[3] = static_cast<uint8_t>( ( l_PeakValue & 0x0000FF00U ) >> 8U );  // .. .. xx ..
            dataToAppend[4] = static_cast<uint8_t>( ( l_PeakValue & 0x000000FFU ) );        // .. .. .. xx
            uint32_t const l_Length { 2U + static_cast<uint32_t>( dataToAppend.size() ) };
            vSendPositiveResponse( l_Length, &dataToAppend );
         }
#else
         uint32_t const l_Length { 2U };
         vSendPositiveResponse( l_Length );
#endif
      }
      break;

      case SUB_FUNC_WAIT_X_MS:
         DIA_TR_INF( "SUB_FUNC_WAIT_X_MS" );

         if( TRACEREQ_BYTEPOS_WAIT_TIME_LB < dataLength )
         {
            uint16_t const l_WaitTime_HB { oDiagMsgBuffer().u8GetData( TRACEREQ_BYTEPOS_WAIT_TIME_HB ) };
            uint16_t const l_WaitTime_LB { oDiagMsgBuffer().u8GetData( TRACEREQ_BYTEPOS_WAIT_TIME_LB ) };
            uint16_t const l_WaitTime { static_cast<uint16_t>(
                                           std::min(
                                              static_cast<int>( std::numeric_limits<uint16_t>::max() ),
                                              ( ( l_WaitTime_HB << 8U ) + l_WaitTime_LB ) )
                                           ) };

            DIA_TR_INF( "ServiceHandlerInternalUtilities Wait for %dms", l_WaitTime );
            ukernel::utils::sleep_ms( l_WaitTime );

            if( MAX_PARAMS_WAIT_TIME < dataLength )
            {
               // This logic is added to send a NRC but after the Waiting time
               DIA_TR_WRN( "SrvHandlerInternalUtilities: 0xBB 0x06 HB LB: Too many parameters for wait time" );
               vSendErrorCodeAsNRC( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
            }
            else
            {
               uint32_t const l_Length { 2U };
               vSendPositiveResponse( l_Length );
            }
         }
         else
         {
            DIA_TR_ERR( "ServiceHandlerInternalUtilities: 0xBB 0x06 HB LB: missing parameters for wait time" );
            vSendErrorCodeAsNRC( DIA_E_INVALID_MESSAGE_LENGTH_OR_INVALID_FORMAT );
         }
         break;

      case SUB_FUNC_STOP_TRACELOGGER:
      {
         DIA_TR_INF( "SUB_FUNC_STOP_TRACELOGGER " );
            #ifdef DIA_DBG_ENABLE_P2_QNX_USER_EVENTS
         TraceEvent( _NTO_TRACE_STOP );
            #endif // DIA_DBG_ENABLE_P2_QNX_USER_EVENTS
         uint32_t const l_Length { 2U };
         vSendPositiveResponse( l_Length );
      }
      break;

      case SUB_FUNC_GENERATE_FAKE_TESTREPORT_ENTRY_FAILED:
      {
         DIA_TR_INF( "SUB_FUNC_GENERATE_FAKE_ERROR_ENTRY - FAILED" );

         dem::ITC                 itc { getFakedITCFromMsgBuffer( dataLength ) };
         auto                     tmp_TestReportFailed { std::make_shared<dem::TestReport>( itc, dem::TestReportStatus::FAILED ) };
         dem::EventMemoryManager* pMemManager { dem::getInstanceOfEventMemoryManager() };

         if( nullptr != pMemManager )
         {
            pMemManager->processTestReport( tmp_TestReportFailed );
         }
         uint32_t const l_Length { 2U };
         vSendPositiveResponse( l_Length );
      }
      break;

      case SUB_FUNC_GENERATE_FAKE_TESTREPORT_ENTRY_PASSED:
      {
         DIA_TR_INF( "SUB_FUNC_GENERATE_FAKE_ERROR_ENTRY - PASSED" );

         dem::ITC                 itc { getFakedITCFromMsgBuffer( dataLength ) };
         auto                     tmp_TestReportPassed { std::make_shared<dem::TestReport>( itc, dem::TestReportStatus::PASSED ) };
         dem::EventMemoryManager* pMemManager { dem::getInstanceOfEventMemoryManager() };

         if( nullptr != pMemManager )
         {
            pMemManager->processTestReport( tmp_TestReportPassed );
         }
         uint32_t const l_Length { 2U };
         vSendPositiveResponse( l_Length );
      }
      break;

      case SUB_FUNC_PERSIST_ERROR_MEMORY:
      {
         DIA_TR_INF( "SUB_FUNC_PERSIST_ERROR_MEMORY" );
         dem::EventMemoryManager* pEventMemoryManager { dem::getInstanceOfEventMemoryManager() };

         if( nullptr != pEventMemoryManager )
         {
            // specify all event memory for persist
            pEventMemoryManager->persistDataByMemoryId( 0xFFFFU );
         }
         uint32_t const l_Length { 2U };
         vSendPositiveResponse( l_Length );
      }
      break;

      case SUB_FUNC_GENERATE_TRACE:
      {
         if( TRACEREQ_BYTEPOS_TRACE_ID < dataLength )
         {
            uint8_t const l_Identifier { oDiagMsgBuffer().u8GetData( TRACEREQ_BYTEPOS_TRACE_ID ) };
            DIA_TR_FAT( "### ID: %u ###", l_Identifier );
         }
         else
         {
            DIA_TR_FAT( "### ID: ?? ###" );
         }
         uint32_t const l_Length { 2U };
         vSendPositiveResponse( l_Length );
      }
      break;

      case SUB_FUNC_GENERATE_PROFILER_TRACE:
      {
         dia::ukernel::Profiler::traceMeasurementRep();
         uint32_t const l_Length { 2U };
         vSendPositiveResponse( l_Length );
      }
      break;

      case SUB_FUNC_GENERATE_FITNESS_REPORT_FILE:
      {
         dia::ukernel::Profiler::createFitnessReportCsvFile();
         uint32_t const l_Length { 2U };
         vSendPositiveResponse( l_Length );
      }
      break;

      case SUB_FUNC_GENERATE_FITNESS_REPORT_ON_SHUTDOWN:
      {
         dia::ukernel::Profiler::setGenerateFitnessReportOnShutdown( true );
         uint32_t const l_Length { 2U };
         vSendPositiveResponse( l_Length );
      }
      break;

      default:
         DIA_TR_FAT( "Unknown subfunction:%u ", traceSubFunc );
         vSendErrorCodeAsNRC( DIA_E_SUBFUNCTION_NOT_SUPPORTED ); // NRC 0x12 for unsupported Subfunction
         break;
   } // end of switch case
}

// ----------------------------------------------------------------------------------------------------------------- //

dem::ITC ServiceHandlerInternalUtilities::getFakedITCFromMsgBuffer( uint32_t f_DataLength )
{
   dem::ITC itc { 1U };   // internal trouble code 1 (default value if no ITC information is provided)

   if( TRACEREQ_BYTEPOS_ITC_START < f_DataLength )
   {
      // overwrite itc with the received information. If we do not enter here, i.e. byte buffer does not contain ITC information, we return 1U as default value
      itc = oDiagMsgBuffer().u8GetData( TRACEREQ_BYTEPOS_ITC_START );
      // Highest byte is at position TRACEREQ_BYTEPOS_ITC_START, lowest byte at position (TRACEREQ_BYTEPOS_ITC_START + 3).
      // The byte buffer might contain 1, 2, 3 or 4 bytes.
      uint8_t actPos { TRACEREQ_BYTEPOS_ITC_START + 1U };

      while( actPos < std::min( f_DataLength, TRACEREQ_BYTEPOS_ITC_START + 4U ) )  // max. read a uint32_t == ITC
      {
         itc  = itc << 8U;
         itc += oDiagMsgBuffer().u8GetData( actPos );
         ++actPos;
      }
      DIA_TR_INF( "received ITC %u", itc );
   }

   return itc;
}

} // namespace srvhdl_internal

} // namespace dia
