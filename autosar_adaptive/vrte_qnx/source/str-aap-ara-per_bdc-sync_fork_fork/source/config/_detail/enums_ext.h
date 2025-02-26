/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef CONFIG_DETAIL_ENUMS_EXT_H
#define CONFIG_DETAIL_ENUMS_EXT_H

#include "config/enums.h"

namespace config
{
namespace _detail
{
/// @brief Used to report from which part of the configuration a value was parsed.
enum class ParsedFrom
{
    INTERFACE = 0,
    DEPLOYMENT = 1,
    REQUIRED_COM_SPEC = INTERFACE
};

/// @brief Filesystem permissions for storage.
enum class Permissions
{
    NONE = 0,
    READ = 1,
    WRITE = 2,
    READ_WRITE = 3
};

}  // namespace _detail
}  // namespace config

#endif  // CONFIG_DETAIL_ENUMS_EXT_H
