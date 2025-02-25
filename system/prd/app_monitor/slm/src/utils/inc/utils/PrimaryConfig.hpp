#ifndef UTILS_PRIMARYCONFIG_HPP_INCLUDED
#define UTILS_PRIMARYCONFIG_HPP_INCLUDED

#include <stdint.h>

namespace prd
{
namespace utils
{

constexpr const char DEFAULT_CONFIG_PATH[] =  "/etc/system/config/prd/prd.xml";

} /* namespace utils */
} /* namespace prd */

#define LAUNCH_PARAMETER_CRASHED        "crashed"
#define LAUNCH_PARAMETER_CONFIG_PATH    "config-path"

#endif

