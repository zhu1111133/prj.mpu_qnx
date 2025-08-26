//=============================================================================
// C O P Y R I G H T
//-----------------------------------------------------------------------------
// Copyright (c) 2022 by DENSO CORPORATION and Robert Bosch GmbH.
// All rights reserved.
//
// This file is property of DENSO CORPORATION and Robert Bosch GmbH. Any
// unauthorized copy, use or distribution is an offensive act against
// international law and may be prosecuted under federal law. Its content is
// company confidential.
//=============================================================================
#include "Profile04m_Common.hpp"

#include "Crc.hpp"
#include "utils/Logger.hpp"

namespace com
{
namespace e2e
{
namespace profile04m
{
bool isConfigValid(const ProfileConfig_04m& profileConfig)
{
    bool checkOk = true;

    constexpr uint32_t HEADER_BIT_LEN{128U};
    constexpr uint32_t DATALEN_BIT_MAX{32768U};    // Max data to be transmitted 4 kbyte
    constexpr uint32_t SOURCE_ID_MAX{0x0FFFFFFFU}; // SourceId is 28bits

    utils::Logger::GetInstance().LogDebug()
        << "Profile 4m isConfigValid: dataId=" << profileConfig.dataId
        << " sourceId=" << static_cast<uint32_t>(profileConfig.sourceId)
        << " offset=" << static_cast<uint32_t>(profileConfig.offset)
        << " minDataLength=" << static_cast<uint32_t>(profileConfig.minDataLength)
        << " maxDataLength=" << static_cast<uint32_t>(profileConfig.maxDataLength)
        << " maxDeltaCounter=" << static_cast<uint32_t>(profileConfig.maxDeltaCounter);

    if (profileConfig.sourceId > SOURCE_ID_MAX)
    {
        utils::Logger::GetInstance().LogError()
            << "Profile 4m configuration invalid for dataId =" << profileConfig.dataId
            << "sourceId should be <= " << SOURCE_ID_MAX << " !"
            << " sourceId=" << static_cast<uint32_t>(profileConfig.sourceId);
        checkOk = false;
    }

    if (((profileConfig.offset % 8U) != 0U) || ((profileConfig.minDataLength % 8U) != 0U)
        || ((profileConfig.maxDataLength % 8U) != 0U))
    {
        utils::Logger::GetInstance().LogError()
            << "Profile 4m configuration invalid for dataId =" << profileConfig.dataId
            << " sourceId=" << static_cast<uint32_t>(profileConfig.sourceId)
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
            << "Profile 4m configuration invalid for dataId =" << profileConfig.dataId
            << " sourceId=" << static_cast<uint32_t>(profileConfig.sourceId) << " Data Length Configuration error!"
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
    // compute CRC on data after CRC bytes
    // part of E2E header(MessageType, MessageResult, SourceID) is after CRC bytes
    result = crc::crc32(&buffer[mConfig.offset + SOURCEID_POS_IN_DATA],
                        length - mConfig.offset - SOURCEID_POS_IN_DATA,
                        result,
                        false);

    return result;
}

ProfileCommon::~ProfileCommon()
{
}

ProfileCommon::ProfileCommon(const ProfileConfig_04m& profileConfig, const uint16_t counterValue)
    : mConfig(profileConfig), mCounter(counterValue)
{
    mConfig.minDataLength /= 8U;
    mConfig.maxDataLength /= 8U;
    mConfig.offset /= 8U;
}

} // namespace profile04m
} // namespace e2e
} // namespace com
