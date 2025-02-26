/*!
 * \file
 *
 * \brief      System Logger
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_LOGGER_H_INCLUDED
#define DIA_UCORE_LOGGER_H_INCLUDED
// project headers
#include <dia_core_types.h>
#include <dia_trace.h>
#include <dia_LogLevel.h>
#include <dia_LogContext.h>
#include <dia_AdapterLogger.h>

// C++ standard library headers
#include <map>
#include <vector>
#include <cstdio>
#include <mutex>


namespace dia {

namespace ukernel {

using LogContextID = uint16_t;

class Logger
{
public:

   /*! Set default-adapter if not yet set
    */
   Logger();

   /*! Set a new Logger backend
    *
    *  \param[in] f_adapter_sp -- new Logger backend
    */
   static void setLoggerInstance( const std::shared_ptr<AdapterLogger>& f_adapter_sp );

   /*! Check the current state of the Logging System (activated / deactivated)
    *
    *  \return true if the Logging System is activated, otherwise false
    */
   static bool isActive();

   /*! Check the current state of the Logging System for a given context (activated / deactivated)
    *
    *  \param[in] f_ctxtId -- ID for the context (generated during context creation process)
    *
    *  \return true if the Logging System is activated for given context, otherwise false
    */
   static bool isActiveContext( const LogContextID f_ctxtId )
   {
      auto contextRep_sp = Logger::getContextRepPtr();

      return ( ( nullptr != contextRep_sp ) && ( 0U != f_ctxtId ) && ( f_ctxtId < contextRep_sp->size() ) ) ? contextRep_sp->at( f_ctxtId )->isActive() : false;
   }

   /*! Activate / Deactivate the complete Logging System
    *
    *  \param[in] f_mode -- true --> enable Logging System, false --> disable Logging System
    */
   static void setLoggerMode(  bool const f_mode );

   //! Set the Log-Level for this Logger-Context
   //!
   //! \param[in] f_level -- new Log-Level
   static void setLogLevel(  LogLevel const f_level );

   /*! Get the current Log-Level
    *
    *  \return current Log-Level
    */
   static LogLevel getLogLevel()
   {
      return s_level;
   }

   //! Get the name of the current active LogLevel
   //!
   //! \return LogLevel as std::string
   static std::string getLogLevelName()
   {
      static std::vector<std::string> logLevelNames = {
         "Fatal",  "Error",  "Warning", "Minimal",
         "Info1",  "Info2",  "Info3",   "Info4",  "Info",
         "Debug1", "Debug2", "Debug3",  "Debug4", "Debug"
      };

      return logLevelNames.at( (size_t) s_level );
   }

   static LogLevel getLogLevelID( std::string const & f_logLevelName )
   {
      static std::vector<std::pair<std::string, LogLevel>> levelMapping = {
         { "FAT",  LogLevel::Fatal   },
         { "ERR",  LogLevel::Error   },
         { "WRN",  LogLevel::Warning },
         { "MIN",  LogLevel::Minimal },
         { "INF1", LogLevel::Info1   }, { "INF2", LogLevel::Info2  }, { "INF3", LogLevel::Info3  }, { "INF4", LogLevel::Info4  }, { "INF5", LogLevel::Info  },
         { "INF",  LogLevel::Info    },
         { "VRB1", LogLevel::Debug1  }, { "VRB2", LogLevel::Debug2 }, { "VRB3", LogLevel::Debug3 }, { "VRB4", LogLevel::Debug4 }, { "VRB5", LogLevel::Debug },
         { "VRB",  LogLevel::Debug   }
      };

      LogLevel logLevel { LogLevel::Fatal };

      for( auto const& item : levelMapping )
      {
         if( item.first == f_logLevelName )
         {
            logLevel = item.second;
            break;
         }
      }

      return logLevel;
   }

   static void setLog2File( bool const f_value, const char* f_filePath )
   {
      if( nullptr != s_logger_sp )
      {
         s_logger_sp->setLog2File( f_value, f_filePath );
      }
   }

   static void setLog2StdOut( bool const f_value )
   {
      if( nullptr != s_logger_sp )
      {
         s_logger_sp->setLog2StdOut( f_value );
      }
   }

   static void setLogTimestamp( bool const f_value )
   {
      if( nullptr != s_logger_sp )
      {
         s_logger_sp->setLogTimestamp( f_value );
      }
   }

   static LogContextID getTraceContext( std::string const & f_ctxtName, bool f_mode = true );

   /*! Set new Log-Level for a given context
    *
    *  \param[in] f_ctxtId -- ID for the context (generated during context creation process)
    *  \param[in] f_level -- new Log-Level
    */
   static void setLogLevelContext( const LogContextID f_ctxtId, const LogLevel f_level )
   {
      auto contextRep_sp = Logger::getContextRepPtr();

      if( ( nullptr != contextRep_sp ) && ( 0U != f_ctxtId ) && ( f_ctxtId < contextRep_sp->size() ) )
      {
         contextRep_sp->at( f_ctxtId )->setLogLevel( f_level );
      }
   }

   static void setLogLevelContext( std::string const & f_ctxtName, const LogLevel f_level )
   {
      auto ctxtId = ukernel::Logger::createLoggerContext( f_ctxtName );

      setLogLevelContext( ctxtId, f_level );
   }

   /*! Get Log-Level for a specific context
    *
    *  \param[in] f_ctxtId -- ID for the context (generated during context creation process)
    *
    *  \return current Log-Level for this context
    */
   static LogLevel getLogLevelContext( const LogContextID f_ctxtId )
   {
      auto contextRep_sp = Logger::getContextRepPtr();

      return ( ( nullptr != contextRep_sp ) && ( 0U != f_ctxtId ) && ( f_ctxtId < contextRep_sp->size() ) ) ? contextRep_sp->at( f_ctxtId )->getLogLevel() : LogLevel::Fatal;
   }

   /*! Activate / Deactivate the Logging System for a given Context
    *
    *  \param[in] f_ctxtId -- ID for the context (generated during context creation process)
    *  \param[in] f_mode -- true --> enable Logging System, false --> disable Logging System
    */
   static void setLoggerModeContext( const LogContextID f_ctxtId, const bool f_mode )
   {
      auto contextRep_sp = Logger::getContextRepPtr();

      if( ( nullptr != contextRep_sp ) && ( 0U != f_ctxtId ) && ( f_ctxtId < contextRep_sp->size() ) )
      {
         contextRep_sp->at( f_ctxtId )->setMode( f_mode );
      }
   }

   static void setLoggerModeContext( std::string const & f_ctxtName, const bool f_Mode )
   {
      auto ctxtId = ukernel::Logger::createLoggerContext( f_ctxtName );

      setLoggerModeContext( ctxtId, f_Mode );
   }

   /*!
    * \TODO currently not used
    */
   //static void setApplicationContext ( std::string const & appContextName );

   /*! Get the name of AppContext (this is the main Logger context)
    *
    *  \return the name of the AppContext
    */
   static std::string const& getAppContextName()
   {
      return s_appContextName;
   }

   /*!
    * * Request the command line arguments from uCore to manipulate TraceMode/TraceLevel
    */
   static tDiaResult evaluateCommandLineArguments( const std::vector<std::string>& args );

   /*!
    * * Deprecated method to request the command line arguments from uCore to manipulate TraceMode/TraceLevel.
    *   Kept here for backward compatibility
    */
   static tDiaResult evaluateCommandLineArguments();

   /*! We will create a new Logger, which can be used for Logging/Tracing.
    *  Afterwards, we can add different LoggerContexts to this Logger.
    *
    *  \param[in] f_appContextName -- Name of the main Logger (can be printed out later or can be used for filtering outputs)
    */
   static void createLogger( std::string const & f_appContextName );

   //! Delete current logger and reset all members
   //!
   //!
   static void deleteLogger();

   /*! Create a new Logger context for the active Logger
    *
    *  \param[in] f_ctxtName -- Name for the new Context
    *
    *  \return the id for the created context
    */
   static LogContextID createLoggerContext( std::string const & f_ctxtName );

   /*! Query for  Context ID using the context name
    *
    *  \param[in] f_ctxtName -- Name for the Context
    *
    *  \return uint16_t for a specified f_ctxtName
    */
   static uint16_t queryContextIDByContextName( std::string const & f_ctxtName );

   /*! Create the String which will be passed to the Logger Backend
    *  The format can be change with the format specifier function
    *
    *  \param[in] f_inputString -- The logging message
    *
    *  \return the formated Logging String
    */
   static std::string formatLoggerOutput( std::string const & f_inputString, LogLevel const& f_logLevel, std::string const & f_prefixString                          = "" );
   static std::string formatLoggerOutput( std::string const & f_inputString, LogLevel const& f_logLevel, const uint16_t f_ctxtId, std::string const & f_prefixString = "" );
   static std::string extractFunctionName( std::string const & f_func, std::string const & f_prettyFunc );

   // overload for c-style strings
   static std::string extractFunctionName( const char* f_func, const char* f_prettyFunc )
   {
      return extractFunctionName( std::string( f_func ), std::string( f_prettyFunc ) );
   }

