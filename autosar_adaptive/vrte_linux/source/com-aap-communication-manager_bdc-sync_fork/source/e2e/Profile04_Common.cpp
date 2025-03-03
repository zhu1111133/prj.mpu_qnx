#include "Profile04_Common.hpp"

#include "Crc.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace e2e
{
namespace profile04
{
bool isConfigValid(const ProfileConfig_04& profileConfig)
{
    bool checkOk = true;

    constexpr uint32_t HEADER_BIT_LEN{96U};
    constexpr uint32_t DATALEN_BIT_MAX{32768U}; // Max data to be transmitted 32 kbyte

    utils::Logger::GetInstance().LogDebug()
        << "Profile 4 isConfigValid: dataId=" << profileConfig.dataId
        << " offset=" << static_cast<uint32_t>(profileConfig.offset)
        << " minDataLength=" << static_cast<uint32_t>(profileConfig.minDataLength)
        << " maxDataLength=" << static_cast<uint32_t>(profileConfig.maxDataLength)
        << " maxDeltaCounter=" << static_cast<uint32_t>(profileConfig.maxDeltaCounter);

    if (((profileConfig.offset % 8U) != 0U) || ((profileConfig.minDataLength % 8U) != 0U)
        || ((profileConfig.maxDataLength % 8U) != 0U))
    {
        utils::Logger::GetInstance().LogError()
            << "Profile 4 configuration invalid for dataId =" << profileConfig.dataId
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
            << "Profile 4 configuration invalid for dataId =" << profileConfig.dataId
            << " Data Length Configuration error!"
            << "  minDataLength (" << static_cast<uint32_t>(profileConfig.minDataLength) << ")"
            << "should be >= then header size (" << HEADER_BIT_LEN << ")"
            << "; maxDataLength (" << static_cast<uint32_t>(profileConfig.maxDataLength) << ")"
            << " should be >= then minDataLength(" << static_cast<uint32_t>(profileConfig.minDataLength) << ")"
            << "; maxDataLength (" << static_cast<uint32_t>(profileConfig.maxDataLength) << ")"
            << " should be <= then DATALEN_BIT_MAX(" << DATALEN_BIT_MAX << ")"
            << "; maxDataLength (" << static_cast<uint32_t>(profileConfig.maxDataLength) << ")"
            << " - HeaderLength (" << HEADER_BIT_LEN << ")"
            << " should be >= then offset(" << static_cast<uint32_t>(profileConfig.offset) << ")";
        checkOk = false;
    }

    return checkOk;
}

uint32_t ProfileCommon::calculateCrc(const uint8_t* buffer, const uint32_t length)
{
    constexpr uint32_t CRCSTARTVALUE{0xFFFFFFFFU};

    // compute CRC on data before CRC bytes
    uint32_t result = crc::crc32(&buffer[0], mConfig.offset + CRC_POS_IN_DATA, CRCSTARTVALUE, true);
    // compute CRC on data after CRC bytes, if any left
    if (length > (mConfig.offset + HEADER_LENGTH))
    {
        result = crc::crc32(&buffer[mConfig.offset + HEADER_LENGTH],
                            length - mConfig.offset - HEADER_LENGTH,
                            result,
                            false);
    }

    return result;
}

ProfileCommon::~ProfileCommon()
{
}

ProfileCommon::ProfileCommon(const ProfileConfig_04& profileConfig, const uint16_t counterValue)
    : mConfig(profileConfig), mCounter(counterValue)
{
    mConfig.minDataLength /= 8U;
    mConfig.maxDataLength /= 8U;
    mConfig.offset /= 8U;
}

} // namespace profile04
} // namespace e2e
} // namespace com
