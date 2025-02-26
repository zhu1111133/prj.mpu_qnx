/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_UTILITIES_H_INCLUDED
#define DIA_UCORE_UTILITIES_H_INCLUDED

// project headers
#include <dia_core.h>
#include <dia_types.h>

// 3rd library headers

// C++ standard library headers
#include <string>
#include <cstring>
#include <sstream> //lint !e537  repeatedly included header file without standard include guard
#include <iomanip>
#include <vector>
#include <condition_variable>
#include <mutex>
#include <time.h>

#if defined ( __QNXNTO__ )
#include <sys/trace.h>
#endif

// activate this define to enable a global instance for an instance of StopWatch
#undef DIA_DBG_ENABLE_GLOBAL_STOPWATCH

/*
 * P2 Peak measurement description:
 *
 * This utility can be used to measure the time from receiving a request until sending out the first NRC $78.
 * When DIA_DBG_ENABLE_P2_PEAK_MEASUREMENT is define the measurement will be done automatically while the diagnostic works.
 * The peak value of the measured time together with the service id which caused the highest value will be stored in a global structure.
 * The values can be be requested via the internal service 0xBB (DIA_C_U8_UDS_SID_DIAG_COMMAND_UTILITIES). There is also an option to reset
 * the values during runtime.
 *
 * In addition with DIA_DBG_ENABLE_P2_QNX_USER_EVENTS it is possible to write some QNX user events while measurement for better evaluation
 * of .kev files which can be recorded via 'tracelogger' application of QNX.
 *    UserEvent 1: Start measurement
 *    UserEvent 2: NRC $78 was sent
 *    UserEvent 3: any other message was sent
 *    UserEvent 4: NRC $78 was sent after 50ms
 *
 * When DIA_DBG_ENABLE_P2_QNX_USER_EVENTS is active, an event to stop the tracelogger will be sent automatically when the time for fist sending NRC $78
 * exceeds 50ms. Further the define DIA_DBG_ENABLE_P2_QNX_USER_EVENTS enables the functionality of Service 0xBB 07 (stop tracelogger by service request)
 *
 */


// activate this define to enable P2 peak measurement
#define DIA_DBG_ENABLE_P2_PEAK_MEASUREMENT
// activate this define to enable QNX user events for P2 peak measurement (does only compile in QNX environment)
#undef DIA_DBG_ENABLE_P2_QNX_USER_EVENTS

/*
 * Macro ct_assert could be used to check size of a variable at compilation time.
 * For example: ct_assert(sizeof(uint32_t)<5)
 * Construction "#if (sizeof(uint32_t)<5)" generates errors and cannot be used, because
 * evaluation of sizeof is done at compilation.
 * */

//#define ASSERT_CONCAT_(a, b) a##b
//#define ASSERT_CONCAT(a, b) ASSERT_CONCAT_(a, b)
//#define ct_assert(e)    enum ASSERT_CONCAT(unique_tag, __LINE__) { ASSERT_CONCAT(assert_line_, __LINE__) = 1/(!!(e)) }

//namespace dia_nsUtilities
//{
//   bool toggleCrc();
//   void generateCrc(std::vector<uint8_t> const&, uint16_t&, uint32_t = 0);
//   bool generateHash(std::vector<uint8_t> const&, std::vector<uint8_t>&);
//
//
//// #define U8_2_U32(u8_highest,u8_high,u8_low,u8_lowest)    ((uint32_t)((((uint32_t) u8_highest) << 24) + (((uint32_t) u8_high) << 16) + (((uint32_t) u8_low) << 8) + ((uint8_t) u8_lowest)))
//   #define U8_2_U32(u8_highest,u8_high,u8_low,u8_lowest)    ((((uint32_t) u8_highest) << 24) | (((uint32_t) u8_high) << 16) | (((uint32_t) u8_low) << 8) | ((uint32_t) u8_lowest))

