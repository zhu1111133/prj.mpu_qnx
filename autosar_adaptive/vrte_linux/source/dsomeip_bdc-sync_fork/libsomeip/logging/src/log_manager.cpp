//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2021-2022 by DENSO CORPORATION. All rights reserved.
//
// This file is property of DENSO CORPORATION. Any unauthorized copy, use or
// distribution is an offensive act against international law and may be
// prosecuted under federal law. Its content is company confidential.
//=============================================================================

/**
 * \file
 */

#include "log_manager.h"

#include <sstream>

namespace ara
{
namespace com
{
namespace someip
{

/**
 * \brief Stops usage of ara::log
 *
 */
void log_manager::stop()
{
    m_pLogger = nullptr;
    m_stopped = true;
}

/**
 * \brief Gets the instance of ara::log::Logger
 *
 * \return ara::log::Logger* ara::log::Logger instance
 */
ara::log::Logger* log_manager::get_logger()
{
    if (!m_stopped)
    {
        if (m_pLogger == nullptr)
        {
            init();
        }
    }
    else
    {
        m_pLogger = nullptr;
    }
    return m_pLogger;
}

/**
 * \brief Initializes ara::log::Logger
 *
 */
void log_manager::init()
{
    if (!m_stopped && (m_pLogger == nullptr))
    {
        ara::core::StringView pSom          = "pSOM";
        ara::core::StringView someip_logger = "SOMEIP Library Context";
        m_pLogger                           = &(ara::log::CreateLogger(pSom, someip_logger));
    }
}

ara::core::String log_manager::getBaseFilename(const ara::core::String& f_fullpath)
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

} // namespace someip
} // namespace com
} // namespace ara
