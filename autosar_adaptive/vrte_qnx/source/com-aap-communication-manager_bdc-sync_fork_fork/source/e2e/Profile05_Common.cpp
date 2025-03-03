#include "Profile05_Common.hpp"

#include "Crc.hpp"
#include "Profile05_Checker.hpp"
#include "Profile05_Protector.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace e2e
{
namespace profile05
{
bool isConfigValid(const ProfileConfig_05& profileConfig)
{
    bool checkOk{true};

    constexpr uint16_t HEADER_BIT_LEN{24U};
    constexpr uint16_t DATALEN_BIT_MAX{32768U};

    utils::Logger::GetInstance().LogDebug()
        << "Profile 5 isConfigValid: dataId=" << static_cast<uint32_t>(profileConfig.dataId)
        << " offset=" << static_cast<uint32_t>(profileConfig.offset)
        << " dataLength=" << static_cast<uint32_t>(profileConfig.dataLength)
        << " maxDeltaCounter=" << static_cast<uint32_t>(profileConfig.maxDeltaCounter);

    if (((profileConfig.offset % 8U) != 0U) || ((profileConfig.dataLength % 8U) != 0U))
    {
        utils::Logger::GetInstance().LogError()
            << "Profile 5 configuration invalid for dataId =" << profileConfig.dataId
            << " offset and dataLength must be multiple of 8 bits!"
            << "  offset=" << static_cast<uint32_t>(profileConfig.offset)
            << ", dataLength=" << static_cast<uint32_t>(profileConfig.dataLength);
        checkOk = false;
    }

    if ((profileConfig.dataLength < HEADER_BIT_LEN) || (profileConfig.dataLength > DATALEN_BIT_MAX)
        || ((profileConfig.dataLength - HEADER_BIT_LEN) < profileConfig.offset))
    {
        utils::Logger::GetInstance().LogError()
            << "Profile 5 configuration invalid for dataId =" << profileConfig.dataId
            << " Data Length Configuration error!"
            << "  dataLength (" << static_cast<uint32_t>(profileConfig.dataLength) << ")"
            << "should be >= then header size (" << HEADER_BIT_LEN << ")"
            << "; dataLength (" << static_cast<uint32_t>(profileConfig.dataLength) << ")"
            << " should be <= then DATALEN_BIT_MAX(" << DATALEN_BIT_MAX << ")"
            << "; dataLength (" << static_cast<uint32_t>(profileConfig.dataLength) << ")"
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

    const ProfileConfig_05& p5 = static_cast<const ProfileConfig_05&>(cde);
    if (isConfigValid(p5))
    {
        retValue = std::make_unique<Protector>(p5);
    }
    else
    {
        utils::Logger::GetInstance().LogError() << "CreateE2EProtector: Profile 5 config NOK!";
    }

    return retValue;
}

// clang-format off
/* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Parameter is casted to sub class", true) */
// clang-format on
std::unique_ptr<IE2EChecker> createE2EChecker(const ProfileConfig& cde)
{
    std::unique_ptr<IE2EChecker> retValue{};

    const ProfileConfig_05& p5 = static_cast<const ProfileConfig_05&>(cde);
    if (isConfigValid(p5))
    {
        retValue = std::make_unique<Checker>(p5);
    }
    else
    {
        utils::Logger::GetInstance().LogError() << "CreateE2EChecker: Profile 5 config NOK!";
    }

    return retValue;
}

uint16_t ProfileCommon::calculateCrc(const uint8_t buffer[], const uint16_t length) const
{
    constexpr uint16_t crcSize{2U};
    constexpr uint16_t startValue{0xFFFFU};

    uint16_t result{0U};

    if (mConfig.offset > 0U)
    {
        result = crc::crc16(buffer, static_cast<std::size_t>(mConfig.offset), startValue, true);
        result = crc::crc16(&buffer[mConfig.offset + crcSize],
                            // clang-format off
                            // coverity[autosar_cpp14_a4_7_1_violation] Because length must be greater than or equal to (mConfig.offset + HEADER_LENGTH)
                            static_cast<std::size_t>(length) - mConfig.offset - crcSize,
                            // clang-format on
                            result,
                            false);
    }
    else
    {
        // coverity[autosar_cpp14_a4_7_1_violation] Because length must be greater than or equal to HEADER_LENGTH
        result = crc::crc16(&buffer[crcSize], static_cast<std::size_t>(length) - crcSize, startValue, true);
    }

    uint8_t dataIdLSB{static_cast<uint8_t>(mConfig.dataId & 0xFFU)};
    result            = crc::crc16(&dataIdLSB, 1UL, result, false);

    uint8_t dataIdMSB{static_cast<uint8_t>((mConfig.dataId & 0xFF00U) >> 8u)};
    result            = crc::crc16(&dataIdMSB, 1UL, result, false);

    return result;
}

ProfileCommon::ProfileCommon(const ProfileConfig_05& profileConfig, const uint8_t counterValue)
    : mConfig(profileConfig), mCounter(counterValue)
{
    mConfig.dataLength /= 8U;
    mConfig.offset /= 8U;
}

} // namespace profile05
} // namespace e2e
} // namespace com
