/*!
 * \file
 *
 * \brief      Engineering extension PeakMeasurement.
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip
 *
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_PLUGIN_DOIP_DOIP_P2_PEAK_MEASUREMENT_HANDLER_H_INCLUDED
#define DIA_PLUGIN_DOIP_DOIP_P2_PEAK_MEASUREMENT_HANDLER_H_INCLUDED

// project headers
#include <dia_utilities.h>
#include "DoIP_Channel.h"

// 3rd library headers

// C++ standard library headers

#ifdef DIA_DBG_ENABLE_P2_PEAK_MEASUREMENT
class P2PeakMeasurementHandler
{
public:
   static void onSendMsg( int32_t const f_bufferLength, uint8_t const* f_data_p )
   {
#ifdef DIA_DBG_ENABLE_P2_QNX_USER_EVENTS
      static char l_DebugString[120];
#endif

      if( ( f_bufferLength > 14 ) && ( f_data_p[12U] == 0x7FU ) && ( f_data_p[14U] == 0x78U ) )
      {
         DIA_P2PeakMeasurement.setP2Elapsed( f_data_p[13U] );
#ifdef DIA_DBG_ENABLE_P2_QNX_USER_EVENTS
         (void) sprintf( l_DebugString, "SendMsg P2elapsed (SVC:0x%02x)", f_data_p[13U] );
         TraceEvent( _NTO_TRACE_INSERTUSRSTREVENT, 2, l_DebugString );
      }
      else
      {
         (void) sprintf( l_DebugString, "DoIP_TX: %s", dia::ukernel::utils::bin2str( f_data_p, f_bufferLength, ' ', std::min( 110, dia::ukernel::utils::defaultMaxNumberOfBytesToBeTraced ) ).c_str() );
         TraceEvent( _NTO_TRACE_INSERTUSRSTREVENT, 3, l_DebugString );
#endif // DIA_DBG_ENABLE_P2_QNX_USER_EVENTS
      }
   }

   static void onRxMsg( dia::doip::DoIP_Channel* f_channel_p )
   {
      // check if f_channel_p is physical (non functional)
      if( ( nullptr != f_channel_p ) && f_channel_p->isPhysicalTA() )
      {
#ifdef DIA_DBG_ENABLE_P2_QNX_USER_EVENTS
         TraceEvent( _NTO_TRACE_INSERTUSRSTREVENT, 1, "Start measurement" );
#endif // DIA_DBG_ENABLE_P2_QNX_USER_EVENTS
         // f_channel_p is physical => Start StopWatch
         DIA_P2PeakMeasurement.restart();
      }
   }
};

static P2PeakMeasurementHandler mP2PeakMeasurementHandler;
#endif // DIA_DBG_ENABLE_P2_PEAK_MEASUREMENT

#if defined ( DIA_DBG_ENABLE_GLOBAL_STOPWATCH )
class StopWatchHandler
{
public:
   bool mTheStopWatchMustBeStarted { false };
   bool mTheStopWatchMustBeStopped { false };
   void onRxInIdle()
   {
      mTheStopWatchMustBeStarted = true;
   }

   void onRxMsgComplete()
   {
      // Example for (re)starting the StopWatch when a message was received completely
      if( mTheStopWatchMustBeStarted )
      {
         mTheStopWatchMustBeStarted = false;
         DIA_STOPWATCH_TRACE( "restart StopWatch" );
         DIA_STOPWATCH_RESTART();
         //dia::ukernel::logThreadInfo();
      }
      DIA_STOPWATCH_TRACE( "leave function onRxMsgComplete()" );
   }

   void onSendMsgPre( int32_t f_bufferLength, uint8_t const* f_data_p )
   {
      mTheStopWatchMustBeStopped = false;

      if( f_bufferLength >= 15 )
      {
         if( ( f_data_p[12U] == 0x7F ) && ( f_data_p[13U] == 0x3E ) && ( f_data_p[14U] == 0x13 ) )
         {
            // Example to stop the StopWatch on NRC for TP message (0x3E) with errorcode 0x13 (IMLOIF)
            mTheStopWatchMustBeStopped = true;
            DIA_TRC_QNX_EVENT( DIA_TRC_QNX_EVENT_SENDMSG, "Msg-Processing finished" );
         }
      }
      // Debug Code end
   }

   void onSendMsgPost( int32_t /*f_bufferLength*/, uint8_t const* /*f_data_p*/ )
   {
      if( mTheStopWatchMustBeStopped )
      {
         mTheStopWatchMustBeStopped = false;

         if( DIA_STOPWATCH_ISELAPSED() )
         {
            DIA_TRC_QNX_EVENT( DIA_TRC_QNX_EVENT_STOPWATCHELAPSED, "ALARM" );
         }
         DIA_STOPWATCH_TRACE( "stopping StopWatch" );
         DIA_STOPWATCH_STOP();
      }
   }
};

static StopWatchHandler mStopWatchHandler;

#endif // DIA_DBG_ENABLE_GLOBAL_STOPWATCH


#endif // DIA_PLUGIN_DOIP_DOIP_P2_PEAK_MEASUREMENT_HANDLER_H_INCLUDED
