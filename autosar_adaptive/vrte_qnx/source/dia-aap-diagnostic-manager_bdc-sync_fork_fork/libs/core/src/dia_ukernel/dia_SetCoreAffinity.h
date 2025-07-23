/*!
 * \file
 *
 * OS-Specific implementation for setting the core affinity to single core.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_SET_CORE_AFFINITY_H_INCLUDED
#define DIA_UCORE_SET_CORE_AFFINITY_H_INCLUDED
// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

/// Set the core affinity to run only on a single core.
///
/// Will also be inherited to any child threads.
tDiaResult setCoreAffinitySingleCore();

}

#endif // DIA_UCORE_SET_CORE_AFFINITY_H_INCLUDED
