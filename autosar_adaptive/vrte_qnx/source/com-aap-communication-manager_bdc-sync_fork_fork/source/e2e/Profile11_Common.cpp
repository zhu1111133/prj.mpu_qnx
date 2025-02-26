#include "Profile11_Common.hpp"

#include "Crc.hpp"
#include "Profile11_Checker.hpp"
#include "Profile11_Protector.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace e2e
{
namespace profile11
{
bool isConfigValid(const ProfileConfig_11& profileConfig)
{
    bool checkOk{true};

    constexpr uint16_t HEADER_BIT_LEN{16U};
    constexpr uint16_t DATALEN_BIT_MAX{32768U};
    constexpr uint8_t COUNTER_MAX{0x0EU};

    utils::Logger::GetInstance().LogDebug()
        << "Profile 11 isConfigValid: dataId=" << static_cast<uint32_t>(profileConfig.dataId)
        << " crcOffset=" << static_cast<uint32_t>(profileConfig.crcOffset)
        << " dataIdMode=" << static_cast<uint32_t>(profileConfig.dataIdMode)
        << " dataLength=" << static_cast<uint32_t>(profileConfig.dataLength)
        << " maxDeltaCounter=" << static_cast<uint32_t>(profileConfig.maxDeltaCounter);

    if (((profileConfig.crcOffset % 8U) != 0U) || ((profileConfig.dataLength % 8U) != 0U))
    {
        utils::Logger::GetInstance().LogError()
            << "Profile 11 configuration invalid for dataId =" << profileConfig.dataId
            << " crcOffset and dataLength must be multiple of 8 bits!"
            << "  crcOffset=" << static_cast<uint32_t>(profileConfig.crcOffset)
            << ", dataLength=" << static_cast<uint32_t>(profileConfig.dataLength);
        checkOk = false;
    }

    if ((profileConfig.dataIdMode != DATAID_NIBBLE) && (profileConfig.dataIdMode != DATAID_BOTH))
    {
        utils::Logger::GetInstance().LogError()
            << "Profile 11 configuration invalid for dataId =" << profileConfig.dataId << " dataIdMode invalid value!"
            << "  dataIdMode=" << static_cast<uint32_t>(profileConfig.dataIdMode) << ")";
        checkOk = false;
    }

    if (profileConfig.maxDeltaCounter > COUNTER_MAX)
    {
        utils::Logger::GetInstance().LogError()
            << "Profile 11 configuration invalid for dataId =" << profileConfig.dataId << " maxDeltaCounter ("
            << static_cast<uint32_t>(profileConfig.maxDeltaCounter) << ")"
            << "should be <= then COUNTER_MAX(" << COUNTER_MAX << ")";
        checkOk = false;
    }

    if ((profileConfig.dataLength < HEADER_BIT_LEN) || (profileConfig.dataLength > DATALEN_BIT_MAX)
        || ((profileConfig.dataLength - 8U) < profileConfig.crcOffset))
    {
        utils::Logger::GetInstance().LogError()
            << "Profile 11 configuration invalid for dataId =" << profileConfig.dataId
            << " Data Length Configuration error!"
            << "  dataLength (" << static_cast<uint32_t>(profileConfig.dataLength) << ")"
            << "should be >= then header size (" << HEADER_BIT_LEN << ")"
            << "; dataLength (" << static_cast<uint32_t>(profileConfig.dataLength) << ")"
            << " should be <= then DATALEN_BIT_MAX(" << DATALEN_BIT_MAX << ")"
            << "; dataLength (" << static_cast<uint32_t>(profileConfig.dataLength) << ")"
            << " - 8 should be >= then crcOffset(" << static_cast<uint32_t>(profileConfig.crcOffset) << ")"
            << ")";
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

    const ProfileConfig_11& p11 = static_cast<const ProfileConfig_11&>(cde);
    if (isConfigValid(p11))
    {
        retValue = std::make_unique<Protector>(p11);
    }
    else
    {
        utils::Logger::GetInstance().LogError() << "CreateE2EProtector: Profile 11 config NOK!";
    }

    return retValue;
}

// clang-format off
/* RULECHECKER_comment(2, 1, check_cheap_to_copy_in_parameter, "Parameter is casted to sub class", true) */
// clang-format on
std::unique_ptr<IE2EChecker> createE2EChecker(const ProfileConfig& cde)
{
    std::unique_ptr<IE2EChecker> retValue{};

    const ProfileConfig_11& p11 = static_cast<const ProfileConfig_11&>(cde);
    if (isConfigValid(p11))
    {
        retValue = std::make_unique<Checker>(p11);
    }
    else
    {
        utils::Logger::GetInstance().LogError() << "CreateE2EChecker: Profile 11 config NOK!";
    }

    return retValue;
}

uint8_t ProfileCommon::calculateCrc(const uint8_t buffer[]) const
{
    constexpr uint32_t CRC_BYTE_SIZE{1U};
    constexpr uint8_t CRC_STARTVALUE{0xFFU};
    constexpr uint32_t DATAID_CRC_CALCSIZE{1U};
    constexpr uint16_t MASK_BYTE{0xFFU};

    uint8_t dataIdLowByte{static_cast<uint8_t>(mConfig.dataId & MASK_BYTE)};
    uint8_t result{crc::crc8(&dataIdLowByte, DATAID_CRC_CALCSIZE, CRC_STARTVALUE, true)};

    if (mConfig.dataIdMode == DATAID_BOTH)
    {
        uint8_t dataIdHighByte{static_cast<uint8_t>(mConfig.dataId >> 8U)};
        result = crc::crc8(&dataIdHighByte, DATAID_CRC_CALCSIZE, result, false);
    }
    else
    {
        uint8_t crcCalcData_Zero{0U};
        result                   = crc::crc8(&crcCalcData_Zero, DATAID_CRC_CALCSIZE, result, false);
    }

    if (mConfig.crcOffset > 0U)
    {
        result = crc::crc8(buffer, static_cast<uint32_t>(mConfig.crcOffset), result, false);

        if (mConfig.dataLength > (mConfig.crcOffset + CRC_BYTE_SIZE))
        {
            result = crc::crc8(&buffer[mConfig.crcOffset + CRC_BYTE_SIZE],
                               static_cast<uint32_t>(mConfig.dataLength) - mConfig.crcOffset - CRC_BYTE_SIZE,
                               result,
                               false);
        }
    }
    else
    {
        result = crc::crc8(&buffer[CRC_BYTE_SIZE],
                           static_cast<uint32_t>(mConfig.dataLength) - CRC_BYTE_SIZE,
                           result,
                           false);
    }
    return result;
}

ProfileCommon::ProfileCommon(const ProfileConfig_11& profileConfig, const uint8_t counterValue)
    : mConfig(profileConfig), mCounter(counterValue)
{
    mConfig.dataLength /= 8U;
    mConfig.crcOffset /= 8U;
}

} // namespace profile11
} // namespace e2e
} // namespace com
