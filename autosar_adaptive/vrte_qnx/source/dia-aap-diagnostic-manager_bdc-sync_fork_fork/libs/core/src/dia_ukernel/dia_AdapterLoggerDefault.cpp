/*!
 * \file
 *
 * \brief      Default logger implementation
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
#include <dia_AdapterLoggerDefault.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

// ------------------------------------------------------------------------------------------------

void AdapterLoggerDefault::logFatal( std::string const& f_str ) const noexcept
{
   (void) ::printf( "%s\n", f_str.c_str() );
   (void) ::fflush( stdout );
}

// ------------------------------------------------------------------------------------------------

void AdapterLoggerDefault::logError( std::string const& f_str ) const noexcept
{
   (void) ::printf( "%s\n", f_str.c_str() );
   (void) ::fflush( stdout );
}

// ------------------------------------------------------------------------------------------------

void AdapterLoggerDefault::logWarning( std::string const& f_str ) const noexcept
{
   (void) ::printf( "%s\n", f_str.c_str() );
   (void) ::fflush( stdout );
}

// ------------------------------------------------------------------------------------------------

void AdapterLoggerDefault::logMinimal( std::string const& f_str ) const noexcept
{
   (void) ::printf( "%s\n", f_str.c_str() );
   (void) ::fflush( stdout );
}

// ------------------------------------------------------------------------------------------------

void AdapterLoggerDefault::logInfo( std::string const& f_str ) const noexcept
{
   (void) ::printf( "%s\n", f_str.c_str() );
   (void) ::fflush( stdout );
}

void AdapterLoggerDefault::logDebug( std::string const& f_str ) const noexcept
{
   (void) ::printf( "%s\n", f_str.c_str() );
   (void) ::fflush( stdout );
}

// ------------------------------------------------------------------------------------------------

} // namespace ukernel

} // namespace dia
