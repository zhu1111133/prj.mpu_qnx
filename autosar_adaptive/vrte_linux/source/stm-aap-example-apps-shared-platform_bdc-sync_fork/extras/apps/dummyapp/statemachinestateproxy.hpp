//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by Robert Bosch GmbH. All rights reserved.
//
// This file is property of Robert Bosch GmbH. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================
//
/// @file      statemachinestateproxy.hpp
/// @brief
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//=============================================================================

#include "ara/sm/machine_state/triggerinout_statemachinestate_proxy.h"

#include "filewatcher.hpp"

#include <memory>
#include <string>

struct StateMachineStateProxy
{
    using proxy_t    = ara::sm::machine_state::proxy::TriggerInOut_StateMachineStateProxy;
    using trigger_t  = ara::sm::FunctionGroupStateType;
    using notifier_t = ara::sm::FunctionGroupStateResultType;

    StateMachineStateProxy(const std::string& f_name, const std::string& f_fwSetPath, const std::string& f_fwGetPath);
    ~StateMachineStateProxy();

    std::unique_ptr<proxy_t> m_proxy;
    std::string              m_name;
    CFileWatcher             m_fwSet;
    CFileWatcher             m_fwGet;
};
