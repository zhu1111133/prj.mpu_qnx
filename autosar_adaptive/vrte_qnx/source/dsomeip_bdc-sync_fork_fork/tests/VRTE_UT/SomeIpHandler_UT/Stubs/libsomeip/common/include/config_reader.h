#ifndef SOMEIP_CONFIGURATION_READER_H
#define SOMEIP_CONFIGURATION_READER_H

#include "config_types.h"
#include "config_validator.h"
#include "enumeration_types.h"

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
public:
    config_reader(std::shared_ptr<someip_config_s> aa_config_local, std::shared_ptr<someip_config_s> sd_config_local);
    ~config_reader();

    bool load_config_file(e_config_app& p_config_type, const ara::core::String& p_file_path);
};

} // namespace someip
} // namespace com
} // namespace ara
#endif