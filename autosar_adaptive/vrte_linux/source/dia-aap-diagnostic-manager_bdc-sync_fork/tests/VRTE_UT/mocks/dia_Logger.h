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
 * \copyright  (c) 2019-2021 Robert Bosch GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_LOGGER_H_INCLUDED
#define DIA_UCORE_LOGGER_H_INCLUDED

#include <iostream>
#include <string>
#include <stdarg.h>
#include <memory>
#include <stdio.h>

#include <dia_LogLevel.h>
#include <dia_AdapterLogger.h>
#include <dia_trace.h>
namespace dia {

namespace ukernel {

using LogContextID = uint16_t;

class Logger
{
public:
   static void createLogger( const std::string& )
   {
   }

   static void setLoggerInstance( const std::shared_ptr<AdapterLogger>& )
   {
   }

   static void setLogLevel( const LogLevel )
   {
   }

   static bool isActive()
   {
      return true;
   }

   static LogLevel getLogLevel()
   {
      return LogLevel::Debug;
   }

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
   static void logFatal( const std::string& prefix, const char* format, TArgs const&... f_Args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( format, processArguments( f_Args )... ), "FATAL: " + prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   template<typename ... TArgs>
   static void logFatalCtxt( const LogContextID, const std::string& prefix, const char* format, TArgs const&... f_Args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( format, processArguments( f_Args )... ), "FATAL: " + prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   template<typename ... TArgs>
   static void logError( const std::string& prefix, const char* format, TArgs const&... f_Args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( format, processArguments( f_Args )... ), "ERROR: " + prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   template<typename ... TArgs>
   static void logErrorCtxt( const LogContextID, const std::string& prefix, const char* format, TArgs const&... f_Args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( format, processArguments( f_Args )... ), "ERROR: " + prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   template<typename ... TArgs>
   static void logWarning( const std::string& prefix, const char* format, TArgs const&... f_Args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( format, processArguments( f_Args )... ), "WARN:  " + prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   template<typename ... TArgs>
   static void logWarningCtxt( const LogContextID, const std::string& prefix, const char* format, TArgs const&... f_Args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( format, processArguments( f_Args )... ), "WARN:  " + prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   template<typename ... TArgs>
   static void logMinimal( const std::string& prefix, const char* format, TArgs const&... f_Args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( format, processArguments( f_Args )... ), "MIN:   " + prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   template<typename ... TArgs>
   static void logMinimalCtxt( const LogContextID, const std::string& prefix, const char* format, TArgs const&... f_Args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( format, processArguments( f_Args )... ), "MIN:   " + prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   template<typename ... TArgs>
   static void logInfo( const std::string& prefix, const char* format, TArgs const&... f_Args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( format, processArguments( f_Args )... ), "INFO:  " + prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   template<typename ... TArgs>
   static void logInfoCtxt( const LogContextID, const std::string& prefix, const char* format, TArgs const&... f_Args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( format, processArguments( f_Args )... ), "INFO:  " + prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   template<typename ... TArgs>
   static void logDebug( const std::string& prefix, const char* format, TArgs const&... f_Args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( format, processArguments( f_Args )... ), "DEBUG: " + prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   template<typename ... TArgs>
   static void logDebugCtxt( const LogContextID, const std::string& prefix, const char* format, TArgs const&... f_Args /*...*/ )
   {
      std::string logString { Logger::formatLoggerOutput( string_format( format, processArguments( f_Args )... ), "DEBUG: " + prefix ) };

      std::cout << "             " << logString << std::endl;
   }

   static std::string extractFunctionName( const std::string& f_func, const std::string& f_prettyFunc )
   {
      std::string retValue { "" };
      size_t      locFunName { f_prettyFunc.find( f_func ) }; // If the input is a constructor, it gets the beginning of the class name, not of the method.
                                                              // That's why later on we have to search for the first parenthesys
      size_t locFunNameBegin { f_prettyFunc.rfind( " ", locFunName ) + 1U };
      size_t locFunNameEnd { f_prettyFunc.find(
                                "(", locFunName + f_func.length() ) }; // Adding function.length() make this faster and also allows to handle operator parenthesys!

      if( f_prettyFunc[locFunNameEnd + 1U] == ')' )
      {
         retValue = ( f_prettyFunc.substr( locFunNameBegin, locFunNameEnd - locFunNameBegin ) + "()" );
      }
      else
      {
         retValue = ( f_prettyFunc.substr( locFunNameBegin, locFunNameEnd - locFunNameBegin ) + "(...)" );
      }

      return retValue;
   }

   static std::string formatLoggerOutput( const std::string& inputString, const std::string& prefixString = "" )
   {
      std::string output;

      if( 0U != prefixString.length() )
      {
         output += prefixString + " >>  " + inputString;
      }
      else
      {
         output += inputString;
      }

      return /*std::move(*/ output /*)*/;
   }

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
};

class ScopeLog
{
public:
   ScopeLog() = delete;

   ScopeLog( const ScopeLog& f_obj ) = delete;

   ScopeLog& operator =( const ScopeLog& f_obj )& = delete;

   explicit ScopeLog( std::string const /*f_data*/ )
   {
   };
   explicit ScopeLog( std::string const /*f_data*/, bool const /*f_useLevelMin*/ )
   {
   };
   explicit ScopeLog( std::string const /*f_data*/, LogLevel /*f_level*/, uint16_t /*f_ctxtId */ = 0 )
   {
   };
   virtual ~ScopeLog() noexcept
   {
   };

private:
   std::string m_logData;
   bool        m_useLevelMin;
   //   uint16_t     mClassID;
   //   bool     mIsTracingActivated;
};

} // namespace ukernel

} // namespace dia

#endif // include protection
