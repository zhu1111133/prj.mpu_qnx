/// @copyright 2023 Robert Bosch GmbH. All rights reserved.

#ifndef CONFIG_ENUMS_H
#define CONFIG_ENUMS_H

#include <cstdint>

namespace config
{
/// @brief Update strategy applied at storage level.
enum class StorageUpdateStrategy : std::uint8_t
{
    DELETE,
    KEEP_EXISTING
};

/// @brief Update strategy applied at element level.
enum class ElementUpdateStrategy : std::uint8_t
{
    DELETE,
    KEEP_EXISTING,
    OVERWRITE
};

/// @brief Specify at what granularity redundancy is applied on a collection.
enum class RedundancyGranularity : std::uint8_t
{
    NONE,
    STORAGE_LEVEL,
    ELEMENT_LEVEL
};

}  // namespace config

#endif  // CONFIG_ENUMS_H
