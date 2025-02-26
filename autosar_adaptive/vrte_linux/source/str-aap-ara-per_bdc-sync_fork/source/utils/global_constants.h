/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UTILS_GLOBAL_CONSTANTS_H
#define UTILS_GLOBAL_CONSTANTS_H

#include <cstdint>

namespace utils
{

class GlobalConstants
{
public:
    static constexpr uint32_t driverBlockSize = 4096U;
};

}  // namespace utils

#endif  // UTILS_GLOBAL_CONSTANTS_H