//   #define U32_BYTE1(u32) ((uint8_t)((u32)>>24))
//   #define U32_BYTE2(u32) ((uint8_t)((u32)>>16))
//   #define U32_BYTE3(u32) ((uint8_t)((u32)>> 8))
//   #define U32_BYTE4(u32) ((uint8_t)((u32)>> 0))
//
//   #define GET_BYTE_N(VAL, N) (((VAL)>>((N)<<3))&0xFF)
//
//   //defines for hash
//   #define DIA_CONFIG_HASH_BINARY_SIZE                (20)     /* size of SHA1 */
//   #define DIA_CONFIG_HASH_STRING_LONG_FORMAT_SIZE    (47)     /* 20*2 ascii + 4 '-' + 2 '{}' + 1 null-terminator */
//
//   uint8_t getBinaryFromHexString(char sHex);
//
//   std::string convertArray2HexString ( std::vector<uint8_t>& data );
//   void convertToHashSpecificFormat ( std::vector<uint8_t>& vectSha1, std::string& strHash );
//
//   tDiaResult readConfiguration( std::vector<uint32_t>& vPropData, std::vector<uint8_t>&);
//   tDiaResult readConfigItem( std::vector<uint8_t>& data, uint32_t id );
//   tDiaResult writeHashLongFormatToRegistry ( const uint8_t* buffer, uint32_t propertyID );
//}

