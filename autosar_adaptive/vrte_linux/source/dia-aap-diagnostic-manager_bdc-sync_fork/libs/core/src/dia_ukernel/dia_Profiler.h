/*!
 * \file
 *
 * \brief      Profiler
 *
 * \details Currently it is not necessary to generate an instance of Profiler because all
 *          methods and member variables are static. Therefore the singleton parts and
 *          the virtual destructor are commented out. Maybe this could change in the future.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef LIBS_CORE_SRC_DIA_UKERNEL_DIA_PROFILER_H_
#define LIBS_CORE_SRC_DIA_UKERNEL_DIA_PROFILER_H_

#include <list>
#include <map>
#include <string>
#include <sstream>

#include <dia_core.h>


#include <dia_MeteringPoint.h>
#include <dia_ProfilerTypes.h>
#include <dia_Ringbuffer.h>

/* Metering point will be added to source code with help of the
 *             macro DIA_METERING_POINT(uid), where the hash uid identifies
 *             the metering point. The metering point will be created, the
 *             configuration measurement will be performed and all listening
 *             fitness functions will get notified.
 */
#define DIA_METERING_POINT( baseUid, name )                                    \
   do                                                                          \
   {                                                                           \
      if( dia::ukernel::Profiler::isActivated() )                              \
      {                                                                        \
         dia::ukernel::Profiler::createMeteringPoint( ( baseUid ), ( name ) ); \
      }                                                                        \
   } while( false )

namespace dia {

namespace ukernel {

//class MeteringPoint;
class FitnessParameterListener;
class FitnessFunction;
class JSONWriterFitnessFunction;

class Profiler
{
   //DECL_SINGLETON_CONSTRUCTOR_AND_DESTRUCTOR( Profiler );

public:
   //! class destructor
   //virtual ~Profiler();

   //! activate profiling
   static void activate();

   //! deactivate profiling
   static void deactivate();

   //! check whether profiling is activated
   static bool isActivated();

   static void initializeFitnessFunctions();

   //! create a new metering point for the given id
   static void createMeteringPoint( UID baseUid, std::string name );

   static void registerFitnessFunction( std::shared_ptr<FitnessFunction> );

   static void registerFitnessParameterListener( std::shared_ptr<FitnessParameterListener> pListener, std::vector<UID> uidVec );

   static void traceMeasurementRep();

   static bool getElapsedTime( UidSetMeteringPointBase startUidPair, UidSetMeteringPointBase endUidPair, ProfilerElapsedTime& f_ElapsedTime );
   static bool getCCRdiff( UidSetMeteringPointBase startUidPair, UidSetMeteringPointBase endUidPair, ProfilerCCRdiff& f_CCRdiff );

   static void createFitnessReportCsvFile();

   static void setGenerateFitnessReportOnShutdown( bool const value )
   {
      m_generateFitnessReportOnShutdown = value;
   }

   static bool getGenerateFitnessReportOnShutdown()
   {
      return m_generateFitnessReportOnShutdown;
   }

   static std::string getStringFromMeterPtUidMap( UID const f_uid );

protected:

   static std::map<UID, std::string> meterPtUidMap;

   static std::shared_ptr<MeteringPoint> findMeteringPoint( UidSetMeteringPointBase uidPair );

   static bool m_isActivated;
   //! map for querying metering points
   //static std::map<uint64_t, std::shared_ptr<MeteringPoint>> m_meteringPointRep;
   //! ring buffer for measurements
   static dia_Ringbuffer<std::shared_ptr<MeteringPoint>> m_measurementRep;

   //! holds the registered fitness functions and their UIDs (FITNESS_FUNC) in a map
   static std::map<UID, std::shared_ptr<FitnessFunction>> m_FitnessFunctionRepository;

   //! each entry holds a relation between a meter point (APP, MSG) and a list of listeners which are interested in updates
   static std::map<UID, std::list<std::shared_ptr<FitnessParameterListener>>> m_Listeners;

   static bool m_generateFitnessReportOnShutdown;
};

} // namespace ukernel

} // namespace dia

#endif /* LIBS_CORE_SRC_DIA_UKERNEL_DIA_PROFILER_H_ */
