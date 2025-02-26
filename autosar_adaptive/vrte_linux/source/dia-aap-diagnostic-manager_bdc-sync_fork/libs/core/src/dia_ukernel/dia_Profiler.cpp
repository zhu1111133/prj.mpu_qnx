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
 */
#include <algorithm>
#include <fstream>

#include <dia_Profiler.h>
#include <dia_MeasurementCCR.h>
#include <dia_MeasurementSysTime.h>
#include <dia_FitnessFunctionStartup.h>
#include <dia_FitnessFunctionShutdown.h>
#include <dia_FitnessFunctionUdsRequest.h>
#include <dia_FitnessReport.h>

namespace dia {

namespace ukernel {

//DIA_IMPL_SINGLETON( Profiler )

// Hint: to deactivate the profiler (e.g. in a release version), set this boolean to false
bool Profiler::m_isActivated { false };

dia_Ringbuffer<std::shared_ptr<MeteringPoint>> Profiler::m_measurementRep( 1000, nullptr );
bool                                           Profiler::m_generateFitnessReportOnShutdown { false };

std::map<UID, std::shared_ptr<FitnessFunction>>                     Profiler::m_FitnessFunctionRepository {};
std::map<UID, std::list<std::shared_ptr<FitnessParameterListener>>> Profiler::m_Listeners {};

std::map<UID, std::string> Profiler::meterPtUidMap
{
   { METERPT_TYPE_SYSTIME, "METERPT_TYPE_SYSTIME" },
   { METERPT_TYPE_CCR, "METERPT_TYPE_CCR" },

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
   { METERPT_HANDLE_UDS_REQUEST_ON_SEND_RESPONSE, "METERPT_HANDLE_UDS_REQUEST_ON_SEND_RESPONSE" }
};


//Profiler::~Profiler()
//{
//}

void Profiler::activate()
{
   m_isActivated = true;
}

void Profiler::deactivate()
{
   m_isActivated = false;
}

bool Profiler::isActivated()
{
   return m_isActivated;
}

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

void Profiler::createMeteringPoint( UID baseUid, std::string name )
{
   DIA_TR_SCOPE_MIN();
   DIA_TR_INF( "Creating metering point with UID 0x%08x (%s) (name=%s)", baseUid, getStringFromMeterPtUidMap( baseUid ), name );

   // generate a new generic metering point
   auto mpoint = std::make_shared<MeteringPointGeneric>( baseUid, name );

   // configure metering point measurements
   // \todo move to configuration
   switch( baseUid )
   {
      case METERPT_HANDLE_UDS_REQUEST_RXMSGCOMPLETE:
      case METERPT_HANDLE_UDS_REQUEST_DIAGACKTXCONF:
      case METERPT_HANDLE_UDS_REQUEST_SENDMSG:
      case METERPT_HANDLE_UDS_REQUEST_RXINDICATION:
      case METERPT_HANDLE_UDS_REQUEST_ON_DIAG_REQUEST:
      case METERPT_HANDLE_UDS_REQUEST_ON_SEND_RESPONSE:
         mpoint->addMeasurement( METERPT_TYPE_SYSTIME, std::move( std::make_unique<MeasurementSysTime>() ) );
         break;

      default:
         mpoint->addMeasurement( METERPT_TYPE_SYSTIME, std::move( std::make_unique<MeasurementSysTime>() ) );
         mpoint->addMeasurement( METERPT_TYPE_CCR, std::move( std::make_unique<MeasurementCCR>() ) );
         break;
   }

   // determine measurement values
   mpoint->evaluate();

   // add metering point to repository
   m_measurementRep.add( mpoint );

   // notify listeners
   auto iter = m_Listeners.find( baseUid );

   if( iter != m_Listeners.end() )
   {
      for( auto listIter = iter->second.begin(); listIter != iter->second.end(); ++listIter )
      {
         ( *listIter )->onFitnessParameterUpdate( mpoint->getUID(), baseUid, name );
      }
   }
}

void Profiler::registerFitnessFunction( std::shared_ptr<FitnessFunction> pFitnessFunction )
{
   m_FitnessFunctionRepository[pFitnessFunction->getUid()] = pFitnessFunction;
}

void Profiler::registerFitnessParameterListener( std::shared_ptr<FitnessParameterListener> pListener, std::vector<UID> uidVec )
{
   for( auto uid : uidVec )
   {
      m_Listeners[uid].push_back( pListener );
   }
}

void Profiler::traceMeasurementRep()
{
   for(uint32_t index = 0; index < m_measurementRep.getNbofElems(); ++index)
   {
      m_measurementRep.getElem( index )->trace();
   }
}

bool Profiler::getElapsedTime( UidSetMeteringPointBase startUidPair, UidSetMeteringPointBase endUidPair, ProfilerElapsedTime& f_ElapsedTime )
{
   //DIA_TR_SCOPE();

   bool ret { false };

   auto startMeteringPoint = findMeteringPoint( startUidPair );
   auto endMeteringPoint   = findMeteringPoint( endUidPair );

   if( startMeteringPoint && endMeteringPoint )
   {
      ret = endMeteringPoint->getElapsedTime( *startMeteringPoint, f_ElapsedTime );
   }

   return ret;
}

bool Profiler::getCCRdiff( UidSetMeteringPointBase startUidPair, UidSetMeteringPointBase endUidPair, ProfilerCCRdiff& f_CCRdiff )
{
   bool ret { false };

   auto startMeteringPoint = findMeteringPoint( startUidPair );
   auto endMeteringPoint   = findMeteringPoint( endUidPair );

   if( startMeteringPoint && endMeteringPoint )
   {
      ret = endMeteringPoint->getCCRdiff( *startMeteringPoint, f_CCRdiff );
   }

   return ret;
}

std::shared_ptr<MeteringPoint> Profiler::findMeteringPoint( UidSetMeteringPointBase uidPair )
{
   std::shared_ptr<MeteringPoint> ret { nullptr };

   for(uint32_t index = 0U; index < m_measurementRep.getNbofElems(); ++index)
   {
      auto meteringPoint = m_measurementRep.getElem( index );

      if( ( meteringPoint->getUID() == uidPair.meteringPointUID ) && ( meteringPoint->getBaseUID() == uidPair.baseUid ) )
      {
         ret = meteringPoint;
         break;
      }
   }

   return ret;
}

void Profiler::createFitnessReportCsvFile()
{
   std::stringstream sstream;
   FitnessReport     fitnessReport;

   fitnessReport.logCsv( m_FitnessFunctionRepository, sstream );
   fitnessReport.save( sstream, "/tmp/rb_dm_profiler.csv" );
}

std::string Profiler::getStringFromMeterPtUidMap( UID const f_uid )
{
   std::string ret { "N/A" };

   if( meterPtUidMap.end() != meterPtUidMap.find( f_uid ) )
   {
      ret = meterPtUidMap[f_uid];
   }

   return ret;
}

} // namespace ukernel

} // namespace dia