/*
 * DIA_C_CTC_OPTION will be defined dependent from the compiler option BUILD_COVERAGE. If BUILD_COVERAGE is set, the define DIA_C_CTC_OPTION
 * will be also be defined and the trace macros will have another content than for production code.
 *
 * This is necessary because the tool CTC++ which is used in VRTE environment for generating the code coverage deals with these macros
 * in another way than i.E. GCOV/LCOV in Linux environment. As a result the production code trace macros would lead to more lines which are
 * not covered in case of branches which will not be covered by a unit tests and contains such trace macros. This makes the coverage reports
 * confusing and results in a lower coverage than in reality.
 * The difference between the two versions of the following macros are that the if-statements are removed from the macros, instead they are
 * located in the called methods (i.E. dia_ukernel::Logger::logFatal(...)
 * The reason why this version cannot also be used for production code is performance. The CTC_OPTION macros needs 40 times more time than the production code
 * trace macros.
 *
 * So in the case that you want to make changes or extensions on the following template methods, take care that you always edit both versions.
 */
#ifdef DIA_C_CTC_OPTION
   DIA_PRAGMA_WARNING( "Using CTC_OPTION trace functions - do not use in production code (lower performance)" )

   template<typename ... TArgs>
   static void logTrace( const ukernel::LogLevel f_level, std::string const & f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( isActive() && ( getLogLevel() >= f_level ) && ( nullptr != s_logger_sp ) )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), f_level, f_prefix ) };
         switch( f_level )
         {
            case ukernel::LogLevel::Fatal:
               s_logger_sp->logFatalBase( logString );
               break;

            case ukernel::LogLevel::Error:
               s_logger_sp->logErrorBase( logString );
               break;

            case ukernel::LogLevel::Warning:
               s_logger_sp->logWarningBase( logString );
               break;

            case ukernel::LogLevel::Minimal:
               s_logger_sp->logMinimalBase( logString );
               break;

            case ukernel::LogLevel::Info1:
            case ukernel::LogLevel::Info2:
            case ukernel::LogLevel::Info3:
            case ukernel::LogLevel::Info4:
            case ukernel::LogLevel::Info:
               s_logger_sp->logInfoBase( logString );
               break;

            case ukernel::LogLevel::Debug1:
            case ukernel::LogLevel::Debug2:
            case ukernel::LogLevel::Debug3:
            case ukernel::LogLevel::Debug4:
            case ukernel::LogLevel::Debug:
               s_logger_sp->logDebugBase( logString );
               break;

            default:
               break;
         }
      }
   }

   template<typename ... TArgs>
   static void logTraceCtxt( const ukernel::LogLevel f_level, const LogContextID f_ctxtId, std::string const & f_prefix, const char* format, TArgs const& ... f_args /*...*/ )
   {
      if( f_ctxtId && isActive() && isActiveContext( f_ctxtId ) && ( getLogLevelContext( f_ctxtId ) >= f_level ) && ( nullptr != s_logger_sp ) )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( format, processArguments( f_args ) ... ), f_level, f_prefix ) };
         switch( f_level )
         {
            case ukernel::LogLevel::Fatal:
               s_logger_sp->logFatalBase( logString );
               break;

            case ukernel::LogLevel::Error:
               s_logger_sp->logErrorBase( logString );
               break;

            case ukernel::LogLevel::Warning:
               s_logger_sp->logWarningBase( logString );
               break;

            case ukernel::LogLevel::Minimal:
               s_logger_sp->logMinimalBase( logString );
               break;

            case ukernel::LogLevel::Info1:
            case ukernel::LogLevel::Info2:
            case ukernel::LogLevel::Info3:
            case ukernel::LogLevel::Info4:
            case ukernel::LogLevel::Info:
               s_logger_sp->logInfoBase( logString );
               break;

            case ukernel::LogLevel::Debug1:
            case ukernel::LogLevel::Debug2:
            case ukernel::LogLevel::Debug3:
            case ukernel::LogLevel::Debug4:
            case ukernel::LogLevel::Debug:
               s_logger_sp->logDebugBase( logString );
               break;

            default:
               break;
         }
      }
   }

   // fatal traces shall be given out always if logger is active, therefore no check of log level is implemented (otherwise we would get MISRA warnings)
   template<typename ... TArgs>
   static void logFatal( std::string const & f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( isActive() && ( nullptr != s_logger_sp ) )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Fatal, f_prefix ) };
         s_logger_sp->logFatalBase( logString );
      }
   }

   // fatal traces shall be given out always if logger is active, therefore no check of log level is implemented (otherwise we would get MISRA warnings)
   template<typename ... TArgs>
   static void logFatalCtxt( const LogContextID f_ctxtId, std::string const & f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( isActive() && isActiveContext( f_ctxtId ) && ( nullptr != s_logger_sp ) )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Fatal, f_prefix ) };
         s_logger_sp->logFatalBase( logString );
      }
   }

   template<typename ... TArgs>
   static void logError( std::string const & f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( isActive() && ( getLogLevel() >= LogLevel::Error ) && ( nullptr != s_logger_sp ) )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Error, f_prefix ) };
         s_logger_sp->logErrorBase( logString );
      }
   }

   template<typename ... TArgs>
   static void logErrorCtxt( const LogContextID f_ctxtId, std::string const & f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( isActive() && isActiveContext( f_ctxtId ) && ( getLogLevelContext( f_ctxtId ) >= LogLevel::Error ) && ( nullptr != s_logger_sp ) )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Error, f_prefix ) };
         s_logger_sp->logErrorBase( logString );
      }
   }

   template<typename ... TArgs>
   static void logWarning( std::string const & f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( isActive() && ( getLogLevel() >= LogLevel::Warning ) && ( nullptr != s_logger_sp ) )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Warning, f_prefix ) };
         s_logger_sp->logWarningBase( logString );
      }
   }

   template<typename ... TArgs>
   static void logWarningCtxt( const LogContextID f_ctxtId, std::string const & f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( isActive() && isActiveContext( f_ctxtId ) && ( getLogLevelContext( f_ctxtId ) >= LogLevel::Warning ) && ( nullptr != s_logger_sp ) )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Warning, f_prefix ) };
         s_logger_sp->logWarningBase( logString );
      }
   }

   template<typename ... TArgs>
   static void logMinimal( std::string const & f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( isActive() && ( getLogLevel() >= LogLevel::Minimal ) && ( nullptr != s_logger_sp ) )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Minimal, f_prefix ) };
         s_logger_sp->logMinimalBase( logString );
      }
   }

   template<typename ... TArgs>
   static void logMinimalCtxt( const LogContextID f_ctxtId, std::string const & f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( isActive() && isActiveContext( f_ctxtId ) && ( getLogLevelContext( f_ctxtId ) >= LogLevel::Minimal ) && ( nullptr != s_logger_sp ) )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Minimal, f_prefix ) };
         s_logger_sp->logMinimalBase( logString );
      }
   }

   template<typename ... TArgs>
   static void logInfo( std::string const & f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( isActive() && ( getLogLevel() >= LogLevel::Info ) && ( nullptr != s_logger_sp ) )
      {
         LogLevel    curLogLevel { LogLevel::Info };
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), curLogLevel, f_prefix ) };
         s_logger_sp->logInfoBase( logString );
      }
   }

   template<typename ... TArgs>
   static void logInfoCtxt( const LogContextID f_ctxtId, std::string const & f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( isActive() && isActiveContext( f_ctxtId ) && ( getLogLevelContext( f_ctxtId ) >= LogLevel::Info ) && ( nullptr != s_logger_sp ) )
      {
         LogLevel    curLogLevel { LogLevel::Info };
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), curLogLevel, f_prefix ) };
         s_logger_sp->logInfoBase( logString );
      }
   }

   template<typename ... TArgs>
   static void logDebug( std::string const & f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( isActive() && ( getLogLevel() >= LogLevel::Debug ) && ( nullptr != s_logger_sp ) )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Debug, f_prefix ) };
         s_logger_sp->logDebugBase( logString );
      }
   }

   template<typename ... TArgs>
   static void logDebugCtxt( const LogContextID f_ctxtId, std::string const & f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( isActive() && isActiveContext( f_ctxtId ) && ( getLogLevelContext( f_ctxtId ) >= LogLevel::Debug ) && ( nullptr != s_logger_sp ) )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Debug, f_prefix ) };
         s_logger_sp->logDebugBase( logString );
      }
   }
