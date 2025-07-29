//! @copyright 2018-2022 Robert Bosch GmbH. All rights reserved.
//! @copyright 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.

// project headers
#include "dia_Logger.h"

#include "dia_AdapterLogger.h"
#include "dia_FeatureToggle.h"
#include "dia_MicroCore.h"
#include "dia_ThreadMonitor.h"

// 3rd library headers

// C++ standard library headers
#include <cstdlib>


namespace dia {

namespace ukernel {

std::mutex Logger::s_syncObj;

std::shared_ptr<AdapterLogger> Logger::s_logger_sp { nullptr };

// global object with file scope must be created here to ensure that the other static variables were initialized before
Logger oLogger;

Logger::Logger()
{
}

bool Logger::isActive()
{
   return true;
}

std::vector<std::shared_ptr<LogContext>>& Logger::getContextRep()
{
   static std::vector<std::shared_ptr<LogContext>> s_contextRep {};
   return s_contextRep;
}

std::string Logger::extractFunctionName( const std::string& f_func, const std::string& f_prettyFunc )
{
   std::string retValue { "" };
   size_t      locFunName { f_prettyFunc.find( f_func ) };    // If the input is a constructor, it gets the beginning of the class name, not of the method.
                                                              // That's why later on we have to search for the first parenthesys
   size_t locFunNameBegin { f_prettyFunc.rfind( " ", locFunName ) + 1U };
   size_t locFunNameEnd { f_prettyFunc.find(
                             "(", locFunName + f_func.length() ) };    // Adding function.length() make this faster and also allows to handle operator parenthesys!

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

std::string Logger::formatLoggerOutput( std::string const& f_inputString, LogLevel const& /*f_logLevel*/, std::string const& f_prefixString )
{
   std::string output;

   if( 0U != f_prefixString.length() )
   {
      output += f_prefixString + " >>  " + f_inputString;
   }
   else
   {
      output += f_inputString;
   }

   return /*std::move(*/ output /*)*/;
}

std::string Logger::formatLoggerOutput( std::string const& f_inputString, LogLevel const& f_logLevel, const uint16_t /*f_ctxtId*/, std::string const& f_prefixString )
{
   std::string output;
   std::string separator { ":" };

   output += "UT no ctxtId" + separator;
   output += f_logLevel;
   output += separator;

   output += " ";

   if( 0U != f_prefixString.length() )
   {
      output += ( f_prefixString + " >>  " + f_inputString );
   }
   else
   {
      output += f_inputString;
   }

   return /*std::move(*/ output /*)*/;
}

LogContextID Logger::getTraceContext( std::string const&, bool )
{
   return 0U;
}

std::string& operator+=( std::string& f_string, LogLevel const& f_logLevel )
{
   static std::string errorReturnString { "???" };

   static std::map<LogLevel, std::string> translateTable
   {
      { LogLevel::Fatal, "FAT" },
      { LogLevel::Error, "ERR" },
      { LogLevel::Warning, "WRN" },
      { LogLevel::Minimal, "MIN" },
      { LogLevel::Info1, "INF1" },
      { LogLevel::Info2, "INF2" },
      { LogLevel::Info3, "INF3" },
      { LogLevel::Info4, "INF4" },
      { LogLevel::Info, "INF5" },
      { LogLevel::Debug1, "VRB1" },
      { LogLevel::Debug2, "VRB2" },
      { LogLevel::Debug3, "VRB3" },
      { LogLevel::Debug4, "VRB4" },
      { LogLevel::Debug, "VRB5" }
   };

   if( translateTable.end() != translateTable.find( f_logLevel ) )
   {
      f_string += translateTable[f_logLevel];
   }
   else
   {
      f_string += errorReturnString;
   }

   return f_string;
}

ScopeLog::ScopeLog( std::string const f_data )
   : m_logData( f_data )
{
   DIA_TRACE_LAMBDA( LogLevel::Debug, ">>>> %s", f_data.c_str() );
}

ScopeLog::ScopeLog( std::string const f_data, bool const /*f_useLevelMin*/ )
   : m_logData( f_data )
{
   DIA_TRACE_LAMBDA( LogLevel::Debug, ">>>> %s", f_data.c_str() );
}

ScopeLog::ScopeLog( std::string const f_data, LogLevel /*f_level*/, uint16_t /*f_ctxtId */ )
   : m_logData( f_data )
{
   DIA_TRACE_LAMBDA( LogLevel::Debug, ">>>> %s", f_data.c_str() );
}

ScopeLog::~ScopeLog() noexcept
{
   DIA_TRACE_LAMBDA( LogLevel::Debug, "<<<< %s", m_logData.c_str() );
}

// implementation of getTraceContext() to be used in namespace 'ukernel'
DIA_IMPL_TRACE_CONTEXT( "ukernel" )

} // namespace ukernel

// implementation of getTraceContext() to be used in namespace 'dia'
DIA_IMPL_TRACE_CONTEXT( "dia" )

} // namespace dia

// implementation of getTraceContext() to be used in global scope
dia::ukernel::LogContextID getTraceContext()
{
   return 1U;
}
