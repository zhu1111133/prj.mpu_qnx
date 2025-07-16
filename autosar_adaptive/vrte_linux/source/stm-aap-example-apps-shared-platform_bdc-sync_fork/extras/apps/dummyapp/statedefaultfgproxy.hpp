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
/// @file      statedefaultfg.hpp
/// @brief
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//=============================================================================

#include "ara/sm/default_fg/triggerinout_statedefaultfg_proxy.h"

#include "filewatcher.hpp"

#include <memory>
#include <string>

struct StateDefaultFgProxy
{
    using proxy_t    = ara::sm::default_fg::proxy::TriggerInOut_StateDefaultFGProxy;
    using trigger_t  = ara::sm::FunctionGroupStateType;
    using notifier_t = ara::sm::FunctionGroupStateResultType;

    StateDefaultFgProxy(const std::string& f_name, const std::string& f_fwSetPath, const std::string& f_fwGetPath);
    ~StateDefaultFgProxy();

    std::unique_ptr<proxy_t> m_proxy;
    std::string              m_name;
    CFileWatcher             m_fwSet;
    CFileWatcher             m_fwGet;
};
