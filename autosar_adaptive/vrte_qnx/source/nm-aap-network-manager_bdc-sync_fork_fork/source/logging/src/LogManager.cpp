//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

#include "LogManager.h"

#include <ara/log/sync.h>

nm::CLogManager nm::s_logManager;

namespace nm
{
ara::log::Logger* CLogManager::getLogger()
{
    if (m_logger_p == nullptr)
    {
        init();
    }
    return m_logger_p;
}

void CLogManager::init()
{
    if (m_logger_p == nullptr)
    {
        ara::core::StringView NM           = "NM";
        ara::core::StringView UdpNm_logger = "UdpNm logger";
        m_logger_p                         = &(ara::log::CreateLogger(NM, UdpNm_logger));
    }
}

ara::core::String CLogManager::getBaseFilename(const ara::core::String& f_fullpath)
{
    ara::core::String basename              = "";
    ara::core::String::size_type last_index = f_fullpath.find_last_of("/");
    if (last_index == ara::core::String::npos)
    {
        basename = f_fullpath;
    }
    else
    {
        basename = f_fullpath.substr(last_index + 1U);
    }
    return basename;
}

void CLogManager::Sync() const
{
    if ((m_logger_p != nullptr) && (m_logger_p->IsEnabled(ara::log::LogLevel::kVerbose)))
    {
        ara::log::Sync();
    }
}

} // namespace nm
