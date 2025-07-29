//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022-2024 by Robert Bosch GmbH
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      extras/plugins/phm/phmrecoveryaction/phmrecoveryactionplugin.cpp
/// @brief     implementation of phmrecoveryaction plugin
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//
//=============================================================================

#define STM_LOG_CONTEXT EH
#include "bosch/vrte/stm/logging.hpp"

#include "phmrecoveryactionplugin.hpp"

#include "ara/phm/recovery_action/InstanceSpecifiers/sern_rb_stm.h"

#include "phmrecoveryaction.hpp"

#ifndef STM_USES_STATIC_LINKING
// define the plugin
// RULECHECKER_comment(1,1,check_definition_duplicate,"false positive - see PWI #29943",false)
STM_PLUGIN(bosch::vrte::stm::eh::CPhmRecoveryActionPlugin)
#endif

namespace bosch
{
namespace vrte
{
namespace stm
{
namespace eh
{

CPhmRecoveryActionPlugin::CPhmRecoveryActionPlugin()
    : CIPlugin()
    , CIPluginExternalInterfaceBase()
    , CPlugin(1,
              "PhmRecoveryAction",
              bosch::vrte::stm::pluginmanager::EPluginType::externalInterfaceDefault,
              bosch::vrte::stm::pluginmanager::EServerPlugin::eh)
    , m_impl(nullptr)
{
}

void CPhmRecoveryActionPlugin::createExternalInterfaces(CIEventHandler&                    f_eh,
                                                        ecucfg::CIConfigManager&           f_ecucfg,
                                                        persistency::CIPersistencyHandler& f_persistency)
{
    static_cast<void>(f_persistency);

    if (!m_impl)
    {
        // because of the wrong generated code. we cannot use "psp_portInstance" directly. We have to reinitialise it
        // again.
        m_impl = stm_make_shared<CPhmRecoveryAction>(ara::phm::recovery_action::rb_stm::rootswcomponentprototype_stm::
                                                         swcomponentprototype_stm_phm::getInstanceSpecifier_PSP_Port(),
                                                     f_eh, f_ecucfg);
    }
}

void CPhmRecoveryActionPlugin::destroyExternalInterfaces()
{
    m_impl.reset();
}

}  // namespace eh
}  // namespace stm
}  // namespace vrte
}  // namespace bosch
