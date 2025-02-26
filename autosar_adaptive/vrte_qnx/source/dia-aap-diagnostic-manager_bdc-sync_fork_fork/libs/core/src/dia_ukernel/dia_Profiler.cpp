/*!
 * \file
 *
 * \brief      Profiler
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_Profiler.h>
#include <dia_MeasurementCcr.h>
#include <dia_MeasurementSysTime.h>
#include <dia_FitnessFunctionStartup.h>
#include <dia_FitnessFunctionShutdown.h>
#include <dia_FitnessFunctionUdsRequest.h>
#include <dia_FitnessReport.h>
#include <dia_utilities.h>

// 3rd library headers

// C++ standard library headers
#include <algorithm>
#include <fstream>


namespace dia {

namespace ukernel {

bool Profiler::s_isActivated { false };

bool Profiler::s_isInitialized { false };

Ringbuffer<std::shared_ptr<MeteringPoint>>                          Profiler::s_measurementRep( 1000U, nullptr );
bool                                                                Profiler::s_generateFitnessReportOnShutdown { false };
std::map<UID, std::shared_ptr<FitnessFunction>>                     Profiler::s_fitnessFunctionRepo {};
std::map<UID, std::list<std::shared_ptr<FitnessParameterListener>>> Profiler::s_listenersRepo {};

std::map<UID, std::string> Profiler::s_meterPtUidMap
{
   { MEASUREMENT_TYPE_TIMES, "MEASUREMENT_TYPE_TIMES" },
   { MEASUREMENT_TYPE_CCR, "MEASUREMENT_TYPE_CCR" },

   { METERPT_FITNESS_FUNC_STARTUP, "Startup" },
   { METERPT_FITNESS_FUNC_SHUTDOWN, "Shutdown" },
   { METERPT_FITNESS_FUNC_UDS_REQUEST, "UdsRequest" },

   { METERPT_GRP_APP, "Application" },
   { METERPT_GRP_PLUGIN, "Plugin" },
   { METERPT_GRP_PARSER, "Parser" },
   { METERPT_GRP_UDSREQUEST, "UDS-Request" },

   { METERPT_APP_ENTER, "METERPT_APP_ENTER" },
   { METERPT_APP_RUNNING, "METERPT_APP_RUNNING" },
   { METERPT_APP_SHUTDOWN, "METERPT_APP_SHUTDOWN" },
   { METERPT_APP_EXIT, "METERPT_APP_EXIT" },

   { METERPT_PLUGIN_SETUP_ENTER, "METERPT_PLUGIN_SETUP_ENTER" },
   { METERPT_PLUGIN_SETUP_EXIT, "METERPT_PLUGIN_SETUP_EXIT" },
   { METERPT_PLUGIN_INSTALL_ENTER, "METERPT_PLUGIN_INSTALL_ENTER" },
   { METERPT_PLUGIN_INSTALL_EXIT, "METERPT_PLUGIN_INSTALL_EXIT" },
   { METERPT_PLUGIN_ACTIVATE_ENTER, "METERPT_PLUGIN_ACTIVATE_ENTER" },
   { METERPT_PLUGIN_ACTIVATE_EXIT, "METERPT_PLUGIN_ACTIVATE_EXIT" },
   { METERPT_PLUGIN_DEACTIVATE_ENTER, "METERPT_PLUGIN_DEACTIVATE_ENTER" },
   { METERPT_PLUGIN_DEACTIVATE_EXIT, "METERPT_PLUGIN_DEACTIVATE_EXIT" },
   { METERPT_PLUGIN_DEINSTALL_ENTER, "METERPT_PLUGIN_DEINSTALL_ENTER" },
   { METERPT_PLUGIN_DEINSTALL_EXIT, "METERPT_PLUGIN_DEINSTALL_EXIT" },
   { METERPT_PLUGIN_SHUTDOWN_ENTER, "METERPT_PLUGIN_SHUTDOWN_ENTER" },
   { METERPT_PLUGIN_SHUTDOWN_EXIT, "METERPT_PLUGIN_SHUTDOWN_EXIT" },

   { METERPT_HANDLE_UDS_REQUEST_RXMSGCOMPLETE, "METERPT_HANDLE_UDS_REQUEST_RXMSGCOMPLETE" },
   { METERPT_HANDLE_UDS_REQUEST_DIAGACKTXCONF, "METERPT_HANDLE_UDS_REQUEST_DIAGACKTXCONF" },
   { METERPT_HANDLE_UDS_REQUEST_SENDMSG, "METERPT_HANDLE_UDS_REQUEST_SENDMSG" },
   { METERPT_HANDLE_UDS_REQUEST_RXINDICATION, "METERPT_HANDLE_UDS_REQUEST_RXINDICATION" },
   { METERPT_HANDLE_UDS_REQUEST_ON_DIAG_REQUEST, "METERPT_HANDLE_UDS_REQUEST_ON_DIAG_REQUEST" },
   { METERPT_HANDLE_UDS_REQUEST_ON_SEND_RESPONSE, "METERPT_HANDLE_UDS_REQUEST_ON_SEND_RESPONSE" },
   { METERPT_HANDLE_DOIP_MSG_RECEIVED, "METERPT_HANDLE_DOIP_MSG_RECEIVED" },
   { METERPT_HANDLE_DOIP_MSG_SENT, "METERPT_HANDLE_DOIP_MSG_SENT" }
};

// ------------------------------------------------------------------------------------------------

void Profiler::setProfilingMode( bool f_mode )
{
   s_isActivated = f_mode;
}

// ------------------------------------------------------------------------------------------------

void Profiler::activate()
{
   s_isActivated = true;
}

// ------------------------------------------------------------------------------------------------

void Profiler::deactivate()
{
   s_isActivated = false;
}

// ------------------------------------------------------------------------------------------------

bool Profiler::isActivated()
{
   if( false == s_isInitialized )
   {
      initializeFitnessFunctions();
      s_isInitialized = true;
   }

   return s_isActivated;
}

// ------------------------------------------------------------------------------------------------

void Profiler::reset()
{
   s_isActivated                     = false;
   s_isInitialized                   = false;
   s_generateFitnessReportOnShutdown = false;
   s_fitnessFunctionRepo.clear();
   s_listenersRepo.clear();
   s_measurementRep.reset();
}

// ------------------------------------------------------------------------------------------------

tDiaResult Profiler::evaluateCommandLineArguments( std::vector<std::string> const& f_args )
{
   DIA_TR_SCOPE();

   static std::map<std::string, bool> mapProfilerMode {
      { "off", false },
      { "on", true }
   };

   tDiaResult retCode { DIA_SUCCESS };

   for( size_t index { 0U }; index < f_args.size(); ++index )
   {
      std::string curArgument { f_args[index] };
      std::transform( curArgument.begin(), curArgument.end(), curArgument.begin(), ::tolower );
      bool const nextArgumentExists = ( ( index + 1U ) < f_args.size() );

      //! parse profiling mode
      if( "-profmode" == curArgument )
      {
         if( nextArgumentExists )
         {
            std::string newMode { f_args[index + 1U] };
            std::transform( newMode.begin(), newMode.end(), newMode.begin(), ::tolower );

            if( mapProfilerMode.end() != mapProfilerMode.find( newMode ) )
            {
               setProfilingMode( mapProfilerMode[newMode] );
               DIA_TR_MIN( "Setting Profiling Mode to '%s'", isActivated() ? "true" : "false" );
               ++index;
            }
            else
            {
               (void) fprintf( stderr, "ERROR: commandline argument -profmode parameter not supported." );
               retCode = DIA_FAILED;
            }
         }
         else
         {
            (void) fprintf( stderr, "ERROR: commandline argument -profmode parameter missing." );
            retCode = DIA_FAILED;
         }
      }

      if( "-gfros" == curArgument )
      {
         s_generateFitnessReportOnShutdown = true;
      }
   }

   return retCode;
}

// ------------------------------------------------------------------------------------------------

void Profiler::initializeFitnessFunctions()
{
   auto pFitnessFunctionStartup = std::make_shared<FitnessFunctionStartup>(); // special case

   registerFitnessFunction( pFitnessFunctionStartup );
   registerFitnessParameterListener( pFitnessFunctionStartup, pFitnessFunctionStartup->getObservedUids() );

   auto pFitnessFunctionShutdown = std::make_shared<FitnessFunctionShutdown>();

   registerFitnessFunction( pFitnessFunctionShutdown );
   registerFitnessParameterListener( pFitnessFunctionShutdown, pFitnessFunctionShutdown->getObservedUids() );

   auto pFitnessFunctionUdsRequest = std::make_shared<FitnessFunctionUdsRequest>();

   registerFitnessFunction( pFitnessFunctionUdsRequest );
   registerFitnessParameterListener( pFitnessFunctionUdsRequest, pFitnessFunctionUdsRequest->getObservedUids() );
}

// ------------------------------------------------------------------------------------------------

void Profiler::createMeteringPoint( UID f_baseUid, std::string f_name )
{
   DIA_TR_INF( "Creating metering point with UID 0x%08x (%s) (name=%s)", f_baseUid, getStringFromMeterPtUidMap( f_baseUid ), f_name );

   // generate a new generic metering point
   auto mpoint_sp = std::make_shared<MeteringPointGeneric>( f_baseUid, f_name );

   // configure metering point measurements
   // \todo move to configuration
   switch( f_baseUid )
   {
      case METERPT_HANDLE_UDS_REQUEST_RXMSGCOMPLETE:
      case METERPT_HANDLE_UDS_REQUEST_DIAGACKTXCONF:
      case METERPT_HANDLE_UDS_REQUEST_SENDMSG:
      case METERPT_HANDLE_UDS_REQUEST_RXINDICATION:
      case METERPT_HANDLE_UDS_REQUEST_ON_DIAG_REQUEST:
      case METERPT_HANDLE_UDS_REQUEST_ON_SEND_RESPONSE:
      case METERPT_HANDLE_DOIP_MSG_RECEIVED:
      case METERPT_HANDLE_DOIP_MSG_SENT:
         mpoint_sp->addMeasurement( MEASUREMENT_TYPE_TIMES, std::move( std::make_unique<MeasurementTimes>() ) );
         break;

      default:
         mpoint_sp->addMeasurement( MEASUREMENT_TYPE_TIMES, std::move( std::make_unique<MeasurementTimes>() ) );
         mpoint_sp->addMeasurement( MEASUREMENT_TYPE_CCR, std::move( std::make_unique<MeasurementCcr>() ) );
         break;
   }

   // determine measurement values
   mpoint_sp->measure();

   // add metering point to repository
   s_measurementRep.add( mpoint_sp );

   // notify listeners
   auto iter = s_listenersRepo.find( f_baseUid );

   if( iter != s_listenersRepo.end() )
   {
      for( auto listIter = iter->second.begin(); listIter != iter->second.end(); ++listIter )
      {
         ( *listIter )->onFitnessParameterUpdate( mpoint_sp->getUid(), f_baseUid, f_name );
      }
   }
}

// ------------------------------------------------------------------------------------------------

void Profiler::createMeteringPoint( UID f_baseUid, /*std::string name,*/ const std::vector<uint8_t>& f_data )
{
   auto hexString = dia::ukernel::utils::bin2str( f_data.data(), f_data.size(), ' ', 32U );

   DIA_TR_INF( "Creating metering point with UID 0x%08x (%s) (data=%s)", f_baseUid, getStringFromMeterPtUidMap( f_baseUid ), hexString );

   // generate a new generic metering point
   auto mpoint_sp = std::make_shared<MeteringPointGeneric>( f_baseUid, "NA" /*name*/, f_data );

   // configure metering point measurements
   // \todo move to configuration
   switch( f_baseUid )
   {
      case METERPT_HANDLE_UDS_REQUEST_RXMSGCOMPLETE:
      case METERPT_HANDLE_UDS_REQUEST_DIAGACKTXCONF:
      case METERPT_HANDLE_UDS_REQUEST_SENDMSG:
      case METERPT_HANDLE_UDS_REQUEST_RXINDICATION:
      case METERPT_HANDLE_UDS_REQUEST_ON_DIAG_REQUEST:
      case METERPT_HANDLE_UDS_REQUEST_ON_SEND_RESPONSE:
      case METERPT_HANDLE_DOIP_MSG_RECEIVED:
      case METERPT_HANDLE_DOIP_MSG_SENT:
         mpoint_sp->addMeasurement( MEASUREMENT_TYPE_TIMES, std::move( std::make_unique<MeasurementTimes>() ) );
         break;

      default:
         mpoint_sp->addMeasurement( MEASUREMENT_TYPE_TIMES, std::move( std::make_unique<MeasurementTimes>() ) );
         mpoint_sp->addMeasurement( MEASUREMENT_TYPE_CCR, std::move( std::make_unique<MeasurementCcr>() ) );
         break;
   }

   // determine measurement values
   mpoint_sp->measure();

   // add metering point to repository
   s_measurementRep.add( mpoint_sp );

   // notify listeners
   auto iter = s_listenersRepo.find( f_baseUid );

   if( iter != s_listenersRepo.end() )
   {
      for( auto listIter = iter->second.begin(); listIter != iter->second.end(); ++listIter )
      {
         if( nullptr != ( *listIter ) )
         {
            ( *listIter )->onFitnessParameterUpdate( mpoint_sp );
         }
      }
   }
}

