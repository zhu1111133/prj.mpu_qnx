/*!
 * \file
 *
 * \brief      Plugin State Class
 *
 * \details
 *
 * \component  Diagnostics
 *
 * \ingroup    dia_ucore
 *
 * \copyright  (c) 2020-2022 Robert Bosch GmbH. All rights reserved.
 * \copyright  (c) 2023-2024 Robert Bosch GmbH and ETAS GmbH. All rights reserved.
 */
#ifndef DIA_UCORE_PLUGIN_STATE_H_INCLUDED
#define DIA_UCORE_PLUGIN_STATE_H_INCLUDED
// project headers
#include <dia_core.h>

// 3rd library headers

// C++ standard library headers


namespace dia {

namespace ukernel {

// ----------------------------------------------------------------------------------------------------------------- //

//! Current State of the Plugin. The state will be changed during Setup, install, activate -- deactivate, deinstall and shutdown
//! The order reflects the life cycle states of a Plugin.
//! The order of the enums is important. Please change it with this in mind.
enum class PluginState : uint8_t
{
   Uninitialized = 0U,
   Setup,
   Installed,
   Activated,
   Deactivated,
   Deinstalled
};

// ----------------------------------------------------------------------------------------------------------------- //

} // namespace ukernel

} // namespace dia

#endif // DIA_UCORE_PLUGIN_STATE_H_INCLUDED
