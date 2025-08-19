/*!
 * \file
 *
 * OS-Specific implementation for setting the core affinity to single core.
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_coreplugin_doip_UT
 *
 * \copyright  (c) 2022 Robert Bosch GmbH. All rights reserved.
 */

#ifndef DIA_PLUGIN_DOIP_UT_MOCK_SET_CORE_AFFINITY_H_INCLUDED
#define DIA_PLUGIN_DOIP_UT_MOCK_SET_CORE_AFFINITY_H_INCLUDED
#include <dia_core.h>

namespace dia {

/// Set the core affinity to run only on a single core.
///
/// Will also be inherited to any child threads.
tDiaResult setCoreAffinitySingleCore();

}

#endif // DIA_PLUGIN_DOIP_UT_MOCK_SET_CORE_AFFINITY_H_INCLUDED
