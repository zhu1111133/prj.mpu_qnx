/*!
 * \file
 *
 * \brief      mock for doip-specific types
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2019 Robert Bosch GmbH. All rights reserved.
 */
#include "stdio.h"
#include <stdarg.h>

namespace dia {
namespace doip {

void DoIP_Trace( int priority, const char* string_buffer )
{
   printf( "DoIP_Trace[%i]:%s\n", priority, string_buffer );
}

void DoIP_TraceFormat( int priority, char const* format, ... )
{
   printf( "DoIP_UT[%i]:", priority );
   va_list arglist;

   va_start( arglist, format );
   vprintf( format, arglist );
   printf( "\n" );
}

} // namespace doip
} // namespace dia
