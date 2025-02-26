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
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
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
#include <algorithm>
#include <array>
#include <cctype>
#include <cstdio>
#include <iterator>
#include <map>
#include <mutex>
#include <vector>
#include <memory>


namespace dia {

namespace ukernel {

class Logger
{
public:

   //! Create default-adapter if no adapter is set already.
   Logger();

   //! Set a new Logger backend
   //!
   //! \param[in] f_adapter_sp -- new Logger backend
   static void setLoggerInstance( const std::shared_ptr<AdapterLogger>& f_adapter_sp );

   //! Check the current state of the Logging System (activated / deactivated)
   //!
   //! \return Status of the Logging System
   //! \retval true  -- Logging System is activated
   //! \retval false -- Logging System is deactivated
   static bool isActive();

   //! Check the current state of the Logging System for a given Logger-Context (activated / deactivated)
   //!
   //! \param[in] f_ctxtId -- id for the Logger-Context (generated during Logger-Context creation process)
   //!
   //! \return Status of the Logging System a given context.
   //! \retval true  -- Logging System is activated for the given context.
   //! \retval false -- Logging System is deactivated for the given context.
   static bool isActiveContext( LogContextID const f_ctxtId )
   {
      auto& contextRep { Logger::getContextRep() };

      try {
         return contextRep.at( f_ctxtId )->isActive();
      }
      catch( std::out_of_range& ) {
         return false;
      }
   }

   //! Activate / Deactivate the complete Logging System (will be used for all Logger-Contexts).
   //!
   //! \param[in] f_mode -- true --> enable Logging System, false --> disable Logging System
   static void setLoggerMode( bool const f_mode );

   //! Set the Log-Level for a specific Logger-Context.
   //!
   //! \param[in] f_level     -- new Log-Level
   //! \param[in] f_forceMode -- override existing configuration
   static void setLogLevel( LogLevel const f_level, bool f_forceMode = true );

   //! Get the current Log-Level
   //!
   //! \return current Log-Level
   static LogLevel getLogLevel()
   {
      return s_level;
   }

   //! Get the name of the current active LogLevel
   //!
   //! \return LogLevel as std::string
   static const std::string& getLogLevelName()
   {
      static const std::array<const std::string, 14> s_logLevelNames {
         "Fatal", "Error", "Warning", "Minimal",
         "Info1", "Info2", "Info3", "Info4", "Info",
         "Debug1", "Debug2", "Debug3", "Debug4", "Debug"
      };

      try {
         return s_logLevelNames.at( static_cast<size_t>( s_level ) );
      }
      catch( std::out_of_range& ) {
         return s_logLevelNames.front();
      }
   }

   //! Get the LogLevel as string for a given LogLevel.
   //!
   //! \param[in] f_logLevel -- LogLevel as string
   static LogLevel getLogLevelId( std::string const& f_logLevelName )
   {
      std::string logLevelNameLower {};

      std::transform( f_logLevelName.cbegin(), f_logLevelName.cend(), std::back_inserter( logLevelNameLower ), []( auto logLevelIn )
            {
               return std::tolower( logLevelIn );
            } );

      LogLevel logLevel { LogLevel::Fatal };

      auto it { s_mapLogLevel.find( logLevelNameLower ) };

      if( s_mapLogLevel.end() != it )
      {
         logLevel = it->second;
      }

      return logLevel;
   }

   //! Activate logging into a file.
   //!
   //! \param[in] f_value    -- true --> enable logging to file, false --> disable logging to file
   //! \param[in] f_filePath -- path to the file
   static void setLog2File( bool const f_value, const char* f_filePath )
   {
      if( nullptr != s_logger_sp )
      {
         s_logger_sp->setLog2File( f_value, f_filePath );
      }
   }

   //! Activate logging into std::out.
   //!
   //! \param[in] f_value -- true --> enable logging to std::out, false --> disable logging to std::out
   static void setLog2StdOut( bool const f_value )
   {
      if( nullptr != s_logger_sp )
      {
         s_logger_sp->setLog2StdOut( f_value );
      }
   }

   //! Shall timestamp be included in the trace statement.
   //!
   //! \param[in] f_value -- true --> enable timestamp, false --> disable timestamp
   static void setLogTimestamp( bool const f_value )
   {
      if( nullptr != s_logger_sp )
      {
         s_logger_sp->setLogTimestamp( f_value );
      }
   }

   //! Get the trace context for a given name.
   //!
   //! \param[in] f_ctxtName -- name of the context
   //! \param[in] f_mode     -- true --> create Logger Context if not existing, false --> do not create Logger Context if not existing.
   static LogContextID getTraceContext( std::string const& f_ctxtName, bool f_mode = true );

