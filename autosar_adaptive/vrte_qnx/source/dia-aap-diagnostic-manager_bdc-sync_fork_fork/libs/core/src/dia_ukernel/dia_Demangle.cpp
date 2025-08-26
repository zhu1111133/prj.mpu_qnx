/*!
 * \file
 *
 * \brief      demangle string from type_info
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2023 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
// project headers
#include "dia_Demangle.h"

// 3rd library headers

// C++ standard library headers
#include <string>
#include <typeinfo>
#ifdef __GNUG__
#include <cstdlib>
#include <memory>
#include <cxxabi.h>
#endif

namespace dia {

namespace ukernel {

#ifdef __GNUG__
std::string demangleTypeName( char const* f_name )
{
   int status { -1 };

   std::unique_ptr<char, void ( * ) ( void* )> res {
      abi::__cxa_demangle( f_name, NULL, NULL, &status ),
      std::free
   };

   return ( status == 0 ) ? res.get() : f_name;
}
#else
// simple return unchanged f_name if not compiling with g++
std::string demangleTypeName( char const* f_name )
{
   return f_name;
}
#endif

} // namespace ukernel

} // namespace dia
