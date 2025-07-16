/*!
 * \file
 *
 * \brief      Adapter to replace uCore Trace Logger with ARA::Log
 *
 * \details    Adapter overrides uCore Trace Logger implementation.
 *             By loading this adapter the trace will be use ARA::Log as logger.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreadapter_trace_aralog
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_AdapterLoggerAraLog.h"

namespace dia {

AdapterLoggerAraLog::AdapterLoggerAraLog( const std::string& name )
   : AdapterLogger( name )
{
   // add the logger to our map (we can handle different loggers for different contexts)
   m_diaLogger.insert( std::pair<std::string, ara::log::Logger&>( "ALL", ara::log::CreateLogger( DIA_C_STR_LOG_APP_ID,
                                                                                                 DIA_C_STR_LOG_CONTEXT_ALL ) ) );
}

// Define the output Log string
void AdapterLoggerAraLog::getFormatSpecifiers( std::list<ukernel::LogFormatSpecifier>& formatSpec, std::string& separator ) const
{
   formatSpec.clear();
   //formatSpec.push_back(ukernel::LogFormatSpecifier::TIMESTAMP);
   formatSpec.push_back( ukernel::LogFormatSpecifier::APPNAME );
   formatSpec.push_back( ukernel::LogFormatSpecifier::CONTEXTNAME );
   //formatSpec.push_back(ukernel::LogFormatSpecifier::LEVEL);
   formatSpec.push_back( ukernel::LogFormatSpecifier::THREADID );
   formatSpec.push_back( ukernel::LogFormatSpecifier::PAYLOAD );

   separator = ":";
}

// Get ARA Logger
ara::log::Logger& AdapterLoggerAraLog::getLogContext( std::string ctxId ) const
{
   auto lIterdiaLogger = m_diaLogger.find( ctxId );

   if( m_diaLogger.end() != lIterdiaLogger )
   {
      return lIterdiaLogger->second;
   }

   return ara::log::CreateLogger( DIA_C_STR_LOG_APP_ID, DIA_C_STR_LOG_CONTEXT_ALL );
}

//
// Logging Methods
//

void AdapterLoggerAraLog::logError( const std::string& str ) const noexcept
{
   ara::log::LogStream logStream( getLogContext( "ALL" ).LogError() );

   logStream << str;
   logStream.Flush();
}

void AdapterLoggerAraLog::logWarning( const std::string& str ) const noexcept
{
   ara::log::LogStream logStream( getLogContext( "ALL" ).LogWarn() );

   logStream << str;
   logStream.Flush();
}

void AdapterLoggerAraLog::logMinimal( const std::string& str ) const noexcept
{
   ara::log::LogStream logStream( getLogContext( "ALL" ).LogInfo() );

   logStream << str;
   logStream.Flush();
}

void AdapterLoggerAraLog::logInfo( const std::string& str ) const noexcept
{
   ara::log::LogStream logStream( getLogContext( "ALL" ).LogDebug() );

   logStream << str;
   logStream.Flush();
}

void AdapterLoggerAraLog::logDebug( const std::string& str ) const noexcept
{
   ara::log::LogStream logStream( getLogContext( "ALL" ).LogVerbose() );

   logStream << str;
   logStream.Flush();
}

} // namespace dia
