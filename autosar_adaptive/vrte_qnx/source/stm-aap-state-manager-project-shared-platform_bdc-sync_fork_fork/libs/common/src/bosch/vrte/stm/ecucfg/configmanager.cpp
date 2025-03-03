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
/// @file      libs/common/src/bosch/vrte/stm/ecucfg/configmanager.cpp
/// @brief     State Management subcomponent ConfigManager, main class
///            (Implementation)
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT CFG

#include "bosch/vrte/stm/ecucfg/configmanager.hpp"
#include "bosch/vrte/stm/logging.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace ecucfg
{

CConfigManager::CConfigManager()
    : CIConfigManager()
{
    static_cast<void>(LOG_DEBUG());
}

}  // namespace ecucfg
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
