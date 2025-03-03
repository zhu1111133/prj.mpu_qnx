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
/// @file      libs/common/include/bosch/vrte/stm/pluginmanager/idebugplugin.hpp
/// @brief     Interface for debug plugins.
/// @copyright Robert Bosch GmbH 2018-2024
/// @author    VRTE StM Team
//
//=============================================================================

#ifndef BOSCH_VRTE_STM_PLUGINMANAGER_IDEBUGPLUGIN_HPP_INCLUDED
#define BOSCH_VRTE_STM_PLUGINMANAGER_IDEBUGPLUGIN_HPP_INCLUDED

#include "bosch/vrte/stm/pluginmanager/plugin.hpp"

namespace bosch
{
namespace vrte
{
namespace stm
{

namespace eh
{
class CIEventHandler;
}  // namespace eh

namespace cm
{
class CIComponentManager;
}  // namespace cm

namespace fgm
{
class CFunctionGroupManager;
}  // namespace fgm

namespace smm
{
class CStateMachineManager;
}  // namespace smm

namespace pluginmanager
{

/// @brief Debug plugins are optional and get access to all internal components.
class CIDebugPlugin : public virtual CIPlugin
{
public:
    virtual ~CIDebugPlugin() = default;

    /// @brief Start the plugin logic.
    ///
    /// @param f_eh         Reference to EH
    /// @param f_cm         Reference to CM
    /// @param f_fgm        Reference to FGM
    /// @param f_smm        Reference to SMM

    virtual void run(eh::CIEventHandler&         f_eh,
                     cm::CIComponentManager&     f_cm,
                     fgm::CFunctionGroupManager& f_fgm,
                     smm::CStateMachineManager&  f_smm) = 0;

    /// @brief Start the plugin logic
    ///
    /// @param f_eh         Reference to EH
    /// @param f_fgm        Reference to FGM
    /// @param f_smm        Reference to SMM

    virtual void run(eh::CIEventHandler& f_eh, fgm::CFunctionGroupManager& f_fgm, smm::CStateMachineManager& f_smm) = 0;
};

}  // namespace pluginmanager
}  // namespace stm
}  // namespace vrte
}  // namespace bosch

#endif  // BOSCH_VRTE_STM_PLUGINMANAGER_IDEBUGPLUGIN_HPP_INCLUDED
