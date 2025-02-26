/*!
 * \file
 *
 * \brief      Mock for Logger
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_LOGGER_H_INCLUDED
#define DIA_UCORE_LOGGER_H_INCLUDED
// project headers
#include <dia_LogLevel.h>
#include <dia_LogContext.h>
#include <dia_AdapterLogger.h>
#include <dia_trace.h>

// 3rd library headers

// C++ standard library headers
#include <iostream>
#include <string>
#include <stdarg.h>
#include <map>
#include <memory>
#include <stdio.h>
#include <vector>


namespace dia {

namespace ukernel {

using LogContextID = uint16_t;

class Logger
{
public:
   Logger();

   static void createLogger( const std::string& )
   {
   }

   static void setLoggerInstance( const std::shared_ptr<AdapterLogger>& )
   {
   }

   static void setLogLevel( const LogLevel )
   {
   }

   static bool isActive();

   static bool isActiveContext( const LogContextID )
   {
      return true;
   }

   static LogLevel getLogLevel()
   {
      return LogLevel::Debug;
   }

   static LogLevel getLogLevelContext( const LogContextID )
   {
      return LogLevel::Debug;
   }

   static std::vector<std::shared_ptr<LogContext>>& getContextRep();

   static LogContextID getTraceContext( std::string const&, bool /*f_mode*/ = true );

   template<typename ... TArgs>
   static void logTrace( LogLevel const f_level, std::string const& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      switch( f_level )
      {
         case LogLevel::Fatal:
            logFatal( f_prefix, f_format, processArguments( f_args )... );
            break;

         case LogLevel::Error:
            logError( f_prefix, f_format, processArguments( f_args )... );
            break;

         case LogLevel::Warning:
            logWarning( f_prefix, f_format, processArguments( f_args )... );
            break;

         case LogLevel::Minimal:
            logMinimal( f_prefix, f_format, processArguments( f_args )... );
            break;

         case LogLevel::Info1:
         case LogLevel::Info2:
         case LogLevel::Info3:
         case LogLevel::Info4:
         case LogLevel::Info:
            logInfo( f_prefix, f_format, processArguments( f_args )... );
            break;

         case LogLevel::Debug1:
         case LogLevel::Debug2:
         case LogLevel::Debug3:
         case LogLevel::Debug4:
         case LogLevel::Debug:
            logDebug( f_prefix, f_format, processArguments( f_args )... );
            break;

         default:
            break;
      }
   }

   template<typename ... TArgs>
   static void logFatal( std::string const& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Fatal, f_prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   template<typename ... TArgs>
   static void logFatalCtxt( const LogContextID f_ctxtId, std::string const& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Fatal, f_ctxtId, f_prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   template<typename ... TArgs>
   static void logError( std::string const& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Error, f_prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   template<typename ... TArgs>
   static void logErrorCtxt( const LogContextID f_ctxtId, std::string const& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Error, f_ctxtId, f_prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   template<typename ... TArgs>
   static void logWarning( std::string const& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Warning, f_prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   template<typename ... TArgs>
   static void logWarningCtxt( const LogContextID f_ctxtId, std::string const& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Warning, f_ctxtId, f_prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   template<typename ... TArgs>
   static void logMinimal( const std::string& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Minimal, f_prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   template<typename ... TArgs>
   static void logMinimalCtxt( LogContextID const f_ctxtId, const std::string& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Minimal, f_ctxtId, f_prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   template<typename ... TArgs>
   static void logInfo( const std::string& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Info, f_prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   template<typename ... TArgs>
   static void logInfoCtxt( LogContextID const f_ctxtId, const std::string& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Info, f_ctxtId, f_prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   template<typename ... TArgs>
   static void logDebug( const std::string& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Debug, f_prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   template<typename ... TArgs>
   static void logDebugCtxt( LogContextID const f_ctxtId, const std::string& f_prefix, const char* f_format, TArgs const& ... f_args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( f_format, processArguments( f_args ) ... ), LogLevel::Debug, f_ctxtId, f_prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   static std::string extractFunctionName( const std::string& f_func, const std::string& f_prettyFunc );

   static std::string formatLoggerOutput( std::string const& f_inputString, LogLevel const& f_logLevel, std::string const& f_prefixString                          = "" );
   static std::string formatLoggerOutput( std::string const& f_inputString, LogLevel const& f_logLevel, const uint16_t f_ctxtId, std::string const& f_prefixString = "" );

   static std::string string_format( const char* format ) noexcept
   {
      return std::string( format );
   }

   template<typename ... TArgs>
   static std::string string_format( const char* format, TArgs const&... f_Args ) noexcept
   {
      const auto   fmt = format;
      const size_t size { snprintf( nullptr, 0, fmt, processArguments( f_Args )... ) + 1U };
      const auto   buf = std::make_unique<char[]>( size );

      snprintf( buf.get(), size, fmt, processArguments( f_Args )... );
      auto res = std::string( buf.get(), buf.get() + size - 1 );

      return res;
   }

   template<typename ... TArgs>
   static std::string string_format( const std::string& format, TArgs const&... f_Args ) noexcept
   {
      const auto   fmt = format.c_str();
      const size_t size { snprintf( nullptr, 0, fmt, processArguments( f_Args )... ) + 1U };
      const auto   buf = std::make_unique<char[]>( size );

      snprintf( buf.get(), size, fmt, processArguments( f_Args )... );
      auto res = std::string( buf.get(), buf.get() + size - 1 );

      return res;
   }

   static tDiaResult evaluateCommandLineArguments();

protected:
   template<typename _T>
   static _T processArguments( _T arg ) noexcept
   {
      return arg;
   }

   template<typename _T>
   static _T const* processArguments( std::basic_string<_T> const& f_Arg ) noexcept
   {
      return f_Arg.c_str();
   }

protected:
   static bool                           s_isInitialized;                                 //!< use to identify if Logger is initialized
   static bool                           s_isActive;                                      //!< Is this Logger activated
   static LogLevel                       s_level;                                         //!< Global Log-Level
   static uint16_t                       s_contextSerial;                                 //!< Counter for Contexts
   static std::shared_ptr<AdapterLogger> s_logger_sp;                                     //!< Log Adapter can be replaced via a custom adapter
   static std::mutex                     s_syncObj;                                       //!< Lock object to ensure correct and locked updates
};

class ScopeLog
{
public:
   ScopeLog() = delete;

   ScopeLog( const ScopeLog& f_obj ) = delete;

   ScopeLog& operator =( const ScopeLog& f_obj )& = delete;

   explicit ScopeLog( std::string const /*f_data*/ );

   explicit ScopeLog( std::string const /*f_data*/, bool const /*f_useLevelMin*/ );

   explicit ScopeLog( std::string const /*f_data*/, LogLevel /*f_level*/, uint16_t /*f_ctxtId */ = 0 );

   virtual ~ScopeLog() noexcept;

private:
   std::string m_logData;
   bool        m_useLevelMin;
   //   uint16_t     mClassID;
   //   bool     mIsTracingActivated;
};

std::string& operator+=( std::string& f_string, LogLevel const& f_logLevel );

} // namespace ukernel

} // namespace dia

#endif // include protection
