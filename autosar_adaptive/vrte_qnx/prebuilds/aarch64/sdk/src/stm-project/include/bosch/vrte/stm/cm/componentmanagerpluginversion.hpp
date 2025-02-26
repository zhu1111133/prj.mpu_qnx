//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2018-2024 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      include/bosch/vrte/stm/cm/componentmanagerpluginversion.hpp
/// @brief     Componenent Manager plugin version
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_CM_COMPONENTMANAGERPLUGINVERSION_HPP_INCLUDED
#define BOSCH_VRTE_STM_CM_COMPONENTMANAGERPLUGINVERSION_HPP_INCLUDED

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace cm
{

// PLUGIN_VERSION has to be increased as soon as the plugin will be incompatible,
// e.g. enums have changed. Plugins (e.g. FSM) and ComponentManager only work together,
// if these versions match.
// This can be used to invalidate old plugins or to prevent that new plugins are used
// with old StM versions.
constexpr uint32_t PLUGIN_VERSION = 3;

}  // namespace cm
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_CM_COMPONENTMANAGERPLUGINVERSION_HPP_INCLUDED
