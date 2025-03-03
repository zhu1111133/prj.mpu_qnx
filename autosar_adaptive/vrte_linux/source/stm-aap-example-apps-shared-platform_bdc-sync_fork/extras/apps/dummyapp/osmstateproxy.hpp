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
/// @file      osmstateproxy.hpp
/// @brief
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//=============================================================================

#include "ara/sm/triggerout_osmstate_proxy.h"

#include "filewatcher.hpp"

#include <memory>
#include <string>

struct OsmStateProxy
{
    using proxy_t    = ara::sm::proxy::TriggerOut_OsmStateProxy;
    using notifier_t = ara::sm::OsmStateType;

    OsmStateProxy(const std::string& f_name, const std::string& f_fwPath);
    ~OsmStateProxy();

    std::unique_ptr<proxy_t> m_proxy;
    std::string              m_name;
    CFileWatcher             m_fileWatcher;
};