   //! Set new Log-Level for a given context by id.
   //!
   //! \param[in] f_ctxtId -- id for the context (generated during context creation process)
   //! \param[in] f_level  -- new Log-Level
   static void setLogLevelContext( LogContextID const f_ctxtId, const LogLevel f_level );

   //! Set new Log-Level for a given context by string.
   //!
   //! \param[in] f_ctxtName -- name of the context
   //! \param[in] f_level    -- new Log-Level
   static void setLogLevelContext( std::string const& f_ctxtName, const LogLevel f_level )
   {
      auto ctxtId { ukernel::Logger::createLoggerContext( f_ctxtName ) };

      setLogLevelContext( ctxtId, f_level );
   }

   //! Get Log-Level for a specific context
   //!
   //! \param[in] f_ctxtId -- ID for the context (generated during context creation process)
   //!
   //! \return current Log-Level for this context
   static LogLevel getLogLevelContext( LogContextID const f_ctxtId )
   {
      auto& contextRep { Logger::getContextRep() };

      try {
         return contextRep.at( f_ctxtId )->getLogLevel();
      }
      catch( std::out_of_range& ) {
         return LogLevel::Fatal;
      }
   }

   //! Activate / Deactivate the Logging System for a given context id.
   //!
   //! \param[in] f_ctxtId -- ID for the context (generated during context creation process)
   //! \param[in] f_mode   -- true --> enable Logging System, false --> disable Logging System
   static void setLoggerModeContext( LogContextID const f_ctxtId, const bool f_mode );

   //! Activate / Deactivate the Logging System for a given context name.
   //!
   //! \param[in] f_ctxtName -- Name of the context
   //! \param[in] f_mode     -- true --> enable Logging System, false --> disable Logging System
   //!
   static void setLoggerModeContext( std::string const& f_ctxtName, const bool f_mode )
   {
      auto ctxtId { ukernel::Logger::createLoggerContext( f_ctxtName ) };

      setLoggerModeContext( ctxtId, f_mode );
   }

   //! Activate / Deactivate the Logging System for a given context id.
   //!
   //! \param[in] f_ctxtId -- ID for the context (generated during context creation process)
   //! \param[in] f_mode   -- true --> enable Logging System, false --> disable Logging System
   //! \param[in] f_level  -- new Log-Level
   //!
   static void setLoggerModeAndLevelContext( LogContextID const f_ctxtId, const bool f_mode, const LogLevel f_level );

   //! Activate / Deactivate the Logging System for a given context name.
   //!
   //! \param[in] f_ctxtName -- Name of the context
   //! \param[in] f_mode     -- true --> enable Logging System, false --> disable Logging System
   //! \param[in] f_level    -- new Log-Level
   //!
   static void setLoggerModeAndLevelContext( std::string const& f_ctxtName, const bool f_mode, const LogLevel f_level )
   {
      auto ctxtId { ukernel::Logger::createLoggerContext( f_ctxtName ) };

      setLoggerModeAndLevelContext( ctxtId, f_mode, f_level );
   }

   //! Get the name of AppContext (this is the main Logger context)
   //!
   //! \return the name of the AppContext
   static std::string const& getAppContextName()
   {
      return s_appContextName;
   }

   //! Request the command line arguments from uCore to manipulate TraceMode/TraceLevel
   //!
   //! \param[in] f_args -- command line arguments
   static tDiaResult evaluateCommandLineArguments( const std::vector<std::string>& f_args );

   //!
   //! Deprecated method to request the command line arguments from uCore to manipulate TraceMode/TraceLevel.
   //! Kept here for backward compatibility
   //!
   static tDiaResult evaluateCommandLineArguments();

   //! We will create a new Logger, which can be used for Logging/Tracing.
   //! Afterwards, we can add different LoggerContexts to this Logger.
   //!
   //! \param[in] f_appContextName -- Name of the main Logger (can be printed out later or can be used for filtering outputs)
   //!
   static void createLogger( std::string const& f_appContextName );

   //! Delete current logger and reset all members
   static void deleteLogger();

   //! Create a new Logger context for the active Logger
   //!
   //! \param[in] f_ctxtName -- Name for the new Context
   //!
   //! \return the id for the created context
   static LogContextID createLoggerContext( std::string const& f_ctxtName );