#else
   template<typename ... TArgs>
   static void logFatal( std::string const & f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( s_logger_sp != nullptr )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Fatal, f_prefix ) };
         s_logger_sp->logFatalBase( logString );
      }
   }

   template<typename ... TArgs>
   static void logError( std::string const & f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( s_logger_sp != nullptr )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Error, f_prefix ) };
         s_logger_sp->logErrorBase( logString );
      }
   }

   template<typename ... TArgs>
   static void logWarning( std::string const & f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( s_logger_sp != nullptr )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Warning, f_prefix ) };
         s_logger_sp->logWarningBase( logString );
      }
   }

   template<typename ... TArgs>
   static void logMinimal( std::string const & f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( s_logger_sp != nullptr )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Minimal, f_prefix ) };
         s_logger_sp->logMinimalBase( logString );
      }
   }

   template<typename ... TArgs>
   static void logInfo( std::string const & f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( s_logger_sp != nullptr )
      {
         LogLevel    curLogLevel { LogLevel::Info };
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), curLogLevel, f_prefix ) };
         s_logger_sp->logInfoBase( logString );
      }
   }

   template<typename ... TArgs>
   static void logDebug( std::string const & f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( s_logger_sp != nullptr )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Debug, f_prefix ) };
         s_logger_sp->logDebugBase( logString );
      }
   }

   template<typename ... TArgs>
   static void logTrace( LogLevel const f_level, std::string const & f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( s_logger_sp != nullptr )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), f_level, f_prefix ) };
         s_logger_sp->logTraceBase( f_level, logString );
      }
   }

   template<typename ... TArgs>
   static void logTraceCtxt( LogLevel f_level, uint16_t f_ctxtId, std::string const & f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( s_logger_sp != nullptr )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), f_level, f_ctxtId, f_prefix ) };
         s_logger_sp->logTraceBase( f_level, logString );
      }
   }
