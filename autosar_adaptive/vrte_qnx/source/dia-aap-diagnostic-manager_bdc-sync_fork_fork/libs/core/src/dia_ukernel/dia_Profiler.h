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
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_DIA_PROFILER_H_INCLUDED
#define DIA_UCORE_DIA_PROFILER_H_INCLUDED
// project headers
#include <dia_core.h>
#include <dia_MeteringPoint.h>
#include <dia_ProfilerTypes.h>
#include <dia_Ringbuffer.h>

// 3rd library headers

// C++ standard library headers
#include <list>
#include <map>
#include <string>
#include <sstream>


/* Metering point will be added to source code with help of the
 *             macro DIA_METERING_POINT(uid), where the hash uid identifies
 *             the metering point. The metering point will be created, the
 *             configuration measurement will be performed and all listening
 *             fitness functions will get notified.
 */
#define DIA_METERING_POINT( baseUid, name )                                         \
        do                                                                          \
        {                                                                           \
           if( dia::ukernel::Profiler::isActivated() )                              \
           {                                                                        \
              dia::ukernel::Profiler::createMeteringPoint( ( baseUid ), ( name ) ); \
           }                                                                        \
        } while( false )

/* Variant of macro DIA_METERING_POINT that attached some binary data to       \
 * the created metering point                                                  \
 */
#define DIA_METERING_POINT_WITH_DATA( baseUid, data )                               \
        do                                                                          \
        {                                                                           \
           if( dia::ukernel::Profiler::isActivated() )                              \
           {                                                                        \
              dia::ukernel::Profiler::createMeteringPoint( ( baseUid ), ( data ) ); \
           }                                                                        \
        } while( false )

namespace dia {

namespace ukernel {

//class MeteringPoint;
class FitnessParameterListener;
class FitnessFunction;

class Profiler
{
public:
   //! class destructor
   //virtual ~Profiler();

   //! set profiling mode
   static void setProfilingMode( bool f_mode );

   //! activate profiling
   static void activate();

   //! deactivate profiling
   static void deactivate();

   //! check whether profiling is activated
   static bool isActivated();

   //! clear all internal repositories of the profiler
   static void reset();

   //! evaluate profiler specific command line arguments
   static tDiaResult evaluateCommandLineArguments( std::vector<std::string> const& f_args );

   static void initializeFitnessFunctions();

   //! create a new metering point for the given id
   static void createMeteringPoint( UID f_baseUid, std::string f_name );

   //! create a new metering point for the given id
   static void createMeteringPoint( UID f_baseUid, const std::vector<uint8_t>& f_data );

   static void registerFitnessFunction( std::shared_ptr<FitnessFunction> );

   static void registerFitnessParameterListener( std::shared_ptr<FitnessParameterListener> f_listener_sp, std::vector<UID> f_uidVec );

   static void traceMeasurementRep();

   static bool getElapsedTime( UidSetMeteringPointBase f_startUidPair, UidSetMeteringPointBase f_endUidPair, ProfilerElapsedTime& f_elapsedTime );
   static bool getCcrDiff( UidSetMeteringPointBase f_startUidPair, UidSetMeteringPointBase f_endUidPair, ProfilerCcrDiff& f_ccrDiff );

   static void createFitnessReportCsvFile();

   static void setGenerateFitnessReportOnShutdown( bool const f_value )
   {
      s_generateFitnessReportOnShutdown = f_value;
   }

   static bool getGenerateFitnessReportOnShutdown()
   {
      return s_generateFitnessReportOnShutdown;
   }

   static std::string getStringFromMeterPtUidMap( UID const f_uid );

protected:
   static std::shared_ptr<MeteringPoint> findMeteringPoint( UidSetMeteringPointBase f_uidPair );

protected:
   static std::map<UID, std::string>                                          s_meterPtUidMap;                   //!< Mapping between UID and name as string
   static bool                                                                s_isActivated;                     //!< is profiling activated or not
   static bool                                                                s_isInitialized;                   //!< is profiler initalized
   static bool                                                                s_generateFitnessReportOnShutdown; //!< shall we create a report on system shutdown
   static Ringbuffer<std::shared_ptr<MeteringPoint>>                          s_measurementRep;                  //!< ring buffer for measurements
   static std::map<UID, std::shared_ptr<FitnessFunction>>                     s_fitnessFunctionRepo;             //!< holds the registered fitness functions and their UIDs (FITNESS_FUNC) in a map
   static std::map<UID, std::list<std::shared_ptr<FitnessParameterListener>>> s_listenersRepo;                   //!< each entry holds a relation between a metering point (APP, MSG) and a list of listeners which are interested in updates
};

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_DIA_PROFILER_H_INCLUDED