   //! Get Log-Level for a specific context
   //!
   //! \param[in] f_ctxtId -- ID for the context (generated during context creation process)
   //!
   //! \return shared pointer to Log-Level for the given context (nullptr if not available)
   //!
   static std::shared_ptr<LogContext> queryContextById( LogContextID const f_ctxtId )
   {
      auto& contextRep { Logger::getContextRep() };
      return ( f_ctxtId < contextRep.size() ) ? contextRep.at( f_ctxtId ) : nullptr;
   }

   //! Query for  Context ID using the context name
   //!
   //! \param[in] f_ctxtName -- Name for the Context
   //!
   //! \return context ID for the given f_ctxtName
   //! \retval valid cxtName   -- ctxtId of the context
   //! \retval invalid cxtName -- 0
   //!
   static uint16_t queryContextIDByContextName( std::string const& f_ctxtName );

   //! Query the context name for the given context ID
   //!
   //! \param[in] f_ctxtId -- Name for the context
   //!
   //! \return std::string for a specified f_ctxtId
   //! \retval valid cxtId   -- name of the context
   //! \retval invalid cxtId -- empty string
   static std::string queryContextNameByContextID( uint16_t f_ctxtId );

   //! Create the String which will be passed to the Logger Backend
   //! The format can be change with the format specifier function
   //!
   //! \param[in] f_inputString -- The logging message
   //!
   //! \return the formatted Logging String
   static std::string formatLoggerOutput( std::string const& f_inputString, LogLevel const& f_logLevel, std::string const& f_prefixString                              = "" );
   static std::string formatLoggerOutput( std::string const& f_inputString, LogLevel const& f_logLevel, LogContextID const f_ctxtId, std::string const& f_prefixString = "" );

   static std::string extractFunctionName( std::string const& f_func, std::string const& f_prettyFunc );

   // overload for c-style strings
   static std::string extractFunctionName( const char* f_func, const char* f_prettyFunc )
   {
      return extractFunctionName( std::string( f_func ), std::string( f_prettyFunc ) );
   }

