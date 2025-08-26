/*!
 * \file
 *
 * \brief      Adapter to replace uCore Trace Logger
 *
 * \details    Adapter overrides uCore Trace Logger implementation.
 *             Can be used to customize the trace/logger output to fit your needs.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreadapter_trace
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#include "dia_AdapterLoggerCustom.h"

namespace dia {

namespace coreadapter_trace {

void AdapterLoggerCustom::logFatal( std::string const& f_Str ) const noexcept
{
   (void) ::printf( "STDOUT: %s\n", f_Str.c_str() );
}

void AdapterLoggerCustom::logError( std::string const& f_Str ) const noexcept
{
   (void) ::printf( "STDOUT: %s\n", f_Str.c_str() );
}

void AdapterLoggerCustom::logWarning( std::string const& f_Str ) const noexcept
{
   (void) ::printf( "STDOUT: %s\n", f_Str.c_str() );
}

void AdapterLoggerCustom::logMinimal( std::string const& f_Str ) const noexcept
{
   (void) ::printf( "STDOUT: %s\n", f_Str.c_str() );
}

void AdapterLoggerCustom::logInfo( std::string const& f_Str ) const noexcept
{
   (void) ::printf( "STDOUT: %s\n", f_Str.c_str() );
}

void AdapterLoggerCustom::logDebug( std::string const& f_Str ) const noexcept
{
   (void) ::printf( "STDOUT: %s\n", f_Str.c_str() );
}

} // namespace coreadapter_trace

} // namespace dia
