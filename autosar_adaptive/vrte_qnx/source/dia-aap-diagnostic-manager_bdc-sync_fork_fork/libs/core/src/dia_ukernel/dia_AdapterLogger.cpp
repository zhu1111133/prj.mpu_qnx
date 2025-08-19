/*!
 * \file
 *
 * \brief      uKernel Adapter for Logging / Trace
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2019-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include <dia_core.h>
#include <dia_AdapterLogger.h>
#include <dia_utilities.h>

// 3rd library headers

// C++ standard library headers
#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <string>
#include <sstream>


namespace dia {

namespace ukernel {

// ------------------------------------------------------------------------------------------------

std::string AdapterLogger::getTimestamp() const
{
   return utils::ConvertTime();
}

// ------------------------------------------------------------------------------------------------

void AdapterLogger::getFormatSpecifiers( std::list<LogFormatSpecifier>& f_formatSpec, std::string& f_separator ) const
{
   f_formatSpec.clear();
   f_formatSpec.push_back( LogFormatSpecifier::TIMESTAMP );
   f_formatSpec.push_back( LogFormatSpecifier::APPNAME );
   f_formatSpec.push_back( LogFormatSpecifier::CONTEXTNAME );
   f_formatSpec.push_back( LogFormatSpecifier::LEVEL );
   f_formatSpec.push_back( LogFormatSpecifier::THREADID );
   f_formatSpec.push_back( LogFormatSpecifier::PAYLOAD );

   f_separator = ":";
}

// ------------------------------------------------------------------------------------------------

void AdapterLogger::logTraceBase( LogLevel f_level, std::string const& f_str, LogContextID f_ctxtId ) const noexcept
{
   switch( f_level )
   {
      case LogLevel::Fatal:
         logFatalCtxt( f_str, f_ctxtId );
         break;

      case LogLevel::Error:
         logErrorCtxt( f_str, f_ctxtId );
         break;

      case LogLevel::Warning:
         logWarningCtxt( f_str, f_ctxtId );
         break;

      case LogLevel::Minimal:
         logMinimalCtxt( f_str, f_ctxtId );
         break;

      case LogLevel::Info1:
      case LogLevel::Info2:
      case LogLevel::Info3:
      case LogLevel::Info4:
      case LogLevel::Info:
         logInfoCtxt( f_str, f_ctxtId );
         break;

      case LogLevel::Debug1:
      case LogLevel::Debug2:
      case LogLevel::Debug3:
      case LogLevel::Debug4:
      case LogLevel::Debug:
         logDebugCtxt( f_str, f_ctxtId );
         break;

      default:
         break;
   }

   logToOutput( f_level, f_str );
}

//-----------------------------------------------------------------------------

void AdapterLogger::logFatalBase( std::string const& f_str ) const noexcept
{
   logFatal( f_str );
   logToOutput( LogLevel::Fatal, f_str );
}

//-----------------------------------------------------------------------------

void AdapterLogger::logFatalBaseCtxt( std::string const& f_str, LogContextID f_ctxtId ) const noexcept
{
   logFatalCtxt( f_str, f_ctxtId );
   logToOutput( LogLevel::Fatal, f_str );
}

//-----------------------------------------------------------------------------

void AdapterLogger::logErrorBase( std::string const& f_str ) const noexcept
{
   logError( f_str );
   logToOutput( LogLevel::Error, f_str );
}

//-----------------------------------------------------------------------------

void AdapterLogger::logErrorBaseCtxt( std::string const& f_str, LogContextID f_ctxtId ) const noexcept
{
   logErrorCtxt( f_str, f_ctxtId );
   logToOutput( LogLevel::Error, f_str );
}

//-----------------------------------------------------------------------------

void AdapterLogger::logWarningBase( std::string const& f_str ) const noexcept
{
   logWarning( f_str );
   logToOutput( LogLevel::Warning, f_str );
}

//-----------------------------------------------------------------------------

void AdapterLogger::logWarningBaseCtxt( std::string const& f_str, LogContextID f_ctxtId ) const noexcept
{
   logWarningCtxt( f_str, f_ctxtId );
   logToOutput( LogLevel::Warning, f_str );
}

//-----------------------------------------------------------------------------

void AdapterLogger::logMinimalBase( std::string const& f_str ) const noexcept
{
   logMinimal( f_str );
   logToOutput( LogLevel::Minimal, f_str );
}

//-----------------------------------------------------------------------------

void AdapterLogger::logMinimalBaseCtxt( std::string const& f_str, LogContextID f_ctxtId ) const noexcept
{
   logMinimalCtxt( f_str, f_ctxtId );
   logToOutput( LogLevel::Minimal, f_str );
}

//-----------------------------------------------------------------------------

void AdapterLogger::logInfoBase( std::string const& f_str ) const noexcept
{
   logInfo( f_str );
   logToOutput( LogLevel::Info, f_str );
}

//-----------------------------------------------------------------------------

void AdapterLogger::logInfoBaseCtxt( std::string const& f_str, LogContextID f_ctxtId ) const noexcept
{
   logInfoCtxt( f_str, f_ctxtId );
   logToOutput( LogLevel::Info, f_str );
}

//-----------------------------------------------------------------------------

void AdapterLogger::logDebugBase( std::string const& f_str ) const noexcept
{
   logDebug( f_str );
   logToOutput( LogLevel::Debug, f_str );
}

//-----------------------------------------------------------------------------

void AdapterLogger::logDebugBaseCtxt( std::string const& f_str, LogContextID f_ctxtId ) const noexcept
{
   logDebugCtxt( f_str, f_ctxtId );
   logToOutput( LogLevel::Debug, f_str );
}

//-----------------------------------------------------------------------------

void AdapterLogger::setLog2File( bool const f_value, char const f_filepath[] ) noexcept
{
   m_log2File = f_value;

   if( m_log2File && !m_fileStream.is_open() )
   {
      m_fileStream.open( f_filepath, std::ofstream::app );
   }
   else if( !m_log2File && m_fileStream.is_open() )
   {
      m_fileStream.close();
   }
}

// ------------------------------------------------------------------------------------------------

void AdapterLogger::setLog2StdOut( bool const f_value ) noexcept
{
   m_log2StdOut = f_value;
}

// ------------------------------------------------------------------------------------------------

void AdapterLogger::logToOutput( LogLevel const f_level, std::string const& f_str ) const noexcept
{
   if( m_log2File )
   {
      log2File( f_level, f_str );
   }

   if( m_log2StdOut )
   {
      log2StdOut( f_level, f_str );
   }
}

// ------------------------------------------------------------------------------------------------

void AdapterLogger::log2File( LogLevel const f_level, std::string const& f_str ) const noexcept
{
   std::lock_guard<std::mutex> guard( m_mutex );

   if( m_fileStream.is_open() )
   {
      m_fileStream << getLogLevelString( f_level ) << f_str << std::endl;
   }
}

// ------------------------------------------------------------------------------------------------

void AdapterLogger::log2StdOut( LogLevel const f_level, std::string const& f_str ) const noexcept
{
   (void) ::printf( "%s %s\n", getLogLevelString( f_level ), f_str.c_str() );
   (void) ::fflush( stdout );
}

// ------------------------------------------------------------------------------------------------

void AdapterLogger::setLogTimestamp( bool const f_value )
{
   m_logTimestamp = f_value;
}

// ------------------------------------------------------------------------------------------------

bool AdapterLogger::getLogTimestamp() const
{
   return m_logTimestamp;
}

// ------------------------------------------------------------------------------------------------

const char* AdapterLogger::getLogLevelString( LogLevel const f_level ) const noexcept
{
   const char* retVal_p = "[---] ";

   switch( f_level )
   {
      case LogLevel::Fatal:
         retVal_p = "[FAT] ";
         break;

      case LogLevel::Error:
         retVal_p = "[ERR] ";
         break;

      case LogLevel::Warning:
         retVal_p = "[WRN] ";
         break;

      case LogLevel::Minimal:
         retVal_p = "[MIN] ";
         break;

      case LogLevel::Info1:
         retVal_p = "[INF1] ";
         break;

      case LogLevel::Info2:
         retVal_p = "[INF2] ";
         break;

      case LogLevel::Info3:
         retVal_p = "[INF3] ";
         break;

      case LogLevel::Info4:
         retVal_p = "[INF4] ";
         break;

      case LogLevel::Info:
         retVal_p = "[INF5] ";
         break;

      case LogLevel::Debug1:
         retVal_p = "[DBG1] ";
         break;

      case LogLevel::Debug2:
         retVal_p = "[DBG2] ";
         break;

      case LogLevel::Debug3:
         retVal_p = "[DBG3] ";
         break;

      case LogLevel::Debug4:
         retVal_p = "[DBG4] ";
         break;

      case LogLevel::Debug:
         retVal_p = "[DBG5] ";
         break;

      default:
         break;
   }

   return retVal_p;
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia

