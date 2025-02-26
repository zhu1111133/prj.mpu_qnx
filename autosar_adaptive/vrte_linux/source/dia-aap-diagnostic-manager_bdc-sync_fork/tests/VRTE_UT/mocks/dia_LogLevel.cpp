/*!
 * \file
 *
 * \brief      Mock for Log-Level types
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 *
 */


#include "dia_LogLevel.h"

namespace dia {
namespace ukernel {

bool operator <( const LogLevel lhs , const LogLevel rhs )
{
   return ( static_cast<uint8_t>(lhs) < static_cast<uint8_t>(rhs) );
}

bool operator <= ( const LogLevel lhs , const LogLevel rhs )
{
   return ( static_cast<uint8_t>(lhs) <= static_cast<uint8_t>(rhs) );
}

bool operator > ( const LogLevel lhs , const LogLevel rhs )
{
   return ( static_cast<uint8_t>(lhs) > static_cast<uint8_t>(rhs) );
}

bool operator >= ( const LogLevel lhs , const LogLevel rhs )
{
   return ( static_cast<uint8_t>(lhs) >= static_cast<uint8_t>(rhs) );
}

}
}
