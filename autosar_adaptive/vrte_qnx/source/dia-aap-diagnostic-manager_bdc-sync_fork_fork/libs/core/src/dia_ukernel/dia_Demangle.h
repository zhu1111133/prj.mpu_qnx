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
#ifndef DIA_UCORE_DEMANGLE_H_INCLUDED
#define DIA_UCORE_DEMANGLE_H_INCLUDED
// project headers

// 3rd library headers

// C++ standard library headers
#include <string>
#include <typeinfo>


namespace dia {

namespace ukernel {

std::string demangleTypeName( char const* f_name );

} // namespace ukernel

} // namespace dia
#endif
