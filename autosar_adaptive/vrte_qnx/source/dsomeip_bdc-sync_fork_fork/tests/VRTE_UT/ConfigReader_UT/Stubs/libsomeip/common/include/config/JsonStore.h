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

#ifndef SOMEIP_JSON_STORE_H
#define SOMEIP_JSON_STORE_H

#include "config_types.h"
#include "enumeration_types.h"

#include <json/json_parser_interface.h>

namespace ara
{
namespace com
{
namespace someip
{

// class config_storer;
class JsonStore final : public bosch::vrte::json::JsonStorerInterface
{
public:
    JsonStore(e_config_app config_type, std::shared_ptr<someip_config_s> config){};
    ~JsonStore() override                  = default;
    JsonStore(const JsonStore&)            = delete;
    JsonStore& operator=(const JsonStore&) = delete;
};

} // namespace someip
} // namespace com
} // namespace ara

#endif
