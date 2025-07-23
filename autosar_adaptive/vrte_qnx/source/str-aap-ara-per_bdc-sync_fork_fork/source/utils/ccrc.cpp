/// @copyright 2021 Robert Bosch GmbH. All rights reserved.

#include "utils/ccrc.h"

#include "utils/chrono_measurement.h"
#include "utils/logging.h"
#include "utils/pmr.h"
#include "utils/serializer.h"
#include "vrte_crc_lib/Crc.h"

#include <ara/per/per_error_domain.h>

#include "ara/core/vector.h"
#include "ara/core/pmr/memory_resource.h"

#include <cstdint>
#include <cstring>
#include <limits>

namespace utils
{
/* RULECHECKER_comment(1, 2, check_max_parameters, "Required by current design.", false) */
ara::core::Result<uint64_t>
CCrcJ1850::calc(const uint8_t* data, uint32_t length, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;

    if (std::numeric_limits<uint8_t>::max() < init)
    {
        ARA_PER_LOG_ERROR() << "Crc calc init value " << std::to_string(init) << " is too high";
        return ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
    }
    uint64_t crc { Crc_CalculateCRC8(data, length, static_cast<uint8_t>(init), first) };
    return ara::core::Result<uint64_t>::FromValue(crc);
}

ara::core::Result<uint64_t>
CCrcJ1850::calc(const utils::pmr::String& data, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;

    if (std::numeric_limits<uint8_t>::max() < init)
    {
        ARA_PER_LOG_ERROR() << "Crc calc init value " << std::to_string(init) << " is too high";
        return ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
    }
    uint64_t dataLength { data.length() };
    if (std::numeric_limits<uint32_t>::max() < dataLength)
    {
        ARA_PER_LOG_ERROR() << "Crc calc data length " << std::to_string(dataLength) << " is too high";
        return ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #62852 () is allowed in cases where the initializer_list constructor is used.
    ara::core::Vector<uint8_t> buffer;
    try
    {
        buffer.resize(dataLength);
    }
    catch(std::bad_alloc&)
    {
        ARA_PER_LOG_ALLOC_FAILED(dataLength, "Resizing ara::core::Vector");
        return ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal);
    }
    static_cast<void>(memcpy(buffer.data(), data.c_str(), dataLength));

    uint64_t crc { Crc_CalculateCRC8(
        buffer.data(), static_cast<uint32_t>(dataLength), static_cast<uint8_t>(init), first) };
    return ara::core::Result<uint64_t>::FromValue(crc);
}
/* RULECHECKER_comment(1, 2, check_max_parameters, "Required by current design.", false) */
ara::core::Result<uint64_t>
CCrc8H2F::calc(const uint8_t* data, uint32_t length, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;

    if (std::numeric_limits<uint8_t>::max() < init)
    {
        ARA_PER_LOG_ERROR() << "Crc calc init value " << std::to_string(init) << " is too high";
        return ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
    }
    uint64_t crc { Crc_CalculateCRC8H2F(data, length, static_cast<uint8_t>(init), first) };
    return ara::core::Result<uint64_t>::FromValue(crc);
}

ara::core::Result<uint64_t>
CCrc8H2F::calc(const utils::pmr::String& data, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;

    if (std::numeric_limits<uint8_t>::max() < init)
    {
        ARA_PER_LOG_ERROR() << "Crc calc init value " << std::to_string(init) << " is too high";
        return ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
    }
    uint64_t dataLength { data.length() };
    if (std::numeric_limits<uint32_t>::max() < dataLength)
    {
        ARA_PER_LOG_ERROR() << "Crc calc data length " << std::to_string(dataLength) << " is too high";
        return ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #62852 () is allowed in cases where the initializer_list constructor is used.
    ara::core::Vector<uint8_t> buffer;
    try
    {
        buffer.resize(dataLength);
    }
    catch(std::bad_alloc&)
    {
        ARA_PER_LOG_ALLOC_FAILED(dataLength, "Resizing ara::core::Vector");
        return ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal);
    }
    static_cast<void>(memcpy(buffer.data(), data.c_str(), dataLength));

    uint64_t crc { Crc_CalculateCRC8H2F(
        buffer.data(), static_cast<uint32_t>(dataLength), static_cast<uint8_t>(init), first) };
    return ara::core::Result<uint64_t>::FromValue(crc);
}
/* RULECHECKER_comment(1, 2, check_max_parameters, "Required by current design.", false) */
ara::core::Result<uint64_t>
CCrcCCITFalse::calc(const uint8_t* data, uint32_t length, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;

    if (std::numeric_limits<uint16_t>::max() < init)
    {
        ARA_PER_LOG_ERROR() << "Crc calc init value " << std::to_string(init) << " is too high";
        return ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
    }
    uint64_t crc { Crc_CalculateCRC16(data, length, static_cast<uint16_t>(init), first) };
    return ara::core::Result<uint64_t>::FromValue(crc);
}

ara::core::Result<uint64_t>
CCrcCCITFalse::calc(const utils::pmr::String& data, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;

    if (std::numeric_limits<uint16_t>::max() < init)
    {
        ARA_PER_LOG_ERROR() << "Crc calc init value " << std::to_string(init) << " is too high";
        return ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
    }
    uint64_t dataLength { data.length() };
    if (std::numeric_limits<uint32_t>::max() < dataLength)
    {
        ARA_PER_LOG_ERROR() << "Crc calc data length " << std::to_string(dataLength) << " is too high";
        return ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #62852 () is allowed in cases where the initializer_list constructor is used.
    ara::core::Vector<uint8_t> buffer;
    try
    {
        buffer.resize(dataLength);
    }
    catch(std::bad_alloc&)
    {
        ARA_PER_LOG_ALLOC_FAILED(dataLength, "Resizing ara::core::Vector");
        return ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal);
    }
    static_cast<void>(memcpy(buffer.data(), data.c_str(), dataLength));

    uint64_t crc { Crc_CalculateCRC16(
        buffer.data(), static_cast<uint32_t>(dataLength), static_cast<uint16_t>(init), first) };
    return ara::core::Result<uint64_t>::FromValue(crc);
}
/* RULECHECKER_comment(1, 2, check_max_parameters, "Required by current design.", false) */
ara::core::Result<uint64_t>
CCrcEthernet::calc(const uint8_t* data, uint32_t length, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;

    if (std::numeric_limits<uint32_t>::max() < init)
    {
        ARA_PER_LOG_ERROR() << "Crc calc init value " << std::to_string(init) << " is too high";
        return ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
    }
    uint64_t crc { Crc_CalculateCRC32(data, length, static_cast<uint32_t>(init), first) };
    return ara::core::Result<uint64_t>::FromValue(crc);
}

ara::core::Result<uint64_t>
CCrcEthernet::calc(const utils::pmr::String& data, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;

    if (std::numeric_limits<uint32_t>::max() < init)
    {
        ARA_PER_LOG_ERROR() << "Crc calc init value " << std::to_string(init) << " is too high";
        return ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
    }
    uint64_t dataLength { data.length() };
    if (std::numeric_limits<uint32_t>::max() < dataLength)
    {
        ARA_PER_LOG_ERROR() << "Crc calc data length " << std::to_string(dataLength) << " is too high";
        return ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #62852 () is allowed in cases where the initializer_list constructor is used.
    ara::core::Vector<uint8_t> buffer;
    try
    {
        buffer.resize(dataLength);
    }
    catch(std::bad_alloc&)
    {
        ARA_PER_LOG_ALLOC_FAILED(dataLength, "Resizing ara::core::Vector");
        return ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal);
    }
    static_cast<void>(memcpy(buffer.data(), data.c_str(), dataLength));

    uint64_t crc { Crc_CalculateCRC32(
        buffer.data(), static_cast<uint32_t>(dataLength), static_cast<uint32_t>(init), first) };
    return ara::core::Result<uint64_t>::FromValue(crc);
}
/* RULECHECKER_comment(1, 2, check_max_parameters, "Required by current design.", false) */
ara::core::Result<uint64_t>
CCrc32P4::calc(const uint8_t* data, uint32_t length, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;

    if (std::numeric_limits<uint32_t>::max() < init)
    {
        ARA_PER_LOG_ERROR() << "Crc calc init value " << std::to_string(init) << " is too high";
        return ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
    }
    uint64_t crc { Crc_CalculateCRC32P4(data, length, static_cast<uint32_t>(init), first) };
    return ara::core::Result<uint64_t>::FromValue(crc);
}

ara::core::Result<uint64_t>
CCrc32P4::calc(const utils::pmr::String& data, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;

    if (std::numeric_limits<uint32_t>::max() < init)
    {
        ARA_PER_LOG_ERROR() << "Crc calc init value " << std::to_string(init) << " is too high";
        return ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
    }
    uint64_t dataLength { data.length() };
    if (std::numeric_limits<uint32_t>::max() < dataLength)
    {
        ARA_PER_LOG_ERROR() << "Crc calc data length " << std::to_string(dataLength) << " is too high";
        return ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #62852 () is allowed in cases where the initializer_list constructor is used.
    ara::core::Vector<uint8_t> buffer;
    try
    {
        buffer.resize(dataLength);
    }
    catch(std::bad_alloc&)
    {
        ARA_PER_LOG_ALLOC_FAILED(dataLength, "Resizing ara::core::Vector");
        return ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal);
    }
    static_cast<void>(memcpy(buffer.data(), data.c_str(), dataLength));

    uint64_t crc { Crc_CalculateCRC32P4(
        buffer.data(), static_cast<uint32_t>(dataLength), static_cast<uint32_t>(init), first) };
    return ara::core::Result<uint64_t>::FromValue(crc);
}
/* RULECHECKER_comment(1, 2, check_max_parameters, "Required by current design.", false) */
ara::core::Result<uint64_t>
CCrc0x42F0E1EBA9EA3693::calc(const uint8_t* data, uint32_t length, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;
    uint64_t crc { Crc_CalculateCRC64(data, length, init, first) };
    return ara::core::Result<uint64_t>::FromValue(crc);
}

ara::core::Result<uint64_t>
CCrc0x42F0E1EBA9EA3693::calc(const utils::pmr::String& data, uint64_t init, bool first)
{
    CHRONO_MEASUREMENT;

    uint64_t dataLength { data.length() };
    if (std::numeric_limits<uint32_t>::max() < dataLength)
    {
        ARA_PER_LOG_ERROR() << "Crc calc data length " << std::to_string(dataLength) << " is too high";
        return ara::core::Result<uint64_t>::FromError(ara::per::PerErrc::kExtArithmeticOverflow);
    }
    // coverity[autosar_cpp14_a8_5_2_violation:FALSE] #62852 () is allowed in cases where the initializer_list constructor is used.
    ara::core::Vector<uint8_t> buffer;
    try
    {
        buffer.resize(dataLength);
    }
    catch(std::bad_alloc&)
    {
        ARA_PER_LOG_ALLOC_FAILED(dataLength, "Resizing ara::core::Vector");
        return ara::core::Result<uint64_t>::FromError(PerErrc::kExtInternal);
    }
    static_cast<void>(memcpy(buffer.data(), data.c_str(), dataLength));

    uint64_t crc { Crc_CalculateCRC64(buffer.data(), static_cast<uint32_t>(dataLength), init, first) };
    return ara::core::Result<uint64_t>::FromValue(crc);
}

}  // namespace utils
