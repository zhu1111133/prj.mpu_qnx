/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "utils/ccrc.h"

namespace utils
{

ara::core::Result<uint64_t>
CCrcJ1850::calc(const uint8_t*, uint32_t, uint64_t, bool)
{
    return ara::core::Result<uint64_t>::FromValue(100U);
}

ara::core::Result<uint64_t>
CCrcJ1850::calc(const utils::pmr::String&, uint64_t, bool)
{
    return ara::core::Result<uint64_t>::FromValue(100U);
}

ara::core::Result<uint64_t>
CCrc8H2F::calc(const uint8_t*, uint32_t, uint64_t, bool)
{
    return ara::core::Result<uint64_t>::FromValue(123U);
}

ara::core::Result<uint64_t>
CCrc8H2F::calc(const utils::pmr::String&, uint64_t, bool)
{
    return ara::core::Result<uint64_t>::FromValue(123U);
}

ara::core::Result<uint64_t>
CCrcCCITFalse::calc(const uint8_t*, uint32_t, uint64_t, bool)
{
    return ara::core::Result<uint64_t>::FromValue(134U);
}

ara::core::Result<uint64_t>
CCrcCCITFalse::calc(const utils::pmr::String&, uint64_t, bool)
{
    return ara::core::Result<uint64_t>::FromValue(134U);
}

ara::core::Result<uint64_t>
CCrcEthernet::calc(const uint8_t*, uint32_t, uint64_t, bool)
{
    return ara::core::Result<uint64_t>::FromValue(145U);
}

ara::core::Result<uint64_t>
CCrcEthernet::calc(const utils::pmr::String&, uint64_t, bool)
{
    return ara::core::Result<uint64_t>::FromValue(145U);
}

ara::core::Result<uint64_t>
CCrc32P4::calc(const uint8_t*, uint32_t, uint64_t, bool)
{
    return ara::core::Result<uint64_t>::FromValue(156U);
}

ara::core::Result<uint64_t>
CCrc32P4::calc(const utils::pmr::String&, uint64_t, bool)
{
    return ara::core::Result<uint64_t>::FromValue(156U);
}

ara::core::Result<uint64_t>
CCrc0x42F0E1EBA9EA3693::calc(const uint8_t*, uint32_t, uint64_t, bool)
{
    return ara::core::Result<uint64_t>::FromValue(167U);
}

ara::core::Result<uint64_t>
CCrc0x42F0E1EBA9EA3693::calc(const utils::pmr::String&, uint64_t, bool)
{
    return ara::core::Result<uint64_t>::FromValue(167U);
}

}  // namespace utils
