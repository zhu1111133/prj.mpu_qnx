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
/// @file      genericproxy.hpp
/// @brief
/// @copyright Robert Bosch GmbH 2022
/// @author    VRTE StM Team
//=============================================================================

#include "bosch/vrte/sm/triggerin_generic_proxy.h"

#include "filewatcher.hpp"

#include <memory>
#include <string>

struct GenericProxy
{
    using proxy_t   = bosch::vrte::sm::proxy::TriggerIn_GenericProxy;
    using trigger_t = bosch::vrte::sm::GenericStateRequestType;

    GenericProxy(const std::string& f_name, const std::string& f_fwSetOsmPath, const std::string& f_fwSetCmPath);

    std::unique_ptr<proxy_t> m_proxy;
    std::string              m_name;
    CFileWatcher             m_fwSetOsm;
    CFileWatcher             m_fwSetCm;
};
