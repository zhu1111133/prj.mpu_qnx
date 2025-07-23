#include "Profile06_Common.hpp"

#include "Profile06_Checker.hpp"
#include "Profile06_Protector.hpp"
#include "crc/Crc.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace e2e
{
namespace profile06
{
// clang-format off
// coverity[autosar_cpp14_m3_4_1_violation] This is a file-static variable, should be kept here for better readability and maintenance.
static constexpr uint16_t HEADER_BIT_LEN{40U};
// coverity[autosar_cpp14_m3_4_1_violation] This is a file-static variable, should be kept here for better readability and maintenance.
static constexpr uint16_t DATALEN_BIT_MAX{32768U}; // max data length: 4KB
// clang-format on

bool isConfigValid(const ProfileConfig_06& profileConfig)
{
    bool checkOk{true};

    utils::Logger::GetInstance().LogDebug()
        << "Profile 6 isConfigValid: dataId=" << static_cast<uint32_t>(profileConfig.dataId)
        << " offset=" << static_cast<uint32_t>(profileConfig.offset)
        << " minDataLength=" << static_cast<uint32_t>(profileConfig.minDataLength)
        << " maxDataLength=" << static_cast<uint32_t>(profileConfig.maxDataLength)
        << " maxDeltaCounter=" << static_cast<uint32_t>(profileConfig.maxDeltaCounter);

    if (((profileConfig.offset % 8U) != 0U) || ((profileConfig.minDataLength % 8U) != 0U)
        || ((profileConfig.maxDataLength % 8U) != 0U))
    {
        utils::Logger::GetInstance().LogError()
            << "Profile 6 configuration invalid for dataId =" << profileConfig.dataId
            << " offset, minDataLength and maxDataLength must be multiple of 8 bits!"
            << "  offset=" << static_cast<uint32_t>(profileConfig.offset)
            << ", minDataLength=" << static_cast<uint32_t>(profileConfig.minDataLength)
            << ", maxDataLength=" << static_cast<uint32_t>(profileConfig.maxDataLength);
        checkOk = false;
    }

    if ((profileConfig.minDataLength < HEADER_BIT_LEN) || (profileConfig.maxDataLength < profileConfig.minDataLength)
        || (profileConfig.maxDataLength > DATALEN_BIT_MAX)
        || ((profileConfig.maxDataLength - HEADER_BIT_LEN) < profileConfig.offset))
    {
        utils::Logger::GetInstance().LogError()
            << "Profile 6 configuration invalid for dataId =" << profileConfig.dataId
            << " Data Length Configuration error!"
            << "  minDataLength (" << static_cast<uint32_t>(profileConfig.minDataLength) << ")"
            << "should be >= then HEADER_BIT_LEN (" << HEADER_BIT_LEN << ")"
            << "; maxDataLength (" << static_cast<uint32_t>(profileConfig.maxDataLength) << ")"
            << " should be >= then minDataLength(" << static_cast<uint32_t>(profileConfig.minDataLength) << ")"
            << "; maxDataLength (" << static_cast<uint32_t>(profileConfig.maxDataLength) << ")"
            << " should be <= then DATALEN_BIT_MAX(" << DATALEN_BIT_MAX << ")"
            << "; maxDataLength (" << static_cast<uint32_t>(profileConfig.maxDataLength) << ")"
            << " - HEADER_BIT_LEN (" << HEADER_BIT_LEN << ")"
            << " should be >= then offset(" << static_cast<uint32_t>(profileConfig.offset) << ")";
        checkOk = false;
    }

    return checkOk;
}

// clang-format off
/* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Parameter is casted to sub class", true) */
// clang-format on
std::unique_ptr<IE2EProtector> createE2EProtector(const ProfileConfig& cde)
{
    std::unique_ptr<IE2EProtector> retValue{};

    const ProfileConfig_06& p6 = static_cast<const ProfileConfig_06&>(cde);
    if (isConfigValid(p6))
    {
        retValue = std::make_unique<Protector>(p6);
    }
    else
    {
        utils::Logger::GetInstance().LogError() << "CreateE2EProtector: Profile 6 config NOK!";
    }

    return retValue;
}

// clang-format off
/* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Parameter is casted to sub class", true) */
// clang-format on
std::unique_ptr<IE2EChecker> createE2EChecker(const ProfileConfig& cde)
{
    std::unique_ptr<IE2EChecker> retValue{};

    const ProfileConfig_06& p6 = static_cast<const ProfileConfig_06&>(cde);
    if (isConfigValid(p6))
    {
        retValue = std::make_unique<Checker>(p6);
    }
    else
    {
        utils::Logger::GetInstance().LogError() << "CreateE2EChecker: Profile 6 config NOK!";
    }

    return retValue;
}

uint16_t ProfileCommon::calculateCrc(const uint8_t buffer[], std::size_t length) const
{
    constexpr uint16_t crcSize{2U};
    constexpr uint16_t defaultStartValue{0xFFFFU};

    uint16_t result{0U};

    if (mConfig.offset > 0U)
    {
        result = crc::crc16(buffer, static_cast<std::size_t>(mConfig.offset), defaultStartValue, true);
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] Because length must be greater than or equal to (mConfig.offset + HEADER_LENGTH)
        result = crc::crc16(&buffer[mConfig.offset + crcSize], length - mConfig.offset - crcSize, result, false);
        // clang-format on
    }
    else
    {
        // clang-format off
        // coverity[autosar_cpp14_a4_7_1_violation] Because length must be greater than or equal to HEADER_LENGTH
        result = crc::crc16(&buffer[crcSize], length - crcSize, defaultStartValue, true);
        // clang-format on
    }

    uint8_t dataIdMSB{static_cast<uint8_t>((mConfig.dataId & 0xFF00U) >> 8U)};
    result            = crc::crc16(&dataIdMSB, 1UL, result, false);

    uint8_t dataIdLSB{static_cast<uint8_t>(mConfig.dataId & 0xFFU)};
    result            = crc::crc16(&dataIdLSB, 1UL, result, false);

    return result;
}

ProfileCommon::ProfileCommon(const ProfileConfig_06& profileConfig, uint8_t counter)
    : mConfig(profileConfig), mCounter(counter)
{
    mConfig.minDataLength = profileConfig.minDataLength / 8U;
    mConfig.maxDataLength = profileConfig.maxDataLength / 8U;
    mConfig.offset        = profileConfig.offset / 8U;
}

} // namespace profile06
} // namespace e2e
} // namespace com
