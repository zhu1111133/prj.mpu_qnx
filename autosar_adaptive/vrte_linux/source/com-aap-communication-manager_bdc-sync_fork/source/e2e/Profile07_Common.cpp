#include "Profile07_Common.hpp"

#include "Crc.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace e2e
{
namespace profile07
{
bool isConfigValid(const ProfileConfig_07& profileConfig)
{
    bool checkOk = true;

    constexpr uint32_t HEADER_BIT_LEN{160U};
    constexpr uint32_t DATALEN_BIT_MAX{0x2000000U}; // Max data to be transmited 4 Mbyte

    utils::Logger::GetInstance().LogDebug()
        << "Profile 7 isConfigValid: dataId=" << profileConfig.dataId << " offset=" << profileConfig.offset
        << " minDataLength=" << profileConfig.minDataLength << " maxDataLength=" << profileConfig.maxDataLength
        << " maxDeltaCounter=" << profileConfig.maxDeltaCounter;

    if (((profileConfig.offset % 8U) != 0U) || ((profileConfig.minDataLength % 8U) != 0U)
        || ((profileConfig.maxDataLength % 8U) != 0U))
    {
        utils::Logger::GetInstance().LogError()
            << "Profile 7 configuration invalid for dataId =" << profileConfig.dataId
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
            << "Profile 7 configuration invalid for dataId =" << profileConfig.dataId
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

uint64_t ProfileCommon::calculateCrc(const uint8_t* buffer, const uint32_t length)
{
    constexpr uint32_t CRC_BYTE_SIZE{8U};
    constexpr uint64_t CRCSTARTVALUE{0xFFFFFFFFFFFFFFFFULL};
    uint64_t result = CRCSTARTVALUE;

    /* If the E2E header is not placed at the start,
     * then we need to calculate the CRC before and after its location */
    if (mConfig.offset > 0U)
    {
        result = crc::crc64(&buffer[0], mConfig.offset, CRCSTARTVALUE, true);
        result = crc::crc64(&buffer[mConfig.offset + CRC_BYTE_SIZE],
                            length - mConfig.offset - CRC_BYTE_SIZE,
                            result,
                            false);
    }
    else
    {
        result = crc::crc64(&buffer[CRC_BYTE_SIZE], length - CRC_BYTE_SIZE, result, true);
    }

    return result;
}

ProfileCommon::~ProfileCommon()
{
}

ProfileCommon::ProfileCommon(const ProfileConfig_07& profileConfig, const uint32_t counterValue)
    : mConfig(profileConfig), mCounter(counterValue)
{
    mConfig.minDataLength /= 8U;
    mConfig.maxDataLength /= 8U;
    mConfig.offset /= 8U;
}

} // namespace profile07
} // namespace e2e
} // namespace com
