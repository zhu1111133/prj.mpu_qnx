#include "config_reader.h"

#include "../include/config_manager.h"

#include <ara/core/string.h>
#include <errno.h>
#include <stdlib.h>

namespace ara
{
namespace com
{
namespace someip
{

config_reader::config_reader(std::shared_ptr<someip_config_s> aa_config_local,
                             std::shared_ptr<someip_config_s> sd_config_local)
{
}

bool config_reader::load_config_file(e_config_app& p_config_type, const ara::core::String& p_file_path)
{
    bool ret = true;
    return ret;
}

} // namespace someip
} // namespace com
} // namespace ara