// ------------------------------------------------------------------------------------------------

void Profiler::registerFitnessFunction( std::shared_ptr<FitnessFunction> f_fitnessFunction_sp )
{
   if( nullptr != f_fitnessFunction_sp )
   {
      s_fitnessFunctionRepo[f_fitnessFunction_sp->getFitnessFunctionUid()] = f_fitnessFunction_sp;
   }
   else
   {
      DIA_TR_ERR( "Unable to register fitness function. Nullptr passed." );
   }
}

// ------------------------------------------------------------------------------------------------

void Profiler::registerFitnessParameterListener( std::shared_ptr<FitnessParameterListener> f_listener_sp, std::vector<UID> f_uidVec )
{
   if( nullptr == f_listener_sp )
   {
      return;
   }

   for( auto const uid : f_uidVec )
   {
      s_listenersRepo[uid].push_back( f_listener_sp );
   }
}

// ------------------------------------------------------------------------------------------------

void Profiler::traceMeasurementRep()
{
   for(uint32_t index = 0U; index < s_measurementRep.getNbofElems(); ++index)
   {
      s_measurementRep.getElem( index )->trace();
   }
}

// ------------------------------------------------------------------------------------------------

bool Profiler::getElapsedTime( UidSetMeteringPointBase f_startUidPair, UidSetMeteringPointBase f_endUidPair, ProfilerElapsedTime& f_elapsedTime )
{
   bool ret { false };

   auto startMeteringPoint = findMeteringPoint( f_startUidPair );
   auto endMeteringPoint   = findMeteringPoint( f_endUidPair );

   if( startMeteringPoint && endMeteringPoint )
   {
      ret = endMeteringPoint->getElapsedTime( *startMeteringPoint, f_elapsedTime );
   }

   return ret;
}