namespace dia {

namespace ukernel {

namespace utils {

// Conversion functions
uint16_t U8_2_U16( uint8_t const f_highByte, uint8_t const f_lowByte );
uint8_t U16_BYTE1( uint16_t const f_value );
uint8_t U16_BYTE2( uint16_t const f_value );

/*
 * This value shall be used for maxLength of vector2string, bin2str, bin2hexstr in default case.
 * Reason is that it costs too much CPU time for message traces if the maximum size of bytes to be traced
 * will not be limited.
 * If you really want to put all bytes into the result string you can use the default parameter or just set
 * maxLength to UINT32_MAX
 */
constexpr uint32_t defaultMaxNumberOfBytesToBeTraced { 64U };

std::vector<uint8_t> string2vector( std::string const& f_data, bool f_addNullTerminator      = false );
std::string vector2string( const std::vector<uint8_t>& f_data, size_t const f_maxLength      = UINT32_MAX );
std::vector<std::string> string2VectorOfStrings( const std::string& f_data, char f_delimiter = ' ' );
std::string vector2string( const std::vector<std::string>& f_data );
std::string bin2str( const unsigned char* f_data_p, size_t f_dataLength, char f_separator       = 0, size_t const f_maxLength     = UINT32_MAX );
std::string bin2str( const std::vector<uint8_t>& f_data, char f_separator                       = 0, size_t const f_maxLength     = UINT32_MAX );
std::string bin2hexstr( unsigned char const* f_data_p, size_t f_dataLength, bool f_addHexPrefix = false, size_t const f_maxLength = UINT32_MAX );
std::string bin2hexstr( const std::vector<uint8_t>& f_data, bool f_addHexPrefix                 = false, size_t const f_maxLength = UINT32_MAX );
std::string byte2hexstr( const uint8_t f_byte, bool f_addHexPrefix                              = false );
uint8_t hexstr2byte( const std::string& f_string );
uint16_t hexstr2word( const std::string& f_string );
tDiaResult hexstr2bin( const char* f_hexString_p, uint8_t* f_bin_p, size_t f_binLength );
tDiaResult hexstr2bin( const std::string& f_hexString, std::vector<uint8_t>& f_binVector );  //convert hex string to data vector

/// @brief This function is used to sleep for a given number of milliseconds.
///        It uses clock_nanosleep(CLOCK_MONOTONIC, ...) because according to POSIX spec nanosleep() shall be based
///        on CLOCK_REALTIME, but at the same time clock_settime() "shall have no effect on threads that are blocked
///        waiting for a relative time service based upon this clock, including the nanosleep() function;
///        nor on the expiration of relative timers based upon this clock."
/// @param f_milliseconds
void sleep_ms( unsigned int f_milliseconds );

int usleep( uint64_t f_microSeconds, uint16_t f_maximumRepeats = 100U );
bool strEqualCaseInsensitive( const std::string& f_str1, const std::string& f_str2 );

//   std::string tail(std::string const& source, size_t const length);
//   tDiaResult scanFilesInDir(const std::string& folderName, const std::string& key, std::list<std::string>& fileRep);

//! get values as uint16_t (big endian)
uint16_t getU16( uint8_t const* f_data_p );

//! get values as uint32_t (big endian)
uint32_t getU32( uint8_t const* f_data_p );

//! get values as uint64_t (big endian)
uint64_t getUxx( uint8_t const* f_data_p, size_t const f_numBytes );

//! split input value into uint8_t vector (with big endian)
//!
//! \param[in] f_value           -- value which shall be converted into a uint8_t vector
//! \param[in] f_numBytes        -- number of bytes which shall be converted. In case of e.g. 1, only f_value && 0xFFU is converted
//! \param[out] f_returnArray_p  -- f_value as uint8_t vector
void setUxx( uint64_t const f_value, size_t const f_numBytes, uint8_t* f_returnArray_p );

//! add value at the end of uint8_t vector (with big endian)
//! \param[in] f_value          -- value which shall be converted into a uint8_t vector
//! \param[in] f_numBytes       -- number of bytes which shall be converted. In case of e.g. 1, only f_value && 0xFFU is converted
//! \param[out] f_returnVector  -- output vector with added f_value at end of uint8_t vector
void addUxx( uint64_t const f_value, size_t const f_numBytes, std::vector<uint8_t>& f_returnVector );

//! get values as uint16_t (little endian)
uint16_t getU16_LE( uint8_t const* const f_data_p );

//! get values as uint32_t (little endian)
uint32_t getU32_LE( uint8_t const* const f_data_p );

//! get values as uint64_t (little endian)
uint64_t getUxx_LE( uint8_t const* const f_data_p, size_t const f_numBytes );

//! split input value into uint8_t vector (with little endian)
//!
//! \param[in] f_value           -- value which shall be converted into a uint8_t vector
//! \param[in] f_numBytes        -- number of bytes which shall be converted starting at the lowest bytes of f_value. In case of e.g. 1, only f_value && 0xFFU is converted
//! \param[out] f_returnArray_p  -- f_value as uint8_t vector
void setUxx_LE( const uint64_t f_value, size_t const f_numBytes, uint8_t* f_returnArray_p );

//! add value at the end of uint8_t vector (with little endian)
//! \param[in] f_value          -- value which shall be converted into a uint8_t vector
//! \param[in] f_numBytes       -- number of bytes which shall be converted starting at the lowest bytes of f_value. In case of e.g. 1, only f_value && 0xFFU is converted
//! \param[out] f_returnVector  -- output vector with added f_value at end of uint8_t vector
void addUxx_LE( uint64_t const f_value, size_t const f_numBytes, std::vector<uint8_t>& f_returnVector );

bool isDecimal( std::string const& f_str );
bool isHex( std::string const& f_str );
bool strToU64( std::string const& f_str, uint64_t& f_res );

std::string ConvertTime() noexcept;

// ----------------------------------------------------------------------------------------------------------------- //

//! For uint8 we need a special handling to ensure the value is added instead of the ASCII char.
//!
//! \param[in] f_input -- value which shall be converted into a string
template<class _T>
std::string toString( const _T& f_input )
{
   std::ostringstream stream;

   stream << f_input;

   return stream.str();
}

// ----------------------------------------------------------------------------------------------------------------- //

//! For uint8 we need a special handling to ensure the value is added instead of the ASCII char.
//!
//! \param[in] f_input -- value which shall be converted into a string
template< >
inline std::string toString<std::vector<uint8_t>>( const std::vector<uint8_t>& f_input )
{
   return bin2hexstr( f_input, false );
}

// ----------------------------------------------------------------------------------------------------------------- //

//! For uint8 we need a special handling to ensure the value is added instead of the ASCII char.
//!
//! \param[in] f_input -- value which shall be converted into a string
template< > inline std::string toString<uint8_t>( const uint8_t& f_input )
{
   return toString( static_cast<uint16_t>( f_input ) );
}

// ----------------------------------------------------------------------------------------------------------------- //

//
//   template<class _T>
//   _T fromString ( const std::string& s )
//   {
//      std::istringstream stream (s);
//      _T t;
//      stream >> t;
//      return t;
//   }

template<class T>
void clearPtrContainer( T& container )
{
   for( auto elem : container )
   {
      delete elem;
   }
   container.clear();
}

template<class CONTAINER_DST, class CONTAINER_SRC>
void appendContainer( CONTAINER_DST& f_dst, CONTAINER_SRC const& f_src )
{
   f_dst.insert( f_dst.end(), f_src.begin(), f_src.end() );
}

template<class CONTAINER>
class PointerContainer
{
public:
   typedef typename CONTAINER::value_type value_type;
   ~PointerContainer()
   {
      clearPtrContainer( mContainer );
   }

