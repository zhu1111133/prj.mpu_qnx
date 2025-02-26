//! @copyright 2023-2024 ETAS GmbH. All rights reserved.

#include <dia_core.h>
#include "dia_AdapterLogger.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <string>
#include <sstream>
#include "Ukernel/dia_AdapterLoggerDelegetee.h"
namespace dia {

namespace ukernel {

std::string AdapterLogger::getTimestamp() const
{
   std::chrono::time_point<std::chrono::system_clock> currentTime { std::chrono::system_clock::now() };
   std::time_t                                        currentPointOfTime { std::chrono::system_clock::to_time_t( currentTime ) };

   std::ostringstream returnStream;

   returnStream << std::put_time( std::gmtime( &currentPointOfTime ), "%FT%TZ" );

   return returnStream.str();
}

void AdapterLogger::getFormatSpecifiers( std::list<LogFormatSpecifier>& formatSpec, std::string& separator ) const
{
   formatSpec.clear();
   formatSpec.push_back( LogFormatSpecifier::TIMESTAMP );
   formatSpec.push_back( LogFormatSpecifier::APPNAME );
   formatSpec.push_back( LogFormatSpecifier::CONTEXTNAME );
   formatSpec.push_back( LogFormatSpecifier::LEVEL );
   formatSpec.push_back( LogFormatSpecifier::THREADID );
   formatSpec.push_back( LogFormatSpecifier::PAYLOAD );

   separator = ":";
}

// ------------------------------------------------------------------------------------------------

void AdapterLogger::logTraceBase( LogLevel /*f_level*/, std::string const& /*f_str*/, LogContextID /*f_ctxtId*/ ) const noexcept
{
}

// ------------------------------------------------------------------------------------------------

void AdapterLogger::logFatalBase( std::string const& ) const noexcept
{
}

// ------------------------------------------------------------------------------------------------

void AdapterLogger::logErrorBase( std::string const& ) const noexcept
{
}

// ------------------------------------------------------------------------------------------------

void AdapterLogger::logWarningBase( std::string const& ) const noexcept
{
}

// ------------------------------------------------------------------------------------------------

void AdapterLogger::logMinimalBase( std::string const& ) const noexcept
{
}

// ------------------------------------------------------------------------------------------------

void AdapterLogger::logInfoBase( std::string const& ) const noexcept
{
}

// ------------------------------------------------------------------------------------------------

void AdapterLogger::logDebugBase( std::string const& ) const noexcept
{
}

bool AdapterLogger::getLogTimestamp() const
{
   return AdapterLoggerMock::GetDelegatee().getLogTimestamp();
}

void AdapterLogger::setLog2StdOut( const bool f_value ) noexcept
{
   (void) f_value;
}

void AdapterLogger::logToOutput( const LogLevel f_level, std::string const& f_str ) const noexcept
{
   (void) f_level;
   (void) f_str;
}

void AdapterLogger::setLog2File( const bool f_value, const char f_filepath[] ) noexcept
{
   (void) f_value;
   (void) f_filepath;
}

void AdapterLogger::setLogTimestamp( const bool f_value )
{
   (void) f_value;
}

void AdapterLogger::log2File( const LogLevel f_level, const std::string& f_str ) const noexcept
{
   (void) f_level;
   (void) f_str;
}

void AdapterLogger::log2StdOut( const LogLevel f_level, const std::string& f_str ) const noexcept
{
   (void) f_level;
   (void) f_str;
}

void AdapterLogger::logInfoBaseCtxt( std::string const&, LogContextID ) const noexcept
{
}

void AdapterLogger::logErrorBaseCtxt( std::string const&, LogContextID ) const noexcept
{
}

} // namespace ukernel

} // namespace dia