   template<typename ... TArgs>
   static void logFatal( std::string const& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( s_logger_sp != nullptr )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Fatal, f_prefix ) };
         s_logger_sp->logFatalBase( logString );
      }
   }

   template<typename ... TArgs>
   static void logFatalCtxt( LogContextID const f_ctxtId, std::string const& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( s_logger_sp != nullptr )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Fatal, f_ctxtId, f_prefix ) };
         s_logger_sp->logFatalBaseCtxt( logString, f_ctxtId );
      }
   }

   template<typename ... TArgs>
   static void logError( std::string const& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( s_logger_sp != nullptr )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Error, f_prefix ) };
         s_logger_sp->logErrorBase( logString );
      }
   }

   template<typename ... TArgs>
   static void logErrorCtxt( LogContextID const f_ctxtId, std::string const& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( s_logger_sp != nullptr )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Error, f_ctxtId, f_prefix ) };
         s_logger_sp->logErrorBaseCtxt( logString, f_ctxtId );
      }
   }

   template<typename ... TArgs>
   static void logWarning( std::string const& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( s_logger_sp != nullptr )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Warning, f_prefix ) };
         s_logger_sp->logWarningBase( logString );
      }
   }

   template<typename ... TArgs>
   static void logWarningCtxt( LogContextID const f_ctxtId, std::string const& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( s_logger_sp != nullptr )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Warning, f_ctxtId, f_prefix ) };
         s_logger_sp->logWarningBaseCtxt( logString, f_ctxtId );
      }
   }

   template<typename ... TArgs>
   static void logMinimal( const std::string& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( s_logger_sp != nullptr )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Minimal, f_prefix ) };
         s_logger_sp->logMinimalBase( logString );
      }
   }

   template<typename ... TArgs>
   static void logMinimalCtxt( LogContextID const f_ctxtId, const std::string& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( s_logger_sp != nullptr )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Minimal, f_ctxtId, f_prefix ) };
         s_logger_sp->logMinimalBaseCtxt( logString, f_ctxtId );
      }
   }

   template<typename ... TArgs>
   static void logInfo( const std::string& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( s_logger_sp != nullptr )
      {
         LogLevel    curLogLevel { LogLevel::Info };
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), curLogLevel, f_prefix ) };
         s_logger_sp->logInfoBase( logString );
      }
   }

   template<typename ... TArgs>
   static void logInfoCtxt( LogContextID const f_ctxtId, const std::string& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( s_logger_sp != nullptr )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Info, f_ctxtId, f_prefix ) };
         s_logger_sp->logInfoBaseCtxt( logString, f_ctxtId );
      }
   }

   template<typename ... TArgs>
   static void logDebug( const std::string& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( s_logger_sp != nullptr )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Debug, f_prefix ) };
         s_logger_sp->logDebugBase( logString );
      }
   }

   template<typename ... TArgs>
   static void logDebugCtxt( LogContextID const f_ctxtId, const std::string& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( s_logger_sp != nullptr )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Debug, f_ctxtId, f_prefix ) };
         s_logger_sp->logDebugBaseCtxt( logString, f_ctxtId );
      }
   }

   template<typename ... TArgs>
   static void logTrace( LogLevel const f_level, const std::string& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( s_logger_sp != nullptr )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), f_level, f_prefix ) };
         s_logger_sp->logTraceBase( f_level, logString );
      }
   }

   template<typename ... TArgs>
   static void logTraceCtxt( LogLevel const f_level, LogContextID const f_ctxtId, const std::string& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      if( s_logger_sp != nullptr )
      {
         std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), f_level, f_ctxtId, f_prefix ) };
         s_logger_sp->logTraceBase( f_level, logString, f_ctxtId );
      }
   }

   static std::string string_format( const char* f_format ) noexcept
   {
      return std::string( f_format );
   }

   template<typename ... TArgs>
   static std::string string_format( const char* f_format, TArgs const& ... f_args ) noexcept
   {
      std::string temp( f_format );

      return string_format( temp, f_args ... );
   }

   template<typename ... TArgs>
   static std::string string_format( std::string const& f_format,
                                     TArgs const& ...   f_args ) noexcept
   {
      const size_t size { std::snprintf( nullptr, 0, f_format.c_str(), processArguments( f_args ) ... ) + 1U };

      const auto buf = std::make_unique<char[]>( size );

      (void) std::snprintf( buf.get(), size, f_format.c_str(), processArguments( f_args ) ... );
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

   static void evaluateEnvVars();
   static void evaluateEnvTraceMode();
   static void evaluateEnvTraceLevel();
   static void evaluateEnvTraceContexts();
   static void evaluateTraceContextConfiguration( std::string const& f_configStr );

public:
   //! Defines mapping for Trace Levels Logging: from string --> log-level
   const static std::map<std::string, LogLevel> s_mapLogLevel;
   //! Defines mapping for Trace Levels Logging: from log-level --> string
   const static std::map<LogLevel, std::string> s_mapLogLevelRev;

private:
   //! Map to hold the context name and context ID
   static std::map<std::string, uint16_t>& getContextNameIdMap();

   //! Map to hold the context ID and context name
   static std::map<uint16_t, std::string>& getContextIdNameMap();

   //! Get vector with all registered contexts.
   //! ContextId is equal to the position within this vector.
   //! Init Repository for Contexts.
   static std::vector<std::shared_ptr<LogContext>>& getContextRep();

   //! Initialize context repo, add main context as first element
   //!
   //! \param[in/out] f_repo -- Repo which will be initialized
   static void initContextRep( std::vector<std::shared_ptr<LogContext>>& f_repo );

   //! Defines mapping for enabling/disabling Logging (used from command line)
   const static std::map<std::string, bool> s_mapLogMode;

// TODO: attributes should not be public
public:
   static bool        s_log2File;
   static bool        s_logFilePathAvailable;
   static std::string s_logFilePath;
   static bool        s_log2StdOut;
   static bool        s_logTimestamp;

protected:
   static bool                           s_isInitialized;        //!< use to identify if Logger is initialized
   static bool                           s_isActive;             //!< Is this Logger activated
   static LogLevel                       s_level;                //!< Global Log-Level
   static bool                           s_isLogLevelConfigured; //!< flag to check level configuration
   static uint16_t                       s_contextSerial;        //!< Counter for Contexts
   static std::shared_ptr<AdapterLogger> s_logger_sp;            //!< Log Adapter can be replaced via a custom adapter
   static std::string                    s_appContextName;       //!< Name of the Context
   static std::mutex                     s_syncObj;              //!< Lock object to ensure correct and locked updates
};

class ScopeLog
{
public:
   ScopeLog() = delete;

   ScopeLog( const ScopeLog& f_obj ) = delete;

   ScopeLog& operator =( const ScopeLog& f_obj )& = delete;

   explicit ScopeLog( std::string const f_data );

   explicit ScopeLog( std::string const f_data, LogLevel const f_level, LogContextID const f_ctxtId = 0 );

   virtual ~ScopeLog() noexcept;

private:
   std::string  m_logData;
   LogLevel     m_level { LogLevel::Minimal };
   LogContextID m_contextId { 0U };
};

std::string& operator+=( std::string& f_string, LogLevel const& f_logLevel );

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_LOGGER_H_INCLUDED
