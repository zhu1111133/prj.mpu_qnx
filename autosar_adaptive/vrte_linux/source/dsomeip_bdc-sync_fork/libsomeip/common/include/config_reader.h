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

#ifndef SOMEIP_CONFIGURATION_READER_H
#define SOMEIP_CONFIGURATION_READER_H

#include "config_types.h"
// #include "config_validator.h"
#include "enumeration_types.h"
// #include "log_manager.h"

// #include "config/JsonStore.h"

#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <string>

namespace ara
{
namespace com
{
namespace someip
{
class config_reader
{
    // Member Variables

public:
    /* RULECHECKER_comment(1, 1, check_expensive_to_copy_in_parameter, "since this is a copy of the pointer, not the value", true) */
    config_reader(std::shared_ptr<someip_config_s> aa_config_local, std::shared_ptr<someip_config_s> sd_config_local);
    ~config_reader()
    {
    }
    // rule of five
    config_reader()                                = delete;
    config_reader(const config_reader&)            = delete;
    config_reader(config_reader&&)                 = delete;
    config_reader& operator=(const config_reader&) = delete;
    config_reader& operator=(config_reader&&)      = delete;

    bool load_config_file(e_config_app& p_config_type, const ara::core::String& p_file_path);

private:
    void Open(ara::core::StringView configPath) noexcept;
    void Parse(e_config_app& config_type) noexcept;
    void DumpConfig() noexcept;

    std::shared_ptr<someip_config_s> m_aa_config;
    std::shared_ptr<someip_config_s> m_sd_config;
    bool m_error_exists;

    std::ifstream _strm{};
    bool _parsed = false;
};

} // namespace someip
} // namespace com
} // namespace ara
#endif
