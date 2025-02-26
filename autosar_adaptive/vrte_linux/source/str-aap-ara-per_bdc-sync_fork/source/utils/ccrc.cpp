/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "utils/ccrc.h"

#include "utils/chrono_measurement.h"
#include "vrte_crc_lib/Crc.h"

#include "ara/core/vector.h"

#include <cstring>

namespace utils
{

ara::core::Result<uint64_t>
CCrcJ1850::calc(const uint8_t* data, uint32_t length, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;
    uint64_t crc = Crc_CalculateCRC8(data, length, static_cast<uint8_t>(init), first);
    return ara::core::Result<uint64_t>::FromValue(crc);
}

ara::core::Result<uint64_t>
CCrcJ1850::calc(const ara::core::String& data, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;

    ara::core::Vector<uint8_t> buffer(data.length());
    static_cast<void>(memcpy(buffer.data(), data.c_str(), data.length()));

    uint64_t crc = Crc_CalculateCRC8(
        buffer.data(), static_cast<uint32_t>(data.length()), static_cast<uint8_t>(init), first);
    return ara::core::Result<uint64_t>::FromValue(crc);
}

ara::core::Result<uint64_t>
CCrc8H2F::calc(const uint8_t* data, uint32_t length, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;
    uint64_t crc = Crc_CalculateCRC8H2F(data, length, static_cast<uint8_t>(init), first);
    return ara::core::Result<uint64_t>::FromValue(crc);
}

ara::core::Result<uint64_t>
CCrc8H2F::calc(const ara::core::String& data, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;

    ara::core::Vector<uint8_t> buffer(data.length());
    static_cast<void>(memcpy(buffer.data(), data.c_str(), data.length()));

    uint64_t crc = Crc_CalculateCRC8H2F(
        buffer.data(), static_cast<uint32_t>(data.length()), static_cast<uint8_t>(init), first);
    return ara::core::Result<uint64_t>::FromValue(crc);
}

ara::core::Result<uint64_t>
CCrcCCITFalse::calc(const uint8_t* data, uint32_t length, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;
    uint64_t crc = Crc_CalculateCRC16(data, length, static_cast<uint16_t>(init), first);
    return ara::core::Result<uint64_t>::FromValue(crc);
}

ara::core::Result<uint64_t>
CCrcCCITFalse::calc(const ara::core::String& data, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;

    ara::core::Vector<uint8_t> buffer(data.length());
    static_cast<void>(memcpy(buffer.data(), data.c_str(), data.length()));

    uint64_t crc = Crc_CalculateCRC16(
        buffer.data(), static_cast<uint32_t>(data.length()), static_cast<uint16_t>(init), first);
    return ara::core::Result<uint64_t>::FromValue(crc);
}

ara::core::Result<uint64_t>
CCrcEthernet::calc(const uint8_t* data, uint32_t length, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;
    uint64_t crc = Crc_CalculateCRC32(data, length, static_cast<uint32_t>(init), first);
    return ara::core::Result<uint64_t>::FromValue(crc);
}

ara::core::Result<uint64_t>
CCrcEthernet::calc(const ara::core::String& data, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;

    ara::core::Vector<uint8_t> buffer(data.length());
    static_cast<void>(memcpy(buffer.data(), data.c_str(), data.length()));

    uint64_t crc = Crc_CalculateCRC32(
        buffer.data(), static_cast<uint32_t>(data.length()), static_cast<uint32_t>(init), first);
    return ara::core::Result<uint64_t>::FromValue(crc);
}

ara::core::Result<uint64_t>
CCrc32P4::calc(const uint8_t* data, uint32_t length, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;
    uint64_t crc = Crc_CalculateCRC32P4(data, length, static_cast<uint32_t>(init), first);
    return ara::core::Result<uint64_t>::FromValue(crc);
}

ara::core::Result<uint64_t>
CCrc32P4::calc(const ara::core::String& data, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;

    ara::core::Vector<uint8_t> buffer(data.length());
    static_cast<void>(memcpy(buffer.data(), data.c_str(), data.length()));

    uint64_t crc = Crc_CalculateCRC32P4(
        buffer.data(), static_cast<uint32_t>(data.length()), static_cast<uint32_t>(init), first);
    return ara::core::Result<uint64_t>::FromValue(crc);
}

ara::core::Result<uint64_t>
CCrc0x42F0E1EBA9EA3693::calc(const uint8_t* data, uint32_t length, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;
    uint64_t crc = Crc_CalculateCRC64(data, length, init, first);
    return ara::core::Result<uint64_t>::FromValue(crc);
}

ara::core::Result<uint64_t>
CCrc0x42F0E1EBA9EA3693::calc(const ara::core::String& data, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;

    ara::core::Vector<uint8_t> buffer(data.length());
    static_cast<void>(memcpy(buffer.data(), data.c_str(), data.length()));

    uint64_t crc = Crc_CalculateCRC64(buffer.data(), static_cast<uint32_t>(data.length()), init, first);
    return ara::core::Result<uint64_t>::FromValue(crc);
}

}  // namespace utils