   value_type add( value_type v )
   {
      mContainer.push_back( v );

      return v;
   }

   CONTAINER mContainer;
};

/*UidFromString is required to generate UID for the string*/
constexpr std::size_t dia_hash( char const* s, std::size_t size, std::size_t value = 5381U )
{
   return ( 0U < size ) ? dia_hash( s + 1, size - 1U, 33U * value + static_cast<uint8_t>( *s ) ) : value;
}

struct UidFromString
{
   std::size_t const len;
   std::size_t const hash;
   char const* const str;

   template<std::size_t N>
   constexpr UidFromString( char const ( &s )[N] ) noexcept
      : len{ N - 1U },
        hash{ dia_hash( s, len ) },
        str{ s }
   {
   }
};


#define UID_FROM_STRING( name )   (dia::UID) dia::ukernel::utils::UidFromString( name ).hash

/**
 * This is a helper class e.g. for debugging multithreading timing problems.
 * In the concrete use case there was a problem which only occurs when DLT trace was disabled
 * and the software runs on a target. Call of printf() doesn't affect the threading
 * in the same way like DLT trace and therefore it was possible to analyze the problem with
 * help of this class.
 *
 * Example:
 *    1) Set up a global instance from class StopWatch.
 *    2) Make the new object visible everywhere where you need a trace output (include <utilities.h>)
 *    3) Start the StopWatch at a appropriate location (DIA_STOPWATCH.start());
 *    4) To generate a trace output call DIA_STOPWATCH_TRACE("<your text>"). This generates a call of printf() in the following form:
 *       STOPWATCH [<ThreadId>,curPrio,prevPrio] <xx>ms @ <your text>
 *    4.1) If the elapsed time exceeds m_AlarmThresholdMs then an additional line will be given out with "...ALARM...". This is
 *         useful to find those lines later in a logfile.
 *    5) To stop the StopWatch call DIA_STOPWATCH.stop()
 *    6) To restart the StopWatch call DIA_STOPWATCH.reset();
 *
 * In example for usage with QNX target you have to modify /etc/startup.sh in the last line in the following way:
 *    /opt/vrte/exm-aap-execution-manager/bin/rb-exmd -t 60000 2> /opt/vrte/exm-aap-execution-manager/data/exm-err.log > /opt/vrte/exm-aap-execution-manager/data/exm.log &
 *
 * Then you will find the trace output later in /opt/vrte/exm-aap-execution-manager/data/exm.log
 */
class StopWatch
{
public:
   StopWatch( const char* f_Tag )
      : m_Tag( f_Tag )
   {
   }

   inline double getElapsedMs()
   {
      calcElapsedTime();

      return m_ElapsedTime * SECOND_2_MILLISECOND_FACTOR;
   }

   inline void start()
   {
      (void) clock_gettime( CLOCK_MONOTONIC, &m_Start );
      m_StartTimeIsSet = true;
   }

