/*!
 * \file
 *
 * OS-Specific implementation for setting the core affinity to single core.
 *
 * \component  Diagnostics
 *
 * \ingroup
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef SRC_DIA_SETCOREAFFINITY_H
#define SRC_DIA_SETCOREAFFINITY_H

#include <dia_core.h>

namespace dia {

/// Set the core affinity to run only on a single core.
///
/// Will also be inherited to any child threads.
tDiaResult setCoreAffinitySingleCore()
{
   return DIA_SUCCESS;
}

}

#endif // SRC_DIA_SETCOREAFFINITY_H
