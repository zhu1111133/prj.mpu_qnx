/*!
 * \file
 *
 * \brief Different supported Log-Level types
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ukernel
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 *
 */
// project headers
#include "dia_LogLevel.h"

// 3rd library headers

// C++ standard library headers



namespace dia {

namespace ukernel {

bool operator <( const LogLevel f_lhs, const LogLevel f_rhs )
{
   return( static_cast<uint8_t>( f_lhs ) < static_cast<uint8_t>( f_rhs ) );
}

bool operator <=( const LogLevel f_lhs, const LogLevel f_rhs )
{
   return( static_cast<uint8_t>( f_lhs ) <= static_cast<uint8_t>( f_rhs ) );
}

bool operator >( const LogLevel f_lhs, const LogLevel f_rhs )
{
   return( static_cast<uint8_t>( f_lhs ) > static_cast<uint8_t>( f_rhs ) );
}

bool operator >=( const LogLevel f_lhs, const LogLevel f_rhs )
{
   return( static_cast<uint8_t>( f_lhs ) >= static_cast<uint8_t>( f_rhs ) );
}

} // namespace ukernel

} // namespace dia