// ------------------------------------------------------------------------------------------------

bool Profiler::getCcrDiff( UidSetMeteringPointBase f_startUidPair, UidSetMeteringPointBase f_endUidPair, ProfilerCcrDiff& f_ccrDiff )
{
   bool ret { false };

   auto startMeteringPoint = findMeteringPoint( f_startUidPair );
   auto endMeteringPoint   = findMeteringPoint( f_endUidPair );

   if( startMeteringPoint && endMeteringPoint )
   {
      ret = endMeteringPoint->getCcrDiff( *startMeteringPoint, f_ccrDiff );
   }

   return ret;
}

// ------------------------------------------------------------------------------------------------

std::shared_ptr<MeteringPoint> Profiler::findMeteringPoint( UidSetMeteringPointBase f_uidPair )
{
   std::shared_ptr<MeteringPoint> ret { nullptr };

   for(uint32_t index { 0U }; index < s_measurementRep.getNbofElems(); ++index)
   {
      auto meteringPoint = s_measurementRep.getElem( index );

      if( ( meteringPoint->getUid() == f_uidPair.meteringPointUID ) && ( meteringPoint->getBaseUid() == f_uidPair.baseUid ) )
      {
         ret = meteringPoint;
         break;
      }
   }

   return ret;
}

// ------------------------------------------------------------------------------------------------

void Profiler::createFitnessReportCsvFile()
{
   DIA_TR_SCOPE();

   std::stringstream sstream;
   FitnessReport     fitnessReport;

   fitnessReport.logCsv( s_fitnessFunctionRepo, sstream );
   fitnessReport.save( sstream, "/tmp/rb_dm_profiler.csv" );
}

// ------------------------------------------------------------------------------------------------

std::string Profiler::getStringFromMeterPtUidMap( UID const f_uid )
{
   std::string ret { "N/A" };

   if( s_meterPtUidMap.end() != s_meterPtUidMap.find( f_uid ) )
   {
      ret = s_meterPtUidMap[f_uid];
   }

   return ret;
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