#endif // DIA_C_CTC_OPTION

   static std::string string_format( const char* f_format ) noexcept
   {
      return std::string( f_format );
   }

   template<typename ... TArgs>
   static std::string string_format( const char* f_format, TArgs const& ... f_args ) noexcept
   {
      const auto   fmt = f_format;
      const size_t size { static_cast<size_t>( std::snprintf( nullptr, 0, fmt, processArguments( f_args ) ... ) + 1U ) };
      const auto   buf = std::make_unique<char[]>( size );

      std::snprintf( buf.get(), size, fmt, processArguments( f_args ) ... );
      auto res = std::string( buf.get(), buf.get() + size - 1 );

      return res;
   }

   template<typename ... TArgs>
   static std::string string_format( std::string const & f_format, TArgs const& ... f_args ) noexcept
   {
      const auto   fmt = f_format.c_str();
      const size_t size { std::snprintf( nullptr, 0, fmt, processArguments( f_args ) ... ) + 1U };
      const auto   buf = std::make_unique<char[]>( size );

      std::snprintf( buf.get(), size, fmt, processArguments( f_args ) ... );
      auto res = std::string( buf.get(), buf.get() + size - 1 );

      return res;
   }

protected:
   template<typename _T>
   static _T processArguments( _T f_args ) noexcept
   {
      return f_args;
   }

   template<typename _T>
   static _T const* processArguments( std::basic_string<_T> const& f_args ) noexcept
   {
      return f_args.c_str();
   }

   static void evaluateEnvTraceMode();
   static void evaluateEnvTraceLevel();
   static void evaluateEnvTraceContexts();
   static void evaluateTraceContextConfiguration( std::string const & configStr );

   static std::shared_ptr<std::map<std::string, uint16_t>> getContextNameIdMapPtr();
   static std::shared_ptr<std::vector<std::shared_ptr<LogContext>>> getContextRepPtr();