   inline void stop()
   {
      m_Start          = timespec();
      m_Stop           = timespec();
      m_StartTimeIsSet = false;
   }

   inline void restart()
   {
      stop();
      start();
   }

   inline void trace( char const* f_Text )
   {
      uint32_t l_ThreadId = static_cast<uint32_t>( pthread_self() );

      struct sched_param l_ParamTest;
      int                policy = 0;

      pthread_getschedparam( pthread_self(), &policy, &l_ParamTest );

      if( m_StartTimeIsSet )
      {
         double const l_ElapsedTime = getElapsedMs();

         if( l_ElapsedTime > m_AlarmThresholdMs )
         {
#if defined ( __QNXNTO__ )
            (void) printf( "%s [%02d;%d;%d] ### %2.0lfms ALARM ###\n", m_Tag, l_ThreadId, l_ParamTest.sched_priority, l_ParamTest.sched_curpriority, l_ElapsedTime );
#else
            (void) printf( "%s [%02d;%d] ### %2.0lfms ALARM ###\n", m_Tag, l_ThreadId, l_ParamTest.sched_priority, l_ElapsedTime );
#endif
         }
#if defined ( __QNXNTO__ )
         (void) printf( "%s [%02d;%d;%d] %2.0lfms @ %s\n", m_Tag, l_ThreadId, l_ParamTest.sched_priority, l_ParamTest.sched_curpriority, l_ElapsedTime, f_Text );
#else
         (void) printf( "%s [%02d;%d] %2.0lfms @ %s\n", m_Tag, l_ThreadId, l_ParamTest.sched_priority, l_ElapsedTime, f_Text );
#endif
      }
      else
      {
         // StopWatch not running, nevertheless tracing the string
#if defined ( __QNXNTO__ )
         (void) printf( "%s [%02d;%d;%d] ---ms @ %s\n", m_Tag, l_ThreadId, l_ParamTest.sched_priority, l_ParamTest.sched_curpriority, f_Text );
#else
         (void) printf( "%s [%02d;%d] ---ms @ %s\n", m_Tag, l_ThreadId, l_ParamTest.sched_priority, f_Text );
#endif
      }
   }

   inline bool isElapsed()
   {
      if( m_StartTimeIsSet )
      {
         double const l_ElapsedTime = getElapsedMs();

         return( l_ElapsedTime > m_AlarmThresholdMs );
      }

      return false;
   }

protected:
   inline void calcElapsedTime()
   {
      (void) clock_gettime( CLOCK_MONOTONIC, &m_Stop );
      m_ElapsedTime = static_cast<double>( m_Stop.tv_sec - m_Start.tv_sec )
                      + static_cast<double>( m_Stop.tv_nsec - m_Start.tv_nsec )
                      / BILLION;
   }

   // constants
   const double BILLION { 1000000000. };
   const double SECOND_2_MILLISECOND_FACTOR { 1000. };

   //! start time
   struct timespec m_Start {};
   //! stop time
   struct timespec m_Stop {};
   //! elapsed time in [s]. A value of -1.0 means invalid.
   double m_ElapsedTime { -1. };
   //! true if start time was set
   bool m_StartTimeIsSet { false };
   //! tag for trace output
   const char* m_Tag;
   //! threshold for ALARM output in [ms]
   //const uint32_t  m_AlarmThresholdMs{10};
   const uint32_t m_AlarmThresholdMs { 1U };
};

#ifdef DIA_DBG_ENABLE_P2_PEAK_MEASUREMENT
class P2PeakMeasurement
{
public:
   P2PeakMeasurement()
      : m_StopWatch( "P2_PeakMeasurement" )
   {
   }

   void reset()
   {
      // CRITICAL SECTION BEGIN
      std::unique_lock<std::mutex> lock( m_Mutex );

      m_StopWatch.stop();
      m_bFirstElapsedTimeSet           = false;
      m_PeakValue                      = 0.;
      m_ServiceWhichIncreasedPeakValue = 0U;
      // CRITICAL SECTION END
   }

