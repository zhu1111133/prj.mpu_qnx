/*!
 * \file
 *
 * \brief
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2018-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_TYPES_H_INCLUDED
#define DIA_UCORE_TYPES_H_INCLUDED
// project headers

// 3rd library headers

// C++ standard library headers
#include <cstdint>

// Typedefs which will be used also in the included files
namespace dia {

using UID         = uint32_t;
using IID         = uint32_t;
using PROPID      = uint32_t;
using tDiaResult  = uint32_t;
using tArgsType   = intptr_t;
using tCookieType = intptr_t;
using CLASSID     = uint32_t;

using t_voidFP = void ( * ) ();

} // namespace dia
#endif // DIA_UCORE_TYPES_H_INCLUDED
