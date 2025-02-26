/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#ifndef UTILS_GLOBAL_CONSTANTS_H
#define UTILS_GLOBAL_CONSTANTS_H

#include <cstdint>
#include <ara/core/pmr/safe_memory_resource.h>

namespace utils
{

class GlobalConstants
{
public:
    // Buffer size used for reading/writing via the pipeline
    static constexpr uint32_t DRIVER_BLOCK_SIZE { 4096U };

    // Page size used for memory pool size
    static constexpr uint32_t PAGE_SIZE { 4096U };

    // Size of the meta information of a directory on the filesystem
    static constexpr uint32_t DIR_METADATA_SIZE { 4096U };

    // Limit for recusive functions
    static constexpr uint32_t DIR_RECURSION_LIMIT { 255U };
};

namespace _detail
{

// For details on the calculation look in memory_resource.rst
const std::size_t GLOBAL_MEM_CAP = ::utils::GlobalConstants::PAGE_SIZE * 418U;

class GLOBAL_MEM_TAG
{ };

}  // namespace _details

}  // namespace utils


using GLOBAL_MEM = ara::core::pmr::GlobalSafeMemoryPool<utils::_detail::GLOBAL_MEM_TAG>;

#endif  // UTILS_GLOBAL_CONSTANTS_H