   void restart()
   {
      // CRITICAL SECTION BEGIN
      std::unique_lock<std::mutex> lock( m_Mutex );

      m_bFirstElapsedTimeSet = false;
      m_StopWatch.stop();
      m_StopWatch.start();
      // CRITICAL SECTION END
   }

   void setP2Elapsed( uint8_t const f_service )
   {
      if( !m_bFirstElapsedTimeSet )
      {
         // CRITICAL SECTION BEGIN
         std::unique_lock<std::mutex> lock( m_Mutex );
         m_bFirstElapsedTimeSet = true;
         double const l_elapsedMs = m_StopWatch.getElapsedMs();

         if( l_elapsedMs >= m_PeakValue )
         {
            m_PeakValue                      = l_elapsedMs;
            m_ServiceWhichIncreasedPeakValue = f_service;

            // Stop Tracelogger when elapsed time exceeds 50ms
            double const l_Threshold = 50.; // [ms]

            if( l_elapsedMs > l_Threshold )
            {
#ifdef DIA_DBG_ENABLE_P2_QNX_USER_EVENTS
               static char    l_DebugString[120];
               uint32_t const l_curElapsedTime = static_cast<uint32_t>( l_elapsedMs );
               (void) sprintf( l_DebugString, "Stop Tracelogger, elapsedMS = %u", l_curElapsedTime );
               TraceEvent( _NTO_TRACE_INSERTUSRSTREVENT, 4, l_DebugString );
               TraceEvent( _NTO_TRACE_STOP );
#endif // DIA_DBG_ENABLE_P2_QNX_USER_EVENTS
            }
         }
         // CRITICAL SECTION END
      }
   }

   void getValues( uint8_t& l_rfService, uint32_t& l_rfPeakValue )
   {
      // CRITICAL SECTION BEGIN
      std::unique_lock<std::mutex> lock( m_Mutex );

      l_rfService   = m_ServiceWhichIncreasedPeakValue;
      l_rfPeakValue = static_cast<uint32_t>( m_PeakValue );
      // CRITICAL SECTION END
   }

protected:
   StopWatch m_StopWatch;

   bool    m_bFirstElapsedTimeSet { false };
   double  m_PeakValue { 0. };
   uint8_t m_ServiceWhichIncreasedPeakValue { 0U };

   // The mutex for locking the values.
   std::mutex m_Mutex;
};
#endif // DIA_DBG_ENABLE_P2_PEAK_MEASUREMENT

} // utils

} // namespace ukernel

} // namespace dia

#ifdef DIA_DBG_ENABLE_GLOBAL_STOPWATCH
// global variable for StopWatch
extern dia::ukernel::utils::StopWatch DIA_StopWatch;
#define DIA_STOPWATCH_START()         DIA_StopWatch.start();
#define DIA_STOPWATCH_STOP()          DIA_StopWatch.stop();
#define DIA_STOPWATCH_RESTART()       DIA_StopWatch.restart();
#define DIA_STOPWATCH_TRACE( text )   DIA_StopWatch.trace( text );
#define DIA_STOPWATCH_ISELAPSED()     DIA_StopWatch.isElapsed()
#else // DIA_DBG_ENABLE_GLOBAL_STOPWATCH
#define DIA_STOPWATCH_START()
#define DIA_STOPWATCH_STOP()
#define DIA_STOPWATCH_RESTART()
#define DIA_STOPWATCH_TRACE( text )
#define DIA_STOPWATCH_ISELAPSED()   false
#endif // DIA_DBG_ENABLE_GLOBAL_STOPWATCH


#ifdef DIA_DBG_ENABLE_P2_PEAK_MEASUREMENT
extern dia::ukernel::utils::P2PeakMeasurement DIA_P2PeakMeasurement;
#endif // DIA_DBG_ENABLE_P2_PEAK_MEASUREMENT

#endif // DIA_UCORE_UTILITIES_H_INCLUDED