// TODO: attributes should not be public
public:
   static bool        s_log2File;
   static bool        s_logFilePathAvailable;
   static std::string s_logFilePath;
   static bool        s_log2StdOut;
   static bool        s_logTimestamp;

protected:
   static bool                                                      s_isInitialized;       //!< use to identify if Logger is initialized
   static bool                                                      s_isActive;            //!< Is this Logger activated
   static LogLevel                                                  s_level;               //!< Global Log-Level
   static std::shared_ptr<std::vector<std::shared_ptr<LogContext>>> s_contextRep_sp;       //!< Repository for Contexts
   static std::shared_ptr<std::map<std::string, uint16_t>>          s_contextNameIdMap_sp; //!< Map to hold the context name and context ID
   static uint16_t                                                  s_contextSerial;       //!< Counter for Contexts
   static std::shared_ptr<AdapterLogger>                            s_logger_sp;           //!< Log Adapter can be replace via a custom adapter
   static std::string                                               s_appContextName;      //!< Name of the Context
   static std::mutex                                                s_syncObj;             //!< Lock object to ensure correct and locked updates
};

class ScopeLog
{
public:
   ScopeLog() = delete;

   ScopeLog( const ScopeLog& f_obj ) = delete;

   ScopeLog& operator =( const ScopeLog& f_obj )& = delete;

   explicit ScopeLog( std::string const f_data );

   explicit ScopeLog( std::string const f_data, bool const f_useLevelMin );

   explicit ScopeLog( std::string const f_data, LogLevel f_level, uint16_t f_ctxtId = 0 );

   virtual ~ScopeLog() noexcept;

private:
   std::string m_logData;
   LogLevel    m_level;
   uint16_t    m_contextId;
};

std::string& operator+=( std::string& f_string, LogLevel const& f_logLevel );

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_LOGGER_H_INCLUDED
